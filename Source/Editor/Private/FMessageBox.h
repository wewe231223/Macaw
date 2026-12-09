/**
 * @file
 * @brief 편집기 모달 메시지와 사용자 응답 콜백의 인터페이스를 선언합니다.
 * @ingroup Editor
 */

#pragma once

#include "Core/Types.h"
#include <functional>

namespace Editor {

    /** @brief 에디터의 메시지 팝업과 버튼 선택 결과를 처리합니다. */
    class FMessageBox {
    public:
        /** @brief 저장 확인과 선택 결과를 처리하는 팝업 상태입니다. */
        struct FSavePrompt {
            /** @brief 저장 확인창에 사용하는 제목 문자열입니다. */
            Core::FString mTitle{};
            /** @brief 저장 확인창에 사용하는 메시지 문자열입니다. */
            Core::FString mMessage{};
            /** @brief 저장 여부를 나타냅니다. */
            std::function<bool()> mSave{};
            /** @brief Discard 여부를 나타냅니다. */
            std::function<bool()> mDiscard{};
        };

    private:
        /** @brief 미저장 변경을 확인하는 대화상자에서 받은 사용자 응답입니다. */
        enum class EChoice {
            None, ///< 사용자가 아직 응답을 선택하지 않았습니다.
            Save, ///< 변경 내용을 저장한 후 보류된 작업을 계속합니다.
            Discard, ///< 변경 내용을 버리고 보류된 작업을 계속합니다.
            Cancel ///< 보류된 작업을 취소합니다.
        };

    public:
        /**
         * @brief 메시지 상자를 표시합니다.
         * @param Title 처리에 사용할 제목입니다.
         * @param Message 처리에 사용할 메시지입니다.
         */
        void Show(Core::FString Title, Core::FString Message);
        /**
         * @brief 메시지 상자의 확인 저장 동작을 처리합니다.
         * @param Prompts 처리에 사용할 확인창 목록입니다.
         * @param Action 동작 단계에서 호출할 함수입니다.
         */
        void ConfirmSave(Core::TArray<FSavePrompt> Prompts, std::function<void()> Action);

        /**
         * @brief 열려 있는지 확인합니다.
         * @return 열려 있으면 true입니다.
         */
        bool IsOpen() const;
        /** @brief 메시지 상자를 그립니다. */
        void Draw();
        /** @brief 메시지 상자를 초기 상태로 되돌립니다. */
        void Reset();

    private:
        /**
         * @brief 버튼 목록을 그립니다.
         * @param CanSave 가능 여부 저장 여부를 지정합니다.
         * @return 그리기 버튼 목록입니다.
         */
        EChoice DrawButtons(bool CanSave) const;
        /**
         * @brief Choice를 처리합니다.
         * @param Choice 처리에 사용할 Choice입니다.
         */
        void HandleChoice(EChoice Choice);

    private:
        /** @brief 메시지 상자에서 사용하는 확인창 목록입니다. */
        Core::TArray<FSavePrompt> mPrompts{};
        /** @brief Discards 여부를 나타냅니다. */
        Core::TArray<std::function<bool()>> mDiscards{};
        /** @brief Action입니다. */
        std::function<void()> mAction{};
        /** @brief 확인창 인덱스입니다. */
        Index_t mPromptIndex{};
        /** @brief Acknowledgement 여부를 나타냅니다. */
        bool mAcknowledgement{};
    };

}
