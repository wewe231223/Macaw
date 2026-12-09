/**
 * @file
 * @brief 컴포넌트 방향을 보여 주는 화살표의 화면 표시를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/Component/UShapeComponent.h"
#include "UArrowComponent.generated.h"

namespace Engine {

	// 에디터 뷰포트에서 액터의 전방 방향을 화살표 선분으로 표시하는 컴포넌트
	/** @brief 컴포넌트 방향을 보여 주는 화살표의 화면 표시를 관리합니다. */
	UCLASS()
	class UArrowComponent : public Engine::UShapeComponent {
		GENERATED_BODY()

	public:
		/** @brief 화살표 컴포넌트를 기본 초기 상태로 구성합니다. */
		UArrowComponent();
		/** @brief 화살표 컴포넌트의 수명을 종료합니다. */
		~UArrowComponent() override;

	public:
		FBox CalcLocalBounds() const override;

		/**
		 * @brief 화살표 길이를 반환합니다.
		 * @return 화살표 길이입니다.
		 */
		float GetArrowLength() const;
		/**
		 * @brief 화살표 길이를 설정합니다.
		 * @param Length 처리에 사용할 길이입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetArrowLength(float Length);

		/**
		 * @brief 화살표 크기를 반환합니다.
		 * @return 화살표 크기입니다.
		 */
		float GetArrowSize() const;
		/**
		 * @brief 화살표 크기를 설정합니다.
		 * @param Size 처리에 사용할 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetArrowSize(float Size);

		/**
		 * @brief 화살표 머리 크기를 반환합니다.
		 * @return 화살표 머리 크기입니다.
		 */
		float GetArrowHeadSize() const;
		/**
		 * @brief 화살표 머리 크기를 설정합니다.
		 * @param HeadSize 처리에 사용할 머리 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetArrowHeadSize(float HeadSize);

	protected:
		void DrawShape(Engine::FPrimitiveDrawInterface& DrawInterface, const FVector& Color, float Opacity) const override;
		void UpdateBodySetup(PhysicsRuntime::FKAggregateGeom& Geometry) const override;

	private:
		/** @brief 화살표 길이입니다. */
		UPROPERTY(Edit, Serialize, Category = "Arrow", Getter = GetArrowLength, Setter = SetArrowLength)
		float mArrowLength{1.0f};

		/** @brief 화살표 크기입니다. */
		UPROPERTY(Edit, Serialize, Category = "Arrow", Getter = GetArrowSize, Setter = SetArrowSize)
		float mArrowSize{1.0f};

		/** @brief 화살표 머리 크기입니다. */
		UPROPERTY(Edit, Serialize, Category = "Arrow", Getter = GetArrowHeadSize, Setter = SetArrowHeadSize)
		float mArrowHeadSize{0.25f};
	};

}
