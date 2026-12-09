/**
 * @file
 * @brief 내비게이션 메시를 생성할 월드 영역을 지정합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FBox.h"
#include "Engine/AActor.h"
#include "ANavMeshBoundsVolume.generated.h"

namespace Engine {

    /** @brief 내비게이션 메시를 생성할 월드 영역을 지정합니다. */
    UCLASS()
    class ANavMeshBoundsVolume final : public Engine::AActor {
        GENERATED_BODY()

    public:
        bool InitializeDefaultComponents() override;
        /**
         * @brief 내비게이션 경계를 반환합니다.
         * @return 내비게이션 경계입니다.
         */
        FBox GetNavigationBounds() const;

    private:
        void OnWorldChanged(Engine::UWorld* PreviousWorld) override;
    };

}
