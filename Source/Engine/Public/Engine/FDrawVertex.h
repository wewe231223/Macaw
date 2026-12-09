/**
 * @file
 * @brief 렌더링용 위치, 텍스처 좌표 및 색상을 가진 정점을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Core/Math/FVector4.h"

namespace Engine {

    /** @brief 렌더링용 위치, 텍스처 좌표 및 색상을 가진 정점을 정의합니다. */
    struct FDrawVertex {
        /** @brief 그리기 정점에 적용되는 위치 벡터입니다. */
        FVector mPosition{};
        /** @brief 그리기 정점에 사용하는 색상입니다. */
        FVector4 mColor{};
    };

}
