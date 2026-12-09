/**
 * @file
 * @brief 엔진 좌표와 Recast 좌표 사이의 변환 및 빌드 보조 연산을 제공합니다.
 * @ingroup Engine
 */

#include "Navigation/RecastHelpers.h"

namespace Engine {

    /**
     * @brief 엔진의 대상 Recast 위치 동작을 처리합니다.
     * @param Position 처리에 사용할 위치입니다.
     * @return 대상 Recast 위치입니다.
     */
    FVector ToRecastPosition(const FVector& Position) {
        return {-Position.x, Position.z, -Position.y};
    }

    /**
     * @brief 엔진의 시작 Recast 위치 동작을 처리합니다.
     * @param Position 처리에 사용할 위치입니다.
     * @return 시작 Recast 위치입니다.
     */
    FVector FromRecastPosition(const float* Position) {
        return {-Position[0], -Position[2], Position[1]};
    }

}
