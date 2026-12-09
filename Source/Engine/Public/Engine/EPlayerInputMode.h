/**
 * @file
 * @brief 게임 플레이와 UI 사이의 입력 전달 모드를 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "EPlayerInputMode.generated.h"

namespace Engine {

	// 플레이어 컨트롤러가 게임과 UI 중 어디로 입력을 보낼지 결정하는 모드
	/** @brief 게임 플레이와 UI 사이의 입력 전달 모드를 정의합니다. */
	UENUM()
	enum class EPlayerInputMode : Uint8 {
		/** @brief 플레이어 입력을 게임에만 전달합니다. */
		GameOnly,
		/** @brief 플레이어 입력을 UI에만 전달합니다. */
		UIOnly,
		/** @brief 플레이어 입력을 게임과 UI에 전달합니다. */
		GameAndUI
	};

}
