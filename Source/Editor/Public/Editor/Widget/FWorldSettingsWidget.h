/**
 * @file
 * @brief 현재 월드 설정을 표시하고 속성 변경을 반영합니다.
 * @ingroup Editor
 */

#pragma once

#include "Core/Types.h"
#include "Editor/FAssetPicker.h"
#include "Editor/Widget/FEditorContextWidget.h"

namespace Editor {

	class FAssetThumbnailCache;
	class FEditorAssetCatalog;

	// 현재 월드의 게임 모드, 중력, 시간 배속, 기본 전환 설정을 편집하는 World Settings 패널 위젯
	/** @brief 현재 월드 설정을 표시하고 속성 변경을 반영합니다. */
	class FWorldSettingsWidget final : public Editor::FEditorContextWidget {
	public:
		/**
		 * @brief 전달받은 컨텍스트 정보로 월드 설정 위젯을 초기화합니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 */
		explicit FWorldSettingsWidget(Editor::FEditorContext* Context);
		/** @brief 월드 설정 위젯의 수명을 종료합니다. */
		~FWorldSettingsWidget() override;

	public:
		/**
		 * @brief 에셋 카탈로그를 설정합니다.
		 * @param AssetCatalog 처리에 사용할 에셋 카탈로그입니다.
		 */
		void SetAssetCatalog(const Editor::FEditorAssetCatalog* AssetCatalog);
		/**
		 * @brief 에셋 Services를 설정합니다.
		 * @param AssetCatalog 처리에 사용할 에셋 카탈로그입니다.
		 * @param Thumbnails 처리에 사용할 썸네일 목록입니다.
		 */
		void SetAssetServices(Editor::FEditorAssetCatalog* AssetCatalog, Editor::FAssetThumbnailCache* Thumbnails);

	private:
		void DrawContent(float DeltaTime) override;

	private:
		/** @brief 에셋 카탈로그에 접근하는 포인터입니다. */
		const Editor::FEditorAssetCatalog* mAssetCatalog{};
		/** @brief Mutable 에셋 카탈로그에 접근하는 포인터입니다. */
		Editor::FEditorAssetCatalog* mMutableAssetCatalog{};
		/** @brief 썸네일 목록에 접근하는 포인터입니다. */
		Editor::FAssetThumbnailCache* mThumbnails{};
		/** @brief 로딩 위젯 선택기입니다. */
		Editor::FAssetPicker mLoadingWidgetPicker{};
		/** @brief 월드 설정 위젯에서 사용하는 필터 버퍼 목록입니다. */
		Core::TStaticArray<char, 128> mFilterBuffer{};
	};

}
