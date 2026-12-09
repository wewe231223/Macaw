/**
 * @file UParticleModuleColorOverLife.h
 * @brief 수명 진행도(0~1)에 따라 색과 알파를 덮어쓰는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Math/FVector4.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleColorOverLife.generated.h"

namespace Engine {

    /**
     * @brief 수명 진행도(0~1)에 따라 색과 알파를 덮어쓰는 모듈입니다.
     * @details 분포의 시간 축은 초가 아니라 수명 진행도입니다.
     */
    UCLASS()
    class UParticleModuleColorOverLife final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 색상 Over 수명을 기본 초기 상태로 구성합니다. */
        UParticleModuleColorOverLife();

        /** @brief 파티클 모듈 색상 Over 수명의 수명을 종료합니다. */
        ~UParticleModuleColorOverLife() override;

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
         * @brief 파티클 모듈 색상 Over 수명을 평가합니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param RelativeTime 처리에 사용할 상대 시간입니다.
         * @return Evaluate입니다.
         */
        FVector4 Evaluate(Engine::FParticleEmitterInstance& Owner, float RelativeTime) const;

    private:
        /** @brief 색상 Over 수명입니다. */
        UPROPERTY(Edit, Serialize, Category = "Color")
        Engine::FVectorDistribution mColorOverLife{};

        /** @brief 알파 Over 수명입니다. */
        UPROPERTY(Edit, Serialize, Category = "Color")
        Engine::FFloatDistribution mAlphaOverLife{};

        /** @brief 제한 알파 여부를 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Color")
        bool mClampAlpha{true};
    };

}
