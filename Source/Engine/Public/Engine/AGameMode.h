/**
 * @file
 * @brief 게임 규칙과 플레이어 컨트롤러, 폰 및 HUD의 생성 흐름을 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FTransform.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/AActor.h"
#include "AGameMode.generated.h"

namespace Engine {

	class APlayerController;
	class APlayerStart;
	class APawn;
	class AHUD;

	// 레벨별 기본 폰, 플레이어 컨트롤러, HUD 스폰과 PlayerStart 배치를 주관하는 게임 모드 액터
	/** @brief 게임 규칙과 플레이어 컨트롤러, 폰 및 HUD의 생성 흐름을 관리합니다. */
	UCLASS()
	class AGameMode : public Engine::AActor {
		GENERATED_BODY()

	public:
		/** @brief 게임 모드를 기본 초기 상태로 구성합니다. */
		AGameMode();
		/** @brief 게임 모드의 수명을 종료합니다. */
		~AGameMode() override;

	public:
		// 월드 BeginPlay 시점에 컨트롤러, HUD, 플레이어 폰을 구성
		/**
		 * @brief 게임 모드의 초기화 게임 동작을 처리합니다.
		 * @param IncomingPlayerStartTag 처리에 사용할 Incoming 플레이어 시작점 태그입니다.
		 */
		virtual void InitGame(const Core::FString& IncomingPlayerStartTag);

		// 태그에 맞는 PlayerStart를 선택
		/**
		 * @brief 게임 모드에서 계산하거나 보관한 선택 플레이어 시작점을 반환합니다.
		 * @param IncomingPlayerStartTag 처리에 사용할 Incoming 플레이어 시작점 태그입니다.
		 * @return 선택 플레이어 시작점의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		virtual Engine::APlayerStart* ChoosePlayerStart(const Core::FString& IncomingPlayerStartTag) const;

		// 지정한 변환에 기본 폰 스폰
		/**
		 * @brief 기본 폰 위치의 변환을 생성합니다.
		 * @param SpawnTransform 처리에 사용할 생성 변환입니다.
		 * @return 생성 기본 폰 위치의 변환의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		virtual Engine::APawn* SpawnDefaultPawnAtTransform(const FTransform& SpawnTransform);

		// 플레이어를 선택된 PlayerStart 위치에 배치하고 컨트롤러로 빙의
		/**
		 * @brief 게임 모드에서 계산하거나 보관한 재시작 플레이어를 반환합니다.
		 * @param Controller 처리에 사용할 컨트롤러입니다.
		 * @param IncomingPlayerStartTag 처리에 사용할 Incoming 플레이어 시작점 태그입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool RestartPlayer(Engine::APlayerController* Controller, const Core::FString& IncomingPlayerStartTag);

		/**
		 * @brief 기본 폰 클래스 이름을 반환합니다.
		 * @return 기본 폰 클래스 이름에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultPawnClassName() const;
		/**
		 * @brief 기본 폰 클래스 이름을 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultPawnClassName(const Core::FString& ClassName);

		/**
		 * @brief 플레이어 컨트롤러 클래스 이름을 반환합니다.
		 * @return 플레이어 컨트롤러 클래스 이름에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetPlayerControllerClassName() const;
		/**
		 * @brief 플레이어 컨트롤러 클래스 이름을 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPlayerControllerClassName(const Core::FString& ClassName);

		/**
		 * @brief HUD 클래스 이름을 반환합니다.
		 * @return HUD 클래스 이름에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetHUDClassName() const;
		/**
		 * @brief HUD 클래스 이름을 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetHUDClassName(const Core::FString& ClassName);

		/**
		 * @brief 반영 게임 인스턴스 폰 선택이 필요한 시점인지 확인합니다.
		 * @return 반영 게임 인스턴스 폰 선택 조건을 만족하면 true입니다.
		 */
		bool ShouldRespectGameInstancePawnSelection() const;
		/**
		 * @brief 반영 게임 인스턴스 폰 선택을 설정합니다.
		 * @param RespectSelection 반영 선택 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetRespectGameInstancePawnSelection(bool RespectSelection);

	protected:
		/**
		 * @brief 폰 클래스 이름을 해석합니다.
		 * @return 폰 클래스 이름입니다.
		 */
		Core::FString ResolvePawnClassName() const;
		/**
		 * @brief 플레이어 컨트롤러를 준비합니다.
		 * @return Ensure 플레이어 컨트롤러의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::APlayerController* EnsurePlayerController();
		/**
		 * @brief HUD를 준비합니다.
		 * @param Controller 처리에 사용할 컨트롤러입니다.
		 * @return Ensure HUD의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::AHUD* EnsureHUD(Engine::APlayerController* Controller);

	private:
		/** @brief 게임 모드에 사용하는 기본 폰 클래스 이름 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Classes", Getter = GetDefaultPawnClassName, Setter = SetDefaultPawnClassName)
		Core::FString mDefaultPawnClassName{"ACharacter"};

		/** @brief 게임 모드에 사용하는 플레이어 컨트롤러 클래스 이름 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Classes", Getter = GetPlayerControllerClassName, Setter = SetPlayerControllerClassName)
		Core::FString mPlayerControllerClassName{"APlayerController"};

		/** @brief 게임 모드에 사용하는 HUD 클래스 이름 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Classes", Getter = GetHUDClassName, Setter = SetHUDClassName)
		Core::FString mHUDClassName{"AGameHUD"};

		/** @brief 반영 게임 인스턴스 폰 선택 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Classes", Getter = ShouldRespectGameInstancePawnSelection, Setter = SetRespectGameInstancePawnSelection)
		bool mRespectGameInstancePawnSelection{true};
	};

}
