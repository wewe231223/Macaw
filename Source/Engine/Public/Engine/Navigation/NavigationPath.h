/**
 * @file
 * @brief 경로 탐색 결과, 웨이포인트 및 경로 설정을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Core/Types.h"

namespace Engine {

    /** @brief 경로 질의가 도달 가능한 경로를 찾았는지 나타냅니다. */
    enum class ENavigationPathStatus : Uint8 {
        /** @brief Not Built에 해당하는 내비게이션 경로 상태입니다. */
        NotBuilt,
        /** @brief 시작 Outside 내비게이션 메시에 해당하는 내비게이션 경로 상태입니다. */
        StartOutsideNavMesh,
        /** @brief Goal Outside 내비게이션 메시에 해당하는 내비게이션 경로 상태입니다. */
        GoalOutsideNavMesh,
        /** @brief Unreachable에 해당하는 내비게이션 경로 상태입니다. */
        Unreachable,
        /** @brief 부분에 해당하는 내비게이션 경로 상태입니다. */
        Partial,
        /** @brief Complete에 해당하는 내비게이션 경로 상태입니다. */
        Complete,
        /** @brief 질의 한도 Exceeded에 해당하는 내비게이션 경로 상태입니다. */
        QueryLimitExceeded,
        /** @brief 작업을 진행하는 중 오류가 발생했습니다. */
        Failed
    };

    /** @brief 경로 탐색 결과와 따라갈 웨이포인트를 담습니다. */
    struct FNavigationPath {
        /** @brief 내비게이션 경로에 사용하는 상태입니다. */
        Engine::ENavigationPathStatus mStatus{Engine::ENavigationPathStatus::NotBuilt};
        /** @brief 시작점부터 도착점 방향으로 정렬된 경로점 목록입니다. */
        Core::TArray<FVector> mPoints{};
    };

}
