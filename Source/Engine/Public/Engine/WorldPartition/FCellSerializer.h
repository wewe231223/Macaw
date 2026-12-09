/**
 * @file
 * @brief 월드 파티션 셀의 액터와 관련 데이터를 저장하고 복원합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/EWorldType.h"
#include "Engine/FWorldSerializer.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"

#include <filesystem>
#include <memory>

namespace Asset {
	class FAssetManager;
}

namespace Core {
	class FArchive;
}

namespace Engine {

	class AActor;
	class FWorldContext;
	class ULevel;
	class UWorld;

	// 개별 셀과 영속 씬 파일의 직렬화 및 점진적 역직렬화를 담당
	/** @brief 월드 파티션 셀의 액터와 관련 데이터를 저장하고 복원합니다. */
	class FCellSerializer {
	public:
		/** @brief 셀 직렬화기에서 사용하는 현재 버전 상수입니다. */
		static constexpr Uint32 CurrentVersion{1u};

		// 셀에 속한 액터 목록을 독립 셀 파일로 저장
		/**
		 * @brief 셀을 저장합니다.
		 * @param FilePath 처리에 사용할 파일 경로입니다.
		 * @param CellIndex 처리에 사용할 셀 좌표입니다.
		 * @param Actors 처리에 사용할 액터 목록입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool SaveCell(const std::filesystem::path& FilePath, const Engine::FCellIndex& CellIndex, const Core::TArray<Engine::AActor*>& Actors, Core::FString& OutError);

		// 셀 파일을 동기 방식으로 읽어 미등록 스트리밍 레벨로 구성
		/**
		 * @brief 셀 동기화를 읽어 들입니다.
		 * @param FilePath 처리에 사용할 파일 경로입니다.
		 * @param TargetWorld 처리에 사용할 대상 월드입니다.
		 * @param OutLevel 레벨을 돌려받을 출력 인수입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool LoadCellSync(const std::filesystem::path& FilePath, Engine::UWorld* TargetWorld, std::unique_ptr<Engine::ULevel>& OutLevel, Core::FString& OutError);

		// 점진적 셀 로드의 헤더 검증 및 액터 배열 진입
		/**
		 * @brief 셀 로드를 시작합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param OutCellIndex 셀 좌표를 돌려받을 출력 인수입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool BeginCellLoad(Core::FArchive& Archive, Engine::FCellIndex& OutCellIndex, Engine::FWorldIncrementalLoadState& State);

		// 셀 파일에서 다음 액터 하나를 역직렬화
		/**
		 * @brief 단계 Deserialize 액터에 필요한 상태를 한 단계 갱신합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @param OutActorLabel 액터 레이블을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool StepDeserializeActor(Core::FArchive& Archive, Engine::FWorldIncrementalLoadState& State, Core::FString& OutActorLabel);

		// 월드 전체 객체 맵과 결합해 셀 내부 및 크로스 레벨 참조를 복원
		/**
		 * @brief 셀 직렬화기의 Finalize 셀 참조 목록 동작을 처리합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param World 작업을 수행할 월드입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool FinalizeCellReferences(Core::FArchive& Archive, const Engine::UWorld* World, Engine::FWorldIncrementalLoadState& State);

		// 역직렬화된 다음 액터 하나를 대상 스트리밍 레벨에 추가
		/**
		 * @brief 단계 추가 액터 대상 레벨에 필요한 상태를 한 단계 갱신합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param TargetLevel 처리에 사용할 대상 레벨입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @param OutActorLabel 액터 레이블을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool StepAddActorToLevel(Core::FArchive& Archive, Engine::ULevel* TargetLevel, Engine::FWorldIncrementalLoadState& State, Core::FString& OutActorLabel);

		// 원본 월드를 건드리지 않고 영속 액터만 담은 런타임 Persistent.scene을 저장
		/**
		 * @brief 영구 장면을 저장합니다.
		 * @param FilePath 처리에 사용할 파일 경로입니다.
		 * @param SourceContext 처리에 사용할 소스 컨텍스트입니다.
		 * @param PersistentActors 처리에 사용할 영구 액터 목록입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool SavePersistentScene(const std::filesystem::path& FilePath, const Engine::FWorldContext* SourceContext, const Core::TArray<Engine::AActor*>& PersistentActors, Core::FString& OutError);

		// 런타임 Persistent.scene을 읽어 새 월드 컨텍스트를 생성
		/**
		 * @brief 영구 장면을 읽어 들입니다.
		 * @param FilePath 처리에 사용할 파일 경로입니다.
		 * @param Assets 처리에 사용할 에셋 목록입니다.
		 * @param Type 처리에 사용할 타입입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 호출자가 소유권을 받는 영구 장면 객체입니다.
		 */
		static std::unique_ptr<Engine::FWorldContext> LoadPersistentScene(const std::filesystem::path& FilePath, Asset::FAssetManager* Assets, Engine::EWorldType Type, Core::FString& OutError);

		// 원본 씬에 유효한 월드 파티션 빌드가 있으면 Persistent.scene과 Manifest로 런타임 컨텍스트를 초기화
		/**
		 * @brief 로드 Partitioned 장면 작업을 시도합니다.
		 * @param SourceScenePath 처리에 사용할 소스 장면 경로입니다.
		 * @param Assets 처리에 사용할 에셋 목록입니다.
		 * @param Type 처리에 사용할 타입입니다.
		 * @param EnforceFreshness Enforce Freshness 여부를 지정합니다.
		 * @param OutContext 컨텍스트를 돌려받을 출력 인수입니다.
		 * @param OutHandledPartition Handled 파티션을 돌려받을 출력 인수입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool TryLoadPartitionedScene(const std::filesystem::path& SourceScenePath, Asset::FAssetManager* Assets, Engine::EWorldType Type, bool EnforceFreshness, std::unique_ptr<Engine::FWorldContext>& OutContext, bool& OutHandledPartition, Core::FString& OutError);
	};

}
