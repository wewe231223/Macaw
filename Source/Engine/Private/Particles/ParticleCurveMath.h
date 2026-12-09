/**
 * @file
 * @brief 파티클 곡선 분포의 보간에 쓰는 수학 함수를 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"

/** @brief 파티클 커브 수학 관련 타입과 연산을 묶습니다. */
namespace Engine::ParticleCurveMath {

    // 두 점과 각 점의 접선으로 정한 Hermite 곡선 위의 점입니다. 접선을 이웃 점 차이의 절반으로 주면 Catmull-Rom이 됩니다.
    /**
     * @brief 파티클 커브 수학의 Cubic Interp 동작을 처리합니다.
     * @param P0 처리에 사용할 P 0입니다.
     * @param T0 처리에 사용할 T 0입니다.
     * @param P1 처리에 사용할 P 1입니다.
     * @param T1 처리에 사용할 T 1입니다.
     * @param Alpha 처리에 사용할 알파입니다.
     * @return Cubic Interp입니다.
     */
    inline FVector CubicInterp(const FVector& P0, const FVector& T0, const FVector& P1, const FVector& T1, float Alpha) {
        const float A2{Alpha * Alpha};
        const float A3{A2 * Alpha};

        return P0 * (2.0f * A3 - 3.0f * A2 + 1.0f) + T0 * (A3 - 2.0f * A2 + Alpha) + P1 * (-2.0f * A3 + 3.0f * A2) + T1 * (A3 - A2);
    }

}
