/**
 * @file FParticleRibbonEmitterInstance.h
 * @brief 에미터가 움직인 길을 따라 점을 놓고 띠로 잇는 리본 에미터 인스턴스입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Literals/QuantityTypes.h"

#include "Core/Math/FVector.h"
#include "Engine/Particles/FParticleEmitterInstance.h"

namespace Engine {

    class UParticleModuleTypeDataRibbon;

    /**
     * @brief 리본 파티클마다 붙는 값입니다.
     */
    struct FRibbonPayloadData {
    public:
        /**
         * @brief 생성 시점까지의 누적 이동 거리를 타일 거리로 나눈 텍스처 좌표입니다.
         */
        float mTiledU{};

        /**
         * @brief 순간 이동이나 재활성화로 끊길 때마다 바뀝니다. 같은 값끼리만 잇습니다.
         */
        Uint32 mTrailId{};

        /** @brief 리본 페이로드 데이터에 사용하는 여백입니다. */
        float mPadding[2]{};
    };

    /**
     * @brief TypeDataRibbon이 만드는 인스턴스입니다. 트레일 하나의 수명과 크기는 첫 점에서 한 번만 뽑습니다.
     */
    class FParticleRibbonEmitterInstance final : public Engine::FParticleEmitterInstance {
    public:
        void Init(const Engine::UParticleEmitter& Template, Engine::UParticleSystemComponent& Component) override;
        /**
         * @brief 실행할 LOD 레벨을 바꿉니다. 범위 밖이면 마지막 레벨로 맞춥니다.
         * @param LODIndex 처리에 사용할 LOD 인덱스입니다.
         */
        void SetCurrentLODIndex(Int32 LODIndex) override;

        /**
         * @brief 살아 있는 파티클을 월드 공간 그리기 데이터로 바꿔 Out 끝에 붙입니다.
         * @param Out 처리에 사용할 출력입니다.
         */
        void FillRenderData(Engine::FParticleRenderData& Out) const override;

        /**
         * @brief 리본 페이로드를 반환합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 리본 페이로드에 대한 참조입니다.
         */
        Engine::FRibbonPayloadData& GetRibbonPayload(Engine::FBaseParticle& Particle) const;

        /**
         * @brief 리본 페이로드를 반환합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 리본 페이로드에 대한 읽기 전용 참조입니다.
         */
        const Engine::FRibbonPayloadData& GetRibbonPayload(const Engine::FBaseParticle& Particle) const;

    protected:
        /**
         * @brief 상속한 인스턴스가 파티클마다 더 필요한 바이트 수입니다. 초기화 안에서 부릅니다.
         * @return 인스턴스 페이로드 크기입니다.
         */
        Int32 GetInstancePayloadSize() const override;

        /**
         * @brief SpawnDistance가 있으면 이동 거리마다 점을 놓고, 없으면 Spawn 모듈을 따릅니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void Spawn(float DeltaTime) override;

        void SpawnParticles(Int32 Count, float StartTime, float Increment) override;

        /**
         * @brief 파티클을 이동·회전시키고 월드 공간 경계를 다시 계산합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void UpdateBoundingBox(float DeltaTime) override;

    private:
        /**
         * @brief 리본 파티클을 생성합니다.
         * @param Position 처리에 사용할 위치입니다.
         * @param SpawnTime 처리에 사용할 생성 시간입니다.
         */
        void SpawnRibbonParticle(const FVector& Position, float SpawnTime);

        /**
         * @brief 상한을 넘지 않도록 가장 오래된 점부터 Count개를 지웁니다.
         * @param Count 처리에 사용할 개수입니다.
         */
        void KillOldest(Int32 Count);

        /** @brief 파티클 리본 이미터 인스턴스의 Break 궤적 동작을 처리합니다. */
        void BreakTrail();

    private:
        /** @brief 리본 타입 데이터에 접근하는 포인터입니다. */
        const Engine::UParticleModuleTypeDataRibbon* mRibbonTypeData{};

        /** @brief 파티클 리본 이미터 인스턴스에 적용되는 마지막 소스 위치 벡터입니다. */
        FVector mLastSourcePosition{};

        /** @brief 파티클 리본 이미터 인스턴스에 적용되는 마지막 생성 위치 벡터입니다. */
        FVector mLastSpawnPosition{};

        /**
         * @brief 아직 점 하나 분량이 안 된 이동 거리입니다.
         */
        Core::FLength mDistanceAccumulated{};

        /**
         * @brief 현재 트레일의 누적 이동 거리입니다.
         */
        Core::FLength mTiledDistance{};

        /** @brief 궤적 One Over 수명입니다. */
        float mTrailOneOverLifetime{};

        /** @brief 궤적 기준 크기입니다. */
        FVector mTrailBaseSize{1.0f, 1.0f, 1.0f};

        /** @brief 궤적 식별자입니다. */
        Uint32 mTrailId{};

        /** @brief 마지막 소스 존재하는지 나타냅니다. */
        bool mHasLastSource{};

        /** @brief 궤적 유무 점 목록 여부를 나타냅니다. */
        bool mTrailHasPoints{};
    };

}
