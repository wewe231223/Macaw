/**
 * @file UParticleModuleAcceleration.h
 * @brief 파티클마다 가속도를 하나 뽑아 매 프레임 속도에 더하는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Math/FVector4.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleAcceleration.generated.h"

namespace Engine {

    /**
     * @brief 파티클마다 가속도를 하나 뽑아 매 프레임 속도에 더하는 모듈입니다.
     * @details 중력·바람에 씁니다. 뽑은 가속도는 시뮬레이션 공간으로 바꿔 Payload에 둡니다.
     */
    UCLASS()
    class UParticleModuleAcceleration final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 가속도를 기본 초기 상태로 구성합니다. */
        UParticleModuleAcceleration();

        /** @brief 파티클 모듈 가속도의 수명을 종료합니다. */
        ~UParticleModuleAcceleration() override;

    public:
        void Spawn(Engine::FParticleEmitterInstance& Owner, Int32 Offset, float SpawnTime, Engine::FBaseParticle& Particle) const override;

        /**
         * @brief 매 프레임 살아 있는 파티클을 갱신합니다. IsUpdateModule()이 true일 때만 불립니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Offset 처리에 사용할 오프셋입니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void Update(Engine::FParticleEmitterInstance& Owner, Int32 Offset, float DeltaTime) const override;

        void BakeDistributions() override;

        /**
         * @brief 뽑은 가속도(FVector)를 파티클마다 저장합니다.
         * @return 필수 바이트입니다.
         */
        Uint32 RequiredBytes() const override;

        /**
         * @brief 가속도를 반환합니다.
         * @return 가속도에 대한 참조입니다.
         */
        Engine::FVectorDistribution& GetAcceleration();

    private:
        /**
         * @brief 가속도(m/s²)입니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Acceleration")
        Engine::FVectorDistribution mAcceleration{};

        /**
         * @brief true면 월드 방향이라 컴포넌트가 회전해도 같은 방향이고, false면 컴포넌트를 따라 회전합니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Acceleration")
        bool mAlwaysInWorldSpace{true};
    };

}
