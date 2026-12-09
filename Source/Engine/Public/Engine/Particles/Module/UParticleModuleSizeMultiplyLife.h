/**
 * @file UParticleModuleSizeMultiplyLife.h
 * @brief 수명 진행도(0~1)에 따른 배율을 크기에 곱하는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Math/FVector4.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleSizeMultiplyLife.generated.h"

namespace Engine {

    /**
     * @brief 수명 진행도(0~1)에 따른 배율을 크기에 곱하는 모듈입니다.
     * @details 크기는 매 프레임 기준 크기로 되돌린 뒤 곱합니다.
     */
    UCLASS()
    class UParticleModuleSizeMultiplyLife final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 크기 곱셈 수명을 기본 초기 상태로 구성합니다. */
        UParticleModuleSizeMultiplyLife();

        /** @brief 파티클 모듈 크기 곱셈 수명의 수명을 종료합니다. */
        ~UParticleModuleSizeMultiplyLife() override;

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

    private:
        /**
         * @brief 파티클 모듈 크기 곱셈 수명을 적용합니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Particle 처리에 사용할 파티클입니다.
         */
        void Apply(Engine::FParticleEmitterInstance& Owner, Engine::FBaseParticle& Particle) const;

    private:
        /** @brief 수명 Multiplier입니다. */
        UPROPERTY(Edit, Serialize, Category = "Size")
        Engine::FVectorDistribution mLifeMultiplier{};

        /** @brief 곱셈 X 여부를 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Size")
        bool mMultiplyX{true};

        /** @brief 곱셈 Y 여부를 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Size")
        bool mMultiplyY{true};

        /** @brief 곱셈 Z 여부를 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Size")
        bool mMultiplyZ{true};
    };

}
