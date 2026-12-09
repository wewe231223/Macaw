/**
 * @file
 * @brief 접거나 펼칠 수 있는 속성 섹션과 자식 위젯을 구성합니다.
 * @ingroup Editor
 */

#include "Editor/Widget/FEditorSectionWidget.h"

using namespace Editor;

FEditorSectionWidget::FEditorSectionWidget(const char* Label, ImGuiTreeNodeFlags Flags)
	: FEditorWidget{Label},
	  mLabel{Core::FString{Label} + "###Header"},
	  mFlags{Flags} {
}

bool FEditorSectionWidget::DrawHeader(const char* Label, ImGuiTreeNodeFlags Flags) {
    FEditorSectionWidget Section{Label, Flags};
    Section.Draw(0.0f);

    return Section.mExpanded;
}

void FEditorSectionWidget::DrawContent(float) {
    mExpanded = ImGui::CollapsingHeader(mLabel.c_str(), mFlags);
}
