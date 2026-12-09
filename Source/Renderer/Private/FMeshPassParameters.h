/**
 * @file FMeshPassParameters.h
 * @brief 메시 패스를 한 번 그릴 때마다 달라지는 출력 타깃과 뷰 투영을 정의합니다.
 * @ingroup Renderer
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Math/FMatrix.h"
#include "Core/Math/FVector4.h"
#include "Core/Types.h"
#include "FPassTarget.h"

#include <span>

namespace Renderer {

    struct FLandscapeViewLods;
    struct FMeshDrawCommand;

    /** @brief 방향광 그림자 패스에 넣을 그리기 항목을 선택하는 컬링 설정입니다. */
    struct FDirectionalShadowCull {
    public:
        /**
         * @brief 방향광 그림자 컬링에서 계산하거나 보관한 교차 목록을 반환합니다.
         * @param Bounds 처리에 사용할 경계입니다.
         * @param CastFarShadow 캐스팅 원거리 그림자 여부를 지정합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Intersects(const FBox& Bounds, bool CastFarShadow) const;

    public:
        /** @brief 방향광 그림자 컬링에서 사용하는 평면 목록입니다. */
        Core::TStaticArray<FVector4, 19> mPlanes{};
        /** @brief 평면 개수입니다. */
        Index_t mPlaneCount{};
        /** @brief 방향광 그림자 컬링에 적용되는 원점 벡터입니다. */
        FVector mOrigin{};
        /** @brief 최소 화면 반경 제곱입니다. */
        float mMinimumScreenRadiusSquared{};
        /** @brief 원거리 캐스케이드 여부를 나타냅니다. */
        bool mFarCascade{};
    };

    /**
     * @brief 메시 패스를 한 번 그릴 때마다 달라지는 출력 타깃과 뷰 투영 묶음입니다.
     */
    struct FMeshPassParameters {
    public:

        /**
         * @brief 패스 결과를 기록할 출력 타깃입니다.
         */
        Renderer::FPassTarget mTarget{};

        /**
         * @brief 호출자가 소유하는 출력 컬러 렌더 타깃 뷰 목록입니다.
         */
        std::span<ID3D11RenderTargetView* const> mColorAttachments{};

        /**
         * @brief 정점 변환과 프러스텀 컬링에 함께 사용하는 월드→클립 행렬입니다.
         */
        FMatrix mViewProjection{};

        /**
         * @brief 패스에 사용하는 래스터라이저 상태입니다.
         */
        ID3D11RasterizerState* mRasterizer{};

        /** @brief 방향광 그림자 컬링에 접근하는 포인터입니다. */
        const FDirectionalShadowCull* mDirectionalShadowCull{};

        // BeginRenderingViewFamily()가 소유하는 테이블을 패스들이 공유합니다.
        /** @brief 지형 LOD 목록에 접근하는 포인터입니다. */
        const FLandscapeViewLods* mLandscapeLods{};

        // 디버그 표시가 켜진 뷰의 불투명 지형 드로를 수집합니다.
        /** @brief 메시 패스 파라미터 목록에서 사용하는 지형 디버그 명령 목록입니다. */
        Core::TArray<FMeshDrawCommand>* mLandscapeDebugCommands{};
    };

}
