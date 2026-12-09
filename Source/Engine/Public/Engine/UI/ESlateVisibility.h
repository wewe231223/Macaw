/**
 * @file
 * @brief 위젯의 표시, 레이아웃 점유 및 입력 검사 방식을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "ESlateVisibility.generated.h"

namespace Engine {

	// 위젯의 표시 및 입력 히트 테스트 상태
	/** @brief 위젯의 표시, 레이아웃 점유 및 입력 검사 방식을 정의합니다. */
	UENUM()
	enum class ESlateVisibility : Uint8 {
		/** @brief 화면에 그리고 포인터 히트 테스트에 포함합니다. */
		Visible,
		/** @brief 화면에 그리지 않고 레이아웃 공간도 사용하지 않습니다. */
		Collapsed,
		/** @brief 화면에 그리지 않고 레이아웃 공간을 유지합니다. */
		Hidden,
		/** @brief 화면에는 그리되 위젯과 자식을 히트 테스트에서 제외합니다. */
		HitTestInvisible
	};

}
