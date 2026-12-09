/**
 * @file
 * @brief 캔버스 슬롯 설정으로 자식 위젯을 배치합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Engine/UI/UPanelWidget.h"
#include "UCanvasPanel.generated.h"

namespace Engine {

	// 앵커와 오프셋을 사용해 자식 위젯을 자유 좌표에 배치하는 캔버스 패널
	/** @brief 캔버스 슬롯 설정으로 자식 위젯을 배치합니다. */
	UCLASS()
	class UCanvasPanel : public Engine::UPanelWidget {
		GENERATED_BODY()

	public:
		/** @brief 캔버스 패널을 기본 초기 상태로 구성합니다. */
		UCanvasPanel();
		/** @brief 캔버스 패널의 수명을 종료합니다. */
		~UCanvasPanel() override;

	public:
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
	};

}
