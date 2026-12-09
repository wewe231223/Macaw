/**
 * @file
 * @brief 색상 값을 표시하고 선택한 색상을 속성에 반영합니다.
 * @ingroup Editor
 */

#pragma once

#include "Editor/Widget/FEditorWidget.h"

struct FVector4;

namespace Editor {
    /** @brief 색상 값을 표시하고 선택한 색상을 속성에 반영합니다. */
    class FEditorColorInputWidget final : public Editor::FEditorWidget {
    private:
        /**
         * @brief 전달받은 레이블 정보로 에디터 색상 입력 위젯을 초기화합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Value 처리에 사용할 값입니다.
         */
        FEditorColorInputWidget(const char* Label, FVector4& Value);

    public:
        /**
         * @brief 에디터 색상 입력 위젯의 편집 값 동작을 처리합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Value 처리에 사용할 값입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool EditValue(const char* Label, FVector4& Value);

    private:
        void DrawContent(float DeltaTime) override;

    private:
        /** @brief 에디터 색상 입력 위젯에 사용하는 레이블 문자열입니다. */
        Core::FString mLabel{};
        /** @brief 에디터 색상 입력 위젯에 사용하는 값입니다. */
        FVector4& mValue;
        /** @brief 변경 사항 여부를 나타냅니다. */
        bool mChanged{};
    };
}
