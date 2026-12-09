/**
 * @file
 * @brief 플레이어가 볼륨과 겹치면 설정에 따라 다음 레벨로 전환합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/AActor.h"
#include "Engine/Component/UPrimitiveComponent.h"
#include "Engine/ELevelTransitionMode.h"
#include "ALevelTransitionVolume.generated.h"

namespace Engine {

	class UBoxComponent;

	// 오버랩 시 다른 레벨이나 중간 전환 맵으로 이동을 요청하는 트리거 볼륨 액터
	/** @brief 플레이어가 볼륨과 겹치면 설정에 따라 다음 레벨로 전환합니다. */
	UCLASS()
	class ALevelTransitionVolume final : public Engine::AActor {
		GENERATED_BODY()

	public:
		/** @brief 레벨 전환 볼륨을 기본 초기 상태로 구성합니다. */
		ALevelTransitionVolume();
		/** @brief 레벨 전환 볼륨의 수명을 종료합니다. */
		~ALevelTransitionVolume() override;

	public:
		bool InitializeDefaultComponents() override;
		void BeginPlay() override;
		void EndPlay() override;

		/**
		 * @brief 전환 모드를 반환합니다.
		 * @return 전환 모드입니다.
		 */
		Engine::ELevelTransitionMode GetTransitionMode() const;
		/**
		 * @brief 전환 모드를 설정합니다.
		 * @param Mode 처리에 사용할 모드입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTransitionMode(Engine::ELevelTransitionMode Mode);

		/**
		 * @brief 대상 장면 경로를 반환합니다.
		 * @return 대상 장면 경로에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetTargetScenePath() const;
		/**
		 * @brief 대상 장면 경로를 설정합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetScenePath(const Core::FString& Path);

		/**
		 * @brief 대상 플레이어 시작점 태그를 반환합니다.
		 * @return 대상 플레이어 시작점 태그에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetTargetPlayerStartTag() const;
		/**
		 * @brief 대상 플레이어 시작점 태그를 설정합니다.
		 * @param Tag 처리에 사용할 태그입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetPlayerStartTag(const Core::FString& Tag);

		/**
		 * @brief 폰 전용 상태인지 확인합니다.
		 * @return 폰 전용 조건을 만족하면 true입니다.
		 */
		bool IsPawnOnly() const;
		/**
		 * @brief 폰 전용을 설정합니다.
		 * @param PawnOnly 폰 전용 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPawnOnly(bool PawnOnly);

		/**
		 * @brief 전환 활성화되어 있는지 확인합니다.
		 * @return 전환 활성화되어 있으면 true입니다.
		 */
		bool IsTransitionEnabled() const;
		/**
		 * @brief 전환 활성화를 설정합니다.
		 * @param Enabled 이 기능의 활성화 여부입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTransitionEnabled(bool Enabled);

		/**
		 * @brief 로딩 위젯 에셋 경로를 반환합니다.
		 * @return 로딩 위젯 에셋 경로에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetLoadingWidgetAssetPath() const;
		/**
		 * @brief 로딩 위젯 에셋 경로를 설정합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetLoadingWidgetAssetPath(const Core::FString& Path);

		/**
		 * @brief 트리거 상자를 반환합니다.
		 * @return 트리거 상자의 주소입니다.
		 */
		Engine::UBoxComponent* GetTriggerBox() const;

	private:
		/**
		 * @brief 시작 겹침을 처리합니다.
		 * @param OverlappedComponent 처리에 사용할 Overlapped 컴포넌트입니다.
		 * @param OtherActor 처리에 사용할 비교 대상 액터입니다.
		 * @param OtherComponent 처리에 사용할 비교 대상 컴포넌트입니다.
		 */
		void HandleBeginOverlap(Engine::UPrimitiveComponent* OverlappedComponent, Engine::AActor* OtherActor, Engine::UPrimitiveComponent* OtherComponent);

	private:
		// 바로 이동, 로딩창 이동, 중간 맵 이동 중 선택
		/** @brief 전환 모드입니다. */
		UPROPERTY(Edit, Serialize, Category = "Transition", Getter = GetTransitionMode, Setter = SetTransitionMode)
		Engine::ELevelTransitionMode mTransitionMode{Engine::ELevelTransitionMode::Direct};

		/** @brief 레벨 전환 볼륨에 사용하는 대상 장면 경로 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Transition", Meta = (AssetType = "Scene", EmptyLabel = "None"), Getter = GetTargetScenePath, Setter = SetTargetScenePath)
		Core::FString mTargetScenePath{};

		/** @brief 레벨 전환 볼륨에 사용하는 대상 플레이어 시작점 태그 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Transition", Getter = GetTargetPlayerStartTag, Setter = SetTargetPlayerStartTag)
		Core::FString mTargetPlayerStartTag{};

		/** @brief 폰 전용 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Transition", Getter = IsPawnOnly, Setter = SetPawnOnly)
		bool mPawnOnly{true};

		/** @brief 활성화되어 있는지 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Transition", Getter = IsTransitionEnabled, Setter = SetTransitionEnabled)
		bool mEnabled{true};

		/** @brief 레벨 전환 볼륨에 사용하는 로딩 위젯 에셋 경로 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Loading UI", Meta = (AssetType = "Widget", EmptyLabel = "Default Loading Screen"), Getter = GetLoadingWidgetAssetPath, Setter = SetLoadingWidgetAssetPath)
		Core::FString mLoadingWidgetAssetPath{};

		/** @brief 겹침 핸들입니다. */
		CoreUObject::FDelegateHandle mOverlapHandle{};
		/** @brief Triggered 여부를 나타냅니다. */
		bool mTriggered{};
	};

}
