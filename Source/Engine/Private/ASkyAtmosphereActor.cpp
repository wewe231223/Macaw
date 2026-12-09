/**
 * @file
 * @brief 대기 산란 설정을 제공하는 스카이 애트모스피어 컴포넌트를 소유합니다.
 * @ingroup Engine
 */

#include "Engine/ASkyAtmosphereActor.h"

#include "CoreUObject/Reflection/NewObject.h"
#include "Engine/Component/USkyAtmosphereComponent.h"

namespace Engine {

    bool Engine::ASkyAtmosphereActor::InitializeDefaultComponents() {
        if (!GetComponents().empty()) {
            return false;
        }

        auto Component{CoreUObject::NewObject<Engine::USkyAtmosphereComponent>()};
        Component->SetName("SkyAtmosphereComponent");

        return AddComponent(std::move(Component));
    }

}
