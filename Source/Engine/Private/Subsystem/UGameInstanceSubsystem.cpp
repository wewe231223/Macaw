/**
 * @file
 * @brief 게임 인스턴스 수명을 따르는 서브시스템의 기반 타입을 제공합니다.
 * @ingroup Engine
 */

#include "Engine/Subsystem/UGameInstanceSubsystem.h"
#include "Engine/UGameInstance.h"
#include "CoreUObject/Reflection/Cast.h"

namespace Engine {

	Engine::UGameInstance* UGameInstanceSubsystem::GetGameInstance() const {
		return CoreUObject::Cast<Engine::UGameInstance>(GetOuter());
	}

	void UGameInstanceSubsystem::OnWorldChanged(Engine::UWorld* PreviousWorld, Engine::UWorld* NextWorld) {
		(void)PreviousWorld;
		(void)NextWorld;
	}

	void UGameInstanceSubsystem::Tick(float DeltaTime) {
		(void)DeltaTime;
	}

}
