/**
 * @file FParticleEmitterInstance.h
 * @brief 에미터 하나를 실행하는 런타임 상태와 파티클 메모리입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Math/FBox.h"
#include "Core/Math/FRandomStream.h"
#include "Core/Math/FVector.h"
#include "Engine/Particles/FParticleEventTypes.h"

#include <cstdint>

namespace Engine {

    struct FBaseParticle;
    struct FParticleRenderData;
    class UParticleEmitter;
    class UParticleLODLevel;
    class UParticleModuleTypeDataBase;
    class UParticleSystemComponent;
    class UPrimitiveComponent;

    /**
     * @brief 에미터 템플릿(캐시된 에셋)을 읽기만 하며 파티클을 생성·갱신·제거합니다.
     * @details 파티클은 mParticleStride 간격의 고정 칸에 있고, mParticleIndices의 앞 mActiveParticles개가
     *          살아 있는 칸 번호입니다. 죽은 파티클은 인덱스 끝과 바꿔 지웁니다.
     *          Mesh·Beam·Ribbon 인스턴스가 이 클래스를 상속합니다.
     */
    class FParticleEmitterInstance {
    public:
        /** @brief 파티클 이미터 인스턴스를 기본 초기 상태로 구성합니다. */
        FParticleEmitterInstance();

        /** @brief 파티클 이미터 인스턴스의 수명을 종료합니다. */
        virtual ~FParticleEmitterInstance();

        /** @brief 파티클 이미터 인스턴스의 복사 생성을 금지합니다. */
        FParticleEmitterInstance(const Engine::FParticleEmitterInstance&) = delete;

        /**
         * @brief 오른쪽 피연산자의 상태를 파티클 이미터 인스턴스에 대입합니다.
         * @return 대입 후 현재 객체의 참조입니다.
         */
        Engine::FParticleEmitterInstance& operator=(const Engine::FParticleEmitterInstance&) = delete;

    public:
        /**
         * @brief 템플릿과 컴포넌트를 연결하고 파티클 메모리를 처음 크기로 잡습니다. 다시 부르면 처음부터 시작합니다.
         * @param Template Build가 끝난 에미터이며 인스턴스보다 오래 살아야 합니다.
         * @param Component 이 인스턴스를 소유한 컴포넌트입니다.
         */
        virtual void Init(const Engine::UParticleEmitter& Template, Engine::UParticleSystemComponent& Component);

        /**
         * @brief 파티클 칸 수를 늘립니다. 줄이지는 않습니다.
         * @return 65535를 넘으면 false입니다.
         * @param MaxActiveParticles 처리에 사용할 최대 활성 파티클 목록입니다.
         */
        virtual bool Resize(Int32 MaxActiveParticles);

        /**
         * @brief 시간을 진행하고 죽은 파티클 제거, 모듈 갱신, 생성, 이동과 경계 갱신을 차례로 합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        virtual void Tick(float DeltaTime);

        /**
         * @brief 실행할 LOD 레벨을 바꿉니다. 범위 밖이면 마지막 레벨로 맞춥니다.
         * @details 살아 있는 파티클은 그대로 두고 다음 Tick부터 새 레벨의 모듈로 갱신·생성합니다.
         * @param LODIndex 처리에 사용할 LOD 인덱스입니다.
         */
        virtual void SetCurrentLODIndex(Int32 LODIndex);

        /**
         * @brief 살아 있는 파티클을 월드 공간 그리기 데이터로 바꿔 Out 끝에 붙입니다.
         * @details 머티리얼·메시 경로는 소유 컴포넌트가 로드합니다.
         * @param Out 처리에 사용할 출력입니다.
         */
        virtual void FillRenderData(Engine::FParticleRenderData& Out) const;

        /**
         * @brief 루프를 모두 끝내 더 생성하지 않는 상태입니다.
         * @return Completed Loops가 있으면 true입니다.
         */
        bool HasCompletedLoops() const;

        /**
         * @brief 더 생성하지 않고 살아 있는 파티클도 없습니다.
         * @return Complete 조건을 만족하면 true입니다.
         */
        bool IsComplete() const;

        /**
         * @brief 살아 있는 파티클을 모두 지웁니다. 소멸 이벤트는 보내지 않습니다.
         */
        void KillAllParticles();

        /**
         * @brief 이벤트 Receiver용입니다. 월드 위치에서 Count개를 바로 만들고 Spawn 모듈 속도 위에 WorldVelocity를 더합니다.
         * @details 비활성화했거나 현재 LOD가 꺼졌으면 만들지 않으며, 현재 LOD 상한을 넘지 않습니다.
         * @param Count 처리에 사용할 개수입니다.
         * @param WorldLocation 처리에 사용할 월드 위치입니다.
         * @param WorldVelocity 처리에 사용할 월드 속도입니다.
         */
        void ForceSpawn(Int32 Count, const FVector& WorldLocation, const FVector& WorldVelocity);

        /**
         * @brief 현재 LOD의 켜진 Generator가 이 종류를 내보내면 true입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @return 이벤트 조건을 만족하면 true입니다.
         */
        bool WantsEvent(Engine::EParticleEventType Type) const;

        /**
         * @brief 충돌 모듈이 충돌을 처리할 때 부릅니다. 위치와 법선은 월드 공간입니다.
         * @param FirstHit 이 파티클의 첫 충돌이면 true입니다.
         * @param LastHit 최대 충돌 횟수에 닿은 충돌이면 true입니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @param WorldLocation 처리에 사용할 월드 위치입니다.
         * @param WorldNormal 처리에 사용할 월드 법선입니다.
         * @param Time 처리에 사용할 시간입니다.
         * @param HitComponent 처리에 사용할 히트 컴포넌트입니다.
         */
        void ReportCollisionEvent(const Engine::FBaseParticle& Particle, const FVector& WorldLocation, const FVector& WorldNormal, float Time, Engine::UPrimitiveComponent* HitComponent, bool FirstHit, bool LastHit);

        /**
         * @brief 시뮬레이션 공간의 에미터 원점입니다. Local Space면 0입니다.
         * @return 이미터 원점입니다.
         */
        FVector GetEmitterOrigin() const;

        /**
         * @brief 로컬 공간 상태인지 확인합니다.
         * @return 로컬 공간 조건을 만족하면 true입니다.
         */
        bool IsLocalSpace() const;

        /**
         * @brief 컴포넌트 스케일을 반환합니다.
         * @return 컴포넌트 스케일입니다.
         */
        FVector GetComponentScale() const;

        /**
         * @brief 파티클 이미터 인스턴스의 시뮬레이션 대상 월드 동작을 처리합니다.
         * @param Position 처리에 사용할 위치입니다.
         * @return 시뮬레이션 대상 월드입니다.
         */
        FVector SimulationToWorld(const FVector& Position) const;

        /**
         * @brief 파티클 이미터 인스턴스의 월드 대상 시뮬레이션 동작을 처리합니다.
         * @param Position 처리에 사용할 위치입니다.
         * @return 월드 대상 시뮬레이션입니다.
         */
        FVector WorldToSimulation(const FVector& Position) const;

        /**
         * @brief 에미터 기준 방향을 시뮬레이션 공간으로 바꿉니다(회전·스케일만 적용).
         * @param Vector 처리에 사용할 벡터입니다.
         * @return 이미터 대상 시뮬레이션 벡터입니다.
         */
        FVector EmitterToSimulationVector(const FVector& Vector) const;

        /**
         * @brief 파티클 이미터 인스턴스의 월드 대상 시뮬레이션 벡터 동작을 처리합니다.
         * @param Vector 처리에 사용할 벡터입니다.
         * @return 월드 대상 시뮬레이션 벡터입니다.
         */
        FVector WorldToSimulationVector(const FVector& Vector) const;

        /**
         * @brief 파티클 이미터 인스턴스의 시뮬레이션 대상 월드 벡터 동작을 처리합니다.
         * @param Vector 처리에 사용할 벡터입니다.
         * @return 시뮬레이션 대상 월드 벡터입니다.
         */
        FVector SimulationToWorldVector(const FVector& Vector) const;

        /**
         * @brief 칸 번호의 파티클 주소입니다.
         * @param SlotIndex 처리에 사용할 슬롯 인덱스입니다.
         * @return 파티클의 주소입니다.
         */
        Engine::FBaseParticle* GetParticle(Index_t SlotIndex) const;

        /**
         * @brief 할당한 파티클 메모리 크기(바이트)입니다.
         * @return 파티클 메모리 바이트입니다.
         */
        Uint64 GetParticleMemoryBytes() const;

    protected:
        /**
         * @brief 현재 타입 데이터를 반환합니다.
         * @return 현재 타입 데이터의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        const Engine::UParticleModuleTypeDataBase* GetCurrentTypeData() const;

        /**
         * @brief 상속한 인스턴스가 파티클마다 더 필요한 바이트 수입니다. Init 안에서 부릅니다.
         * @return 인스턴스 페이로드 크기입니다.
         */
        virtual Int32 GetInstancePayloadSize() const;

        /**
         * @brief 이미터 경과 시간을 갱신합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        virtual void UpdateEmitterTime(float DeltaTime);

        /**
         * @brief 버스트 개수를 계산합니다.
         * @return 버스트 개수입니다.
         */
        Int32 ComputeBurstCount();

        /** @brief 파티클 이미터 인스턴스의 제거 파티클 목록 동작을 처리합니다. */
        virtual void KillParticles();

        /**
         * @brief 속도·크기·회전 속도·색을 기준값으로 되돌리고 수명을 진행합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        virtual void ResetParticleParameters(float DeltaTime);

        /**
         * @brief 이번 프레임에 생성할 개수를 정해 생성합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        virtual void Spawn(float DeltaTime);

        /**
         * @brief 에미터 원점에서 Count개를 생성합니다.
         * @param StartTime 첫 파티클의 생성 시점부터 프레임 끝까지 남은 시간(초)입니다.
         * @param Increment 파티클 사이 생성 간격(초)입니다.
         * @param Count 처리에 사용할 개수입니다.
         */
        virtual void SpawnParticles(Int32 Count, float StartTime, float Increment);

        /**
         * @brief 기준 위치와 추가 속도(시뮬레이션 공간)로 Count개를 생성합니다.
         * @param Count 처리에 사용할 개수입니다.
         * @param StartTime 처리에 사용할 시작 시간입니다.
         * @param Increment 처리에 사용할 증가입니다.
         * @param InitialLocation 처리에 사용할 초기 위치입니다.
         * @param ExtraVelocity 처리에 사용할 추가 속도입니다.
         */
        virtual void SpawnParticles(Int32 Count, float StartTime, float Increment, const FVector& InitialLocation, const FVector& ExtraVelocity);

        /**
         * @brief 파티클 이미터 인스턴스의 Pre 생성 동작을 처리합니다.
         * @param Particle 처리한 파티클을 기록할 인수입니다.
         * @param InitialLocation 처리에 사용할 초기 위치입니다.
         */
        virtual void PreSpawn(Engine::FBaseParticle& Particle, const FVector& InitialLocation);

        /**
         * @brief 파티클 이미터 인스턴스의 이후 생성 동작을 처리합니다.
         * @param Particle 처리한 파티클을 기록할 인수입니다.
         * @param SpawnTime 처리에 사용할 생성 시간입니다.
         */
        virtual void PostSpawn(Engine::FBaseParticle& Particle, float SpawnTime);

        /**
         * @brief 파티클을 이동·회전시키고 월드 공간 경계를 다시 계산합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        virtual void UpdateBoundingBox(float DeltaTime);

        /**
         * @brief 스케일 적용 전 파티클 중심에서 가장 먼 점까지의 거리(m)입니다.
         * @param Particle 처리에 사용할 파티클입니다.
         * @return 파티클 반경입니다.
         */
        virtual float GetParticleRadius(const Engine::FBaseParticle& Particle) const;

        /** @brief 파티클 이미터 인스턴스의 해제 파티클 메모리 동작을 처리합니다. */
        void FreeParticleMemory();

        /**
         * @brief 이벤트 공통 부분(에미터, 시간, 월드 위치·속도·방향)을 파티클로 채웁니다.
         * @param Event 처리한 이벤트를 기록할 인수입니다.
         * @param Type 처리에 사용할 타입입니다.
         * @param Particle 처리에 사용할 파티클입니다.
         */
        void FillEventData(Engine::FParticleEventData& Event, Engine::EParticleEventType Type, const Engine::FBaseParticle& Particle) const;

        /**
         * @brief Generator 설정마다 빈도와 첫·마지막 조건을 보고 이름을 붙여 컴포넌트에 보고합니다.
         * @param Event 처리한 이벤트를 기록할 인수입니다.
         * @param Report 처리에 사용할 보고서입니다.
         * @param FirstHit 첫 번째 히트 여부를 지정합니다.
         * @param LastHit 마지막 히트 여부를 지정합니다.
         */
        template <typename TEvent>
        void SendEvent(TEvent& Event, void (Engine::UParticleSystemComponent::*Report)(const TEvent&), bool FirstHit = true, bool LastHit = true);

    private:
        /**
         * @brief 16바이트 정렬 메모리 칸입니다.
         */
        struct alignas(16) FParticleBlock {
            /** @brief 파티클 블록에 사용하는 바이트입니다. */
            Uint8 mBytes[16];
        };

    public:
        /** @brief 템플릿에 접근하는 포인터입니다. */
        const Engine::UParticleEmitter* mTemplate{};

        /** @brief 컴포넌트에 접근하는 포인터입니다. */
        Engine::UParticleSystemComponent* mComponent{};

        /** @brief 현재 LOD 레벨에 접근하는 포인터입니다. */
        const Engine::UParticleLODLevel* mCurrentLODLevel{};

        /** @brief 현재 LOD 인덱스입니다. */
        Int32 mCurrentLODIndex{};

        /**
         * @brief 파티클 칸 메모리의 시작 주소이며 mParticleBlocks를 가리킵니다.
         */
        Uint8* mParticleData{};

        /**
         * @brief 살아 있는 칸 번호 목록이며 앞 mActiveParticles개가 유효합니다.
         */
        std::uint16_t* mParticleIndices{};

        /**
         * @brief 에미터가 계산한 크기에 인스턴스 Payload를 더한 크기입니다.
         */
        Int32 mParticleSize{};

        /**
         * @brief 16바이트로 올림한 실제 칸 간격입니다.
         */
        Int32 mParticleStride{};

        /** @brief 활성 파티클 목록입니다. */
        Int32 mActiveParticles{};

        /** @brief 최대 활성 파티클 목록입니다. */
        Int32 mMaxActiveParticles{};

        /**
         * @brief 생성 순번이며 mFlags 하위 비트에 기록됩니다.
         */
        Uint32 mParticleCounter{};

        /**
         * @brief 인스턴스 전용 Payload 시작 위치입니다. 0이면 없습니다.
         */
        Int32 mInstancePayloadOffset{};

        /**
         * @brief SubUV 모듈 Payload 위치입니다. 0이면 SubUV 모듈이 없습니다.
         */
        Int32 mSubUVDataOffset{};

        /**
         * @brief 초당 생성에서 남은 소수 부분입니다.
         */
        float mSpawnFraction{};

        /**
         * @brief 이번 루프 안의 시간(초)이며 지연 중에는 음수입니다.
         */
        float mEmitterTime{};

        /** @brief 초 Since Creation입니다. */
        float mSecondsSinceCreation{};

        /**
         * @brief 끝낸 루프 수입니다.
         */
        Uint32 mLoopCount{};

        /**
         * @brief false면 생성만 멈추고 살아 있는 파티클은 계속 갱신합니다.
         */
        bool mSpawningEnabled{true};

        /**
         * @brief Burst마다 이번 루프에 터졌는지입니다.
         */
        Core::TArray<Uint8> mBurstFired{};

        /** @brief 난수 스트림입니다. */
        FRandomStream mRandomStream{};

        /**
         * @brief 파티클 크기와 컴포넌트 스케일까지 포함한 월드 공간 경계입니다.
         */
        FBox mBoundingBox{};

    private:
        /** @brief 파티클 이미터 인스턴스에서 사용하는 파티클 블록 목록입니다. */
        Core::TArray<FParticleBlock> mParticleBlocks{};

        /** @brief 파티클 이미터 인스턴스에서 사용하는 인덱스 Storage 목록입니다. */
        Core::TArray<std::uint16_t> mIndexStorage{};

        /**
         * @brief Generator 설정마다 지금까지 일어난 사건 수이며 빈도 판단에 씁니다.
         */
        Core::TArray<Int32> mEventCounters{};
    };

}
