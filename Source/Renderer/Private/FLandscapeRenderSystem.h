/**
 * @file
 * @brief 뷰와 지형 컴포넌트에 따라 지오메트리 LOD 및 렌더링 데이터를 계산합니다.
 * @ingroup Renderer
 */

#pragma once

#include "FLandscapeViewLods.h"

struct ID3D11Device;

namespace Engine {
    class FLandscapeComponentSceneProxy;
    struct FSceneView;
}

namespace Renderer {

    class FScene;

    /** @brief 뷰와 지형 컴포넌트에 따라 지오메트리 LOD 및 렌더링 데이터를 계산합니다. */
    class FLandscapeRenderSystem {
    public:
        /**
         * @brief 뷰를 준비합니다.
         * @param Scene 처리에 사용할 장면입니다.
         * @param View 처리에 사용할 뷰입니다.
         * @param Device 처리에 사용할 장치입니다.
         * @return 준비 뷰입니다.
         */
        FLandscapeViewLods PrepareView(const FScene& Scene, const Engine::FSceneView& View, ID3D11Device* Device);

    private:
        /**
         * @brief 지형 LOD를 계산합니다.
         * @param Proxy 처리에 사용할 프록시입니다.
         * @param View 처리에 사용할 뷰입니다.
         * @return 지형 LOD입니다.
         */
        float ComputeLandscapeLod(const Engine::FLandscapeComponentSceneProxy& Proxy, const Engine::FSceneView& View) const;

        // 그림자에 영향을 주는 내부 LOD와 네 에지 LOD를 함께 비교합니다.
        /** @brief 이전 Caster LOD 목록 항목을 키로 조회하는 매핑입니다. */
        Core::TMap<Core::FGuid, FLandscapeTileLod, Core::FGuidHash> mPreviousCasterLods{};
        /** @brief 그림자 리비전입니다. */
        Core::FRevision mShadowRevision{};
    };

}
