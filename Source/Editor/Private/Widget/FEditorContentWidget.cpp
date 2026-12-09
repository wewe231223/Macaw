/**
 * @file
 * @brief 등록된 그리기 콜백을 에디터 위젯 콘텐츠로 실행합니다.
 * @ingroup Editor
 */

#include "Editor/Widget/FEditorContentWidget.h"

#include <utility>

using namespace Editor;

FEditorContentWidget::FEditorContentWidget(Core::FString Id, std::function<void(float)> Content, std::function<FVector2()> DesiredSize, bool ContentRegion)
	: FEditorWidget{std::move(Id)},
	  mContent{std::move(Content)},
	  mDesiredSize{std::move(DesiredSize)},
	  mContentRegion{ContentRegion} {
}

FEditorContentWidget::~FEditorContentWidget() = default;

FVector2 FEditorContentWidget::ComputeDesiredSize() const {
    return mDesiredSize ? mDesiredSize() : FVector2{};
}

bool FEditorContentWidget::UsesContentRegion() const {
    return mContentRegion;
}

void FEditorContentWidget::DrawContent(float DeltaTime) {
    if (mContent) {
        mContent(DeltaTime);
    }
}
