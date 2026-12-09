/**
 * @file
 * @brief 레벨 전환 중 로딩을 처리하는 방식을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "ELevelTransitionMode.generated.h"

namespace Engine {

	// 트리거 볼륨에서 선택하는 레벨 전환 방식
	/** @brief 레벨 전환 중 로딩을 처리하는 방식을 정의합니다. */
	UENUM()
	enum class ELevelTransitionMode : Uint8 {
		/** @brief Direct에 해당하는 레벨 전환 모드입니다. */
		Direct,
		/** @brief 로딩 화면에 해당하는 레벨 전환 모드입니다. */
		LoadingScreen
	};

}
