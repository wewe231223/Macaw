/**
 * @file UParticleModuleEventReceiverSpawn.h
 * @brief 이벤트를 받으면 이 에미터의 파티클을 이벤트 위치에 만드는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "Engine/Particles/Module/UParticleModuleEventReceiverBase.h"
#include "UParticleModuleEventReceiverSpawn.generated.h"

namespace Engine {

    /**
     * @brief 빗방울 충돌에서 물보라, 로켓 소멸에서 폭발을 만들 때 씁니다. 받는 에미터는 보통 Spawn Rate를 0으로 둡니다.
     */
    UCLASS()
    class UParticleModuleEventReceiverSpawn final : public Engine::UParticleModuleEventReceiverBase {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 이벤트 수신자 생성을 기본 초기 상태로 구성합니다. */
        UParticleModuleEventReceiverSpawn();

        /** @brief 파티클 모듈 이벤트 수신자 생성의 수명을 종료합니다. */
        ~UParticleModuleEventReceiverSpawn() override;

    public:
        void BakeDistributions() override;

        /**
         * @brief 배달할 때 이 모듈을 가진 에미터 인스턴스로 부릅니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        void ProcessEvent(Engine::FParticleEmitterInstance& Owner, const Engine::FParticleEventData& Event) const override;

    private:
        /**
         * @brief 이벤트 하나당 만들 개수입니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Spawn")
        Engine::FFloatDistribution mSpawnCount{};

        /**
         * @brief true면 이벤트 위치 대신 에미터 위치에 만듭니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Location")
        bool mUseEmitterLocation{};

        /**
         * @brief true면 이벤트 속도에 배율을 곱해 생성 속도에 더합니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Velocity")
        bool mInheritVelocity{};

        /** @brief Inherit 속도 스케일입니다. */
        UPROPERTY(Edit, Serialize, Category = "Velocity")
        float mInheritVelocityScale{1.0f};
    };

}
