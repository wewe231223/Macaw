/**
 * @file
 * @brief 경로 탐색과 내비게이션 데이터 갱신의 공통 액터 인터페이스를 제공합니다.
 * @ingroup Engine
 */

#include "Engine/Navigation/ANavigationData.h"

#include "Engine/Navigation/UNavigationSystem.h"
#include "Engine/UWorld.h"

namespace Engine {

    void ANavigationData::OnWorldChanged(Engine::UWorld* PreviousWorld) {
        if (auto* NavigationSystem{PreviousWorld != nullptr ? PreviousWorld->GetSubsystem<Engine::UNavigationSystem>() : nullptr}; NavigationSystem != nullptr) {
            NavigationSystem->UnregisterNavData(*this);
        }

        if (auto* NavigationSystem{GetWorld() != nullptr ? GetWorld()->GetSubsystem<Engine::UNavigationSystem>() : nullptr}; NavigationSystem != nullptr) {
            NavigationSystem->RegisterNavData(*this);
        }
    }

}
