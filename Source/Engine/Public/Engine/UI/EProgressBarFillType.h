/**
 * @file
 * @brief 진행 막대를 채우는 방향을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "EProgressBarFillType.generated.h"

namespace Engine {

	// 프로그레스 바가 채워지는 방향
	/** @brief 진행 막대를 채우는 방향을 정의합니다. */
	UENUM()
	enum class EProgressBarFillType : Uint8 {
		/** @brief 왼쪽 대상 오른쪽에 해당하는 진행 막대 채우기 타입입니다. */
		LeftToRight,
		/** @brief 오른쪽 대상 왼쪽에 해당하는 진행 막대 채우기 타입입니다. */
		RightToLeft,
		/** @brief 아래 대상 위에 해당하는 진행 막대 채우기 타입입니다. */
		BottomToTop
	};

}
