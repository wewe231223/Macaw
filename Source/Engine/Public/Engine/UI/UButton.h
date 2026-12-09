/**
 * @file
 * @brief 버튼 렌더링 상태와 포인터 입력에 따른 클릭을 처리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector4.h"
#include "Core/ReflectionMacros.h"
#include "CoreUObject/TDelegate.h"
#include "Engine/UI/UWidget.h"

#include <memory>

#include "UButton.generated.h"

namespace Engine {

	// 포인터 호버, 누름, 클릭 이벤트를 처리하는 버튼 위젯
	/** @brief 버튼 렌더링 상태와 포인터 입력에 따른 클릭을 처리합니다. */
	UCLASS()
	class UButton : public Engine::UWidget {
		GENERATED_BODY()

	public:
		/** @brief 발생 시 클릭 델리게이트를 구독하거나 호출할 때 사용하는 타입입니다. */
		using FOnClickedDelegate = CoreUObject::TDelegate<>;

	public:
		/** @brief 버튼을 기본 초기 상태로 구성합니다. */
		UButton();
		/** @brief 버튼의 수명을 종료합니다. */
		~UButton() override;

	public:
		/**
		 * @brief 콘텐츠를 설정합니다.
		 * @param Content 소유권을 전달할 콘텐츠 객체입니다.
		 * @return 집합 콘텐츠의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::UWidget* SetContent(std::unique_ptr<Engine::UWidget> Content);
		/**
		 * @brief 콘텐츠를 반환합니다.
		 * @return 콘텐츠의 주소입니다.
		 */
		Engine::UWidget* GetContent() const;

		/**
		 * @brief 발생 시 클릭을 반환합니다.
		 * @return 발생 시 클릭에 대한 참조입니다.
		 */
		FOnClickedDelegate& GetOnClicked();

		/**
		 * @brief 법선 색상을 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 */
		void SetNormalColor(const FVector4& Color);
		/**
		 * @brief 포인터아래 색상을 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 */
		void SetHoveredColor(const FVector4& Color);
		/**
		 * @brief 눌림 색상을 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 */
		void SetPressedColor(const FVector4& Color);

		/**
		 * @brief 포인터아래 상태인지 확인합니다.
		 * @return 포인터아래 조건을 만족하면 true입니다.
		 */
		bool IsHovered() const;
		/**
		 * @brief 눌림 상태인지 확인합니다.
		 * @return 눌림 조건을 만족하면 true입니다.
		 */
		bool IsPressed() const;

		/**
		 * @brief 버튼에서 계산하거나 보관한 네이티브 프레임 갱신을 반환합니다.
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
		/** @brief 버튼에서 수명을 관리하는 콘텐츠 객체입니다. */
		std::unique_ptr<Engine::UWidget> mContent{};
		/** @brief 발생 시 클릭입니다. */
		FOnClickedDelegate mOnClicked{};
		/** @brief 버튼에 적용되는 법선 색상 벡터입니다. */
		FVector4 mNormalColor{0.18f, 0.22f, 0.28f, 0.95f};
		/** @brief 포인터아래 색상입니다. */
		FVector4 mHoveredColor{0.26f, 0.34f, 0.44f, 0.98f};
		/** @brief 눌림 색상입니다. */
		FVector4 mPressedColor{0.14f, 0.18f, 0.24f, 1.0f};
		/** @brief 포인터아래 여부를 나타냅니다. */
		bool mHovered{};
		/** @brief 눌림 여부를 나타냅니다. */
		bool mPressed{};
	};

}
