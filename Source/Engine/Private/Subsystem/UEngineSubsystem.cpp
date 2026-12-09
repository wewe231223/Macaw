/**
 * @file
 * @brief 엔진의 수명 동안 사용하는 서브시스템의 기반 타입을 제공합니다.
 * @ingroup Engine
 */

#include "Engine/Subsystem/UEngineSubsystem.h"
#include "CoreUObject/Reflection/Cast.h"
#include "Engine/Engine.h"

namespace Engine {

    Engine::UEngine* UEngineSubsystem::GetEngine() const {
        return CoreUObject::Cast<Engine::UEngine>(GetOuter());
    }

}
