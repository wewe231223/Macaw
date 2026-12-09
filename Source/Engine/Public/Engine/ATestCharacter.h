/**
 * @file
 * @brief 테스트 게임 모드에서 사용하는 캐릭터와 기본 동작을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/ACharacter.h"
#include "ATestCharacter.generated.h"

namespace Engine {

	// 스켈레탈 메시, 애님 그래프, 스프링 암 카메라가 기본 연결된 테스트 플레이어 캐릭터
	/** @brief 테스트 게임 모드에서 사용하는 캐릭터와 기본 동작을 정의합니다. */
	UCLASS()
	class ATestCharacter final : public Engine::ACharacter {
		GENERATED_BODY()

	public:
		/** @brief 검사 캐릭터를 기본 초기 상태로 구성합니다. */
		ATestCharacter();
		/** @brief 검사 캐릭터의 수명을 종료합니다. */
		~ATestCharacter() override;

	public:
		bool InitializeDefaultComponents() override;
		void BeginPlay() override;
		void Tick(float DeltaTime) override;
		void Input(const Core::FInput& Input, float DeltaTime) override;
		void EndPlay() override;

		/**
		 * @brief 기본 메시 경로를 반환합니다.
		 * @return 기본 메시 경로에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultMeshPath() const;
		/**
		 * @brief 기본 메시 경로를 설정합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultMeshPath(const Core::FString& Path);

		/**
		 * @brief 기본 스켈레톤 경로를 반환합니다.
		 * @return 기본 스켈레톤 경로에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultSkeletonPath() const;
		/**
		 * @brief 기본 스켈레톤 경로를 설정합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultSkeletonPath(const Core::FString& Path);

		/**
		 * @brief 기본 애니메이션 그래프 경로를 반환합니다.
		 * @return 기본 애니메이션 그래프 경로에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultAnimGraphPath() const;
		/**
		 * @brief 기본 애니메이션 그래프 경로를 설정합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultAnimGraphPath(const Core::FString& Path);

		/**
		 * @brief Jog 속력을 반환합니다.
		 * @return Jog 속력입니다.
		 */
		float GetJogSpeed() const;
		/**
		 * @brief Jog 속력을 설정합니다.
		 * @param Speed 처리에 사용할 속력입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetJogSpeed(float Speed);

		/**
		 * @brief Sprint 속력을 반환합니다.
		 * @return Sprint 속력입니다.
		 */
		float GetSprintSpeed() const;
		/**
		 * @brief Sprint 속력을 설정합니다.
		 * @param Speed 처리에 사용할 속력입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetSprintSpeed(float Speed);

		/**
		 * @brief Crouch 속력을 반환합니다.
		 * @return Crouch 속력입니다.
		 */
		float GetCrouchSpeed() const;
		/**
		 * @brief Crouch 속력을 설정합니다.
		 * @param Speed 처리에 사용할 속력입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetCrouchSpeed(float Speed);

		/**
		 * @brief 카메라 거리를 반환합니다.
		 * @return 카메라 거리입니다.
		 */
		float GetCameraDistance() const;
		/**
		 * @brief 카메라 거리를 설정합니다.
		 * @param Distance 처리에 사용할 거리입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetCameraDistance(float Distance);

		/**
		 * @brief 카메라 대상 높이를 반환합니다.
		 * @return 카메라 대상 높이입니다.
		 */
		float GetCameraTargetHeight() const;
		/**
		 * @brief 카메라 대상 높이를 설정합니다.
		 * @param Height 처리에 사용할 높이입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetCameraTargetHeight(float Height);

		/**
		 * @brief 시점 감도를 반환합니다.
		 * @return 시점 감도입니다.
		 */
		float GetLookSensitivity() const;
		/**
		 * @brief 시점 감도를 설정합니다.
		 * @param Sensitivity 처리에 사용할 감도입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetLookSensitivity(float Sensitivity);

		/**
		 * @brief 자동 활성화 카메라가 필요한 시점인지 확인합니다.
		 * @return 자동 활성화 카메라 조건을 만족하면 true입니다.
		 */
		bool ShouldAutoActivateCamera() const;
		/**
		 * @brief 자동 활성화 카메라를 설정합니다.
		 * @param AutoActivate 자동 활성화 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetAutoActivateCamera(bool AutoActivate);

	private:
		/** @brief 기본 캐릭터 에셋 목록을 적용합니다. */
		void ApplyDefaultCharacterAssets();
		/** @brief 애니메이션 파라미터 목록을 갱신합니다. */
		void UpdateAnimationParameters();

	private:
		/** @brief 검사 캐릭터에 사용하는 기본 메시 경로 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Assets", Meta = (AssetType = "SkeletalMesh"), Getter = GetDefaultMeshPath, Setter = SetDefaultMeshPath)
		Core::FString mDefaultMeshPath{"Characters/UAL1_Standard/UAL1_Standard.masset"};

		/** @brief 검사 캐릭터에 사용하는 기본 스켈레톤 경로 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Assets", Meta = (AssetType = "Skeleton"), Getter = GetDefaultSkeletonPath, Setter = SetDefaultSkeletonPath)
		Core::FString mDefaultSkeletonPath{"Characters/UAL1_Standard/UAL1_Standard_Skeleton.masset"};

		/** @brief 검사 캐릭터에 사용하는 기본 애니메이션 그래프 경로 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Assets", Meta = (AssetType = "AnimGraph"), Getter = GetDefaultAnimGraphPath, Setter = SetDefaultAnimGraphPath)
		Core::FString mDefaultAnimGraphPath{"Animation/AG_ThirdPerson.masset"};

		/** @brief Jog 속력입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetJogSpeed, Setter = SetJogSpeed)
		float mJogSpeed{3.5f};

		/** @brief Sprint 속력입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetSprintSpeed, Setter = SetSprintSpeed)
		float mSprintSpeed{6.0f};

		/** @brief Crouch 속력입니다. */
		UPROPERTY(Edit, Serialize, Category = "Character Movement", Getter = GetCrouchSpeed, Setter = SetCrouchSpeed)
		float mCrouchSpeed{1.5f};

		/** @brief 카메라 거리입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = GetCameraDistance, Setter = SetCameraDistance)
		float mCameraDistance{4.0f};

		/** @brief 카메라 대상 높이입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = GetCameraTargetHeight, Setter = SetCameraTargetHeight)
		float mCameraTargetHeight{0.5f};

		/** @brief 시점 감도입니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = GetLookSensitivity, Setter = SetLookSensitivity)
		float mLookSensitivity{0.18f};

		/** @brief 자동 활성화 카메라 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Camera", Getter = ShouldAutoActivateCamera, Setter = SetAutoActivateCamera)
		bool mAutoActivateCamera{true};

		/** @brief Crouching 여부를 나타냅니다. */
		bool mCrouching{};
		/** @brief Dancing 여부를 나타냅니다. */
		bool mDancing{};
	};

}
