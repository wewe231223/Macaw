/**
 * @file UMovementComponent.h
 * @brief 공간 컴포넌트의 이동 대상과 월드 속도를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Literals/QuantityTypes.h"
#include "Core/Math/FVector.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/Component/UActorComponent.h"
#include "UMovementComponent.generated.h"

namespace Engine {

    class USceneComponent;
    class UPrimitiveComponent;
    struct FHitResult;

    /** @brief 이동 대상 지정과 월드 공간 이동을 제공하는 컴포넌트입니다. */
    UCLASS()
    class UMovementComponent : public Engine::UActorComponent {
        GENERATED_BODY()

    public:
        /** @brief 이동 컴포넌트를 기본 초기 상태로 구성합니다. */
        UMovementComponent();

        /** @brief 명시적 대상을 지정합니다. nullptr을 전달하면 루트 자동 선택도 해제합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         */
        virtual void SetUpdatedComponent(Engine::USceneComponent* Component);

        /** @brief 등록된 월드에서 사용할 수 있는 이동 대상을 반환합니다.
         * @return 갱신됨 컴포넌트의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::USceneComponent* GetUpdatedComponent() const;

        /** @brief 이동 대상이 프리미티브이면 해당 컴포넌트를 반환합니다.
         * @return 갱신됨 프리미티브의 주소입니다.
         */
        Engine::UPrimitiveComponent* GetUpdatedPrimitive() const;

        /**
         * @brief 속도를 반환합니다.
         * @return 속도에 대한 읽기 전용 참조입니다.
         */
        const FVector& GetVelocity() const;
        /**
         * @brief 속도를 설정합니다.
         * @param Velocity 처리에 사용할 속도입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        virtual bool SetVelocity(const FVector& Velocity);

        /** @brief 유효한 시간 간격과 이동 대상이 있는지 확인합니다.
         * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
         * @return Skip 갱신 조건을 만족하면 true입니다.
         */
        bool ShouldSkipUpdate(Core::FTime DeltaTime) const;

        /**
         * @brief 월드 위치 변화량과 새 회전을 적용합니다.
         * @details 스윕은 시작 자세에서 차단 가능한 대상 형상의 평행 이동을 검사합니다.
         * @return 변환을 적용하면 true입니다. 차단 여부는 OutHit에 기록합니다.
         * @param Delta 처리에 사용할 변화량입니다.
         * @param NewRotation 처리에 사용할 새 회전입니다.
         * @param Sweep 스윕 여부를 지정합니다.
         * @param OutHit 히트를 돌려받을 출력 인수입니다.
         */
        bool MoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool Sweep = false, Engine::FHitResult* OutHit = nullptr);

        /**
         * @brief 초기 관통에서 빠져나갈 공간이 있으면 보정 위치에서 이동을 다시 시도합니다.
         * @details 보정에 성공하면 재시도 결과를, 실패하면 최초 관통 결과를 OutHit에 기록합니다.
         * @param Delta 처리에 사용할 변화량입니다.
         * @param NewRotation 처리에 사용할 새 회전입니다.
         * @param Sweep 스윕 여부를 지정합니다.
         * @param OutHit 히트를 돌려받을 출력 인수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SafeMoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool Sweep, Engine::FHitResult& OutHit);

        /** @brief 차단 충돌 뒤 남은 변위를 충돌면에 투영하고 스윕으로 이동합니다.
         * @param Delta 처리에 사용할 변화량입니다.
         * @param Hit 처리에 사용할 히트입니다.
         * @param OutHit 히트를 돌려받을 출력 인수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SlideAlongSurface(const FVector& Delta, const Engine::FHitResult& Hit, Engine::FHitResult* OutHit = nullptr);

        /** @brief 현재 월드 속도를 0으로 만듭니다. */
        virtual void StopMovementImmediately();

        void RegisterComponentTickFunctions(bool Register) override;

    protected:
        /** @brief 자동으로 선택하거나 직렬화로 복원한 이동 대상을 검사합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         * @return 기본 구현에서는 true입니다.
         */
        virtual bool CanUseUpdatedComponent(const Engine::USceneComponent& Component) const;

        /** @brief 대상 설정이 바뀌거나 등록이 해제될 때 호출합니다. 새 대상은 아직 월드 등록 전일 수 있습니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         */
        virtual void OnUpdatedComponentChanged(Engine::USceneComponent* Component);

    private:
        /** @brief 액터에서 이동 컴포넌트의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class AActor;

        /**
         * @brief 갱신됨 컴포넌트를 해석합니다.
         * @return 갱신됨 컴포넌트의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::USceneComponent* ResolveUpdatedComponent() const;
        /** @brief 프레임 갱신 활성화 상태를 갱신합니다. */
        void UpdateTickEnabledState();
        /**
         * @brief Explicit 갱신됨 컴포넌트를 설정합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         */
        void SetExplicitUpdatedComponent(const CoreUObject::TObjectRef<Engine::USceneComponent>& Component);
        /**
         * @brief 갱신됨 컴포넌트 내부를 이동합니다.
         * @param Delta 처리에 사용할 변화량입니다.
         * @param NewRotation 처리에 사용할 새 회전입니다.
         * @param Sweep 스윕 여부를 지정합니다.
         * @param ResolvePenetration 해석 Penetration 여부를 지정합니다.
         * @param OutHit 히트를 돌려받을 출력 인수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool MoveUpdatedComponentInternal(const FVector& Delta, const FQuat& NewRotation, bool Sweep, bool ResolvePenetration, Engine::FHitResult* OutHit);

    private:
        /** @brief 처음에는 소유 액터의 현재 루트를 이동 대상으로 사용합니다. */
        UPROPERTY(Serialize)
        bool mUseOwnerRoot{true};

        /** @brief 명시적 대상의 GUID와 로드 후 연결된 핸들을 보관합니다. */
        UPROPERTY(Serialize, Name = "UpdatedComponent", Setter = SetExplicitUpdatedComponent)
        CoreUObject::TObjectRef<Engine::USceneComponent> mExplicitUpdatedComponent{};

        /** @brief 이동 컴포넌트에 적용되는 속도 벡터입니다. */
        FVector mVelocity{};
    };

}
