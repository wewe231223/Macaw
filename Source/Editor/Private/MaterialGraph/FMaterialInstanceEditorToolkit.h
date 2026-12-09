/**
 * @file
 * @brief 머티리얼 인스턴스의 부모 에셋과 파라미터 재정의를 편집합니다.
 * @ingroup Editor
 */

#pragma once

#include "FAssetEditorToolkit.h"
#include "Asset/MaterialGraph/UMaterialInstance.h"
#include "Editor/FAssetPicker.h"
#include "Engine/EPrimitiveType.h"
#include "Viewer/FAssetViewer.h"

namespace Viewer {
    class FMeshViewerContent;
}

namespace Editor {
    class FAssetThumbnailCache;
    class FEditorAssetCatalog;
    class FEditorContext;

    /** @brief 머티리얼 인스턴스의 부모 에셋과 파라미터 재정의를 편집합니다. */
    class FMaterialInstanceEditorToolkit final : public Editor::FAssetEditorToolkit {
    private:
        /** @brief 에디터에서 조절하는 색상 값을 보관합니다. */
        struct FColorEdit {
            /** @brief 파라미터입니다. */
            Core::FGuid mParameter{Core::FGuid::Null()};
            /** @brief 색상편집에 사용하는 값입니다. */
            FVector4 mValue{};
        };

    public:
        /**
         * @brief 전달받은 컨텍스트 정보로 머티리얼 인스턴스 에디터 툴킷을 초기화합니다.
         * @param Context 처리에 사용할 컨텍스트입니다.
         * @param Path 작업 대상 경로입니다.
         * @param Instance 처리에 사용할 인스턴스입니다.
         * @param Catalog 처리에 사용할 카탈로그입니다.
         * @param Thumbnails 처리에 사용할 썸네일 목록입니다.
         * @param Messages 처리에 사용할 메시지 목록입니다.
         */
        FMaterialInstanceEditorToolkit(Editor::FEditorContext& Context, const std::filesystem::path& Path, Asset::UMaterialInstance& Instance, Editor::FEditorAssetCatalog& Catalog, Editor::FAssetThumbnailCache& Thumbnails, Editor::FMessageBox& Messages);
        /** @brief 머티리얼 인스턴스 에디터 툴킷의 수명을 종료합니다. */
        ~FMaterialInstanceEditorToolkit() override = default;

    public:
        /**
         * @brief 닫기 확인창을 반환합니다.
         * @return 닫기 확인창 값입니다. 결과가 없으면 빈 값입니다.
         */
        std::optional<Editor::FMessageBox::FSavePrompt> GetClosePrompt() override;

    private:
        void UpdateEditor(float DeltaTime) override;
        void HandleCommands() override;
        /** @brief 뷰포트를 그립니다. */
        void DrawViewport();
        /**
         * @brief 뷰포트 제어 목록을 그립니다.
         * @param Content 처리에 사용할 콘텐츠입니다.
         */
        void DrawViewportControls(Viewer::FMeshViewerContent& Content);
        /** @brief 파라미터 목록을 그립니다. */
        void DrawParameters();
        /**
         * @brief 파라미터 행을 그립니다.
         * @param Name 작업 대상의 이름입니다.
         * @param Default 처리에 사용할 기본입니다.
         * @return 그리기 파라미터 행의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Asset::FMaterialParameterOverride* DrawParameterRow(const Core::FString& Name, const Asset::FMaterialParameterOverride& Default);
        /**
         * @brief 텍스처 파라미터를 그립니다.
         * @param Binding 처리에 사용할 바인딩입니다.
         */
        void DrawTextureParameter(const Asset::FMaterialGraphTexture& Binding);
        /**
         * @brief 색상 선택기를 그립니다.
         * @param Parameters 처리에 사용할 파라미터 목록입니다.
         */
        void DrawColorPicker(const Core::TArray<Asset::FMaterialGraphParameter>& Parameters);

        /**
         * @brief Draft를 적용합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @param PreviewColor 미리 보기 색상 여부를 지정합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool ApplyDraft(Core::FString& Error, bool PreviewColor);
        /**
         * @brief 미리 보기 메시를 복원합니다.
         * @param Content 처리에 사용할 콘텐츠입니다.
         */
        void RestorePreviewMesh(Viewer::FMeshViewerContent& Content);
        /**
         * @brief 미리 보기 프리미티브를 설정합니다.
         * @param Content 처리에 사용할 콘텐츠입니다.
         * @param Primitive 처리에 사용할 프리미티브입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetPreviewPrimitive(Viewer::FMeshViewerContent& Content, Engine::EPrimitiveType Primitive, Core::FString& Error);
        /**
         * @brief 미리 보기 메시를 설정합니다.
         * @param Content 처리에 사용할 콘텐츠입니다.
         * @param Path 작업 대상 경로입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetPreviewMesh(Viewer::FMeshViewerContent& Content, const std::filesystem::path& Path, Core::FString& Error);

        /**
         * @brief 변경 사항 상태인지 확인합니다.
         * @return 변경 사항 조건을 만족하면 true입니다.
         */
        bool IsDirty() const;
        /**
         * @brief 머티리얼 인스턴스 에디터 툴킷을 저장합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Save();
        /**
         * @brief 탭 닫기를 요청합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RequestTabClose();

    private:
        /** @brief 컨텍스트입니다. */
        Editor::FEditorContext& mContext;
        /** @brief 카탈로그입니다. */
        Editor::FEditorAssetCatalog& mCatalog;
        /** @brief 썸네일 목록입니다. */
        Editor::FAssetThumbnailCache& mThumbnails;
        /** @brief 메시지 목록입니다. */
        Editor::FMessageBox& mMessages;
        /** @brief 인스턴스 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Asset::UMaterialInstance> mInstance{};
        /** @brief 머티리얼 인스턴스 에디터 툴킷에서 사용하는 재정의목록입니다. */
        Core::TArray<Asset::FMaterialParameterOverride> mOverrides{};
        /** @brief 색상편집입니다. */
        std::optional<FColorEdit> mColorEdit{};
        /** @brief 머티리얼 인스턴스 에디터 툴킷에 사용하는 오류 문자열입니다. */
        Core::FString mError{};

        /** @brief 머티리얼 인스턴스 에디터 툴킷에서 수명을 관리하는 미리 보기 머티리얼 객체입니다. */
        std::unique_ptr<Asset::UMaterialInstance> mPreviewMaterial{};
        /** @brief 머티리얼 인스턴스 에디터 툴킷에 사용하는 뷰어입니다. */
        Viewer::FAssetViewer mViewer;
        /** @brief 미리 보기 메시 선택기입니다. */
        Editor::FAssetPicker mPreviewMeshPicker{};
        /** @brief 텍스처 선택기입니다. */
        Editor::FAssetPicker mTexturePicker{};
        /** @brief 미리 보기 프리미티브입니다. */
        Engine::EPrimitiveType mPreviewPrimitive{Engine::EPrimitiveType::Sphere};
        /** @brief 뷰 모드입니다. */
        Engine::EViewMode mViewMode{Engine::EViewMode::Lit};
        /** @brief 머티리얼 인스턴스 에디터 툴킷에 사용하는 미리 보기 메시 경로 문자열입니다. */
        Core::FString mPreviewMeshPath{};
        /** @brief 머티리얼 인스턴스 에디터 툴킷에 사용하는 미리 보기 메시 오류 문자열입니다. */
        Core::FString mPreviewMeshError{};
        /** @brief 프레임 필요한지 나타냅니다. */
        bool mNeedsFrame{true};
    };
}
