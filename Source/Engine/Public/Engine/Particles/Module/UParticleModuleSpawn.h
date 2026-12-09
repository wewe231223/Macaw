/**
 * @file UParticleModuleSpawn.h
 * @brief 초당 생성 수와 Burst 목록으로 생성 개수를 정하는 필수 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleDistribution.h"
#include "UParticleModuleSpawn.generated.h"

struct FRandomStream;

namespace Engine {

    /**
     * @brief 루프 안의 정해진 시간에 한꺼번에 만드는 생성입니다.
     */
    USTRUCT()
    struct FParticleBurst {
        GENERATED_BODY()

    public:
        /** @brief 파티클 버스트에 사용하는 개수입니다. */
        UPROPERTY(Edit, Serialize)
        Int32 mCount{};

        /**
         * @brief -1이면 mCount로 고정하고, 아니면 [mCountLow, mCount]에서 고릅니다.
         */
        UPROPERTY(Edit, Serialize)
        Int32 mCountLow{-1};

        /**
         * @brief 루프 시작부터의 시간(초)입니다.
         */
        UPROPERTY(Edit, Serialize)
        float mTime{};
    };

    /**
     * @brief 생성 개수를 정합니다. LOD 레벨의 Spawn 슬롯에만 둡니다.
     */
    UCLASS()
    class UParticleModuleSpawn final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 생성을 기본 초기 상태로 구성합니다. */
        UParticleModuleSpawn();

        /** @brief 파티클 모듈 생성의 수명을 종료합니다. */
        ~UParticleModuleSpawn() override;

    public:
        /**
         * @brief 이미터가 모듈을 분류할 때 사용하는 유형을 반환합니다.
         * @return 모듈 타입입니다.
         */
        Engine::EParticleModuleType GetModuleType() const override;

        void BakeDistributions() override;

        /**
         * @brief 에미터 시간에 맞는 초당 생성 수이며 음수는 0으로 자릅니다.
         * @param EmitterTime 처리에 사용할 이미터 경과 시간입니다.
         * @param Random 처리에 사용할 난수입니다.
         * @return 생성 빈도입니다.
         */
        float GetSpawnRate(float EmitterTime, FRandomStream& Random) const;

        /**
         * @brief Burst 하나가 만들 개수입니다. 범위 밖이면 0입니다.
         * @param BurstIndex 처리에 사용할 버스트 인덱스입니다.
         * @param Random 처리에 사용할 난수입니다.
         * @return 버스트 개수입니다.
         */
        Int32 GetBurstCount(Index_t BurstIndex, FRandomStream& Random) const;

        /**
         * @brief 빈도를 반환합니다.
         * @return 빈도에 대한 참조입니다.
         */
        Engine::FFloatDistribution& GetRate();

        /**
         * @brief 빈도 스케일을 반환합니다.
         * @return 빈도 스케일에 대한 참조입니다.
         */
        Engine::FFloatDistribution& GetRateScale();

        /**
         * @brief 버스트 목록을 반환합니다.
         * @return 버스트 목록에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<Engine::FParticleBurst>& GetBurstList() const;

        /**
         * @brief 버스트를 추가합니다.
         * @param Burst 처리에 사용할 버스트입니다.
         */
        void AddBurst(const Engine::FParticleBurst& Burst);

        /** @brief 버스트 목록을 비웁니다. */
        void ClearBursts();

    private:
        /**
         * @brief 초당 생성 수입니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Spawn")
        Engine::FFloatDistribution mRate{};

        /**
         * @brief mRate에 곱하는 배율입니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Spawn")
        Engine::FFloatDistribution mRateScale{};

        /** @brief 파티클 모듈 생성에서 사용하는 버스트 목록입니다. */
        UPROPERTY(Edit, Serialize, Category = "Burst")
        Core::TArray<Engine::FParticleBurst> mBurstList{};
    };

}
