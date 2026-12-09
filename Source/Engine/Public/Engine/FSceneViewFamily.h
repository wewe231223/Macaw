/**
 * @file FSceneViewFamily.h
 * @brief 렌더링할 장면, 출력 타깃, 뷰와 에디터 보조 도형을 묶습니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Guid.h"
#include "Core/ReflectionMacros.h"
#include "Engine/FSceneView.h"
#include "Engine/EViewMode.h"
#include "Engine/FEngineShowFlags.h"

namespace Engine {

    class FSceneInterface;
    class FRenderTarget;
    class FPrimitiveDrawInterface;

    /** @brief 지형 뷰포트의 브러시 영향 범위를 표시할 때 사용하는 상태입니다. */
    struct FLandscapeBrushPreview {
        /** @brief 지형 식별자입니다. */
        Core::FGuid mLandscapeId{Core::FGuid::Null()};
        /** @brief 중심 입력 사각형 목록입니다. */
        FVector2 mCenterInQuads{};
        /** @brief 지형 브러시 미리 보기에 사용하는 색상입니다. */
        FVector mColor{};
        /** @brief 반경 입력 사각형 목록입니다. */
        float mRadiusInQuads{};
        /** @brief 내부 반경 입력 사각형 목록입니다. */
        float mInnerRadiusInQuads{};
        /** @brief 사각형 목록 당 타일입니다. */
        Uint32 mQuadsPerTile{};
    };

    /**
     * @brief 렌더링할 장면, 출력 타깃, 뷰와 에디터 보조 도형을 묶습니다.
     * @ingroup Engine
     */
    struct FSceneViewFamily {
    public:

        /**
         * @brief 연결된 렌더 장면입니다.
         */
        const Engine::FSceneInterface* mScene{};

        /**
         * @brief 그릴 렌더 타깃입니다.
         */
        Engine::FRenderTarget* mTarget{};

        /**
         * @brief 렌더링에 사용할 카메라 뷰입니다.
         */
        Engine::FSceneView mView{};

        /**
         * @brief 에디터 보조 도형의 비소유 주소입니다.
         */
        const Engine::FPrimitiveDrawInterface* mEditorElements{};

        /**
         * @brief 장면의 Lit 또는 Wireframe 표시 모드입니다.
         */
        Engine::EViewMode mViewMode{Engine::EViewMode::Lit};

        /**
         * @brief 뷰포트별 장면·보조 표시 필터입니다.
         */
        Engine::FEngineShowFlags mShowFlags{};

        /**
         * @brief 에디터 그리드의 보조선 간격이며 0이면 그리드를 그리지 않습니다.
         */
        float mGridSpacing{};

        /**
         * @brief 깊이 테스트와 함께 배경에 그릴 외부 소유 오버레이입니다.
         */
        const Engine::FPrimitiveDrawInterface* mBackgroundOverlay{};

        /**
         * @brief true이면 장면 하늘 대신 에셋 뷰어용 미리 보기 파노라마로 하늘을 그립니다.
         */
        bool mPreviewSky{};

        /** @brief 체크무늬 배경 여부를 나타냅니다. */
        bool mCheckerboardBackground{};

		// 월드 파티션 셀 시각화용 격자 원점과 셀 크기
		/** @brief 장면 뷰 Family에 적용되는 월드 파티션 격자 원점 벡터입니다. */
		FVector mWorldPartitionGridOrigin{};
		/** @brief 월드 파티션 셀 크기입니다. */
		float mWorldPartitionCellSize{128.0f};

        /** @brief 지형 브러시입니다. */
        Engine::FLandscapeBrushPreview mLandscapeBrush{};
    };

}
