/**
 * @file
 * @brief 월드 파티션 설정과 스트리밍 셀을 레벨 에디터에서 조작합니다.
 * @ingroup Editor
 */

#pragma once

#include "Editor/Widget/FEditorContextWidget.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"
#include "WorldPartition/FWorldPartitionBuilder.h"

namespace Editor {

	class FPlayInEditorSession;

	// 에디터 격자 미리 보기, 수동 빌드 실행, PIE 런타임 셀 상태를 표시하는 월드 파티션 패널
	/** @brief 월드 파티션 설정과 스트리밍 셀을 레벨 에디터에서 조작합니다. */
	class FWorldPartitionWidget final : public Editor::FEditorContextWidget {
	public:
		/**
		 * @brief 전달받은 컨텍스트 정보로 월드 파티션 위젯을 초기화합니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param PlaySession 처리에 사용할 플레이 세션입니다.
		 */
		FWorldPartitionWidget(Editor::FEditorContext* Context, Editor::FPlayInEditorSession* PlaySession);

	protected:
		void DrawContent(float DeltaTime) override;

	private:
		/**
		 * @brief 빌드 툴바를 그립니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 */
		void DrawBuildToolbar(Editor::FEditorContext* Context);
		/**
		 * @brief 에디터 격자 뷰를 그립니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 */
		void DrawEditorGridView(Editor::FEditorContext* Context);
		/**
		 * @brief 런타임 디버그 뷰를 그립니다.
		 * @param RuntimeWorld 처리에 사용할 런타임 월드입니다.
		 */
		void DrawRuntimeDebugView(Engine::UWorld* RuntimeWorld);

	private:
		/** @brief 플레이 세션에 접근하는 포인터입니다. */
		Editor::FPlayInEditorSession* mPlaySession{};
		/** @brief 선택 셀 존재하는지 나타냅니다. */
		bool mHasSelectedCell{};
		/** @brief 선택 셀입니다. */
		Engine::FCellIndex mSelectedCell{};
		/** @brief 뷰 Pan입니다. */
		FVector2 mViewPan{};
		/** @brief 뷰 확대 배율입니다. */
		float mViewZoom{1.0f};
		/** @brief 런타임 필터 모드입니다. */
		Int32 mRuntimeFilterMode{};
		/** @brief 마지막 빌드 보고서입니다. */
		Editor::FWorldPartitionBuildReport mLastBuildReport{};
	};

}
