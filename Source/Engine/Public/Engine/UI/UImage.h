/**
 * @file
 * @brief 이미지 브러시와 색조를 사용해 텍스처를 표시합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector4.h"
#include "Core/ReflectionMacros.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/UI/UWidget.h"
#include "UImage.generated.h"

namespace Asset {
	class UTexture2D;
}

namespace Engine {

	// 단색 사각형 또는 텍스처를 그리는 이미지 위젯
	/** @brief 이미지 브러시와 색조를 사용해 텍스처를 표시합니다. */
	UCLASS()
	class UImage : public Engine::UWidget {
		GENERATED_BODY()

	public:
		/** @brief 이미지를 기본 초기 상태로 구성합니다. */
		UImage();
		/** @brief 이미지의 수명을 종료합니다. */
		~UImage() override;

	public:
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
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처의 주소입니다.
		 */
		Asset::UTexture2D* GetTexture() const;
		/**
		 * @brief 텍스처를 설정합니다.
		 * @param Texture 처리에 사용할 텍스처입니다.
		 */
		void SetTexture(Asset::UTexture2D* Texture);

		/**
		 * @brief UV 사각형을 반환합니다.
		 * @return UV 사각형에 대한 읽기 전용 참조입니다.
		 */
		const FVector4& GetUVRect() const;
		/**
		 * @brief UV 사각형을 설정합니다.
		 * @param UVRect 샘플링할 텍스처 UV 좌표 범위입니다.
		 */
		void SetUVRect(const FVector4& UVRect);

		/**
		 * @brief 그리기 명령 목록을 수집합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param EffectiveOpacity 처리에 사용할 실제 불투명도입니다.
		 * @param BaseZOrder 처리에 사용할 기준 앞뒤 표시 순서입니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 */
		void CollectDrawCommands(const Engine::FWidgetRect& AllocatedRect, float EffectiveOpacity, Int32 BaseZOrder, Engine::FWidgetDrawList& OutDrawList) const override;

	private:
		/** @brief 색상 및 불투명도입니다. */
		FVector4 mColorAndOpacity{1.0f, 1.0f, 1.0f, 1.0f};
		/** @brief UV 사각형입니다. */
		FVector4 mUVRect{0.0f, 0.0f, 1.0f, 1.0f};
		/** @brief 텍스처 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Asset::UTexture2D> mTexture{};
	};

}
