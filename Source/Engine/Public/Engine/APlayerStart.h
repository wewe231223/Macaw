/**
 * @file
 * @brief 게임 모드가 플레이어 폰을 배치할 시작 변환을 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/AActor.h"
#include "Engine/Component/UArrowComponent.h"
#include "APlayerStart.generated.h"

namespace Engine {

	class UCapsuleComponent;

	// 레벨 시작과 전환 시 플레이어가 배치될 위치와 방향을 표시하는 액터
	/** @brief 게임 모드가 플레이어 폰을 배치할 시작 변환을 제공합니다. */
	UCLASS()
	class APlayerStart final : public Engine::AActor {
		GENERATED_BODY()

	public:
		/** @brief 플레이어 시작점을 기본 초기 상태로 구성합니다. */
		APlayerStart();
		/** @brief 플레이어 시작점의 수명을 종료합니다. */
		~APlayerStart() override;

	public:
		bool InitializeDefaultComponents() override;

		/**
		 * @brief 플레이어 시작점 태그를 반환합니다.
		 * @return 플레이어 시작점 태그에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetPlayerStartTag() const;
		/**
		 * @brief 플레이어 시작점 태그를 설정합니다.
		 * @param Tag 처리에 사용할 태그입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPlayerStartTag(const Core::FString& Tag);

		/**
		 * @brief 캡슐 컴포넌트를 반환합니다.
		 * @return 캡슐 컴포넌트의 주소입니다.
		 */
		Engine::UCapsuleComponent* GetCapsuleComponent() const;
		/**
		 * @brief 화살표 컴포넌트를 반환합니다.
		 * @return 화살표 컴포넌트의 주소입니다.
		 */
		Engine::UArrowComponent* GetArrowComponent() const;

	private:
		/** @brief 플레이어 시작점에 사용하는 플레이어 시작점 태그 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "PlayerStart", Getter = GetPlayerStartTag, Setter = SetPlayerStartTag)
		Core::FString mPlayerStartTag{};

		/** @brief 화살표 컴포넌트 객체를 가리키는 비소유 참조입니다. */
		UPROPERTY(ReadOnly, Serialize, Category = "Components")
		CoreUObject::TObjectRef<Engine::UArrowComponent> mArrowComponent{};
	};

}
