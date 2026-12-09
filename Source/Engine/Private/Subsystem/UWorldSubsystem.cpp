/**
 * @file
 * @brief 하나의 월드에 소속되는 서브시스템의 기반 타입을 제공합니다.
 * @ingroup Engine
 */

#include "Engine/Subsystem/UWorldSubsystem.h"
#include "CoreUObject/Reflection/Cast.h"
#include "Engine/UWorld.h"

namespace Engine {

    Engine::UWorld* UWorldSubsystem::GetWorld() const {
        return CoreUObject::Cast<Engine::UWorld>(GetOuter());
    }

}
