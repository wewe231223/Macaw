/**
 * @file
 * @brief 플레이어 입력 라우팅과 폰 소유, 시점 및 HUD를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FRotator.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/AActor.h"
#include "Engine/EPlayerInputMode.h"
#include "APlayerController.generated.h"

namespace Engine {

	class APawn;
	class ACharacter;
	class APlayerCameraManager;
	class AHUD;

	// 플레이어 입력, 시점 회전, 폰 빙의, 카메라 관리자와 HUD를 연결하는 컨트롤러 액터
	/** @brief 플레이어 입력 라우팅과 폰 소유, 시점 및 HUD를 관리합니다. */
	UCLASS()
	class APlayerController : public Engine::AActor {
		GENERATED_BODY()

	public:
		/** @brief 플레이어 컨트롤러를 기본 초기 상태로 구성합니다. */
		APlayerController();
		/** @brief 플레이어 컨트롤러의 수명을 종료합니다. */
		~APlayerController() override;

	public:
		void BeginPlay() override;
		void Input(const Core::FInput& Input, float DeltaTime) override;
		void EndPlay() override;

		// 대상 폰을 빙의하거나 해제
		/**
		 * @brief 플레이어 컨트롤러에서 계산하거나 보관한 소유를 반환합니다.
		 * @param InPawn 처리에 사용할 폰입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool Possess(Engine::APawn* InPawn);
		/** @brief 플레이어 컨트롤러의 Un 소유 동작을 처리합니다. */
		void UnPossess();

		/**
		 * @brief 폰을 반환합니다.
		 * @return 폰의 주소입니다.
		 */
		Engine::APawn* GetPawn() const;
		/**
		 * @brief 캐릭터를 반환합니다.
		 * @return 캐릭터의 주소입니다.
		 */
		Engine::ACharacter* GetCharacter() const;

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
		 * @brief 요 입력을 추가합니다.
		 * @param ValueDegrees 처리에 사용할 값 Degrees입니다.
		 */
		void AddYawInput(float ValueDegrees);
		/**
		 * @brief 피치 입력을 추가합니다.
		 * @param ValueDegrees 처리에 사용할 값 Degrees입니다.
		 */
		void AddPitchInput(float ValueDegrees);

		/**
		 * @brief 입력 모드를 반환합니다.
		 * @return 입력 모드입니다.
		 */
		Engine::EPlayerInputMode GetInputMode() const;
		/**
		 * @brief 입력 모드를 설정합니다.
		 * @param Mode 처리에 사용할 모드입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetInputMode(Engine::EPlayerInputMode Mode);

		/**
		 * @brief 표시 마우스 커서가 필요한 시점인지 확인합니다.
		 * @return 표시 마우스 커서 조건을 만족하면 true입니다.
		 */
		bool ShouldShowMouseCursor() const;
		/**
		 * @brief 표시 마우스 커서를 설정합니다.
		 * @param ShowCursor 커서를 표시할지 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetShowMouseCursor(bool ShowCursor);

		/**
		 * @brief 사용 마우스 시점이 필요한 시점인지 확인합니다.
		 * @return 사용 마우스 시점 조건을 만족하면 true입니다.
		 */
		bool ShouldUseMouseLook() const;
		/**
		 * @brief 사용 마우스 시점을 설정합니다.
		 * @param UseMouseLook 마우스 시점을 사용할지 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetUseMouseLook(bool UseMouseLook);

		/**
		 * @brief 마우스 시점 감도를 반환합니다.
		 * @return 마우스 시점 감도입니다.
		 */
		float GetMouseLookSensitivity() const;
		/**
		 * @brief 마우스 시점 감도를 설정합니다.
		 * @param Sensitivity 처리에 사용할 감도입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetMouseLookSensitivity(float Sensitivity);

		/**
		 * @brief 플레이어 카메라 관리자를 반환합니다.
		 * @return 플레이어 카메라 관리자의 주소입니다.
		 */
		Engine::APlayerCameraManager* GetPlayerCameraManager() const;
		/**
		 * @brief 플레이어 카메라 관리자를 설정합니다.
		 * @param CameraManager 처리에 사용할 카메라 관리자입니다.
		 */
		void SetPlayerCameraManager(Engine::APlayerCameraManager* CameraManager);

		/**
		 * @brief HUD를 반환합니다.
		 * @return HUD의 주소입니다.
		 */
		Engine::AHUD* GetHUD() const;
		/**
		 * @brief HUD를 설정합니다.
		 * @param Hud 처리에 사용할 Hud입니다.
		 */
		void SetHUD(Engine::AHUD* Hud);

		// 카메라 관리자의 뷰 타깃을 교체
		/**
		 * @brief 뷰 대상을 설정합니다.
		 * @param NewViewTarget 처리에 사용할 새 뷰 대상입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetViewTarget(Engine::AActor* NewViewTarget);

	private:
		/** @brief 입력 모드입니다. */
		UPROPERTY(Edit, Serialize, Category = "Input", Getter = GetInputMode, Setter = SetInputMode)
		Engine::EPlayerInputMode mInputMode{Engine::EPlayerInputMode::GameOnly};

		/** @brief 마우스 커서 표시할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "Input", Getter = ShouldShowMouseCursor, Setter = SetShowMouseCursor)
		bool mShowMouseCursor{};

		/** @brief 마우스 시점 사용할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "Input", Getter = ShouldUseMouseLook, Setter = SetUseMouseLook)
		bool mUseMouseLook{};

		/** @brief 마우스 시점 감도입니다. */
		UPROPERTY(Edit, Serialize, Category = "Input", Getter = GetMouseLookSensitivity, Setter = SetMouseLookSensitivity)
		float mMouseLookSensitivity{0.15f};

		/** @brief 제어 회전입니다. */
		FRotator mControlRotation{};
		/** @brief 폰 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::APawn> mPawn{};
		/** @brief 플레이어 카메라 관리자 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::APlayerCameraManager> mPlayerCameraManager{};
		/** @brief HUD 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::AHUD> mHUD{};
	};

}
