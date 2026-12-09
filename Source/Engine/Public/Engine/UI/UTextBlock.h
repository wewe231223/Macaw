/**
 * @file
 * @brief 텍스트, 글꼴 크기 및 색상으로 게임 UI의 글자를 그립니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector4.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/UI/UWidget.h"
#include "UTextBlock.generated.h"

namespace Engine {

	// 화면에 문자열을 출력하는 텍스트 위젯
	/** @brief 텍스트, 글꼴 크기 및 색상으로 게임 UI의 글자를 그립니다. */
	UCLASS()
	class UTextBlock : public Engine::UWidget {
		GENERATED_BODY()

	public:
		/** @brief 텍스트 블록을 기본 초기 상태로 구성합니다. */
		UTextBlock();
		/** @brief 텍스트 블록의 수명을 종료합니다. */
		~UTextBlock() override;

	public:
		/**
		 * @brief 텍스트를 반환합니다.
		 * @return 텍스트에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetText() const;
		/**
		 * @brief 텍스트를 설정합니다.
		 * @param Text 처리에 사용할 텍스트입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetText(const Core::FString& Text);

		/**
		 * @brief 글꼴 크기를 반환합니다.
		 * @return 글꼴 크기입니다.
		 */
		float GetFontSize() const;
		/**
		 * @brief 글꼴 크기를 설정합니다.
		 * @param FontSize 처리에 사용할 글꼴 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetFontSize(float FontSize);

		/**
		 * @brief 색상 및 불투명도를 반환합니다.
		 * @return 색상 및 불투명도에 대한 읽기 전용 참조입니다.
		 */
		const FVector4& GetColorAndOpacity() const;
		/**
		 * @brief 색상 및 불투명도를 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetColorAndOpacity(const FVector4& Color);

		/**
		 * @brief 가로 정렬을 반환합니다.
		 * @return 가로 정렬입니다.
		 */
		Engine::EWidgetHorizontalAlignment GetHorizontalAlignment() const;
		/**
		 * @brief 가로 정렬을 설정합니다.
		 * @param Alignment 처리에 사용할 정렬입니다.
		 */
		void SetHorizontalAlignment(Engine::EWidgetHorizontalAlignment Alignment);

		/**
		 * @brief 세로 정렬을 반환합니다.
		 * @return 세로 정렬입니다.
		 */
		Engine::EWidgetVerticalAlignment GetVerticalAlignment() const;
		/**
		 * @brief 세로 정렬을 설정합니다.
		 * @param Alignment 처리에 사용할 정렬입니다.
		 */
		void SetVerticalAlignment(Engine::EWidgetVerticalAlignment Alignment);

		/**
		 * @brief 그리기 명령 목록을 수집합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param EffectiveOpacity 처리에 사용할 실제 불투명도입니다.
		 * @param BaseZOrder 처리에 사용할 기준 앞뒤 표시 순서입니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 */
		void CollectDrawCommands(const Engine::FWidgetRect& AllocatedRect, float EffectiveOpacity, Int32 BaseZOrder, Engine::FWidgetDrawList& OutDrawList) const override;

	private:
		/** @brief 텍스트 블록에 사용하는 텍스트 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Content", Getter = GetText, Setter = SetText)
		Core::FString mText{};

		/** @brief 글꼴 크기입니다. */
		UPROPERTY(Edit, Serialize, Category = "Appearance", Getter = GetFontSize, Setter = SetFontSize)
		float mFontSize{24.0f};

		/** @brief 색상 및 불투명도입니다. */
		FVector4 mColorAndOpacity{1.0f, 1.0f, 1.0f, 1.0f};
		/** @brief 가로 정렬입니다. */
		Engine::EWidgetHorizontalAlignment mHorizontalAlignment{Engine::EWidgetHorizontalAlignment::Left};
		/** @brief 세로 정렬입니다. */
		Engine::EWidgetVerticalAlignment mVerticalAlignment{Engine::EWidgetVerticalAlignment::Center};
	};

}
