/**
 * @file
 * @brief UI 위젯 트리, 속성 및 디자인 화면을 편집합니다.
 * @ingroup Editor
 */

#pragma once

#include "FAssetEditorToolkit.h"

#include <memory>

namespace Asset {
	class FAssetManager;
}

namespace Engine {
	class UWidgetAsset;
	struct FWidgetNodeData;
}

namespace Editor {

	class FEditorAssetCatalog;
	class FEditorContext;

	// UI 위젯 에셋의 계층 트리, 실시간 캔버스 미리보기, 속성 편집을 제공하는 에셋 에디터 툴킷
	/** @brief UI 위젯 트리, 속성 및 디자인 화면을 편집합니다. */
	class FWidgetEditorToolkit final : public Editor::FAssetEditorToolkit {
	public:
		/**
		 * @brief 전달받은 컨텍스트 정보로 위젯 에디터 툴킷을 초기화합니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param Path 작업 대상 경로입니다.
		 * @param Catalog 처리에 사용할 카탈로그입니다.
		 * @param Messages 처리에 사용할 메시지 목록입니다.
		 */
		FWidgetEditorToolkit(Editor::FEditorContext& Context, const std::filesystem::path& Path, Editor::FEditorAssetCatalog& Catalog, Editor::FMessageBox& Messages);
		/** @brief 위젯 에디터 툴킷의 수명을 종료합니다. */
		~FWidgetEditorToolkit() override;

	public:
		/**
		 * @brief 위젯 에디터 툴킷을 엽니다.
		 * @param Asset 처리에 사용할 에셋입니다.
		 * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool Open(Engine::UWidgetAsset& Asset, Core::FString& Error);
		void CloseRetired(const std::filesystem::path& Absolute) override;
		/**
		 * @brief 닫기 확인창을 반환합니다.
		 * @return 닫기 확인창 값입니다. 결과가 없으면 빈 값입니다.
		 */
		std::optional<Editor::FMessageBox::FSavePrompt> GetClosePrompt() override;

	private:
		void UpdateEditor(float DeltaTime) override;
		void HandleCommands() override;
		/**
		 * @brief 닫기를 요청합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RequestClose();
		/**
		 * @brief 위젯 에디터 툴킷을 저장합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool Save();
		/**
		 * @brief 위젯 에디터 툴킷에서 계산하거나 보관한 다시 로드를 반환합니다.
		 * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool Reload(Core::FString& Error);
		/** @brief 제목을 갱신합니다. */
		void UpdateTitle();
		/** @brief 변경 사항을 표시합니다. */
		void MarkDirty();

		/**
		 * @brief 레이아웃을 빌드합니다.
		 * @param DockSpace 처리에 사용할 도킹 공간입니다.
		 */
		void BuildLayout(Uint32 DockSpace);
		/** @brief 툴바를 그립니다. */
		void DrawToolbar();
		/** @brief Hierarchy를 그립니다. */
		void DrawHierarchy();
		/** @brief 캔버스 미리 보기를 그립니다. */
		void DrawCanvasPreview();
		/** @brief 상세 정보를 그립니다. */
		void DrawDetails();

		/**
		 * @brief 기본 노드를 추가합니다.
		 * @param NodeTypeValue 처리에 사용할 노드 타입 값입니다.
		 */
		void AddDefaultNode(Uint8 NodeTypeValue);
		/**
		 * @brief 선택 노드를 반환합니다.
		 * @return 선택 노드의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::FWidgetNodeData* GetSelectedNode();

	private:
		/** @brief 컨텍스트입니다. */
		Editor::FEditorContext& mContext;
		/** @brief 에셋 목록입니다. */
		Asset::FAssetManager& mAssets;
		/** @brief 카탈로그입니다. */
		Editor::FEditorAssetCatalog& mCatalog;
		/** @brief 메시지 목록입니다. */
		Editor::FMessageBox& mMessages;
		/** @brief 위젯 에디터 툴킷에서 수명을 관리하는 Working 복사 객체입니다. */
		std::unique_ptr<Engine::UWidgetAsset> mWorkingCopy{};
		/** @brief 선택 인덱스입니다. */
		Int32 mSelectedIndex{-1};
		/** @brief 미리 보기 진행률입니다. */
		float mPreviewProgress{0.65f};
		/** @brief 미리 보기 진행률 사용할지 지정합니다. */
		bool mUsePreviewProgress{true};
		/** @brief 변경 사항 여부를 나타냅니다. */
		bool mDirty{};
		/** @brief 위젯 에디터 툴킷에 사용하는 오류 문자열입니다. */
		Core::FString mError{};
	};

}
