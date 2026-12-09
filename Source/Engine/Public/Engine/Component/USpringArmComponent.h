/**
 * @file
 * @brief 대상 회전과 충돌 결과를 반영해 카메라 부착 위치를 계산합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FRotator.h"
#include "Core/Math/FVector.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/Component/USceneComponent.h"
#include "USpringArmComponent.generated.h"

namespace Engine {

	// 자식 카메라 등을 일정 거리 뒤에 배치하고 장애물 충돌 시 길이를 조절하는 스프링 암 컴포넌트
	/** @brief 대상 회전과 충돌 결과를 반영해 카메라 부착 위치를 계산합니다. */
	UCLASS()
	class USpringArmComponent : public Engine::USceneComponent {
		GENERATED_BODY()

	public:
		/** @brief 스프링 암 컴포넌트를 기본 초기 상태로 구성합니다. */
		USpringArmComponent();
		/** @brief 스프링 암 컴포넌트의 수명을 종료합니다. */
		~USpringArmComponent() override;

	public:
		void BeginPlay() override;
		void Tick(float DeltaTime) override;
		void EndPlay() override;

		// 현재 암 원점과 회전 및 충돌 길이를 계산해 자식 컴포넌트 변환을 갱신
		/**
		 * @brief 목표 암 위치를 갱신합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void UpdateDesiredArmLocation(float DeltaTime);

		/**
		 * @brief 대상 암 길이를 반환합니다.
		 * @return 대상 암 길이입니다.
		 */
		float GetTargetArmLength() const;
		/**
		 * @brief 대상 암 길이를 설정합니다.
		 * @param Length 처리에 사용할 길이입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetArmLength(float Length);

		/**
		 * @brief 대상 오프셋을 반환합니다.
		 * @return 대상 오프셋에 대한 읽기 전용 참조입니다.
		 */
		const FVector& GetTargetOffset() const;
		/**
		 * @brief 대상 오프셋을 설정합니다.
		 * @param Offset 처리에 사용할 오프셋입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetOffset(const FVector& Offset);

		/**
		 * @brief Socket 오프셋을 반환합니다.
		 * @return Socket 오프셋에 대한 읽기 전용 참조입니다.
		 */
		const FVector& GetSocketOffset() const;
		/**
		 * @brief Socket 오프셋을 설정합니다.
		 * @param Offset 처리에 사용할 오프셋입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetSocketOffset(const FVector& Offset);

		/**
		 * @brief Do 충돌 검사 상태인지 확인합니다.
		 * @return Do 충돌 검사 조건을 만족하면 true입니다.
		 */
		bool IsDoCollisionTest() const;
		/**
		 * @brief Do 충돌 검사를 설정합니다.
		 * @param DoCollisionTest Do 충돌 검사 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDoCollisionTest(bool DoCollisionTest);

		/**
		 * @brief Probe 크기를 반환합니다.
		 * @return Probe 크기입니다.
		 */
		float GetProbeSize() const;
		/**
		 * @brief Probe 크기를 설정합니다.
		 * @param ProbeSize 처리에 사용할 Probe 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetProbeSize(float ProbeSize);

		/**
		 * @brief 사용 폰 제어 회전이 필요한 시점인지 확인합니다.
		 * @return 사용 폰 제어 회전 조건을 만족하면 true입니다.
		 */
		bool ShouldUsePawnControlRotation() const;
		/**
		 * @brief 사용 폰 제어 회전을 설정합니다.
		 * @param UseControlRotation 제어 회전을 사용할지 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetUsePawnControlRotation(bool UseControlRotation);

		/**
		 * @brief 카메라 지연 활성화되어 있는지 확인합니다.
		 * @return 카메라 지연 활성화되어 있으면 true입니다.
		 */
		bool IsCameraLagEnabled() const;
		/**
		 * @brief 카메라 지연 활성화를 설정합니다.
		 * @param Enabled 이 기능의 활성화 여부입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetCameraLagEnabled(bool Enabled);

		/**
		 * @brief 카메라 지연 속력을 반환합니다.
		 * @return 카메라 지연 속력입니다.
		 */
		float GetCameraLagSpeed() const;
		/**
		 * @brief 카메라 지연 속력을 설정합니다.
		 * @param Speed 처리에 사용할 속력입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetCameraLagSpeed(float Speed);

		/**
		 * @brief 제어 회전을 반환합니다.
		 * @return 제어 회전에 대한 읽기 전용 참조입니다.
		 */
		const FRotator& GetControlRotation() const;
		/**
		 * @brief 제어 회전을 설정합니다.
		 * @param Rotation 처리에 사용할 회전입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetControlRotation(const FRotator& Rotation);
		/**
		 * @brief 제어 요 입력을 추가합니다.
		 * @param DeltaDegrees 처리에 사용할 변화량 Degrees입니다.
		 */
		void AddControlYawInput(float DeltaDegrees);
		/**
		 * @brief 제어 피치 입력을 추가합니다.
		 * @param DeltaDegrees 처리에 사용할 변화량 Degrees입니다.
		 */
		void AddControlPitchInput(float DeltaDegrees);

		/**
		 * @brief 현재 암 길이를 반환합니다.
		 * @return 현재 암 길이입니다.
		 */
		float GetCurrentArmLength() const;

	private:
		/**
		 * @brief 목표 회전을 해석합니다.
		 * @return 목표 회전입니다.
		 */
		FQuat ResolveDesiredRotation() const;

	private:
		/** @brief 대상 암 길이입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = GetTargetArmLength, Setter = SetTargetArmLength)
		float mTargetArmLength{4.0f};

		/** @brief 스프링 암 컴포넌트에 적용되는 대상 오프셋 벡터입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = GetTargetOffset, Setter = SetTargetOffset)
		FVector mTargetOffset{0.0f, 0.0f, 0.5f};

		/** @brief 스프링 암 컴포넌트에 적용되는 Socket 오프셋 벡터입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = GetSocketOffset, Setter = SetSocketOffset)
		FVector mSocketOffset{};

		/** @brief Do 충돌 검사 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera Collision", Getter = IsDoCollisionTest, Setter = SetDoCollisionTest)
		bool mDoCollisionTest{true};

		/** @brief Probe 크기입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera Collision", Getter = GetProbeSize, Setter = SetProbeSize)
		float mProbeSize{0.20f};

		/** @brief 폰 제어 회전 사용할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera Settings", Getter = ShouldUsePawnControlRotation, Setter = SetUsePawnControlRotation)
		bool mUsePawnControlRotation{true};

		/** @brief 카메라 지연 활성화할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "Lag", Getter = IsCameraLagEnabled, Setter = SetCameraLagEnabled)
		bool mEnableCameraLag{true};

		/** @brief 카메라 지연 속력입니다. */
		UPROPERTY(Edit, Serialize, Category = "Lag", Getter = GetCameraLagSpeed, Setter = SetCameraLagSpeed)
		float mCameraLagSpeed{12.0f};

		/** @brief 제어 회전입니다. */
		FRotator mControlRotation{-12.0f, 0.0f, 0.0f};
		/** @brief 스프링 암 컴포넌트에 적용되는 이전 암 원점 벡터입니다. */
		FVector mPreviousArmOrigin{};
		/** @brief 현재 암 길이입니다. */
		float mCurrentArmLength{4.0f};
		/** @brief 이전 원점 존재하는지 나타냅니다. */
		bool mHasPreviousOrigin{};
	};

}
