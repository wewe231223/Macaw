/**
 * @file
 * @brief 게임 HUD의 화면 표시를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "CoreUObject/Reflection/NewObject.h"
#include "Engine/AHUD.h"
#include "Engine/UI/UUserWidget.h"

#include <concepts>
#include <utility>

#include "AGameHUD.generated.h"

namespace Engine {

	// 기본 게임 HUD 액터로 위젯 생성 및 추가 편의 함수를 제공
	/** @brief 게임 HUD의 화면 표시를 관리합니다. */
	UCLASS()
	class AGameHUD : public Engine::AHUD {
		GENERATED_BODY()

	public:
		/** @brief 게임 HUD를 기본 초기 상태로 구성합니다. */
		AGameHUD();
		/** @brief 게임 HUD의 수명을 종료합니다. */
		~AGameHUD() override;

	public:
		/**
		 * @brief 및 추가 위젯을 생성합니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 * @return 및 추가 위젯의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		template <typename T>
			requires std::derived_from<T, Engine::UUserWidget>
		T* CreateAndAddWidget(Int32 ZOrder = 0);
	};

	template <typename T>
		requires std::derived_from<T, Engine::UUserWidget>
	T* AGameHUD::CreateAndAddWidget(Int32 ZOrder) {
		std::unique_ptr<T> Widget{CoreUObject::NewObject<T>()};

		if (Widget == nullptr) {
			return nullptr;
		}

		T* RawWidget{Widget.get()};

		return AddWidget(std::move(Widget), ZOrder) ? RawWidget : nullptr;
	}

}
