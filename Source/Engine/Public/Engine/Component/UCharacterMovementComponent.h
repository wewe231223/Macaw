/**
 * @file
 * @brief 캐릭터의 지상 이동, 낙하, 점프 및 충돌 응답을 계산합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/Component/UPawnMovementComponent.h"
#include "Engine/EMovementMode.h"
#include "UCharacterMovementComponent.generated.h"

namespace Engine {

	// 지면 보행, 낙하, 점프, 비행을 처리하는 캐릭터 이동 컴포넌트
	/** @brief 캐릭터의 지상 이동, 낙하, 점프 및 충돌 응답을 계산합니다. */
	UCLASS()
	class UCharacterMovementComponent : public Engine::UPawnMovementComponent {
		GENERATED_BODY()

	public:
		/** @brief 캐릭터 이동 컴포넌트를 기본 초기 상태로 구성합니다. */
		UCharacterMovementComponent();
		/** @brief 캐릭터 이동 컴포넌트의 수명을 종료합니다. */
		~UCharacterMovementComponent() override;

	public:
		void BeginPlay() override;
		void Tick(float DeltaTime) override;
		void EndPlay() override;
		void StopMovementImmediately() override;

		/**
		 * @brief 이동 모드를 반환합니다.
		 * @return 이동 모드입니다.
		 */
		Engine::EMovementMode GetMovementMode() const;
		/**
		 * @brief 이동 모드를 설정합니다.
		 * @param Mode 처리에 사용할 모드입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetMovementMode(Engine::EMovementMode Mode);

		/**
		 * @brief Moving 발생 시 지면 상태인지 확인합니다.
		 * @return Moving 발생 시 지면 조건을 만족하면 true입니다.
		 */
		bool IsMovingOnGround() const;
		/**
		 * @brief 낙하인지 확인합니다.
		 * @return 낙하 조건을 만족하면 true입니다.
		 */
		bool IsFalling() const;
		/**
		 * @brief Flying인지 확인합니다.
		 * @return Flying 조건을 만족하면 true입니다.
		 */
		bool IsFlying() const;

		// 지면 상태에서 수직 점프 속도 적용
		/**
		 * @brief 캐릭터 이동 컴포넌트에서 계산하거나 보관한 Do 점프를 반환합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool DoJump();

		/**
		 * @brief 최대 보행 속력을 반환합니다.
		 * @return 최대 보행 속력입니다.
		 */
		float GetMaxWalkSpeed() const;
		/**
		 * @brief 최대 보행 속력을 설정합니다.
		 * @param Speed 처리에 사용할 속력입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetMaxWalkSpeed(float Speed);

		/**
		 * @brief 최대 가속도를 반환합니다.
		 * @return 최대 가속도입니다.
		 */
		float GetMaxAcceleration() const;
		/**
		 * @brief 최대 가속도를 설정합니다.
		 * @param Acceleration 처리에 사용할 가속도입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetMaxAcceleration(float Acceleration);

		/**
		 * @brief Braking Deceleration 보행을 반환합니다.
		 * @return Braking Deceleration 보행입니다.
		 */
		float GetBrakingDecelerationWalking() const;
		/**
		 * @brief Braking Deceleration 보행을 설정합니다.
		 * @param Deceleration 처리에 사용할 Deceleration입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetBrakingDecelerationWalking(float Deceleration);

		/**
		 * @brief 점프 Z 속도를 반환합니다.
		 * @return 점프 Z 속도입니다.
		 */
		float GetJumpZVelocity() const;
		/**
		 * @brief 점프 Z 속도를 설정합니다.
		 * @param VelocityZ 처리에 사용할 속도 Z입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetJumpZVelocity(float VelocityZ);

		/**
		 * @brief 중력 배율을 반환합니다.
		 * @return 중력 배율입니다.
		 */
		float GetGravityScale() const;
		/**
		 * @brief 중력 배율을 설정합니다.
		 * @param Scale 처리에 사용할 스케일입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetGravityScale(float Scale);

		/**
		 * @brief 공중 제어를 반환합니다.
		 * @return 공중 제어입니다.
		 */
		float GetAirControl() const;
		/**
		 * @brief 공중 제어를 설정합니다.
		 * @param Control 처리에 사용할 제어입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetAirControl(float Control);

		/**
		 * @brief 보행가능 바닥 Z를 반환합니다.
		 * @return 보행가능 바닥 Z입니다.
		 */
		float GetWalkableFloorZ() const;
		/**
		 * @brief 보행가능 바닥 Z를 설정합니다.
		 * @param FloorZ 처리에 사용할 바닥 Z입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWalkableFloorZ(float FloorZ);

		/**
		 * @brief Orient 회전 대상 이동이 필요한 시점인지 확인합니다.
		 * @return Orient 회전 대상 이동 조건을 만족하면 true입니다.
		 */
		bool ShouldOrientRotationToMovement() const;
		/**
		 * @brief Orient 회전 대상 이동을 설정합니다.
		 * @param Orient Orient 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetOrientRotationToMovement(bool Orient);

		/**
		 * @brief 회전 빈도 요를 반환합니다.
		 * @return 회전 빈도 요입니다.
		 */
		float GetRotationRateYaw() const;
		/**
		 * @brief 회전 빈도 요를 설정합니다.
		 * @param RateDegreesPerSecond 처리에 사용할 빈도 도 당 초입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetRotationRateYaw(float RateDegreesPerSecond);

	private:
		/**
		 * @brief 다음 회전을 계산합니다.
		 * @param CurrentRotation 처리에 사용할 현재 회전입니다.
		 * @param HorizontalVelocity 처리에 사용할 가로 속도입니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 * @return 다음 회전입니다.
		 */
		FQuat ComputeNextRotation(const FQuat& CurrentRotation, const FVector& HorizontalVelocity, float DeltaTime) const;
		/**
		 * @brief 보행을 시뮬레이션합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 * @param InputVector 처리에 사용할 입력 벡터입니다.
		 */
		void SimulateWalking(float DeltaTime, const FVector& InputVector);
		/**
		 * @brief 낙하를 시뮬레이션합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 * @param InputVector 처리에 사용할 입력 벡터입니다.
		 */
		void SimulateFalling(float DeltaTime, const FVector& InputVector);
		/**
		 * @brief Flying를 시뮬레이션합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 * @param InputVector 처리에 사용할 입력 벡터입니다.
		 */
		void SimulateFlying(float DeltaTime, const FVector& InputVector);

	private:
		/** @brief 이동 모드입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetMovementMode, Setter = SetMovementMode)
		Engine::EMovementMode mMovementMode{Engine::EMovementMode::Walking};

		/** @brief 최대 보행 속력입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetMaxWalkSpeed, Setter = SetMaxWalkSpeed)
		float mMaxWalkSpeed{6.0f};

		/** @brief 최대 가속도입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetMaxAcceleration, Setter = SetMaxAcceleration)
		float mMaxAcceleration{20.0f};

		/** @brief Braking Deceleration 보행입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetBrakingDecelerationWalking, Setter = SetBrakingDecelerationWalking)
		float mBrakingDecelerationWalking{20.0f};

		/** @brief 점프 Z 속도입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetJumpZVelocity, Setter = SetJumpZVelocity)
		float mJumpZVelocity{5.5f};

		/** @brief 중력 배율입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetGravityScale, Setter = SetGravityScale)
		float mGravityScale{1.0f};

		/** @brief 공중 제어입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetAirControl, Setter = SetAirControl)
		float mAirControl{0.35f};

		/** @brief 보행가능 바닥 Z입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetWalkableFloorZ, Setter = SetWalkableFloorZ)
		float mWalkableFloorZ{0.71f};

		/** @brief Orient 회전 대상 이동 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = ShouldOrientRotationToMovement, Setter = SetOrientRotationToMovement)
		bool mOrientRotationToMovement{true};

		/** @brief 회전 빈도 요입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetRotationRateYaw, Setter = SetRotationRateYaw)
		float mRotationRateYaw{540.0f};

		/** @brief 캐릭터 이동 컴포넌트에 적용되는 보행 바닥 법선 벡터입니다. */
		FVector mWalkingFloorNormal{0.0f, 0.0f, 1.0f};
	};

}
