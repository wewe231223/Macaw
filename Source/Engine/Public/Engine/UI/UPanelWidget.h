/**
 * @file
 * @brief 자식 위젯을 소유하고 레이아웃과 그리기를 전달합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/UI/UWidget.h"

#include <memory>

#include "UPanelWidget.generated.h"

namespace Engine {

	// 여러 자식 위젯을 소유하고 계층을 구성하는 추상 패널 위젯
	/** @brief 자식 위젯을 소유하고 레이아웃과 그리기를 전달합니다. */
	UCLASS(Abstract)
	class UPanelWidget : public Engine::UWidget {
		GENERATED_BODY()

	public:
		/** @brief 패널 위젯을 기본 초기 상태로 구성합니다. */
		UPanelWidget();
		/** @brief 패널 위젯의 수명을 종료합니다. */
		~UPanelWidget() override;

	public:
		/**
		 * @brief 자식을 추가합니다.
		 * @param Child 소유권을 전달할 자식 객체입니다.
		 * @return 추가 자식의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::UWidget* AddChild(std::unique_ptr<Engine::UWidget> Child);
		/**
		 * @brief 자식을 제거합니다.
		 * @param Child 처리에 사용할 자식입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RemoveChild(Engine::UWidget* Child);
		/** @brief 자식 목록을 비웁니다. */
		void ClearChildren();

		/**
		 * @brief 자식 목록을 반환합니다.
		 * @return 자식 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TArray<std::unique_ptr<Engine::UWidget>>& GetChildren() const;
		/**
		 * @brief 자식 목록 개수를 반환합니다.
		 * @return 자식 목록 개수입니다.
		 */
		Index_t GetChildrenCount() const;

		/**
		 * @brief 패널 위젯의 네이티브 프레임 갱신 동작을 처리합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void NativeTick(float DeltaTime) override;

	protected:
		/** @brief 패널 위젯에서 사용하는 자식 목록입니다. */
		Core::TArray<std::unique_ptr<Engine::UWidget>> mChildren{};
	};

}
