/**
 * @file
 * @brief 캐릭터 이동 컴포넌트의 이동 상태를 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "EMovementMode.generated.h"

namespace Engine {

	// 캐릭터 이동 컴포넌트의 현재 이동 상태
	/** @brief 캐릭터 이동 컴포넌트의 이동 상태를 정의합니다. */
	UENUM()
	enum class EMovementMode : Uint8 {
		/** @brief 해당 동작을 적용하지 않습니다. */
		None,
		/** @brief 바닥을 기준으로 지상 이동을 계산합니다. */
		Walking,
		/** @brief 공중 이동 상태에서 중력과 낙하를 처리합니다. */
		Falling,
		/** @brief 바닥 접촉 없이 공중 이동을 처리합니다. */
		Flying
	};

}
