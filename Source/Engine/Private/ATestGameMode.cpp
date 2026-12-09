/**
 * @file
 * @brief 테스트 월드에서 사용할 기본 플레이어 타입을 구성합니다.
 * @ingroup Engine
 */

#include "Engine/ATestGameMode.h"

namespace Engine {

	ATestGameMode::ATestGameMode() {
		SetDefaultPawnClassName("ATestCharacter");
		SetPlayerControllerClassName("APlayerController");
		SetHUDClassName("AGameHUD");
		SetRespectGameInstancePawnSelection(true);
	}

	ATestGameMode::~ATestGameMode() = default;

}
