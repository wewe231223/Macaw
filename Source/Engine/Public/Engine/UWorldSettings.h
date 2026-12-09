/**
 * @file
 * @brief 월드별 게임 모드와 내비게이션, 스트리밍 및 환경 설정을 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/UObject.h"
#include "Engine/ELevelTransitionMode.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"
#include "UWorldSettings.generated.h"

namespace Engine {

	// 레벨별 게임 모드 재정의, 중력, 시간 배속, 기본 전환 방식을 보관하는 월드 설정 객체
	/** @brief 월드별 게임 모드와 내비게이션, 스트리밍 및 환경 설정을 제공합니다. */
	UCLASS()
	class UWorldSettings : public CoreUObject::UObject {
		GENERATED_BODY()

	public:
		/** @brief 월드 설정을 기본 초기 상태로 구성합니다. */
		UWorldSettings();
		/** @brief 월드 설정의 수명을 종료합니다. */
		~UWorldSettings() override;

	public:
		/** @brief 대상 기본 목록을 초기 상태로 되돌립니다. */
		void ResetToDefaults();

		/**
		 * @brief 게임 모드 재정의를 반환합니다.
		 * @return 게임 모드 재정의에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetGameModeOverride() const;
		/**
		 * @brief 게임 모드 재정의를 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetGameModeOverride(const Core::FString& ClassName);

		/**
		 * @brief 기본 폰 클래스를 반환합니다.
		 * @return 기본 폰 클래스에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultPawnClass() const;
		/**
		 * @brief 기본 폰 클래스를 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultPawnClass(const Core::FString& ClassName);

		/**
		 * @brief 플레이어 컨트롤러 클래스를 반환합니다.
		 * @return 플레이어 컨트롤러 클래스에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetPlayerControllerClass() const;
		/**
		 * @brief 플레이어 컨트롤러 클래스를 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPlayerControllerClass(const Core::FString& ClassName);

		/**
		 * @brief HUD 클래스를 반환합니다.
		 * @return HUD 클래스에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetHUDClass() const;
		/**
		 * @brief HUD 클래스를 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetHUDClass(const Core::FString& ClassName);

		/**
		 * @brief 반영 게임 인스턴스 폰 선택이 필요한 시점인지 확인합니다.
		 * @return 반영 게임 인스턴스 폰 선택 조건을 만족하면 true입니다.
		 */
		bool ShouldRespectGameInstancePawnSelection() const;
		/**
		 * @brief 반영 게임 인스턴스 폰 선택을 설정합니다.
		 * @param RespectSelection 반영 선택 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetRespectGameInstancePawnSelection(bool RespectSelection);

		/**
		 * @brief 재정의 월드 중력 상태인지 확인합니다.
		 * @return 재정의 월드 중력 조건을 만족하면 true입니다.
		 */
		bool IsOverrideWorldGravity() const;
		/**
		 * @brief 재정의 월드 중력을 설정합니다.
		 * @param OverrideGravity 재정의 중력 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetOverrideWorldGravity(bool OverrideGravity);

		/**
		 * @brief 전역 중력 Z를 반환합니다.
		 * @return 전역 중력 Z입니다.
		 */
		float GetGlobalGravityZ() const;
		/**
		 * @brief 전역 중력 Z를 설정합니다.
		 * @param GravityZ 처리에 사용할 중력 Z입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetGlobalGravityZ(float GravityZ);

		/**
		 * @brief 월드 경계 검사 목록 활성화되어 있는지 확인합니다.
		 * @return 월드 경계 검사 목록 활성화되어 있으면 true입니다.
		 */
		bool IsWorldBoundsChecksEnabled() const;
		/**
		 * @brief 월드 경계 검사 목록 활성화를 설정합니다.
		 * @param Enabled 이 기능의 활성화 여부입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldBoundsChecksEnabled(bool Enabled);

		/**
		 * @brief 제거 Z를 반환합니다.
		 * @return 제거 Z입니다.
		 */
		float GetKillZ() const;
		/**
		 * @brief 제거 Z를 설정합니다.
		 * @param KillZ 처리에 사용할 제거 Z입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetKillZ(float KillZ);

		/**
		 * @brief 시간 Dilation를 반환합니다.
		 * @return 시간 Dilation입니다.
		 */
		float GetTimeDilation() const;
		/**
		 * @brief 시간 Dilation를 설정합니다.
		 * @param TimeDilation 처리에 사용할 시간 Dilation입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTimeDilation(float TimeDilation);

		/**
		 * @brief 기본 전환 모드를 반환합니다.
		 * @return 기본 전환 모드입니다.
		 */
		Engine::ELevelTransitionMode GetDefaultTransitionMode() const;
		/**
		 * @brief 기본 전환 모드를 설정합니다.
		 * @param Mode 처리에 사용할 모드입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultTransitionMode(Engine::ELevelTransitionMode Mode);

		/**
		 * @brief 기본 대상 맵을 반환합니다.
		 * @return 기본 대상 맵에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultTargetMap() const;
		/**
		 * @brief 기본 대상 맵을 설정합니다.
		 * @param ScenePath 처리에 사용할 장면 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultTargetMap(const Core::FString& ScenePath);

		/**
		 * @brief 기본 로딩 위젯을 반환합니다.
		 * @return 기본 로딩 위젯에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetDefaultLoadingWidget() const;
		/**
		 * @brief 기본 로딩 위젯을 설정합니다.
		 * @param WidgetPath 처리에 사용할 위젯 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetDefaultLoadingWidget(const Core::FString& WidgetPath);

		// 월드 파티션 설정 구조체 조회 및 일괄 반영
		/**
		 * @brief 월드 파티션 설정을 반환합니다.
		 * @return 월드 파티션 설정입니다.
		 */
		Engine::FWorldPartitionSettings GetWorldPartitionSettings() const;
		/**
		 * @brief 월드 파티션 설정을 설정합니다.
		 * @param Settings 처리에 사용할 설정입니다.
		 */
		void SetWorldPartitionSettings(const Engine::FWorldPartitionSettings& Settings);

		/**
		 * @brief 월드 파티션 활성화되어 있는지 확인합니다.
		 * @return 월드 파티션 활성화되어 있으면 true입니다.
		 */
		bool IsWorldPartitionEnabled() const;
		/**
		 * @brief 월드 파티션 활성화를 설정합니다.
		 * @param Enabled 이 기능의 활성화 여부입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionEnabled(bool Enabled);

		/**
		 * @brief 월드 파티션 격자 원점을 반환합니다.
		 * @return 월드 파티션 격자 원점에 대한 읽기 전용 참조입니다.
		 */
		const FVector& GetWorldPartitionGridOrigin() const;
		/**
		 * @brief 월드 파티션 격자 원점을 설정합니다.
		 * @param Origin 처리에 사용할 원점입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionGridOrigin(const FVector& Origin);

		/**
		 * @brief 월드 파티션 셀 크기를 반환합니다.
		 * @return 월드 파티션 셀 크기입니다.
		 */
		float GetWorldPartitionCellSize() const;
		/**
		 * @brief 월드 파티션 셀 크기를 설정합니다.
		 * @param CellSize 처리에 사용할 셀 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionCellSize(float CellSize);

		/**
		 * @brief 월드 파티션 활성화 반경을 반환합니다.
		 * @return 월드 파티션 활성화 반경입니다.
		 */
		float GetWorldPartitionActivationRange() const;
		/**
		 * @brief 월드 파티션 활성화 반경을 설정합니다.
		 * @param Range 처리에 사용할 범위입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionActivationRange(float Range);

		/**
		 * @brief 월드 파티션 로드 반경을 반환합니다.
		 * @return 월드 파티션 로드 반경입니다.
		 */
		float GetWorldPartitionLoadRange() const;
		/**
		 * @brief 월드 파티션 로드 반경을 설정합니다.
		 * @param Range 처리에 사용할 범위입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionLoadRange(float Range);

		/**
		 * @brief 월드 파티션 언로드 반경을 반환합니다.
		 * @return 월드 파티션 언로드 반경입니다.
		 */
		float GetWorldPartitionUnloadRange() const;
		/**
		 * @brief 월드 파티션 언로드 반경을 설정합니다.
		 * @param Range 처리에 사용할 범위입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionUnloadRange(float Range);

		/**
		 * @brief 월드 파티션 스트리밍 예산 밀리초를 반환합니다.
		 * @return 월드 파티션 스트리밍 예산 밀리초입니다.
		 */
		float GetWorldPartitionStreamingBudgetMs() const;
		/**
		 * @brief 월드 파티션 스트리밍 예산 밀리초를 설정합니다.
		 * @param BudgetMs 처리에 사용할 예산 밀리초입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionStreamingBudgetMs(float BudgetMs);

		/**
		 * @brief 월드 파티션 최대 동시 실행 로드 작업 목록을 반환합니다.
		 * @return 월드 파티션 최대 동시 실행 로드 작업 목록입니다.
		 */
		Int32 GetWorldPartitionMaxConcurrentLoadJobs() const;
		/**
		 * @brief 월드 파티션 최대 동시 실행 로드 작업 목록을 설정합니다.
		 * @param MaxJobs 처리에 사용할 최대 작업 목록입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetWorldPartitionMaxConcurrentLoadJobs(Int32 MaxJobs);

	private:
		/** @brief 월드 설정에 사용하는 게임 모드 재정의 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Game Mode", Getter = GetGameModeOverride, Setter = SetGameModeOverride)
		Core::FString mGameModeOverride{};

		/** @brief 월드 설정에 사용하는 기본 폰 클래스 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Game Mode", Getter = GetDefaultPawnClass, Setter = SetDefaultPawnClass)
		Core::FString mDefaultPawnClass{"ACharacter"};

		/** @brief 월드 설정에 사용하는 플레이어 컨트롤러 클래스 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Game Mode", Getter = GetPlayerControllerClass, Setter = SetPlayerControllerClass)
		Core::FString mPlayerControllerClass{"APlayerController"};

		/** @brief 월드 설정에 사용하는 HUD 클래스 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Game Mode", Getter = GetHUDClass, Setter = SetHUDClass)
		Core::FString mHUDClass{"AGameHUD"};

		/** @brief 반영 게임 인스턴스 폰 선택 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Game Mode", Getter = ShouldRespectGameInstancePawnSelection, Setter = SetRespectGameInstancePawnSelection)
		bool mRespectGameInstancePawnSelection{true};

		/** @brief 재정의 월드 중력 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "World", Getter = IsOverrideWorldGravity, Setter = SetOverrideWorldGravity)
		bool mOverrideWorldGravity{};

		/** @brief 전역 중력 Z입니다. */
		UPROPERTY(Edit, Serialize, Category = "World", Getter = GetGlobalGravityZ, Setter = SetGlobalGravityZ)
		float mGlobalGravityZ{-9.81f};

		/** @brief 월드 경계 검사 목록 활성화할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "World", Getter = IsWorldBoundsChecksEnabled, Setter = SetWorldBoundsChecksEnabled)
		bool mEnableWorldBoundsChecks{};

		/** @brief 제거 Z입니다. */
		UPROPERTY(Edit, Serialize, Category = "World", Getter = GetKillZ, Setter = SetKillZ)
		float mKillZ{-1000.0f};

		/** @brief 시간 Dilation입니다. */
		UPROPERTY(Edit, Serialize, Category = "Time", Getter = GetTimeDilation, Setter = SetTimeDilation)
		float mTimeDilation{1.0f};

		/** @brief 기본 전환 모드입니다. */
		UPROPERTY(Edit, Serialize, Category = "Level Transition", Getter = GetDefaultTransitionMode, Setter = SetDefaultTransitionMode)
		Engine::ELevelTransitionMode mDefaultTransitionMode{Engine::ELevelTransitionMode::Direct};

		/** @brief 월드 설정에 사용하는 기본 대상 맵 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Level Transition", Meta = (AssetType = "Scene", EmptyLabel = "None"), Getter = GetDefaultTargetMap, Setter = SetDefaultTargetMap)
		Core::FString mDefaultTargetMap{};

		/** @brief 월드 설정에 사용하는 기본 로딩 위젯 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Level Transition", Meta = (AssetType = "Widget", EmptyLabel = "Default Loading Screen"), Getter = GetDefaultLoadingWidget, Setter = SetDefaultLoadingWidget)
		Core::FString mDefaultLoadingWidget{};

		/** @brief 월드 파티션 활성화되어 있는지 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = IsWorldPartitionEnabled, Setter = SetWorldPartitionEnabled)
		bool mWorldPartitionEnabled{};

		/** @brief 월드 설정에 적용되는 월드 파티션 격자 원점 벡터입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionGridOrigin, Setter = SetWorldPartitionGridOrigin)
		FVector mWorldPartitionGridOrigin{};

		/** @brief 월드 파티션 셀 크기입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionCellSize, Setter = SetWorldPartitionCellSize)
		float mWorldPartitionCellSize{128.0f};

		/** @brief 월드 파티션 활성화 반경입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionActivationRange, Setter = SetWorldPartitionActivationRange)
		float mWorldPartitionActivationRange{256.0f};

		/** @brief 월드 파티션 로드 반경입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionLoadRange, Setter = SetWorldPartitionLoadRange)
		float mWorldPartitionLoadRange{384.0f};

		/** @brief 월드 파티션 언로드 반경입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionUnloadRange, Setter = SetWorldPartitionUnloadRange)
		float mWorldPartitionUnloadRange{512.0f};

		/** @brief 월드 파티션 스트리밍 예산 밀리초입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionStreamingBudgetMs, Setter = SetWorldPartitionStreamingBudgetMs)
		float mWorldPartitionStreamingBudgetMs{3.0f};

		/** @brief 월드 파티션 최대 동시 실행 로드 작업 목록입니다. */
		UPROPERTY(Edit, Serialize, Category = "World Partition", Getter = GetWorldPartitionMaxConcurrentLoadJobs, Setter = SetWorldPartitionMaxConcurrentLoadJobs)
		Int32 mWorldPartitionMaxConcurrentLoadJobs{4};
	};

}
