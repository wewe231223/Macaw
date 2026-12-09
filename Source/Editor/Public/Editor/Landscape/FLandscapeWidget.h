/**
 * @file
 * @brief 지형 생성 설정을 입력하고 편집 월드에 적용하는 위젯을 선언합니다.
 * @ingroup Editor
 */

#pragma once

#include "Core/Guid.h"
#include "Core/Math/FVector.h"
#include "Core/Math/FVector2.h"
#include "CoreUObject/TObjectRef.h"
#include "Editor/FAssetPicker.h"
#include "Editor/Landscape/FLandscapeCreateSettings.h"
#include "Editor/Widget/FEditorContextWidget.h"
#include "Engine/Landscape/FLandscapeBrush.h"
#include "Engine/Landscape/FLandscapeSculptTool.h"

namespace Engine {
    class ALandscape;
    class AActor;
    class FSceneViewport;
    class ULandscapeComponent;
    struct FHitProxy;
    struct FLandscapeBrushPreview;
    struct FViewportInput;
}

namespace Editor {
    /** @brief 타일 구성, 생성 위치와 높이맵을 입력받아 지형 생성 요청을 보냅니다. */
    class FLandscapeWidget final : public Editor::FEditorContextWidget {
    private:
        /** @brief 편집기가 적용하는 도구 또는 작업 모드입니다. */
        enum class EMode {
            /** @brief Manage에 해당하는 모드입니다. */
            Manage,
            /** @brief 스컬프에 해당하는 모드입니다. */
            Sculpt,
            /** @brief 페인팅에 해당하는 모드입니다. */
            Paint
        };

    public:
        /**
         * @brief 지형 생성 입력 위젯을 초기화합니다.
         * @param[in] Context 지형을 생성할 편집 컨텍스트의 비소유 주소입니다.
         */
        explicit FLandscapeWidget(Editor::FEditorContext* Context);
        /** @brief 지형 생성 위젯이 소유한 상태를 정리합니다. */
        ~FLandscapeWidget() override;

    public:
        /**
         * @brief 높이맵 선택기에 필요한 작업 공간의 에셋 서비스를 연결합니다.
         * @param[in] Catalog 선택 가능한 텍스처를 찾을 에셋 카탈로그입니다.
         * @param[in] Thumbnails 에셋 미리보기를 제공하는 썸네일 캐시입니다.
         */
        void SetAssetServices(Editor::FEditorAssetCatalog& Catalog, Editor::FAssetThumbnailCache& Thumbnails);
        /**
         * @brief 모드 활성을 설정합니다.
         * @param Active 활성 여부를 지정합니다.
         */
        void SetModeActive(bool Active);
        /**
         * @brief 스컬프 활성 상태인지 확인합니다.
         * @param Context 처리에 사용할 컨텍스트입니다.
         * @return 스컬프 활성 조건을 만족하면 true입니다.
         */
        bool IsSculptActive(const Editor::FEditorContext& Context) const;

        /**
         * @brief 지형 위젯의 입력 스컬프 동작을 처리합니다.
         * @param Viewport 작업 결과를 표시할 뷰포트입니다.
         * @param Input 현재 처리할 입력입니다.
         * @param Hit 처리에 사용할 히트입니다.
         * @param HitPoint 처리에 사용할 히트 점입니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void InputSculpt(const Engine::FSceneViewport& Viewport, const Engine::FViewportInput& Input, const Engine::FHitProxy& Hit, const FVector& HitPoint, float DeltaTime);
        /**
         * @brief 브러시 미리 보기를 반환합니다.
         * @param Viewport 작업 결과를 표시할 뷰포트입니다.
         * @return 브러시 미리 보기입니다.
         */
        Engine::FLandscapeBrushPreview GetBrushPreview(const Engine::FSceneViewport& Viewport) const;
        /**
         * @brief 뷰포트를 해제합니다.
         * @param Viewport 작업 결과를 표시할 뷰포트입니다.
         */
        void ReleaseViewport(const Engine::FSceneViewport* Viewport);

    private:
        /**
         * @brief 지형 설정과 생성 버튼을 표시하고 마지막 생성 오류를 출력합니다.
         * @param[in] DeltaTime 호출 규약의 프레임 경과 시간입니다. 이 위젯에서는 사용하지 않습니다.
         */
        void DrawContent(float DeltaTime) override;
        /** @brief 모드 Selector를 그립니다. */
        void DrawModeSelector();
        /** @brief 대상 선택기를 그립니다. */
        void DrawTargetPicker();
        /** @brief Manage를 그립니다. */
        void DrawManage();
        /** @brief 새 지형을 그립니다. */
        void DrawNewLandscape();
        /** @brief 임포트 내보내기를 그립니다. */
        void DrawImportExport();
        /** @brief 스컬프를 그립니다. */
        void DrawSculpt();
        /** @brief 페인팅을 그립니다. */
        void DrawPaint();
        /**
         * @brief 브러시 설정을 그립니다.
         * @param Sculpt 스컬프 여부를 지정합니다.
         * @param Editable Editable 여부를 지정합니다.
         */
        void DrawBrushSettings(bool Sculpt, bool Editable);
        /** @brief 편집 레이어 목록을 그립니다. */
        static void DrawEditLayers();

        /**
         * @brief 스컬프 도구를 반환합니다.
         * @return 스컬프 도구에 대한 참조입니다.
         */
        Engine::FLandscapeSculptTool& GetSculptTool();
        /**
         * @brief 대상을 반환합니다.
         * @return 대상의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::ALandscape* GetTarget() const;
        /**
         * @brief 대상을 설정합니다.
         * @param Target 처리에 사용할 대상입니다.
         */
        void SetTarget(Engine::ALandscape* Target);
        /** @brief 스트로크를 완료합니다. */
        void FinishStroke();
        /** @brief 브러시를 비웁니다. */
        void ClearBrush();
        /**
         * @brief 지형을 해석합니다.
         * @param Actor 처리에 사용할 액터입니다.
         * @return 지형의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        static Engine::ALandscape* ResolveLandscape(Engine::AActor* Actor);

    private:
        Editor::FEditorAssetCatalog* mAssetCatalog{}; ///< 높이맵을 조회하는 에셋 카탈로그의 비소유 주소입니다.
        Editor::FAssetThumbnailCache* mThumbnails{}; ///< 높이맵 선택용 썸네일 캐시의 비소유 주소입니다.
        Editor::FAssetPicker mAssetPicker{}; ///< 높이맵 텍스처 선택 상태를 관리합니다.
        Editor::FLandscapeCreateSettings mSettings{}; ///< 현재 폼에서 입력한 지형 생성 설정입니다.
        /** @brief 대상 GUID입니다. */
        Core::FGuid mTargetGuid{Core::FGuid::Null()};
        /** @brief 대상 객체를 가리키는 비소유 참조입니다. */
        mutable CoreUObject::TObjectRef<Engine::ALandscape> mTarget{};
        /** @brief 스트로크 대상 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Engine::ALandscape> mStrokeTarget{};
        /** @brief 브러시 타일 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Engine::ULandscapeComponent> mBrushTile{};
        /** @brief 스트로크 뷰포트에 접근하는 포인터입니다. */
        const Engine::FSceneViewport* mStrokeViewport{};
        /** @brief 브러시 뷰포트에 접근하는 포인터입니다. */
        const Engine::FSceneViewport* mBrushViewport{};
        /** @brief 장면 편집 토큰입니다. */
        Uint64 mSceneEditToken{};
        /** @brief 브러시 격자입니다. */
        FVector2 mBrushGrid{};
        /** @brief 마지막 격자입니다. */
        FVector2 mLastGrid{};
        /** @brief 지형 위젯에 사용하는 브러시입니다. */
        Engine::FLandscapeBrush mBrush{};
        /** @brief 올리기 내리기 도구입니다. */
        Engine::FLandscapeRaiseLowerTool mRaiseLowerTool{};
        /** @brief 평활화 도구입니다. */
        Engine::FLandscapeSmoothTool mSmoothTool{};
        /** @brief 평탄화 도구입니다. */
        Engine::FLandscapeFlattenTool mFlattenTool{};
        /** @brief 지형 위젯에서 사용하는 스컬프 도구 목록입니다. */
        const Core::TStaticArray<Engine::FLandscapeSculptTool*, 3> mSculptTools{&mRaiseLowerTool, &mSmoothTool, &mFlattenTool};
        /** @brief 스컬프 도구 인덱스입니다. */
        Index_t mSculptToolIndex{};
        /** @brief 지형 위젯에 사용하는 모드입니다. */
        EMode mMode{EMode::Manage};
        /** @brief 모드 활성 여부를 나타냅니다. */
        bool mModeActive{};
        /** @brief 임포트 내보내기 표시할지 지정합니다. */
        bool mShowImportExport{};
        /** @brief 내보내기 표시할지 지정합니다. */
        bool mShowExport{};
        /** @brief 생성 시작 높이맵 여부를 나타냅니다. */
        bool mCreateFromHeightmap{};
        /** @brief 마지막 격자 존재하는지 나타냅니다. */
        bool mHasLastGrid{};
        /** @brief 내리기 여부를 나타냅니다. */
        bool mLower{};
        Core::FString mError{}; ///< 화면에 표시할 마지막 지형 생성 오류입니다.
    };
}
