/**
 * @file UParticleSystemComponent.h
 * @brief 파티클 시스템 에셋을 월드에서 실행하는 컴포넌트입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Literals/QuantityTypes.h"
#include "CoreUObject/TDelegate.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/Component/UPrimitiveComponent.h"
#include "Engine/Particles/FParticleEventTypes.h"

#include <memory>

#include "UParticleSystemComponent.generated.h"

namespace Asset {
    class UMaterial;
    class UStaticMesh;
}

namespace Engine {

    class FParticleEmitterInstance;
    class UParticleSystem;
    struct FParticleRenderData;

    /**
     * @brief 템플릿 에셋의 에미터마다 인스턴스를 만들어 매 Tick 시뮬레이션합니다.
     * @details 템플릿은 에셋 캐시가 소유하며 읽기만 합니다. 에디터 월드에서도 Tick해 배치한 자리에서 미리 보입니다.
     */
    UCLASS()
    class UParticleSystemComponent final : public Engine::UPrimitiveComponent {
        GENERATED_BODY()

    public:
        /** @brief 파티클 생성 델리게이트를 구독하거나 호출할 때 사용하는 타입입니다. */
        using FParticleSpawnDelegate = CoreUObject::TDelegate<Engine::UParticleSystemComponent*, const Engine::FParticleEventSpawnData&>;

        /** @brief 파티클 소멸 델리게이트를 구독하거나 호출할 때 사용하는 타입입니다. */
        using FParticleDeathDelegate = CoreUObject::TDelegate<Engine::UParticleSystemComponent*, const Engine::FParticleEventDeathData&>;

        /** @brief 파티클 Collide 델리게이트를 구독하거나 호출할 때 사용하는 타입입니다. */
        using FParticleCollideDelegate = CoreUObject::TDelegate<Engine::UParticleSystemComponent*, const Engine::FParticleEventCollisionData&>;

        /** @brief 파티클 버스트 델리게이트를 구독하거나 호출할 때 사용하는 타입입니다. */
        using FParticleBurstDelegate = CoreUObject::TDelegate<Engine::UParticleSystemComponent*, const Engine::FParticleEventBurstData&>;

    public:
        /** @brief 파티클 시스템 컴포넌트를 기본 초기 상태로 구성합니다. */
        UParticleSystemComponent();

        /** @brief 파티클 시스템 컴포넌트의 수명을 종료합니다. */
        ~UParticleSystemComponent() override;

    public:
        /**
         * @brief 템플릿 경로를 반환합니다.
         * @return 템플릿 경로에 대한 읽기 전용 참조입니다.
         */
        const Core::FString& GetTemplatePath() const;

        /**
         * @brief 템플릿 에셋 경로를 바꿉니다. 등록된 상태면 바로 다시 로드하고 자동 활성화 설정에 따라 시작합니다.
         * @param Path 작업 대상 경로입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetTemplatePath(const Core::FString& Path);

        /**
         * @brief 미리 보기 템플릿을 설정합니다.
         * @param Template 처리에 사용할 템플릿입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetPreviewTemplate(Engine::UParticleSystem* Template);

        /**
         * @brief 로드한 템플릿이며 경로가 비었거나 로드에 실패하면 nullptr입니다.
         * @return 템플릿의 주소입니다.
         */
        Engine::UParticleSystem* GetTemplate() const;

        /**
         * @brief 자동 활성화되어 있는지 확인합니다.
         * @return 자동 활성화되어 있으면 true입니다.
         */
        bool IsAutoActivate() const;

        /**
         * @brief 자동 활성화를 설정합니다.
         * @param AutoActivate 자동 활성화 여부를 지정합니다.
         */
        void SetAutoActivate(bool AutoActivate);

        /**
         * @brief 인스턴스를 새로 만들고 LOD를 다시 적용합니다. 생성은 활성화 상태와 상관없이 켜진 상태로 시작합니다.
         */
        void InitializeSystem();

        /**
         * @brief 생성을 시작합니다. 인스턴스가 없거나 Reset이면 처음부터 다시 만듭니다.
         * @param Reset 초기화 여부를 지정합니다.
         */
        void ActivateSystem(bool Reset = false);

        /**
         * @brief 생성만 멈춥니다. 살아 있는 파티클은 수명이 끝날 때까지 갱신됩니다.
         */
        void DeactivateSystem();

        /**
         * @brief 모든 인스턴스를 지웁니다.
         */
        void ResetParticles();

        /**
         * @brief 모든 에미터가 생성을 끝내고 살아 있는 파티클도 없으면 true입니다.
         * @return Completed가 있으면 true입니다.
         */
        bool HasCompleted() const;

        /**
         * @brief 이미터 인스턴스 목록을 반환합니다.
         * @return 이미터 인스턴스 목록에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<std::unique_ptr<Engine::FParticleEmitterInstance>>& GetEmitterInstances() const;

        /**
         * @brief 인스턴스의 에미터 번호입니다.
         * @return 없으면 -1입니다.
         * @param Instance 처리에 사용할 인스턴스입니다.
         */
        Int32 GetEmitterIndex(const Engine::FParticleEmitterInstance* Instance) const;

        /**
         * @brief 현재 LOD 레벨입니다.
         * @return LOD 레벨입니다.
         */
        Int32 GetLODLevel() const;

        /**
         * @brief LOD 레벨을 직접 정합니다. DirectSet 방식에서 게임 코드가 씁니다.
         * @param LODLevel 처리에 사용할 LOD 레벨입니다.
         */
        void SetLODLevel(Int32 LODLevel);

        /**
         * @brief 에디터 미리보기에서 강제할 LOD이며 -1이면 끕니다. 게임 월드에서는 무시합니다.
         * @return 미리 보기 LOD 재정의입니다.
         */
        Int32 GetPreviewLODOverride() const;

        /**
         * @brief 미리 보기 LOD 재정의를 설정합니다.
         * @param LODLevel 처리에 사용할 LOD 레벨입니다.
         */
        void SetPreviewLODOverride(Int32 LODLevel);

        /**
         * @brief 살아 있는 파티클 수의 합입니다.
         * @return 활성 파티클 개수입니다.
         */
        Int32 GetActiveParticleCount() const;

        void Tick(float DeltaTime) override;

        void UnregisterComponent() override;

        Engine::EPrimitiveType GetPrimitiveType() const override;

        const Asset::FMeshData& GetMeshData() const override;

        FBox GetWorldBounds() const override;

        bool ShouldCreateRenderState() const override;

        /**
         * @brief 그림자와 데칼을 받지 않고 마지막으로 만든 그리기 데이터를 담은 프록시입니다.
         * @return 호출자가 소유권을 받는 장면 프록시 객체입니다.
         */
        std::unique_ptr<Engine::FPrimitiveSceneProxy> CreateSceneProxy() const override;

        /**
         * @brief 에미터가 쓰는 머티리얼 경로를 로드합니다. 한 번 찾은 결과(실패 포함)는 이 컴포넌트가 기억합니다.
         * @return 경로가 비었거나 로드에 실패하면 nullptr입니다.
         * @param Path 작업 대상 경로입니다.
         */
        Asset::UMaterial* ResolveMaterial(const Core::FString& Path);

        /**
         * @brief 메시 에미터가 쓰는 메시 경로를 로드합니다. 한 번 찾은 결과(실패 포함)는 이 컴포넌트가 기억합니다.
         * @return 경로가 비었거나 로드에 실패하면 nullptr입니다.
         * @param Path 작업 대상 경로입니다.
         */
        Asset::UStaticMesh* ResolveMesh(const Core::FString& Path);

        /**
         * @brief 에미터 인스턴스가 이벤트를 보고합니다. 모든 에미터 Tick이 끝난 뒤 한꺼번에 배달합니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        void ReportEventSpawn(const Engine::FParticleEventSpawnData& Event);

        /**
         * @brief 파티클 시스템 컴포넌트에서 계산하거나 보관한 보고서 이벤트 Death를 반환합니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        void ReportEventDeath(const Engine::FParticleEventDeathData& Event);

        /**
         * @brief 파티클 시스템 컴포넌트의 보고서 이벤트 충돌 동작을 처리합니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        void ReportEventCollision(const Engine::FParticleEventCollisionData& Event);

        /**
         * @brief 파티클 시스템 컴포넌트의 보고서 이벤트 버스트 동작을 처리합니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        void ReportEventBurst(const Engine::FParticleEventBurstData& Event);

        /**
         * @brief Generator가 낸 이벤트를 게임 코드가 받는 델리게이트입니다. Tick 맨 끝에 부릅니다.
         * @return 발생 시 파티클 생성에 대한 참조입니다.
         */
        FParticleSpawnDelegate& GetOnParticleSpawn();

        /**
         * @brief 발생 시 파티클 Death를 반환합니다.
         * @return 발생 시 파티클 Death에 대한 참조입니다.
         */
        FParticleDeathDelegate& GetOnParticleDeath();

        /**
         * @brief 발생 시 파티클 Collide를 반환합니다.
         * @return 발생 시 파티클 생성에 대한 참조입니다.
         */
        FParticleCollideDelegate& GetOnParticleCollide();

        /**
         * @brief 발생 시 파티클 버스트를 반환합니다.
         * @return 발생 시 파티클 Death에 대한 참조입니다.
         */
        FParticleBurstDelegate& GetOnParticleBurst();

    private:
        void OnRegister() override;

        /**
         * @brief 경로의 템플릿을 로드합니다. 경로가 비었거나 실패하면 비웁니다.
         */
        void ResolveTemplate();

        /**
         * @brief 템플릿을 바꾼 뒤 인스턴스를 다시 만들고 필요하면 시작합니다.
         */
        void RestartForTemplate();

        /**
         * @brief 에셋의 LOD 방식에 따라 주기적으로 LOD를 다시 고릅니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         */
        void UpdateLODLevel(Core::FTime DeltaTime);

        /**
         * @brief 범위를 맞춰 저장하고 모든 인스턴스에 전달합니다.
         * @param LODLevel 처리에 사용할 LOD 레벨입니다.
         */
        void ApplyLODLevel(Int32 LODLevel);

        /**
         * @brief 가장 가까운 뷰 거리로 고른 LOD이며 뷰를 알 수 없으면 -1입니다.
         * @return 목표 LOD입니다.
         */
        Int32 ComputeDesiredLOD() const;

        /**
         * @brief 미리 보기 LOD 활성 상태인지 확인합니다.
         * @return 미리 보기 LOD 활성 조건을 만족하면 true입니다.
         */
        bool IsPreviewLODActive() const;

        /**
         * @brief 인스턴스 상태로 그리기 데이터를 새로 만들고 렌더 상태 갱신을 예약합니다.
         */
        void UpdateRenderData();

        /**
         * @brief 모인 이벤트를 각 에미터의 Receiver에 배달하고 버퍼를 비웁니다.
         * @details 배달 중 새로 생긴 이벤트는 다음 Tick에 배달합니다. 서로 부르는 설정이어도 한 프레임에 한 단계만 진행합니다.
         */
        void DispatchEvents();

        /**
         * @brief 이번 Tick에 배달한 이벤트를 게임 코드 델리게이트로 보냅니다. 콜백이 이 컴포넌트를 바꾸거나 파괴할 수 있어 맨 마지막에 부릅니다.
         */
        void BroadcastGameEvents();

        /** @brief 이벤트 목록을 비웁니다. */
        void ClearEvents();

    private:
        /** @brief 파티클 시스템 컴포넌트에 사용하는 템플릿 경로 문자열입니다. */
        UPROPERTY(Edit, Serialize, Category = "Particles", Name = "Template", Meta = (AssetType = "ParticleSystem", EmptyLabel = "None"), Getter = GetTemplatePath, Setter = SetTemplatePath)
        Core::FString mTemplatePath{};

        /** @brief 자동 활성화되어 있는지 나타냅니다. */
        UPROPERTY(Edit, Serialize, Category = "Activation", Getter = IsAutoActivate, Setter = SetAutoActivate)
        bool mAutoActivate{true};

        /** @brief 템플릿 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Engine::UParticleSystem> mTemplate{};

        /**
         * @brief 인스턴스를 만든 템플릿입니다. 템플릿이 바뀌면 이 값과 달라집니다.
         */
        CoreUObject::TObjectRef<Engine::UParticleSystem> mInitializedTemplate{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 이미터 인스턴스 목록입니다. */
        Core::TArray<std::unique_ptr<Engine::FParticleEmitterInstance>> mEmitterInstances{};

        /** @brief Was Completed 여부를 나타냅니다. */
        bool mWasCompleted{};

        /** @brief LOD 레벨입니다. */
        Int32 mLODLevel{};

        /** @brief LOD 검사 Timer입니다. */
        Core::FTime mLODCheckTimer{};

        /** @brief 미리 보기 LOD 재정의입니다. */
        Int32 mPreviewLODOverride{-1};

        /**
         * @brief 활성화할 때 뷰가 없어 LOD를 정하지 못했으면 true입니다.
         */
        bool mPendingActivateLOD{};

        /**
         * @brief 마지막으로 만든 그리기 데이터이며 프록시가 공유합니다.
         */
        std::shared_ptr<const Engine::FParticleRenderData> mRenderData{};

        /**
         * @brief 경로별로 찾은 에미터 머티리얼이며 실패한 경로는 nullptr로 남깁니다.
         */
        Core::TMap<Core::FString, CoreUObject::TObjectRef<Asset::UMaterial>> mMaterials{};

        /**
         * @brief 경로별로 찾은 메시이며 실패한 경로는 nullptr로 남깁니다.
         */
        Core::TMap<Core::FString, CoreUObject::TObjectRef<Asset::UStaticMesh>> mMeshes{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 생성 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventSpawnData> mSpawnEvents{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 소멸 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventDeathData> mDeathEvents{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 충돌 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventCollisionData> mCollisionEvents{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 버스트 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventBurstData> mBurstEvents{};

        /**
         * @brief 이번 Tick에 Receiver로 배달했고 델리게이트로 보낼 이벤트입니다.
         */
        Core::TArray<Engine::FParticleEventSpawnData> mDispatchingSpawnEvents{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 Dispatching 소멸 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventDeathData> mDispatchingDeathEvents{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 Dispatching 충돌 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventCollisionData> mDispatchingCollisionEvents{};

        /** @brief 파티클 시스템 컴포넌트에서 사용하는 Dispatching 버스트 이벤트 목록입니다. */
        Core::TArray<Engine::FParticleEventBurstData> mDispatchingBurstEvents{};

        /** @brief 발생 시 파티클 생성입니다. */
        FParticleSpawnDelegate mOnParticleSpawn{};

        /** @brief 발생 시 파티클 Death입니다. */
        FParticleDeathDelegate mOnParticleDeath{};

        /** @brief 발생 시 파티클 Collide입니다. */
        FParticleCollideDelegate mOnParticleCollide{};

        /** @brief 발생 시 파티클 버스트입니다. */
        FParticleBurstDelegate mOnParticleBurst{};
    };

}
