/**
 * @file
 * @brief 로딩 진행률과 관련 안내 정보를 화면에 표시합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/UI/UUserWidget.h"
#include "ULoadingScreenWidget.generated.h"

namespace Asset {
	class FAssetManager;
}

namespace Engine {

	class UCanvasPanel;
	class UImage;
	class UProgressBar;
	class UTextBlock;
	class UWidgetAsset;

	// 로딩창 표시 레이아웃 형태
	/** @brief 로딩 화면에서 배경과 진행 상태를 배치하는 구성을 구분합니다. */
	enum class ELoadingScreenLayout : Uint8 {
		/** @brief 전체 화면에 해당하는 로딩 화면 레이아웃입니다. */
		FullScreen,
		/** @brief 아래 오버레이에 해당하는 로딩 화면 레이아웃입니다. */
		BottomOverlay
	};

	// 맵 전환 시 진행률 프로그레스 바와 상태 문구를 표시하는 로딩 UI 위젯
	/** @brief 로딩 진행률과 관련 안내 정보를 화면에 표시합니다. */
	UCLASS()
	class ULoadingScreenWidget : public Engine::UUserWidget {
		GENERATED_BODY()

	public:
		/** @brief 로딩 화면 위젯을 기본 초기 상태로 구성합니다. */
		ULoadingScreenWidget();
		/** @brief 로딩 화면 위젯의 수명을 종료합니다. */
		~ULoadingScreenWidget() override;

	public:
		/** @brief 로딩 화면 위젯의 네이티브 Construct 동작을 처리합니다. */
		void NativeConstruct() override;
		/**
		 * @brief 로딩 화면 위젯의 네이티브 프레임 갱신 동작을 처리합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void NativeTick(float DeltaTime) override;

		/**
		 * @brief 전체 화면을 구성합니다.
		 * @param Title 처리에 사용할 제목입니다.
		 * @param Subtitle 처리에 사용할 Subtitle입니다.
		 */
		void ConfigureFullScreen(const Core::FString& Title, const Core::FString& Subtitle);
		/**
		 * @brief 아래 오버레이를 구성합니다.
		 * @param Title 처리에 사용할 제목입니다.
		 * @param Subtitle 처리에 사용할 Subtitle입니다.
		 */
		void ConfigureBottomOverlay(const Core::FString& Title, const Core::FString& Subtitle);
		/**
		 * @brief 시작 위젯 에셋을 구성합니다.
		 * @param Asset 처리에 사용할 에셋입니다.
		 * @param Assets 처리에 사용할 에셋 목록입니다.
		 * @param Title 처리에 사용할 제목입니다.
		 * @param Subtitle 처리에 사용할 Subtitle입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool ConfigureFromWidgetAsset(const Engine::UWidgetAsset* Asset, Asset::FAssetManager* Assets, const Core::FString& Title, const Core::FString& Subtitle);
		/**
		 * @brief 그리기 명령 목록을 수집합니다.
		 * @param AllocatedRect 처리에 사용할 할당됨 사각형입니다.
		 * @param EffectiveOpacity 처리에 사용할 실제 불투명도입니다.
		 * @param BaseZOrder 처리에 사용할 기준 앞뒤 표시 순서입니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 */
		void CollectDrawCommands(const Engine::FWidgetRect& AllocatedRect, float EffectiveOpacity, Int32 BaseZOrder, Engine::FWidgetDrawList& OutDrawList) const override;

		/**
		 * @brief 제목 텍스트를 설정합니다.
		 * @param Title 처리에 사용할 제목입니다.
		 */
		void SetTitleText(const Core::FString& Title);
		/**
		 * @brief 상태 텍스트를 설정합니다.
		 * @param Status 작업에서 참고할 상태입니다.
		 */
		void SetStatusText(const Core::FString& Status);
		/**
		 * @brief 진행률 진행률을 설정합니다.
		 * @param Percent 처리에 사용할 진행률입니다.
		 * @param Immediate Immediate 여부를 지정합니다.
		 */
		void SetProgressPercent(float Percent, bool Immediate);

		/**
		 * @brief Fade 출력을 시작합니다.
		 * @param DurationSeconds 처리에 사용할 지속 시간 초입니다.
		 */
		void BeginFadeOut(float DurationSeconds);
		/** @brief Immediate를 숨깁니다. */
		void HideImmediate();

		/**
		 * @brief 로딩 활성 상태인지 확인합니다.
		 * @return 로딩 활성 조건을 만족하면 true입니다.
		 */
		bool IsLoadingActive() const;
		/**
		 * @brief Fading 출력 상태인지 확인합니다.
		 * @return Fading 출력 조건을 만족하면 true입니다.
		 */
		bool IsFadingOut() const;
		/**
		 * @brief 진행 막대를 반환합니다.
		 * @return 진행 막대의 주소입니다.
		 */
		Engine::UProgressBar* GetProgressBar() const;

	private:
		/** @brief 위젯 Tree를 빌드합니다. */
		void BuildWidgetTree();
		/**
		 * @brief 레이아웃을 적용합니다.
		 * @param Layout 처리에 사용할 레이아웃입니다.
		 */
		void ApplyLayout(Engine::ELoadingScreenLayout Layout);
		/** @brief 진행률 레이블을 갱신합니다. */
		void UpdatePercentLabel();

	private:
		/** @brief 루트 캔버스에 접근하는 포인터입니다. */
		Engine::UCanvasPanel* mRootCanvas{};
		/** @brief 배경에 접근하는 포인터입니다. */
		Engine::UImage* mBackdrop{};
		/** @brief Accent 선에 접근하는 포인터입니다. */
		Engine::UImage* mAccentLine{};
		/** @brief 제목 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mTitleText{};
		/** @brief 상태 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mStatusText{};
		/** @brief 진행률 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mPercentText{};
		/** @brief 진행 막대에 접근하는 포인터입니다. */
		Engine::UProgressBar* mProgressBar{};

		// 사용자 위젯 에셋으로 교체했을 때 소유하는 런타임 위젯 인스턴스
		/** @brief 로딩 화면 위젯에서 수명을 관리하는 Custom 위젯 객체입니다. */
		std::unique_ptr<Engine::UUserWidget> mCustomWidget{};
		/** @brief 활성 제목 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mActiveTitleText{};
		/** @brief 활성 상태 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mActiveStatusText{};
		/** @brief 활성 진행률 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mActivePercentText{};
		/** @brief 활성 진행 막대에 접근하는 포인터입니다. */
		Engine::UProgressBar* mActiveProgressBar{};

		/** @brief 레이아웃입니다. */
		Engine::ELoadingScreenLayout mLayout{Engine::ELoadingScreenLayout::FullScreen};
		/** @brief 활성 여부를 나타냅니다. */
		bool mActive{};
		/** @brief Fading 출력 여부를 나타냅니다. */
		bool mFadingOut{};
		/** @brief Fade 지속 시간입니다. */
		float mFadeDuration{0.25f};
		/** @brief Fade Elapsed입니다. */
		float mFadeElapsed{};
	};

}
