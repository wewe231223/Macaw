/**
 * @file
 * @brief 진행률, 채우기 방향 및 브러시를 사용해 진행 막대를 표시합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector4.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/UI/EProgressBarFillType.h"
#include "Engine/UI/UWidget.h"
#include "UProgressBar.generated.h"

namespace Engine {

	// 진행 비율을 막대 형태로 시각화하는 프로그레스 바 위젯
	/** @brief 진행률, 채우기 방향 및 브러시를 사용해 진행 막대를 표시합니다. */
	UCLASS()
	class UProgressBar : public Engine::UWidget {
		GENERATED_BODY()

	public:
		/** @brief 진행 막대를 기본 초기 상태로 구성합니다. */
		UProgressBar();
		/** @brief 진행 막대의 수명을 종료합니다. */
		~UProgressBar() override;

	public:
		/**
		 * @brief 진행률을 반환합니다.
		 * @return 진행률입니다.
		 */
		float GetPercent() const;
		/**
		 * @brief 진행률을 설정합니다.
		 * @param Percent 처리에 사용할 진행률입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPercent(float Percent);

		// 보간 목표 비율을 지정해 프레임마다 부드럽게 추적
		/**
		 * @brief 대상 진행률을 반환합니다.
		 * @return 대상 진행률입니다.
		 */
		float GetTargetPercent() const;
		/**
		 * @brief 대상 진행률을 설정합니다.
		 * @param Percent 처리에 사용할 진행률입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetPercent(float Percent);

		// 보간 없이 표시 비율과 목표 비율을 즉시 설정
		/**
		 * @brief 진행률 Immediate를 설정합니다.
		 * @param Percent 처리에 사용할 진행률입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPercentImmediate(float Percent);

		/**
		 * @brief 채우기 타입을 반환합니다.
		 * @return 채우기 타입입니다.
		 */
		Engine::EProgressBarFillType GetFillType() const;
		/**
		 * @brief 채우기 타입을 설정합니다.
		 * @param FillType 처리에 사용할 채우기 타입입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetFillType(Engine::EProgressBarFillType FillType);

		/**
		 * @brief 평활화 Interp 속력을 반환합니다.
		 * @return 평활화 Interp 속력입니다.
		 */
		float GetSmoothInterpSpeed() const;
		/**
		 * @brief 평활화 Interp 속력을 설정합니다.
		 * @param Speed 처리에 사용할 속력입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetSmoothInterpSpeed(float Speed);

		/**
		 * @brief 배경 색상을 반환합니다.
		 * @return 배경 색상에 대한 읽기 전용 참조입니다.
		 */
		const FVector4& GetBackgroundColor() const;
		/**
		 * @brief 배경 색상을 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetBackgroundColor(const FVector4& Color);

		/**
		 * @brief 채우기 색상을 반환합니다.
		 * @return 채우기 색상에 대한 읽기 전용 참조입니다.
		 */
		const FVector4& GetFillColor() const;
		/**
		 * @brief 채우기 색상을 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetFillColor(const FVector4& Color);

		/**
		 * @brief 테두리 색상을 반환합니다.
		 * @return 테두리 색상에 대한 읽기 전용 참조입니다.
		 */
		const FVector4& GetBorderColor() const;
		/**
		 * @brief 테두리 색상을 설정합니다.
		 * @param Color 처리에 사용할 색상입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetBorderColor(const FVector4& Color);

		/**
		 * @brief 테두리 두께를 반환합니다.
		 * @return 테두리 두께입니다.
		 */
		float GetBorderThickness() const;
		/**
		 * @brief 테두리 두께를 설정합니다.
		 * @param Thickness 처리에 사용할 두께입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetBorderThickness(float Thickness);

		/**
		 * @brief 진행 막대의 네이티브 프레임 갱신 동작을 처리합니다.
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

	private:
		/** @brief 진행 막대에 사용하는 진행률입니다. */
		UPROPERTY(Edit, Serialize, Category = "Progress", Getter = GetPercent, Setter = SetPercent)
		float mPercent{};

		/** @brief 채우기 타입입니다. */
		UPROPERTY(Edit, Serialize, Category = "Progress", Getter = GetFillType, Setter = SetFillType)
		Engine::EProgressBarFillType mFillType{Engine::EProgressBarFillType::LeftToRight};

		/** @brief 평활화 Interp 속력입니다. */
		UPROPERTY(Edit, Serialize, Category = "Progress", Getter = GetSmoothInterpSpeed, Setter = SetSmoothInterpSpeed)
		float mSmoothInterpSpeed{8.0f};

		/** @brief 테두리 두께입니다. */
		UPROPERTY(Edit, Serialize, Category = "Appearance", Getter = GetBorderThickness, Setter = SetBorderThickness)
		float mBorderThickness{2.0f};

		/** @brief 대상 진행률입니다. */
		float mTargetPercent{};
		/** @brief 배경 색상입니다. */
		FVector4 mBackgroundColor{0.10f, 0.12f, 0.16f, 0.92f};
		/** @brief 채우기 색상입니다. */
		FVector4 mFillColor{0.20f, 0.72f, 0.95f, 1.0f};
		/** @brief 테두리 색상입니다. */
		FVector4 mBorderColor{0.35f, 0.45f, 0.58f, 0.95f};
	};

}
