/**
 * @file
 * @brief 캡슐과 캐릭터 이동, 메시, 스프링 암 및 카메라를 갖춘 폰을 구성합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/APawn.h"
#include "Engine/Component/UCameraComponent.h"
#include "Engine/Component/UCapsuleComponent.h"
#include "Engine/Component/UCharacterMovementComponent.h"
#include "Engine/Component/USkeletalMeshComponent.h"
#include "Engine/Component/USpringArmComponent.h"
#include "ACharacter.generated.h"

namespace Engine {

	// 캡슐 충돌체, 스켈레탈 메시, 스프링 암, 카메라, 캐릭터 이동 컴포넌트를 갖춘 플레이어블 캐릭터 액터
	/** @brief 캡슐과 캐릭터 이동, 메시, 스프링 암 및 카메라를 갖춘 폰을 구성합니다. */
	UCLASS()
	class ACharacter : public Engine::APawn {
		GENERATED_BODY()

	public:
		/** @brief 캐릭터를 기본 초기 상태로 구성합니다. */
		ACharacter();
		/** @brief 캐릭터의 수명을 종료합니다. */
		~ACharacter() override;

	public:
		bool InitializeDefaultComponents() override;
		void Input(const Core::FInput& Input, float DeltaTime) override;
		void EndPlay() override;

		/**
		 * @brief 캡슐 컴포넌트를 반환합니다.
		 * @return 캡슐 컴포넌트의 주소입니다.
		 */
		Engine::UCapsuleComponent* GetCapsuleComponent() const;
		/**
		 * @brief 메시를 반환합니다.
		 * @return 메시의 주소입니다.
		 */
		Engine::USkeletalMeshComponent* GetMesh() const;
		/**
		 * @brief 카메라 암을 반환합니다.
		 * @return 카메라 암의 주소입니다.
		 */
		Engine::USpringArmComponent* GetCameraBoom() const;
		/**
		 * @brief 추적 카메라를 반환합니다.
		 * @return 추적 카메라의 주소입니다.
		 */
		Engine::UCameraComponent* GetFollowCamera() const;
		/**
		 * @brief 캐릭터 이동 컴포넌트를 반환합니다.
		 * @return 캐릭터 이동 컴포넌트의 주소입니다.
		 */
		Engine::UCharacterMovementComponent* GetCharacterMovement() const;

		// 이동 입력 및 점프 제어
		/**
		 * @brief 캐릭터의 요 회전에 따른 수평 전방 축으로 이동 입력을 누적합니다.
		 * @param Value 이동 방향의 부호와 입력 세기를 전달하는 축 값입니다.
		 */
		void MoveForward(float Value);
		/**
		 * @brief 캐릭터의 요 회전에 따른 수평 오른쪽 축으로 이동 입력을 누적합니다.
		 * @param Value 이동 방향의 부호와 입력 세기를 전달하는 축 값입니다.
		 */
		void MoveRight(float Value);
		/** @brief 지상 이동 중 점프를 시도하고 이동 컴포넌트가 점프를 시작하면 버튼 상태를 기록합니다. */
		void Jump();
		/** @brief 점프 버튼 상태를 해제합니다. */
		void StopJumping();
		/**
		 * @brief 캐릭터가 지상에서 점프를 시작할 수 있는지 확인합니다.
		 * @return 이동 컴포넌트가 있고 지상 이동 중이면 true입니다.
		 */
		bool CanJump() const;
		/**
		 * @brief 점프 입력 상태와 이동 컴포넌트의 낙하 상태를 검사합니다.
		 * @return 점프 입력이 유지된 상태에서 이동 컴포넌트가 낙하 중이면 true입니다.
		 */
		bool IsJumping() const;

	private:
		/** @brief 캐릭터 메시 객체를 가리키는 비소유 참조입니다. */
		UPROPERTY(ReadOnly, Serialize, Category = "Components")
		CoreUObject::TObjectRef<Engine::USkeletalMeshComponent> mCharacterMesh{};

		/** @brief 카메라 암 객체를 가리키는 비소유 참조입니다. */
		UPROPERTY(ReadOnly, Serialize, Category = "Components")
		CoreUObject::TObjectRef<Engine::USpringArmComponent> mCameraBoom{};

		/** @brief 추적 카메라 객체를 가리키는 비소유 참조입니다. */
		UPROPERTY(ReadOnly, Serialize, Category = "Components")
		CoreUObject::TObjectRef<Engine::UCameraComponent> mFollowCamera{};

		/** @brief 캐릭터 이동 객체를 가리키는 비소유 참조입니다. */
		UPROPERTY(ReadOnly, Serialize, Category = "Components")
		CoreUObject::TObjectRef<Engine::UCharacterMovementComponent> mCharacterMovement{};

		/** @brief 성공한 점프의 입력이 아직 해제되지 않았는지 나타냅니다. */
		bool mPressedJump{};
	};

}
