/**
 * @file
 * @brief 스트리밍 소스 주변 셀의 로딩, 활성화 및 언로딩을 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/Subsystem/UWorldSubsystem.h"
#include "Engine/WorldPartition/FCellLoadJob.h"
#include "Engine/WorldPartition/FWorldPartitionGrid.h"
#include "Engine/WorldPartition/FWorldPartitionManifest.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"

#include <filesystem>
#include <memory>

#include "UWorldPartitionSubsystem.generated.h"

namespace Engine {

	class ULevel;

	// 런타임 셀의 로드·활성화·제거 상태 머신과 스트리밍 작업을 관리하는 월드 서브시스템
	/** @brief 스트리밍 소스 주변 셀의 로딩, 활성화 및 언로딩을 관리합니다. */
	UCLASS()
	class UWorldPartitionSubsystem final : public Engine::UWorldSubsystem {
		GENERATED_BODY()

	public:
		// 런타임에 각 셀의 현재 상태와 로딩 작업을 추적하는 레코드
		/** @brief 메타데이터와 비동기 작업 및 활성 액터를 연결하는 런타임 셀입니다. */
		struct FRuntimeCell {
			/** @brief 셀 좌표와 파일 경로, 액터 경계를 담은 빌드 시점 메타데이터입니다. */
			Engine::FWorldPartitionCellDesc mDesc{};
			/** @brief 셀의 현재 로드 또는 활성화 단계입니다. */
			Engine::EWorldPartitionCellState mState{Engine::EWorldPartitionCellState::Unloaded};
			/** @brief 현재 스트리밍 소스들을 기준으로 결정한 셀의 목표 상태입니다. */
			Engine::EWorldPartitionCellState mDesiredState{Engine::EWorldPartitionCellState::Unloaded};
			/** @brief 월드에 등록된 활성 셀 레벨의 비소유 주소입니다. */
			Engine::ULevel* mLoadedLevel{};
			/** @brief 로딩을 마쳤으며 월드에 등록하기 전인 셀 레벨의 소유 객체입니다. */
			std::unique_ptr<Engine::ULevel> mStagedLevel{};
			/** @brief 런타임 셀에서 수명을 관리하는 로드 작업 객체입니다. */
			std::unique_ptr<Engine::FCellLoadJob> mLoadJob{};
			/** @brief 마지막 스트리밍 평가의 소스 거리 제곱입니다. */
			float mLastDistanceSquared{};
			/** @brief 로드 진행률입니다. */
			float mLoadProgress{};
			/** @brief 런타임 셀에 사용하는 오류 문자열입니다. */
			Core::FString mError{};
			/** @brief 거리 평가와 별개로 이 셀을 강제로 로드할지 나타냅니다. */
			bool mForcedLoaded{};
			/** @brief 거리 평가와 별개로 이 셀을 강제로 언로드할지 나타냅니다. */
			bool mForcedUnloaded{};
		};

		// 디버그 패널과 성능 확인에 사용하는 런타임 스트리밍 통계
		/** @brief 셀 스트리밍 단계별 현재 집계값을 담습니다. */
		struct FRuntimeStats {
			/** @brief 등록된 전체 셀 수입니다. */
			Uint32 mTotalCells{};
			/** @brief 로드하지 않은 셀 수입니다. */
			Uint32 mUnloadedCells{};
			/** @brief 로딩 중인 셀 수입니다. */
			Uint32 mLoadingCells{};
			/** @brief 로드를 마치고 활성화 대기 중인 셀 수입니다. */
			Uint32 mLoadedCells{};
			/** @brief 월드에 등록되는 중인 셀 수입니다. */
			Uint32 mActivatingCells{};
			/** @brief 월드에 등록된 활성 셀 수입니다. */
			Uint32 mActivatedCells{};
			/** @brief 비활성화 중인 셀 수입니다. */
			Uint32 mDeactivatingCells{};
			/** @brief 레벨 리소스를 해제하는 중인 셀 수입니다. */
			Uint32 mUnloadingCells{};
			/** @brief 로드 또는 상태 전환에 실패한 셀 수입니다. */
			Uint32 mFailedCells{};
			/** @brief 활성 셀에 속한 액터의 총수입니다. */
			Uint32 mActiveActors{};
			/** @brief 완료를 기다리는 작업 수입니다. */
			Uint32 mPendingJobs{};
			/** @brief 가장 최근 스트리밍 갱신에 걸린 시간입니다. 단위는 밀리초입니다. */
			float mLastStreamingTimeMs{};
		};

	public:
		/** @brief 월드 파티션 서브시스템을 기본 초기 상태로 구성합니다. */
		UWorldPartitionSubsystem();
		/** @brief 월드 파티션 서브시스템의 수명을 종료합니다. */
		~UWorldPartitionSubsystem() override;

	public:
		void Initialize() override;
		void Deinitialize() override;
		/**
		 * @brief 프레임 동안 경과한 시간을 반영하여 상태를 갱신합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void Tick(float DeltaTime) override;

		// 빌드된 Manifest 파일로 런타임 격자와 셀 메타데이터를 초기화
		/**
		 * @brief 매니페스트를 읽고 기존 런타임 셀과 격자를 새 구성으로 바꿉니다.
		 * @param ManifestPath 월드 파티션 빌드가 생성한 매니페스트 파일 경로입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool InitializeFromManifest(const std::filesystem::path& ManifestPath, Core::FString& OutError);

		// 시작 위치나 텔레포트 목적지 주변의 필수 셀을 먼저 활성화해 충돌체를 확보
		/**
		 * @brief 지정 위치의 활성화 반경 안에 있는 셀을 동기 로드하고 가능하면 월드에 등록합니다.
		 * @param Position 처리에 사용할 위치입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool LoadInitialCellsAtPosition(const FVector& Position, Core::FString& OutError);

		// 목적지 위치 주변 셀을 동기 준비해 텔레포트 직후 낙하를 방지
		/**
		 * @brief 목적지에 임시 스트리밍 소스를 추가해 주변 셀을 동기 준비한 뒤 소스를 제거합니다.
		 * @param TargetLocation 처리에 사용할 대상 위치입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool PrepareLocationForTeleport(const FVector& TargetLocation, Core::FString& OutError);

		// 지정 위치의 활성화 반경 내 셀 중 현재 활성화된 개수를 조회
		/**
		 * @brief 지정 위치의 활성화 반경에서 필요한 셀 수와 활성화된 셀 수를 집계합니다.
		 * @param TargetLocation 처리에 사용할 대상 위치입니다.
		 * @param OutActivatedCount 조회를 마친 시점에 활성화된 셀 수를 돌려받습니다.
		 * @param OutRequiredCount 지정 위치의 활성화 반경에 포함된 전체 셀 수를 돌려받습니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool QueryActivationProgressAtPosition(const FVector& TargetLocation, Uint32& OutActivatedCount, Uint32& OutRequiredCount) const;

		// 매 프레임 스트리밍 소스 기준 셀 로드·활성화·비활성화·언로드를 갱신
		/**
		 * @brief 스트리밍을 갱신합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		void UpdateStreaming(float DeltaTime);

		/**
		 * @brief 파티션 활성 상태인지 확인합니다.
		 * @return 파티션 활성 조건을 만족하면 true입니다.
		 */
		bool IsPartitionActive() const;
		/**
		 * @brief 스트리밍 일시 정지 상태인지 확인합니다.
		 * @return 스트리밍 일시 정지 조건을 만족하면 true입니다.
		 */
		bool IsStreamingPaused() const;
		/**
		 * @brief 스트리밍 일시 정지를 설정합니다.
		 * @param Paused 일시 정지 여부를 지정합니다.
		 */
		void SetStreamingPaused(bool Paused);

		/**
		 * @brief 스트리밍 소스를 추가합니다.
		 * @param Source 처리에 사용할 소스입니다.
		 */
		void AddStreamingSource(const Engine::FStreamingSource& Source);
		/**
		 * @brief 스트리밍 소스를 제거합니다.
		 * @param Name 작업 대상의 이름입니다.
		 */
		void RemoveStreamingSource(const Core::FString& Name);

		/**
		 * @brief 셀에 강제 로드 상태를 설정하고 다음 스트리밍 갱신에서 로드를 요청합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool ForceLoadCell(const Engine::FCellIndex& Index);
		/**
		 * @brief 셀에 강제 언로드 상태를 설정합니다. 요청에 따라 플레이어가 있는 셀의 강제 언로드를 허용합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @param AllowPlayerCell 플레이어 셀을 허용할지 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool ForceUnloadCell(const Engine::FCellIndex& Index, bool AllowPlayerCell = false);
		/**
		 * @brief 셀 재정의목록을 비웁니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 */
		void ClearCellOverrides(const Engine::FCellIndex& Index);

		/**
		 * @brief 런타임 통계를 반환합니다.
		 * @return 런타임 통계입니다.
		 */
		Engine::UWorldPartitionSubsystem::FRuntimeStats GetRuntimeStats() const;
		/**
		 * @brief 매니페스트를 반환합니다.
		 * @return 매니페스트에 대한 읽기 전용 참조입니다.
		 */
		const Engine::FWorldPartitionManifest& GetManifest() const;
		/**
		 * @brief 격자를 반환합니다.
		 * @return 격자에 대한 읽기 전용 참조입니다.
		 */
		const Engine::FWorldPartitionGrid& GetGrid() const;
		/**
		 * @brief 런타임 셀 목록을 반환합니다.
		 * @return 런타임 셀 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TMap<Engine::FCellIndex, Engine::UWorldPartitionSubsystem::FRuntimeCell, Engine::FCellIndexHash>& GetRuntimeCells() const;
		/**
		 * @brief 스트리밍 소스 목록을 반환합니다.
		 * @return 스트리밍 소스 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TArray<Engine::FStreamingSource>& GetStreamingSources() const;

	private:
		/** @brief 스트리밍 소스 목록을 갱신합니다. */
		void UpdateStreamingSources();
		/** @brief 목표 셀 상태 목록을 계산합니다. */
		void CalculateDesiredCellStates();
		/** @brief 월드 파티션 서브시스템의 전파 셀 Dependencies 동작을 처리합니다. */
		void PropagateCellDependencies();
		/** @brief 셀 로드 목록을 요청합니다. */
		void RequestCellLoads();
		/**
		 * @brief 스트리밍 작업 목록을 처리합니다.
		 * @param TotalBudgetMs 처리에 사용할 전체 예산 밀리초입니다.
		 */
		void ProcessStreamingJobs(float TotalBudgetMs);
		/** @brief 셀 활성화 목록을 요청합니다. */
		void RequestCellActivations();
		/** @brief 셀 비활성화 목록 및 언로드 목록을 요청합니다. */
		void RequestCellDeactivationsAndUnloads();
		/** @brief 스트리밍으로 추가되거나 제거된 셀을 반영해 월드 객체 참조를 다시 연결합니다. */
		void RebindWorldObjectReferences();
		/** @brief 셀 언로드 뒤 월드에서 더 이상 참조하지 않는 스트리밍 에셋을 정리합니다. */
		void PruneUnusedWorldAssets();
		/**
		 * @brief 준비한 셀 레벨을 월드에 등록하고 상태를 활성화로 바꿉니다.
		 * @param Cell 처리한 셀을 기록할 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool ActivateStagedCell(Engine::UWorldPartitionSubsystem::FRuntimeCell& Cell);
		/**
		 * @brief 로딩 작업을 정리하고 셀 레벨을 월드에서 제거합니다.
		 * @param Cell 처리한 셀을 기록할 인수입니다.
		 */
		void UnloadCellImmediate(Engine::UWorldPartitionSubsystem::FRuntimeCell& Cell);

	private:
		/** @brief 파티션 활성 여부를 나타냅니다. */
		bool mPartitionActive{};
		/** @brief 스트리밍 일시 정지 여부를 나타냅니다. */
		bool mStreamingPaused{};
		/** @brief 생성된 Dir입니다. */
		std::filesystem::path mGeneratedDir{};
		/** @brief 매니페스트입니다. */
		Engine::FWorldPartitionManifest mManifest{};
		/** @brief 월드 파티션 서브시스템에 사용하는 설정입니다. */
		Engine::FWorldPartitionSettings mSettings{};
		/** @brief 월드 파티션 서브시스템에 사용하는 격자입니다. */
		Engine::FWorldPartitionGrid mGrid{};
		/** @brief 런타임 셀 목록 항목을 키로 조회하는 매핑입니다. */
		Core::TMap<Engine::FCellIndex, Engine::UWorldPartitionSubsystem::FRuntimeCell, Engine::FCellIndexHash> mRuntimeCells{};
		/** @brief 월드 파티션 서브시스템에서 사용하는 스트리밍 소스 목록입니다. */
		Core::TArray<Engine::FStreamingSource> mStreamingSources{};
		/** @brief 월드 파티션 서브시스템에 적용되는 이전 플레이어 위치 벡터입니다. */
		FVector mPreviousPlayerPosition{};
		/** @brief 플레이어 앞 XY입니다. */
		FVector mPlayerForwardXY{};
		/** @brief 이전 플레이어 위치 존재하는지 나타냅니다. */
		bool mHasPreviousPlayerPosition{};
		/** @brief 마지막 스트리밍 시간 밀리초입니다. */
		float mLastStreamingTimeMs{};
	};

}
