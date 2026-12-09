/**
 * @file
 * @brief 언어 서버 프로세스와 JSON-RPC 요청 및 응답을 처리합니다.
 * @ingroup NativeIDE
 */

#include "FLanguageServer.h"
#include "Core/Types.h"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <memory>
#include <string_view>
#include <utility>

using namespace NativeIDE;

/** @brief 언어 서버 구현에서만 사용하는 보조 선언을 묶습니다. */
namespace {
    /** @brief 운영체제 핸들의 수명이 끝날 때 핸들을 닫습니다. */
    struct FHandleCloser {
        /**
         * @brief 핸들 Closer에 정의된 호출 동작을 실행합니다.
         * @param Handle 처리에 사용할 핸들입니다.
         */
        void operator()(HANDLE Handle) const;
    };

    void FHandleCloser::operator()(HANDLE Handle) const {
        CloseHandle(Handle);
    }

    /** @brief 언어 서버에서 사용하는 핸들의 타입 별칭입니다. */
    using FHandle = std::unique_ptr<void, FHandleCloser>;

    /**
     * @brief Pipe를 구성합니다.
     * @param Read 처리에 사용할 읽기입니다.
     * @param Write 처리에 사용할 쓰기입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool MakePipe(FHandle& Read, FHandle& Write) {
        SECURITY_ATTRIBUTES Attributes{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
        HANDLE ReadHandle{};
        HANDLE WriteHandle{};
        if (!CreatePipe(&ReadHandle, &WriteHandle, &Attributes, 0)) {
            return false;
        }

        Read.reset(ReadHandle);
        Write.reset(WriteHandle);
        return true;
    }

    /**
     * @brief Packet를 기록합니다.
     * @param Output 처리에 사용할 출력입니다.
     * @param Packet 처리에 사용할 Packet입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool WritePacket(HANDLE Output, std::string_view Packet) {
        while (!Packet.empty()) {
            DWORD Count{};
            if (!WriteFile(Output, Packet.data(), static_cast<DWORD>(std::min<size_t>(Packet.size(), 65536)), &Count, nullptr) || Count == 0) {
                return false;
            }

            Packet.remove_prefix(Count);
        }

        return true;
    }
}

FLanguageServer::~FLanguageServer() {
    Stop();
}

bool FLanguageServer::Start(const std::filesystem::path& Executable, const std::filesystem::path& Directory, std::wstring_view Arguments) {
    Stop();

    std::error_code Error{};
    if (!std::filesystem::is_regular_file(Executable, Error)) {
        return false;
    }

    FHandle Job{CreateJobObjectW(nullptr, nullptr)};
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION Limits{};
    Limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (Job == nullptr || !SetInformationJobObject(Job.get(), JobObjectExtendedLimitInformation, &Limits, sizeof(Limits))) {
        return false;
    }

    FHandle ChildInput{};
    FHandle ParentInput{};
    FHandle ParentOutput{};
    FHandle ChildOutput{};
    if (!MakePipe(ChildInput, ParentInput) || !MakePipe(ParentOutput, ChildOutput) || !SetHandleInformation(ParentInput.get(), HANDLE_FLAG_INHERIT, 0) || !SetHandleInformation(ParentOutput.get(), HANDLE_FLAG_INHERIT, 0)) {
        return false;
    }

    SECURITY_ATTRIBUTES Attributes{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    const HANDLE ErrorHandle{CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &Attributes, OPEN_EXISTING, 0, nullptr)};
    if (ErrorHandle == INVALID_HANDLE_VALUE) {
        return false;
    }
    const FHandle ChildError{ErrorHandle};

    SIZE_T AttributeSize{};
    InitializeProcThreadAttributeList(nullptr, 2, 0, &AttributeSize);
    const auto AttributeStorage{std::make_unique<std::byte[]>(AttributeSize)};
    auto* AttributeList{reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(AttributeStorage.get())};
    if (!InitializeProcThreadAttributeList(AttributeList, 2, 0, &AttributeSize)) {
        return false;
    }

    Core::TStaticArray<HANDLE, 3> Handles{ChildInput.get(), ChildOutput.get(), ChildError.get()};
    HANDLE JobHandle{Job.get()};
    STARTUPINFOEXW Startup{};
    Startup.StartupInfo.cb = sizeof(Startup);
    Startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    Startup.StartupInfo.hStdInput = ChildInput.get();
    Startup.StartupInfo.hStdOutput = ChildOutput.get();
    Startup.StartupInfo.hStdError = ChildError.get();
    Startup.lpAttributeList = AttributeList;
    PROCESS_INFORMATION Process{};
    std::wstring Command{L"\"" + Executable.wstring() + L"\" "};
    Command += Arguments;
    const bool AttributesSet{UpdateProcThreadAttribute(AttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, Handles.data(), sizeof(Handles), nullptr, nullptr) && UpdateProcThreadAttribute(AttributeList, 0, PROC_THREAD_ATTRIBUTE_JOB_LIST, &JobHandle, sizeof(JobHandle), nullptr, nullptr)};
    const bool Started{AttributesSet && CreateProcessW(Executable.c_str(), Command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW | EXTENDED_STARTUPINFO_PRESENT, nullptr, Directory.c_str(), &Startup.StartupInfo, &Process)};
    DeleteProcThreadAttributeList(AttributeList);
    if (!Started) {
        return false;
    }

    CloseHandle(Process.hThread);
    mProcess = Process.hProcess;
    mJob = Job.release();
    mInput = ParentInput.release();
    mOutput = ParentOutput.release();
    mRunning = true;
    try {
        mReader = std::jthread{[this]() {
            Read();
        }};
        mWriter = std::jthread{[this](std::stop_token Stop) {
            Write(Stop);
        }};
    } catch (const std::system_error&) {
        Stop();
        return false;
    }
    return true;
}

void FLanguageServer::Stop() {
    if (mProcess == nullptr) {
        return;
    }

    mRunning = false;
    mWriter.request_stop();
    mQueued.notify_all();
    CloseHandle(std::exchange(mJob, nullptr));
    if (mReader.joinable()) {
        mReader.join();
    }
    if (mWriter.joinable()) {
        mWriter.join();
    }

    CloseHandle(std::exchange(mInput, nullptr));
    CloseHandle(std::exchange(mOutput, nullptr));
    WaitForSingleObject(mProcess, INFINITE);
    CloseHandle(std::exchange(mProcess, nullptr));
    mIncoming.clear();
    mOutgoing.clear();
}

bool FLanguageServer::IsRunning() const {
    return mRunning;
}

void FLanguageServer::Send(std::string Message) {
    if (mRunning) {
        const std::lock_guard Lock{mMutex};
        mOutgoing.push_back(std::move(Message));
        mQueued.notify_one();
    }
}

std::vector<std::string> FLanguageServer::TakeMessages() {
    const std::lock_guard Lock{mMutex};
    return std::exchange(mIncoming, {});
}

void FLanguageServer::Read() {
    constexpr std::string_view ContentLength{"Content-Length: "};
    Core::TStaticArray<char, 8192> Bytes{};
    std::string Buffer{};
    DWORD Count{};
    while (mRunning && ReadFile(mOutput, Bytes.data(), static_cast<DWORD>(Bytes.size()), &Count, nullptr) && Count != 0) {
        Buffer.append(Bytes.data(), Count);
        for (;;) {
            const auto HeaderEnd{Buffer.find("\r\n\r\n")};
            if (HeaderEnd == std::string::npos && Buffer.size() <= Bytes.size()) {
                break;
            }

            const auto LengthStart{Buffer.find(ContentLength)};
            size_t Length{};
            if (HeaderEnd == std::string::npos || LengthStart == std::string::npos || LengthStart + ContentLength.size() >= HeaderEnd || std::from_chars(Buffer.data() + LengthStart + ContentLength.size(), Buffer.data() + HeaderEnd, Length).ec != std::errc{} || Length > 32 * 1024 * 1024) {
                mRunning = false;
                mQueued.notify_all();
                return;
            }

            const size_t Body{HeaderEnd + 4};
            if (Buffer.size() - Body < Length) {
                break;
            }

            {
                const std::lock_guard Lock{mMutex};
                mIncoming.emplace_back(Buffer.substr(Body, Length));
            }
            Buffer.erase(0, Body + Length);
        }
    }

    mRunning = false;
    mQueued.notify_all();
}

void FLanguageServer::Write(std::stop_token Stop) {
    while (!Stop.stop_requested() && mRunning) {
        std::unique_lock Lock{mMutex};
        mQueued.wait(Lock, Stop, [this]() {
            return !mOutgoing.empty() || !mRunning;
        });
        auto Messages{std::exchange(mOutgoing, {})};
        Lock.unlock();

        for (const auto& Message : Messages) {
            if (Stop.stop_requested() || !WritePacket(mInput, "Content-Length: " + std::to_string(Message.size()) + "\r\n\r\n") || !WritePacket(mInput, Message)) {
                mRunning = false;
                return;
            }
        }
    }
}
