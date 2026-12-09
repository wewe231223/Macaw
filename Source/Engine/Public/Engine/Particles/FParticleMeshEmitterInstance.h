/**
 * @file FParticleMeshEmitterInstance.h
 * @brief 파티클마다 메시를 회전시켜 그리는 메시 에미터 인스턴스입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Engine/Particles/FParticleEmitterInstance.h"

namespace Engine {

    class UParticleModuleTypeDataMesh;

    /**
     * @brief 메시 에미터가 파티클마다 붙이는 회전 상태입니다. 단위는 모두 도입니다.
     */
    struct FMeshRotationPayloadData {
    public:
        /**
         * @brief 생성할 때 정한 방향입니다. X = Roll, Y = Pitch, Z = Yaw입니다.
         */
        FVector mInitialOrientation{};

        /**
         * @brief 생성 뒤 누적한 회전입니다.
         */
        FVector mRotation{};

        /**
         * @brief 이번 프레임 회전 속도(도/초)이며 모듈이 바꿀 수 있습니다.
         */
        FVector mRotationRate{};

        /**
         * @brief 매 프레임 mRotationRate를 되돌릴 기준 속도입니다.
         */
        FVector mRotationRateBase{};
    };

    /**
     * @brief TypeDataMesh가 만드는 인스턴스입니다. 회전 상태를 인스턴스 Payload에 둡니다.
     */
    class FParticleMeshEmitterInstance final : public Engine::FParticleEmitterInstance {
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
         * @brief 메시 회전 페이로드를 반환합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 메시 회전 페이로드에 대한 참조입니다.
         */
        Engine::FMeshRotationPayloadData& GetMeshRotationPayload(Engine::FBaseParticle& Particle) const;

        /**
         * @brief 메시 회전 페이로드를 반환합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 메시 회전 페이로드에 대한 읽기 전용 참조입니다.
         */
        const Engine::FMeshRotationPayloadData& GetMeshRotationPayload(const Engine::FBaseParticle& Particle) const;

    protected:
        /**
         * @brief 상속한 인스턴스가 파티클마다 더 필요한 바이트 수입니다. 초기화 안에서 부릅니다.
         * @return 인스턴스 페이로드 크기입니다.
         */
        Int32 GetInstancePayloadSize() const override;

        /**
         * @brief 속도·크기·회전 속도·색을 기준값으로 되돌리고 수명을 진행합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void ResetParticleParameters(float DeltaTime) override;

        /**
         * @brief 파티클 메시 이미터 인스턴스의 이후 생성 동작을 처리합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @param SpawnTime 처리에 사용할 생성 시간입니다.
         */
        void PostSpawn(Engine::FBaseParticle& Particle, float SpawnTime) override;

        /**
         * @brief 파티클을 이동·회전시키고 월드 공간 경계를 다시 계산합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void UpdateBoundingBox(float DeltaTime) override;

        /**
         * @brief 스케일 적용 전 파티클 중심에서 가장 먼 점까지의 거리(m)입니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 파티클 반경입니다.
         */
        float GetParticleRadius(const Engine::FBaseParticle& Particle) const override;

    private:
        /** @brief 메시 타입 데이터에 접근하는 포인터입니다. */
        const Engine::UParticleModuleTypeDataMesh* mMeshTypeData{};

        /**
         * @brief 메시 원점에서 가장 먼 꼭짓점까지의 거리(m)이며 경계를 갱신할 때마다 다시 구합니다.
         */
        float mMeshRadius{};
    };

}
