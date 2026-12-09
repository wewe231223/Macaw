/**
 * @file UParticleModuleColor.h
 * @brief 생성할 때 색과 알파를 정하는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Math/FVector4.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleColor.generated.h"

namespace Engine {

    /**
     * @brief 생성할 때 색과 알파를 정하는 모듈입니다.
     * @details RGB와 알파를 따로 정합니다.
     */
    UCLASS()
    class UParticleModuleColor final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 색상을 기본 초기 상태로 구성합니다. */
        UParticleModuleColor();

        /** @brief 파티클 모듈 색상의 수명을 종료합니다. */
        ~UParticleModuleColor() override;

    public:
        void Spawn(Engine::FParticleEmitterInstance& Owner, Int32 Offset, float SpawnTime, Engine::FBaseParticle& Particle) const override;

        void BakeDistributions() override;

        /**
         * @brief 시작 색상을 반환합니다.
         * @return 시작 색상에 대한 참조입니다.
         */
        Engine::FVectorDistribution& GetStartColor();

        /**
         * @brief 시작 알파를 반환합니다.
         * @return 시작 알파에 대한 참조입니다.
         */
        Engine::FFloatDistribution& GetStartAlpha();

    private:
        /** @brief 시작 색상입니다. */
        UPROPERTY(Edit, Serialize, Category = "Color")
        Engine::FVectorDistribution mStartColor{};

        /** @brief 시작 알파입니다. */
        UPROPERTY(Edit, Serialize, Category = "Color")
        Engine::FFloatDistribution mStartAlpha{};

        /**
         * @brief true면 알파를 [0, 1]로 자릅니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Color")
        bool mClampAlpha{true};
    };

}
