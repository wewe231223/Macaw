/**
 * @file FParticleBeamEmitterInstance.h
 * @brief 파티클 하나를 에미터에서 끝점까지 이어진 빔으로 그리는 인스턴스입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Engine/Particles/FParticleEmitterInstance.h"

namespace Engine {

    class UParticleModuleBeamNoise;
    class UParticleModuleTypeDataBeam;

    /**
     * @brief 빔 파티클마다 붙는 양 끝점입니다. 월드 공간(m)입니다.
     */
    struct FBeamPayloadData {
    public:
        /** @brief 소스 점입니다. */
        FVector mSourcePoint{};

        /** @brief 대상 점입니다. */
        FVector mTargetPoint{};
    };

    /**
     * @brief TypeDataBeam이 만드는 인스턴스입니다. 끝점은 경계를 갱신할 때마다 컴포넌트 위치로 다시 구합니다.
     */
    class FParticleBeamEmitterInstance final : public Engine::FParticleEmitterInstance {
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
         * @brief 빔 페이로드를 반환합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 빔 페이로드에 대한 참조입니다.
         */
        Engine::FBeamPayloadData& GetBeamPayload(Engine::FBaseParticle& Particle) const;

        /**
         * @brief 빔 페이로드를 반환합니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 빔 페이로드에 대한 읽기 전용 참조입니다.
         */
        const Engine::FBeamPayloadData& GetBeamPayload(const Engine::FBaseParticle& Particle) const;

    protected:
        /**
         * @brief 상속한 인스턴스가 파티클마다 더 필요한 바이트 수입니다. 초기화 안에서 부릅니다.
         * @return 인스턴스 페이로드 크기입니다.
         */
        Int32 GetInstancePayloadSize() const override;

        /**
         * @brief 초당 생성과 Burst가 같은 프레임에 겹쳐도 최대 빔 수를 넘지 않게 자릅니다.
         * @param Count 처리에 사용할 개수입니다.
         * @param StartTime 처리에 사용할 시작 시간입니다.
         * @param Increment 처리에 사용할 증가입니다.
         */
        void SpawnParticles(Int32 Count, float StartTime, float Increment) override;

        /**
         * @brief 파티클을 이동·회전시키고 월드 공간 경계를 다시 계산합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void UpdateBoundingBox(float DeltaTime) override;

    private:
        /**
         * @brief 빔 점 목록을 해석합니다.
         * @param Payload 처리한 페이로드를 기록할 인수입니다.
         */
        void ResolveBeamPoints(Engine::FBeamPayloadData& Payload) const;

        /**
         * @brief 현재 LOD에서 켜진 노이즈 모듈입니다. 없으면 nullptr입니다.
         * @return 노이즈 모듈의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        const Engine::UParticleModuleBeamNoise* FindNoiseModule() const;

    private:
        /** @brief 빔 타입 데이터에 접근하는 포인터입니다. */
        const Engine::UParticleModuleTypeDataBeam* mBeamTypeData{};
    };

}
