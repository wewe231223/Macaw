/**
 * @file
 * @brief 게임 UI 위젯의 레이아웃, 가시성 및 입력 인터페이스를 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector2.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/UObject.h"
#include "Engine/UI/ESlateVisibility.h"
#include "Engine/UI/FWidgetDrawList.h"
#include "UWidget.generated.h"

namespace Engine {

	// 부모 영역 대비 앵커, 오프셋, 피벗 정렬을 정의하는 배치 데이터
	/** @brief 부모 영역에서 위젯의 기준 위치와 크기를 정하는 앵커 설정입니다. */
	struct FWidgetAnchorData {
		/** @brief 앵커 최소입니다. */
		FVector2 mAnchorMin{0.0f, 0.0f};
		/** @brief 앵커 최대입니다. */
		FVector2 mAnchorMax{0.0f, 0.0f};
		/** @brief 오프셋 왼쪽입니다. */
		float mOffsetLeft{};
		/** @brief 오프셋 위입니다. */
		float mOffsetTop{};
		/** @brief 오프셋 오른쪽입니다. */
		float mOffsetRight{100.0f};
		/** @brief 오프셋 아래입니다. */
		float mOffsetBottom{40.0f};
		/** @brief 위젯 앵커 데이터에 사용하는 정렬입니다. */
		FVector2 mAlignment{0.0f, 0.0f};
	};

	// 모든 인게임 UI 요소의 기반 위젯 클래스
	/** @brief 게임 UI 위젯의 레이아웃, 가시성 및 입력 인터페이스를 제공합니다. */
	UCLASS(Abstract)
	class UWidget : public CoreUObject::UObject {
		GENERATED_BODY()

	public:
		/** @brief 위젯을 기본 초기 상태로 구성합니다. */
		UWidget();
		/** @brief 위젯의 수명을 종료합니다. */
		~UWidget() override;

	public:
		/**
		 * @brief 가시성을 반환합니다.
		 * @return 가시성입니다.
		 */
		Engine::ESlateVisibility GetVisibility() const;
		/**
		 * @brief 가시성을 설정합니다.
		 * @param Visibility 처리에 사용할 가시성입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetVisibility(Engine::ESlateVisibility Visibility);
		/**
		 * @brief Rendered 상태인지 확인합니다.
		 * @return Rendered 조건을 만족하면 true입니다.
		 */
		bool IsRendered() const;
		/**
		 * @brief 히트 Testable 상태인지 확인합니다.
		 * @return 히트 Testable 조건을 만족하면 true입니다.
		 */
		bool IsHitTestable() const;

		/**
		 * @brief 렌더링 불투명도를 반환합니다.
		 * @return 렌더링 불투명도입니다.
		 */
		float GetRenderOpacity() const;
		/**
		 * @brief 렌더링 불투명도를 설정합니다.
		 * @param Opacity 처리에 사용할 불투명도입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetRenderOpacity(float Opacity);

		/**
		 * @brief 앞뒤 표시 순서를 반환합니다.
		 * @return 앞뒤 표시 순서입니다.
		 */
		Int32 GetZOrder() const;
		/**
		 * @brief 앞뒤 표시 순서를 설정합니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetZOrder(Int32 ZOrder);

		/**
		 * @brief 앵커 데이터를 반환합니다.
		 * @return 앵커 데이터에 대한 읽기 전용 참조입니다.
		 */
		const Engine::FWidgetAnchorData& GetAnchorData() const;
		/**
		 * @brief 앵커 데이터를 설정합니다.
		 * @param AnchorData 처리에 사용할 앵커 데이터입니다.
		 */
		void SetAnchorData(const Engine::FWidgetAnchorData& AnchorData);
		/**
		 * @brief 앵커 목록을 설정합니다.
		 * @param AnchorMin 처리에 사용할 앵커 최소입니다.
		 * @param AnchorMax 처리에 사용할 앵커 최대입니다.
		 */
		void SetAnchors(const FVector2& AnchorMin, const FVector2& AnchorMax);
		/**
		 * @brief 오프셋 목록을 설정합니다.
		 * @param Left 처리에 사용할 왼쪽입니다.
		 * @param Top 처리에 사용할 위입니다.
		 * @param Right 처리에 사용할 오른쪽입니다.
		 * @param Bottom 처리에 사용할 아래입니다.
		 */
		void SetOffsets(float Left, float Top, float Right, float Bottom);
		/**
		 * @brief 정렬을 설정합니다.
		 * @param Alignment 처리에 사용할 정렬입니다.
		 */
		void SetAlignment(const FVector2& Alignment);

		/**
		 * @brief 부모 위젯을 반환합니다.
		 * @return 부모 위젯의 주소입니다.
		 */
		Engine::UWidget* GetParentWidget() const;
		/**
		 * @brief 부모 위젯을 설정합니다.
		 * @param Parent 처리에 사용할 부모입니다.
		 */
		void SetParentWidget(Engine::UWidget* Parent);

		// 부모 사각형을 기준으로 자신의 화면 픽셀 영역 계산
		/**
		 * @brief 사각형을 계산합니다.
		 * @param ParentRect 처리에 사용할 부모 사각형입니다.
		 * @return 사각형입니다.
		 */
		Engine::FWidgetRect ComputeRect(const Engine::FWidgetRect& ParentRect) const;

		// 매 프레임 위젯 상태 갱신
		/**
		 * @brief 위젯의 네이티브 프레임 갱신 동작을 처리합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		virtual void NativeTick(float DeltaTime);

		// 자신과 하위 위젯의 그리기 커맨드를 드로우 리스트에 추가
		/**
		 * @brief 그리기 명령 목록을 수집합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param EffectiveOpacity 처리에 사용할 실제 불투명도입니다.
		 * @param BaseZOrder 처리에 사용할 기준 앞뒤 표시 순서입니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 */
		virtual void CollectDrawCommands(const Engine::FWidgetRect& AllocatedRect, float EffectiveOpacity, Int32 BaseZOrder, Engine::FWidgetDrawList& OutDrawList) const;

		// 포인터 입력 처리 확장 지점
		/**
		 * @brief 포인터 이동을 처리합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool HandlePointerMove(const Engine::FWidgetRect& AllocatedRect, const FVector2& PointerPosition);
		/**
		 * @brief 포인터 누름을 처리합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool HandlePointerDown(const Engine::FWidgetRect& AllocatedRect, const FVector2& PointerPosition);
		/**
		 * @brief 포인터 뗌을 처리합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool HandlePointerUp(const Engine::FWidgetRect& AllocatedRect, const FVector2& PointerPosition);

	private:
		/** @brief 위젯에 사용하는 가시성입니다. */
		UPROPERTY(Edit, Serialize, Category = "Appearance", Getter = GetVisibility, Setter = SetVisibility)
		Engine::ESlateVisibility mVisibility{Engine::ESlateVisibility::Visible};

		/** @brief 렌더링 불투명도입니다. */
		UPROPERTY(Edit, Serialize, Category = "Appearance", Getter = GetRenderOpacity, Setter = SetRenderOpacity)
		float mRenderOpacity{1.0f};

		/** @brief 앞뒤 표시 순서입니다. */
		UPROPERTY(Edit, Serialize, Category = "Layout", Getter = GetZOrder, Setter = SetZOrder)
		Int32 mZOrder{};

		/** @brief 앵커 데이터입니다. */
		Engine::FWidgetAnchorData mAnchorData{};
		/** @brief 부모에 접근하는 포인터입니다. */
		Engine::UWidget* mParent{};
	};

}
