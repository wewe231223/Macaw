/**
 * @file UParticleModuleMeshRotationRate.h
 * @brief 메시 파티클의 회전 속도를 정하는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleMeshRotationRate.generated.h"

namespace Engine {

    /**
     * @brief 메시 에미터가 아니면 아무것도 하지 않습니다.
     */
    UCLASS()
    class UParticleModuleMeshRotationRate final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 메시 회전 빈도를 기본 초기 상태로 구성합니다. */
        UParticleModuleMeshRotationRate();

        /** @brief 파티클 모듈 메시 회전 빈도의 수명을 종료합니다. */
        ~UParticleModuleMeshRotationRate() override;

    public:
        void Spawn(Engine::FParticleEmitterInstance& Owner, Int32 Offset, float SpawnTime, Engine::FBaseParticle& Particle) const override;

        void BakeDistributions() override;

        /**
         * @brief 시작 회전 빈도를 반환합니다.
         * @return 시작 회전 빈도에 대한 참조입니다.
         */
        Engine::FVectorDistribution& GetStartRotationRate();

    private:
        /**
         * @brief 회전 속도(도/초)입니다. X = Roll, Y = Pitch, Z = Yaw입니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Rotation")
        Engine::FVectorDistribution mStartRotationRate{};
    };

}
