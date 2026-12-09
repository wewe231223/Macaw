/**
 * @file
 * @brief 레벨 전환 중 로딩 화면과 진행률 표시를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/LoadingStatus.h"
#include "Core/Math/FVector2.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/Subsystem/UGameInstanceSubsystem.h"

#include <memory>

#include "ULoadingScreenSubsystem.generated.h"

namespace Asset {
	class FAssetManager;
}

namespace Engine {

	class ULoadingScreenWidget;
	struct FWidgetDrawList;

	// 게임 인스턴스 수명 동안 로딩창 위젯과 진행률 수신을 관리하는 서브시스템
	/** @brief 레벨 전환 중 로딩 화면과 진행률 표시를 관리합니다. */
	UCLASS()
	class ULoadingScreenSubsystem final : public Engine::UGameInstanceSubsystem, public Core::LoadingStatus::ISink {
		GENERATED_BODY()

	public:
		/** @brief 로딩 화면 서브시스템을 기본 초기 상태로 구성합니다. */
		ULoadingScreenSubsystem();
		/** @brief 로딩 화면 서브시스템의 수명을 종료합니다. */
		~ULoadingScreenSubsystem() override;

	public:
		void Initialize() override;
		void Deinitialize() override;
		/**
		 * @brief 프레임 동안 경과한 시간을 반영하여 상태를 갱신합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void Tick(float DeltaTime) override;

		// 로딩 상태 수신 인터페이스 구현
		void OnStage(std::string_view Stage, float Progress) override;
		void OnFile(std::string_view Action, const std::filesystem::path& File) override;

		/**
		 * @brief 전체 화면 로딩을 시작합니다.
		 * @param Title 처리에 사용할 제목입니다.
		 * @param Subtitle 처리에 사용할 Subtitle입니다.
		 */
		void BeginFullScreenLoading(const Core::FString& Title, const Core::FString& Subtitle);
		/**
		 * @brief 로딩 포함 에셋을 시작합니다.
		 * @param Assets 처리에 사용할 에셋 목록입니다.
		 * @param WidgetAssetPath 처리에 사용할 위젯 에셋 경로입니다.
		 * @param Title 처리에 사용할 제목입니다.
		 * @param Subtitle 처리에 사용할 Subtitle입니다.
		 */
		void BeginLoadingWithAsset(Asset::FAssetManager* Assets, const Core::FString& WidgetAssetPath, const Core::FString& Title, const Core::FString& Subtitle);
		/**
		 * @brief 로딩 진행률을 설정합니다.
		 * @param Percent 처리에 사용할 진행률입니다.
		 * @param StatusText 작업에서 참고할 상태 텍스트입니다.
		 * @param Immediate Immediate 여부를 지정합니다.
		 */
		void SetLoadingProgress(float Percent, const Core::FString& StatusText, bool Immediate);
		/**
		 * @brief 진행률 범위를 설정합니다.
		 * @param RangeMin 처리에 사용할 범위 최소입니다.
		 * @param RangeMax 처리에 사용할 범위 최대입니다.
		 */
		void SetProgressRange(float RangeMin, float RangeMax);

		/** @brief 로딩 상태 Sink를 연결합니다. */
		void AttachLoadingStatusSink();
		/** @brief 로딩 상태 Sink를 분리합니다. */
		void DetachLoadingStatusSink();

		/**
		 * @brief 로딩 포함 Fade를 완료합니다.
		 * @param FadeDurationSeconds 처리에 사용할 Fade 지속 시간 초입니다.
		 */
		void FinishLoadingWithFade(float FadeDurationSeconds = 0.25f);
		/** @brief 로딩 Immediate를 숨깁니다. */
		void HideLoadingImmediate();

		/**
		 * @brief 로딩 화면 표시 상태인지 확인합니다.
		 * @return 로딩 화면 표시 조건을 만족하면 true입니다.
		 */
		bool IsLoadingScreenVisible() const;
		/**
		 * @brief 로딩 위젯을 반환합니다.
		 * @return 로딩 위젯의 주소입니다.
		 */
		Engine::ULoadingScreenWidget* GetLoadingWidget() const;

		// 활성 로딩창 위젯을 최상단 ZOrder로 드로우 리스트에 수집
		/**
		 * @brief 로딩 그리기 명령 목록을 수집합니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 * @param ViewportSize 처리에 사용할 뷰포트 크기입니다.
		 */
		void CollectLoadingDrawCommands(Engine::FWidgetDrawList& OutDrawList, const FVector2& ViewportSize) const;

	private:
		/** @brief 로딩 화면 서브시스템에서 수명을 관리하는 로딩 위젯 객체입니다. */
		std::unique_ptr<Engine::ULoadingScreenWidget> mLoadingWidget{};
		/** @brief 진행률 범위 최소입니다. */
		float mProgressRangeMin{0.35f};
		/** @brief 진행률 범위 최대입니다. */
		float mProgressRangeMax{0.92f};
		/** @brief 출력 장치 Attached 여부를 나타냅니다. */
		bool mSinkAttached{};
	};

}
