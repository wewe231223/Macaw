/**
 * @file
 * @brief 접거나 펼칠 수 있는 속성 섹션과 자식 위젯을 구성합니다.
 * @ingroup Editor
 */

#pragma once

#include "Editor/Widget/FEditorWidget.h"

#include <imgui.h>

namespace Editor {
    /** @brief 접거나 펼칠 수 있는 속성 섹션과 자식 위젯을 구성합니다. */
    class FEditorSectionWidget final : public Editor::FEditorWidget {
    private:
        /**
         * @brief 전달받은 레이블 정보로 에디터 섹션 위젯을 초기화합니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Flags 처리에 사용할 플래그입니다.
         */
        FEditorSectionWidget(const char* Label, ImGuiTreeNodeFlags Flags);

    public:
        /**
         * @brief 헤더를 그립니다.
         * @param Label 처리에 사용할 레이블입니다.
         * @param Flags 처리에 사용할 플래그입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool DrawHeader(const char* Label, ImGuiTreeNodeFlags Flags = 0);

    private:
        void DrawContent(float DeltaTime) override;

    private:
        /** @brief 에디터 섹션 위젯에 사용하는 레이블 문자열입니다. */
        Core::FString mLabel{};
        /** @brief 에디터 섹션 위젯에 사용하는 플래그입니다. */
        ImGuiTreeNodeFlags mFlags{};
        /** @brief Expanded 여부를 나타냅니다. */
        bool mExpanded{};
    };
}
