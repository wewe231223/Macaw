/**
 * @file
 * @brief 사용자가 만든 위젯 트리의 배치, 그리기와 입력 수명을 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/UI/UWidget.h"

#include <memory>

#include "UUserWidget.generated.h"

namespace Engine {

	class AHUD;
	class UWorld;

	// 루트 위젯 트리를 소유하고 생명주기 콜백을 제공하는 사용자 위젯 기반 클래스
	/** @brief 사용자가 만든 위젯 트리의 배치, 그리기와 입력 수명을 관리합니다. */
	UCLASS()
	class UUserWidget : public Engine::UWidget {
		GENERATED_BODY()

	public:
		/** @brief 사용자 위젯을 기본 초기 상태로 구성합니다. */
		UUserWidget();
		/** @brief 사용자 위젯의 수명을 종료합니다. */
		~UUserWidget() override;

	public:
		// 위젯이 뷰포트에 처음 올라갈 때 호출되는 초기화 지점
		/** @brief 사용자 위젯의 네이티브 Construct 동작을 처리합니다. */
		virtual void NativeConstruct();

		// 위젯이 제거되거나 파괴되기 전에 호출되는 정리 지점
		/** @brief 사용자 위젯의 네이티브 Destruct 동작을 처리합니다. */
		virtual void NativeDestruct();

		/**
		 * @brief 루트 위젯을 설정합니다.
		 * @param RootWidget 소유권을 전달할 루트 위젯 객체입니다.
		 * @return 집합 루트 위젯의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::UWidget* SetRootWidget(std::unique_ptr<Engine::UWidget> RootWidget);
		/**
		 * @brief 루트 위젯을 반환합니다.
		 * @return 루트 위젯의 주소입니다.
		 */
		Engine::UWidget* GetRootWidget() const;

		// 현재 월드의 HUD에 이 위젯을 등록하고 뷰포트에 표시
		/**
		 * @brief 위젯 대상 월드 HUD를 추가합니다.
		 * @param World 작업을 수행할 월드입니다.
		 * @param Widget 소유권을 전달할 위젯 객체입니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool AddWidgetToWorldHUD(Engine::UWorld* World, std::unique_ptr<Engine::UUserWidget> Widget, Int32 ZOrder = 0);

		// 자신을 소유한 HUD에서 제거 요청
		/**
		 * @brief 시작 부모를 제거합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RemoveFromParent();

		/**
		 * @brief Constructed 상태인지 확인합니다.
		 * @return Constructed 조건을 만족하면 true입니다.
		 */
		bool IsConstructed() const;
		/**
		 * @brief 입력 뷰포트 상태인지 확인합니다.
		 * @return 입력 뷰포트 조건을 만족하면 true입니다.
		 */
		bool IsInViewport() const;
		/**
		 * @brief 소유하는 HUD를 설정합니다.
		 * @param Hud 처리에 사용할 Hud입니다.
		 */
		void SetOwningHUD(Engine::AHUD* Hud);
		/**
		 * @brief 소유하는 HUD를 반환합니다.
		 * @return 소유하는 HUD의 주소입니다.
		 */
		Engine::AHUD* GetOwningHUD() const;

		/**
		 * @brief 사용자 위젯의 네이티브 프레임 갱신 동작을 처리합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void NativeTick(float DeltaTime) override;
		/**
		 * @brief 그리기 명령 목록을 수집합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param EffectiveOpacity 처리에 사용할 실제 불투명도입니다.
		 * @param BaseZOrder 처리에 사용할 기준 앞뒤 표시 순서입니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 */
		void CollectDrawCommands(const Engine::FWidgetRect& AllocatedRect, float EffectiveOpacity, Int32 BaseZOrder, Engine::FWidgetDrawList& OutDrawList) const override;
		/**
		 * @brief 포인터 이동을 처리합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool HandlePointerMove(const Engine::FWidgetRect& AllocatedRect, const FVector2& PointerPosition) override;
		/**
		 * @brief 포인터 누름을 처리합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool HandlePointerDown(const Engine::FWidgetRect& AllocatedRect, const FVector2& PointerPosition) override;
		/**
		 * @brief 포인터 뗌을 처리합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool HandlePointerUp(const Engine::FWidgetRect& AllocatedRect, const FVector2& PointerPosition) override;

	private:
		/** @brief 사용자 위젯에서 수명을 관리하는 루트 위젯 객체입니다. */
		std::unique_ptr<Engine::UWidget> mRootWidget{};
		/** @brief 소유하는 HUD 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::AHUD> mOwningHUD{};
		/** @brief Constructed 여부를 나타냅니다. */
		bool mConstructed{};
		/** @brief 입력 뷰포트 여부를 나타냅니다. */
		bool mInViewport{};
	};

}
