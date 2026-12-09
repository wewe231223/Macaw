/**
 * @file
 * @brief 스트리밍 셀의 액터를 읽고 로딩 결과를 주 스레드에 전달합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/FWorldSerializer.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"

#include <atomic>
#include <filesystem>
#include <memory>
#include <thread>

namespace Serialization {
	class FJsonArchive;
}

namespace Engine {

	class ULevel;
	class UWorld;

	// 비동기 셀 로딩 작업의 진행 단계
	/** @brief 셀 파일을 읽는 작업의 진행과 완료 상태를 구분합니다. */
	enum class ECellLoadJobState : Uint8 {
		/** @brief 대기 중입니다. */
		Idle,
		/** @brief Parsing 비동기에 해당하는 셀 로드 작업 상태입니다. */
		ParsingAsync,
		/** @brief Deserializing 액터 목록에 해당하는 셀 로드 작업 상태입니다. */
		DeserializingActors,
		/** @brief Finalizing 참조 목록에 해당하는 셀 로드 작업 상태입니다. */
		FinalizingReferences,
		/** @brief Adding 액터 목록에 해당하는 셀 로드 작업 상태입니다. */
		AddingActors,
		/** @brief 준비됨에 해당하는 셀 로드 작업 상태입니다. */
		Ready,
		/** @brief 작업을 진행하는 중 오류가 발생했습니다. */
		Failed
	};

	// 워커 스레드 파일 파싱과 메인 스레드 분할 역직렬화로 셀 스트리밍 레벨을 준비
	/** @brief 스트리밍 셀의 액터를 읽고 로딩 결과를 주 스레드에 전달합니다. */
	class FCellLoadJob {
	public:
		/** @brief 셀 로드 작업을 기본 초기 상태로 구성합니다. */
		FCellLoadJob();
		/** @brief 셀 로드 작업의 수명을 종료합니다. */
		~FCellLoadJob();

		/** @brief 셀 로드 작업의 복사 생성을 금지합니다. */
		FCellLoadJob(const Engine::FCellLoadJob&) = delete;
		/**
		 * @brief 오른쪽 피연산자의 상태를 셀 로드 작업에 대입합니다.
		 * @return 대입 후 현재 객체의 참조입니다.
		 */
		Engine::FCellLoadJob& operator=(const Engine::FCellLoadJob&) = delete;

	public:
		/**
		 * @brief 셀 로드 작업을 시작합니다.
		 * @param CellIndex 처리에 사용할 셀 좌표입니다.
		 * @param FilePath 처리에 사용할 파일 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool Start(const Engine::FCellIndex& CellIndex, const std::filesystem::path& FilePath);

		// 공유 프레임 예산 내에서 역직렬화 및 레벨 조립을 점진적으로 수행
		/**
		 * @brief 단계에 필요한 상태를 한 단계 갱신합니다.
		 * @param TargetWorld 처리에 사용할 대상 월드입니다.
		 * @param InOutRemainingBudgetMs 처리에 사용할 출력 Remaining 예산 밀리초입니다.
		 */
		void Step(Engine::UWorld* TargetWorld, double& InOutRemainingBudgetMs);

		/** @brief 셀 로드 작업을 취소합니다. */
		void Cancel();

		/**
		 * @brief 상태를 반환합니다.
		 * @return 상태입니다.
		 */
		Engine::ECellLoadJobState GetState() const;
		/**
		 * @brief 셀 좌표를 반환합니다.
		 * @return 셀 좌표에 대한 읽기 전용 참조입니다.
		 */
		const Engine::FCellIndex& GetCellIndex() const;
		/**
		 * @brief 활성 상태인지 확인합니다.
		 * @return 활성 조건을 만족하면 true입니다.
		 */
		bool IsActive() const;
		/**
		 * @brief 준비됨 상태인지 확인합니다.
		 * @return 준비됨 조건을 만족하면 true입니다.
		 */
		bool IsReady() const;
		/**
		 * @brief 실패가 있는지 확인합니다.
		 * @return 실패가 있으면 true입니다.
		 */
		bool HasFailed() const;
		/**
		 * @brief 진행률을 반환합니다.
		 * @return 진행률입니다.
		 */
		float GetProgress() const;
		/**
		 * @brief 오류를 반환합니다.
		 * @return 오류에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetError() const;

		// 조립이 끝난 미등록 스트리밍 레벨의 소유권을 반환
		/**
		 * @brief 셀 로드 작업에서 계산하거나 보관한 획득 레벨을 반환합니다.
		 * @return 호출자가 소유권을 받는 오류 객체입니다.
		 */
		std::unique_ptr<Engine::ULevel> TakeLevel();

	private:
		/** @brief 셀 로드 작업의 Join Worker 동작을 처리합니다. */
		void JoinWorker();
		/**
		 * @brief 셀 로드 작업의 Fail 동작을 처리합니다.
		 * @param Message 처리에 사용할 메시지입니다.
		 */
		void Fail(const Core::FString& Message);

	private:
		/** @brief 셀 좌표입니다. */
		Engine::FCellIndex mCellIndex{};
		/** @brief 파일 경로입니다. */
		std::filesystem::path mFilePath{};
		/** @brief 셀 로드 작업에서 수명을 관리하는 아카이브 객체입니다. */
		std::unique_ptr<Serialization::FJsonArchive> mArchive{};
		/** @brief 셀 로드 작업에서 수명을 관리하는 레벨 객체입니다. */
		std::unique_ptr<Engine::ULevel> mLevel{};
		/** @brief 로드 상태입니다. */
		Engine::FWorldIncrementalLoadState mLoadState{};

		/** @brief 파싱 Thread입니다. */
		std::jthread mParseThread{};
		/** @brief 파싱 Finished 여부를 나타냅니다. */
		std::atomic<bool> mParseFinished{};
		/** @brief 파싱 성공 여부를 나타냅니다. */
		bool mParseSucceeded{};
		/** @brief 셀 로드 작업에 사용하는 파싱 오류 문자열입니다. */
		Core::FString mParseError{};

		/** @brief 셀 로드 작업에 사용하는 상태입니다. */
		Engine::ECellLoadJobState mState{Engine::ECellLoadJobState::Idle};
		/** @brief 셀 로드 작업에 사용하는 진행률입니다. */
		float mProgress{};
		/** @brief 셀 로드 작업에 사용하는 오류 문자열입니다. */
		Core::FString mError{};
	};

}
