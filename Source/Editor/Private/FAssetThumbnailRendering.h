/**
 * @file
 * @brief 에셋 미리보기 썸네일을 만드는 내부 렌더링 진입점을 선언합니다.
 * @ingroup Editor
 */

#pragma once

#include "Asset/FAssetFile.h"

namespace CoreUObject {
    class UObject;
}

namespace Asset {
    class UAnimSequence;
}

namespace Editor {
    class FEditorAssetCatalog;
}

namespace RenderCore {
    class IRendererModule;
}

namespace Viewer {
    class FAssetViewer;
}

/** @brief 에셋 썸네일 렌더링 관련 타입과 연산을 묶습니다. */
namespace Editor::AssetThumbnailRendering {
    /**
     * @brief 애니메이션 미리 보기를 설정합니다.
     * @param Viewer 처리에 사용할 뷰어입니다.
     * @param Catalog 처리에 사용할 카탈로그입니다.
     * @param Path 작업 대상 경로입니다.
     * @param Sequence 처리에 사용할 순번입니다.
     * @param MeshPath 처리에 사용할 메시 경로입니다.
     * @param SkeletonPath 처리에 사용할 스켈레톤 경로입니다.
     * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool SetAnimationPreview(Viewer::FAssetViewer& Viewer, Editor::FEditorAssetCatalog& Catalog, const std::filesystem::path& Path, const Asset::UAnimSequence& Sequence, const Core::FString& MeshPath, const Core::FString& SkeletonPath, Core::FString& Error);
    /**
     * @brief 스켈레탈 에셋 미리 보기를 설정합니다.
     * @param Viewer 처리에 사용할 뷰어입니다.
     * @param Catalog 처리에 사용할 카탈로그입니다.
     * @param Path 작업 대상 경로입니다.
     * @param Type 처리에 사용할 타입입니다.
     * @param Object 처리에 사용할 객체입니다.
     * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool SetSkeletalAssetPreview(Viewer::FAssetViewer& Viewer, Editor::FEditorAssetCatalog& Catalog, const std::filesystem::path& Path, Asset::EAssetType Type, CoreUObject::UObject* Object, Core::FString& Error);
    /**
     * @brief Animated 에셋 미리 보기를 설정합니다.
     * @param Viewer 처리에 사용할 뷰어입니다.
     * @param Catalog 처리에 사용할 카탈로그입니다.
     * @param Renderer 처리에 사용할 렌더러입니다.
     * @param Path 작업 대상 경로입니다.
     * @param Object 처리에 사용할 객체입니다.
     * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
     * @return 요청한 작업을 처리했으면 true입니다.
     */
    bool SetAnimatedAssetPreview(Viewer::FAssetViewer& Viewer, Editor::FEditorAssetCatalog& Catalog, RenderCore::IRendererModule* Renderer, const std::filesystem::path& Path, CoreUObject::UObject* Object, Core::FString& Error);
}
