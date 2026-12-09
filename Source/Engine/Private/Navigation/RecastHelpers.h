/**
 * @file
 * @brief 엔진 좌표와 Recast 좌표 사이의 변환 및 빌드 보조 연산을 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"

namespace Engine {

    FVector ToRecastPosition(const FVector& Position);
    FVector FromRecastPosition(const float* Position);

}
