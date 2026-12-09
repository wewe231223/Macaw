/**
 * @file
 * @brief 테스트 월드에서 사용할 기본 플레이어 타입을 구성합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Engine/AGameMode.h"
#include "ATestGameMode.generated.h"

namespace Engine {

	// 테스트 캐릭터, 기본 플레이어 컨트롤러, 기본 게임 HUD를 사용하는 테스트용 게임 모드
	/** @brief 테스트 월드에서 사용할 기본 플레이어 타입을 구성합니다. */
	UCLASS()
	class ATestGameMode final : public Engine::AGameMode {
		GENERATED_BODY()

	public:
		/** @brief 검사 게임 모드를 기본 초기 상태로 구성합니다. */
		ATestGameMode();
		/** @brief 검사 게임 모드의 수명을 종료합니다. */
		~ATestGameMode() override;
	};

}
