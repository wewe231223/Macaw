/**
 * @file UVehicleMovementComponent.h
 * @brief Pawn의 조작 입력과 PhysX 차체를 연결하는 차량 이동 기반 클래스입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FTransform.h"
#include "Core/Literals/QuantityTypes.h"
#include "CoreUObject/TDelegate.h"
#include "Engine/Component/UPawnMovementComponent.h"
#include "UVehicleMovementComponent.generated.h"

namespace physx {
    class PxVehicleWheelsSimData;
}

namespace PhysicsRuntime {
    struct FBodyInstance;
    class FVehicleManager;
}

namespace Engine {

    class USkeletalMeshComponent;
    class UStaticMeshComponent;

    /** @brief 차체 로컬 좌표와 미터·킬로그램 단위로 지정하는 바퀴 및 서스펜션 설정입니다. */
    USTRUCT()
    struct FVehicleWheelSettings {
        GENERATED_BODY()

        /** @brief 차량 바퀴 설정에 적용되는 중심 오프셋 벡터입니다. */
        UPROPERTY(Edit, Serialize)
        FVector mCenterOffset{};

        /** @brief 차량 바퀴 설정에 사용하는 반경입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FLength mRadius{Core::FLength::FromBase(0.32f)};

        /** @brief 차량 바퀴 설정에 사용하는 너비입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FLength mWidth{Core::FLength::FromBase(0.22f)};

        /** @brief 차량 바퀴 설정에 사용하는 질량입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FMass mMass{Core::FMass::FromBase(20.0f)};

        /** @brief 최대 압축입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FLength mMaxCompression{Core::FLength::FromBase(0.25f)};

        /** @brief 최대 Droop입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FLength mMaxDroop{Core::FLength::FromBase(0.2f)};

        /** @brief 스프링 강도입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FSpringStiffness mSpringStrength{Core::FSpringStiffness::FromBase(35000.0f)};

        /** @brief Damper 빈도입니다. */
        UPROPERTY(Edit, Serialize)
        Core::FLinearDampingCoefficient mDamperRate{Core::FLinearDampingCoefficient::FromBase(4500.0f)};

        /**
         * @brief 차량 바퀴 설정의 값을 피연산자와 비교합니다.
         * @return 두 값의 비교 결과입니다.
         */
        bool operator==(const FVehicleWheelSettings&) const = default;
    };

    /** @brief 최근 서스펜션 업데이트에서 얻은 차체 로컬 자세와 접지 상태입니다. */
    struct FVehicleWheelState {
        /** @brief 로컬 포즈입니다. */
        FTransform mLocalPose{};
        /** @brief 서스펜션 Jounce입니다. */
        Core::FLength mSuspensionJounce{};
        /** @brief 입력 공중 여부를 나타냅니다. */
        bool mInAir{true};
    };

    /** @brief 등록된 강체의 수명에 맞춰 차량을 연결하고 고정 스텝에 조작 입력을 넘깁니다. */
    UCLASS(Abstract)
    class UVehicleMovementComponent : public Engine::UPawnMovementComponent {
        GENERATED_BODY()

    public:
        /** @brief 차량 이동 컴포넌트를 기본 초기 상태로 구성합니다. */
        UVehicleMovementComponent();

        /**
         * @brief 바퀴 설정을 반환합니다.
         * @return 바퀴 설정에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<Engine::FVehicleWheelSettings>& GetWheelSettings() const;

        /** @brief 바퀴 설정을 저장하고 이미 연결된 차량을 갱신합니다. 빈 목록이면 차량 등록을 해제합니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetWheelSettings(const Core::TArray<Engine::FVehicleWheelSettings>& Wheels);

        /** @brief 등록된 차량의 바퀴 결과를 값으로 복사합니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @param OutState 상태를 돌려받을 출력 인수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool GetWheelState(Uint32 WheelIndex, Engine::FVehicleWheelState& OutState) const;

        /** @brief 같은 Pawn의 충돌이 꺼진 메시를 바퀴에 연결합니다. nullptr로 연결을 해제합니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @param Mesh 처리에 사용할 메시입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetWheelMesh(Uint32 WheelIndex, Engine::UStaticMeshComponent* Mesh);
        /**
         * @brief 바퀴 메시를 반환합니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @return 바퀴 메시의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::UStaticMeshComponent* GetWheelMesh(Uint32 WheelIndex) const;

        /**
         * @brief 바퀴 본을 움직일 같은 Pawn의 스켈레탈 메시입니다. nullptr로 연결을 해제합니다.
         * @details 차체(이동 대상) 자신과 충돌이 켜진 메시는 지정할 수 없습니다. 본 이름 목록은 유지합니다.
         * @param Mesh 처리에 사용할 메시입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetWheelSkeletalMesh(Engine::USkeletalMeshComponent* Mesh);
        /**
         * @brief 바퀴 스켈레탈 메시를 반환합니다.
         * @return 바퀴 스켈레탈 메시의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::USkeletalMeshComponent* GetWheelSkeletalMesh() const;

        /**
         * @brief 바퀴에 스켈레탈 메시의 본을 연결합니다. 빈 이름으로 연결을 해제합니다.
         * @details 바인드 포즈를 정지 상태로 보고, 바퀴 중심(mCenterOffset) 기준의 조향·굴림·서스펜션 변화만 본에 더합니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @param BoneName 처리에 사용할 본 이름입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetWheelBone(Uint32 WheelIndex, const Core::FString& BoneName);
        /**
         * @brief 바퀴 본을 반환합니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @return 바퀴 본에 대한 읽기 전용 참조입니다.
         */
        const Core::FString& GetWheelBone(Uint32 WheelIndex) const;

        /** @brief 엔진이 있는 차량의 입력입니다. 가속과 조향은 [-1, 1], 제동은 [0, 1]이며 음수 가속은 후진을 요청합니다. NoDrive 차량은 false를 반환합니다.
         * @param Throttle 처리에 사용할 가속 페달입니다.
         * @param Brake 처리에 사용할 브레이크입니다.
         * @param Steering 처리에 사용할 조향입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetDriveInput(float Throttle, float Brake, float Steering);

        /** @brief 차체 위치를 보존하면서 속도와 구동계 상태를 초기화합니다. NoDrive 차량은 false를 반환합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool ResetDrive();

        /** @brief 후진은 -1, 중립은 0, 전진은 1부터 시작합니다. NoDrive 차량은 0입니다.
         * @return 현재 Gear입니다.
         */
        Int32 GetCurrentGear() const;

        /** @brief 차체 전방 기준의 부호 있는 속도(m/s)입니다.
         * @return 앞 속력입니다.
         */
        Core::FSpeed GetForwardSpeed() const;

        void Tick(float DeltaTime) override;
        void EndPlay() override;
        bool SetTickGroup(Engine::ETickingGroup Group) override;
        void RegisterComponentTickFunctions(bool Register) override;

    protected:
        /**
         * @brief 자동으로 선택하거나 직렬화로 복원한 이동 대상을 검사합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         * @return 사용 갱신됨 컴포넌트 조건을 만족하면 true입니다.
         */
        bool CanUseUpdatedComponent(const Engine::USceneComponent& Component) const override;
        /**
         * @brief 대상 설정이 바뀌거나 등록이 해제될 때 호출합니다. 새 대상은 아직 월드 등록 전일 수 있습니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         */
        void OnUpdatedComponentChanged(Engine::USceneComponent* Component) override;

        /** @brief 준비된 바퀴 설정으로 파생 클래스의 구동 방식을 장면에 등록합니다.
         * @param Manager 처리에 사용할 관리자입니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        virtual bool CreateVehicle(PhysicsRuntime::FVehicleManager& Manager, const PhysicsRuntime::FBodyInstance& Body,
                                   const physx::PxVehicleWheelsSimData& Wheels) = 0;

        /** @brief PrePhysics에서 Pawn의 이번 입력을 차량에 전달합니다.
         * @param Manager 처리에 사용할 관리자입니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Input 현재 처리할 입력입니다.
         */
        virtual void ApplyVehicleInput(PhysicsRuntime::FVehicleManager& Manager, const PhysicsRuntime::FBodyInstance& Body,
                                       const FVector& Input);

        /** @brief PostPhysics에서 차체 자세와 속도를 반영한 뒤 호출합니다. */
        virtual void UpdateVehicleVisuals();

        /**
         * @brief 차량 관리자를 반환합니다.
         * @return 차량 관리자의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        PhysicsRuntime::FVehicleManager* GetVehicleManager() const;
        /**
         * @brief 등록된 바디를 반환합니다.
         * @return 등록된 바디의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        const PhysicsRuntime::FBodyInstance* GetRegisteredBody() const;

    private:
        /** @brief 물리 갱신 뒤 실행할 컴포넌트 틱을 연결합니다. */
        class FPostPhysicsTick final : public Engine::FTickFunction {
        public:
            /**
             * @brief 전달받은 대상 정보로 이후 물리 프레임 갱신을 초기화합니다.
             * @param Target 처리에 사용할 대상입니다.
             */
            explicit FPostPhysicsTick(UVehicleMovementComponent& Target);

        private:
            /**
             * @brief 이 Tick의 등록과 실행 조건을 확인할 대상 객체를 반환합니다.
             * @return 대상의 주소입니다.
             */
            const CoreUObject::UObject* GetTarget() const override;
            void ExecuteTick(float DeltaTime) override;

            /** @brief 이후 물리 프레임 갱신에 사용하는 대상입니다. */
            UVehicleMovementComponent& mTarget;
        };

        /**
         * @brief 바디 상태 변경 사항 이벤트가 전달되었을 때 처리합니다.
         * @param Chassis 처리에 사용할 Chassis입니다.
         * @param Created Created 여부를 지정합니다.
         */
        void OnBodyStateChanged(Engine::UPrimitiveComponent* Chassis, bool Created);
        /** @brief 등록 차량 작업을 시도합니다. */
        void TryRegisterVehicle();
        /** @brief 차량을 등록 해제합니다. */
        void UnregisterVehicle();
        /** @brief 차량 이동 컴포넌트의 동기화 속도 동작을 처리합니다. */
        void SynchronizeVelocity();
        /**
         * @brief 바퀴 본 목록을 갱신합니다.
         * @param ChassisPose 처리에 사용할 차체 포즈입니다.
         */
        void UpdateWheelBones(const FTransform& ChassisPose);

        /** @brief 차량 이동 컴포넌트에서 사용하는 바퀴 설정 목록입니다. */
        UPROPERTY(Edit, Serialize, Getter = GetWheelSettings, Setter = SetWheelSettings)
        Core::TArray<Engine::FVehicleWheelSettings> mWheelSettings{};

        /** @brief 차량 이동 컴포넌트에서 사용하는 바퀴 메시 목록입니다. */
        UPROPERTY(Serialize, Name = "WheelMeshes")
        Core::TArray<CoreUObject::TObjectRef<Engine::UStaticMeshComponent>> mWheelMeshes{};

        /** @brief 바퀴 스켈레탈 메시 객체를 가리키는 비소유 참조입니다. */
        UPROPERTY(Serialize, Name = "WheelSkeletalMesh")
        CoreUObject::TObjectRef<Engine::USkeletalMeshComponent> mWheelSkeletalMesh{};

        /** @brief 차량 이동 컴포넌트에서 사용하는 바퀴 본 목록입니다. */
        UPROPERTY(Serialize, Name = "WheelBones")
        Core::TArray<Core::FString> mWheelBones{};

        /** @brief 차체 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Engine::UPrimitiveComponent> mChassis{};
        /** @brief 바디 상태 핸들입니다. */
        CoreUObject::FDelegateHandle mBodyStateHandle{};
        /** @brief 차량 등록된 여부를 나타냅니다. */
        bool mVehicleRegistered{};
        /** @brief 이후 물리 프레임 갱신입니다. */
        FPostPhysicsTick mPostPhysicsTick{*this};
    };

}
