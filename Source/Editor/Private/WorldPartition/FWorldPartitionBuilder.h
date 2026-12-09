/**
 * @file
 * @brief 레벨 액터를 스트리밍 셀로 나누고 셀 데이터와 매니페스트를 작성합니다.
 * @ingroup Editor
 */

#pragma once

#include "Core/Types.h"
#include "Engine/WorldPartition/FWorldPartitionGrid.h"
#include "Engine/WorldPartition/FWorldPartitionManifest.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"

#include <filesystem>
#include <chrono>

namespace Engine {
	class AActor;
	class FWorldContext;
	class UWorld;
}

namespace Editor {

	class FEditorContext;

	// 월드 파티션 빌드 실행 결과와 통계를 담는 보고서
	/** @brief 월드 파티션 빌드 결과와 진단을 모읍니다. */
	struct FWorldPartitionBuildReport {
		/** @brief 성공 여부를 나타냅니다. */
		bool mSucceeded{};
		/** @brief 소스 액터 개수입니다. */
		Uint32 mSourceActorCount{};
		/** @brief 영구 액터 개수입니다. */
		Uint32 mPersistentActorCount{};
		/** @brief 공간 액터 개수입니다. */
		Uint32 mSpatialActorCount{};
		/** @brief 생성된 셀 개수입니다. */
		Uint32 mGeneratedCellCount{};
		/** @brief 생성된 파일 바이트입니다. */
		Uint64 mGeneratedFileBytes{};
		/** @brief 빌드 시간 초입니다. */
		double mBuildTimeSeconds{};
		/** @brief 월드 파티션 빌드 보고서에 사용하는 빌드 식별자 문자열입니다. */
		Core::FString mBuildId{};
		/** @brief 월드 파티션 빌드 보고서에 사용하는 출력 디렉터리 문자열입니다. */
		Core::FString mOutputDirectory{};
		/** @brief 월드 파티션 빌드 보고서에서 사용하는 경고 목록입니다. */
		Core::TArray<Core::FString> mWarnings{};
		/** @brief 월드 파티션 빌드 보고서에 사용하는 오류 문자열입니다. */
		Core::FString mError{};
	};

	// 에디터 월드를 변경하지 않고 공간 분할과 런타임 파티션 파일을 생성하는 빌더
	/** @brief 레벨 액터를 스트리밍 셀로 나누고 셀 데이터와 매니페스트를 작성합니다. */
	class FWorldPartitionBuilder {
	public:
		// 게임플레이 필수 액터, 동적 액터, 전역 환경 액터의 영속 소속 강제 여부를 판정
		/**
		 * @brief 강제 영구가 필요한 시점인지 확인합니다.
		 * @param Actor 처리에 사용할 액터입니다.
		 * @param CellSize 처리에 사용할 셀 크기입니다.
		 * @return 강제 영구 조건을 만족하면 true입니다.
		 */
		static bool ShouldForcePersistent(const Engine::AActor& Actor, float CellSize);

		// 원본 에디터 월드의 액터를 읽기 전용으로 분석해 디스크립터와 격자를 구성
		/**
		 * @brief 월드 파티션 생성기에서 계산하거나 보관한 Analyze 액터 목록을 반환합니다.
		 * @param EditorWorld 처리에 사용할 에디터 월드입니다.
		 * @param Settings 처리에 사용할 설정입니다.
		 * @param OutDescriptors Descriptors를 돌려받을 출력 인수입니다.
		 * @param OutGrid 격자를 돌려받을 출력 인수입니다.
		 * @param OutWarnings 경고 목록을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool AnalyzeActors(const Engine::UWorld& EditorWorld, const Engine::FWorldPartitionSettings& Settings, Core::TArray<Engine::FWorldPartitionActorDesc>& OutDescriptors, Engine::FWorldPartitionGrid& OutGrid, Core::TArray<Core::FString>& OutWarnings);

		// 현재 씬과 디스크 Manifest 해시를 비교해 최신 빌드 상태를 판별
		/**
		 * @brief 빌드 상태를 평가합니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param OutManifest 매니페스트를 돌려받을 출력 인수입니다.
		 * @return Evaluate 빌드 상태입니다.
		 */
		static Engine::EWorldPartitionBuildStatus EvaluateBuildStatus(const Editor::FEditorContext& Context, Engine::FWorldPartitionManifest* OutManifest = nullptr);

		// 임시 디렉터리에서 영속 씬, 셀 파일, Manifest를 생성·검증한 뒤 안전하게 교체
		/**
		 * @brief 파티션을 빌드합니다.
		 * @param EditorContext 처리에 사용할 에디터 컨텍스트입니다.
		 * @param SourceScenePath 처리에 사용할 소스 장면 경로입니다.
		 * @param Settings 처리에 사용할 설정입니다.
		 * @param OutReport 보고서를 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool BuildPartition(const Engine::FWorldContext& EditorContext, const std::filesystem::path& SourceScenePath, const Engine::FWorldPartitionSettings& Settings, Editor::FWorldPartitionBuildReport& OutReport);
	};

	// 두 편집 패널이 빌드 상태와 격자 분석 결과를 공유합니다.
	/** @brief 월드 파티션 화면에서 현재 월드의 셀과 액터를 표시할 때 재사용하는 캐시입니다. */
	class FWorldPartitionEditorCache {
	public:
		/** @brief 월드 파티션 빌드 시작 시점의 설정과 작업 상태를 보관합니다. */
		struct FBuildSnapshot {
			/** @brief 빌드 스냅샷에 사용하는 상태입니다. */
			Engine::EWorldPartitionBuildStatus mStatus{};
			/** @brief 매니페스트입니다. */
			Engine::FWorldPartitionManifest mManifest{};
		};

		/** @brief 편집기 격자 표시에 필요한 월드 파티션 셀 정보를 보관합니다. */
		struct FGridSnapshot {
			/** @brief 격자 스냅샷에서 사용하는 Descriptors 목록입니다. */
			Core::TArray<Engine::FWorldPartitionActorDesc> mDescriptors{};
			/** @brief 격자 스냅샷에 사용하는 격자입니다. */
			Engine::FWorldPartitionGrid mGrid{};
			/** @brief 격자 스냅샷에서 사용하는 경고 목록입니다. */
			Core::TArray<Core::FString> mWarnings{};
		};

		/**
		 * @brief 빌드 스냅샷을 반환합니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @return 빌드 스냅샷에 대한 읽기 전용 참조입니다.
		 */
		const FBuildSnapshot& GetBuildSnapshot(const FEditorContext& Context);
		/**
		 * @brief 격자 스냅샷을 반환합니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @return 격자 스냅샷에 대한 읽기 전용 참조입니다.
		 */
		const FGridSnapshot& GetGridSnapshot(const FEditorContext& Context);
		/** @brief 월드 파티션 에디터 캐시의 Invalidate 빌드 상태 동작을 처리합니다. */
		void InvalidateBuildStatus();

	private:
		/**
		 * @brief 파일 Stamp를 갱신합니다.
		 * @param ScenePath 처리에 사용할 장면 경로입니다.
		 */
		void RefreshFileStamp(const std::filesystem::path& ScenePath);

		/** @brief 월드 파티션 에디터 캐시에 사용하는 빌드입니다. */
		FBuildSnapshot mBuild{};
		/** @brief 월드 파티션 에디터 캐시에 사용하는 격자입니다. */
		FGridSnapshot mGrid{};
		/** @brief 빌드 월드에 접근하는 포인터입니다. */
		const Engine::UWorld* mBuildWorld{};
		/** @brief 격자 월드에 접근하는 포인터입니다. */
		const Engine::UWorld* mGridWorld{};
		/** @brief 빌드 경로입니다. */
		std::filesystem::path mBuildPath{};
		/** @brief 빌드 리비전입니다. */
		Uint64 mBuildRevision{};
		/** @brief 격자 리비전입니다. */
		Uint64 mGridRevision{};
		/** @brief 빌드 설정입니다. */
		Engine::FWorldPartitionSettings mBuildSettings{};
		/** @brief 격자 설정입니다. */
		Engine::FWorldPartitionSettings mGridSettings{};
		/** @brief 빌드 유효 여부를 나타냅니다. */
		bool mBuildValid{};
		/** @brief 격자 유효 여부를 나타냅니다. */
		bool mGridValid{};
		/** @brief 빌드 미저장 편집 목록 여부를 나타냅니다. */
		bool mBuildUnsavedEdits{};
		/** @brief 마지막 파일 검사입니다. */
		std::chrono::steady_clock::time_point mLastFileCheck{};
		/** @brief 장면 쓰기 시간입니다. */
		std::filesystem::file_time_type mSceneWriteTime{};
		/** @brief 매니페스트 쓰기 시간입니다. */
		std::filesystem::file_time_type mManifestWriteTime{};
		/** @brief 생성된 쓰기 시간입니다. */
		std::filesystem::file_time_type mGeneratedWriteTime{};
		/** @brief 셀 목록 쓰기 시간입니다. */
		std::filesystem::file_time_type mCellsWriteTime{};
	};

}
