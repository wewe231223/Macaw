/**
 * @file
 * @brief 셀 파일의 목록과 스트리밍에 필요한 레벨 메타데이터를 저장합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/GuidHash.h"
#include "Engine/WorldPartition/FWorldPartitionTypes.h"

#include <filesystem>

namespace Engine {

	// 빌드된 월드 파티션 메타데이터와 셀 매핑 정보를 보관
	/** @brief 셀 파일의 목록과 스트리밍에 필요한 레벨 메타데이터를 저장합니다. */
	struct FWorldPartitionManifest {
		/** @brief 월드 파티션 매니페스트에서 사용하는 현재 버전 상수입니다. */
		static constexpr Uint32 CurrentVersion{1u};

		/** @brief 버전 필드를 읽을 때 사용하는 형식 버전입니다. */
		Uint32 mVersion{CurrentVersion};
		/** @brief 월드 파티션 매니페스트에 사용하는 소스 장면 문자열입니다. */
		Core::FString mSourceScene{};
		/** @brief 월드 파티션 매니페스트에 사용하는 빌드 식별자 문자열입니다. */
		Core::FString mBuildId{};
		/** @brief 소스 콘텐츠 해시입니다. */
		Uint64 mSourceContentHash{};
		/** @brief 월드 파티션 매니페스트에 사용하는 영구 장면 경로 문자열입니다. */
		Core::FString mPersistentScenePath{"Persistent.scene"};
		/** @brief 월드 파티션 매니페스트에 사용하는 설정입니다. */
		Engine::FWorldPartitionSettings mSettings{};
		/** @brief 소스 액터 개수입니다. */
		Uint32 mSourceActorCount{};
		/** @brief 영구 액터 개수입니다. */
		Uint32 mPersistentActorCount{};
		/** @brief 공간 액터 개수입니다. */
		Uint32 mSpatialActorCount{};
		/** @brief 월드 파티션 매니페스트에서 사용하는 셀 목록입니다. */
		Core::TArray<Engine::FWorldPartitionCellDesc> mCells{};
		/** @brief 액터 셀 항목을 키로 조회하는 매핑입니다. */
		Core::TMap<Core::FGuid, Engine::FCellIndex, Core::FGuidHash> mActorCellMap{};

		// 원본 씬 경로에서 생성 결과 디렉터리와 파일 경로를 유도
		/**
		 * @brief 생성된 디렉터리를 반환합니다.
		 * @param SourceScenePath 처리에 사용할 소스 장면 경로입니다.
		 * @return 생성된 디렉터리입니다.
		 */
		static std::filesystem::path GetGeneratedDirectory(const std::filesystem::path& SourceScenePath);
		/**
		 * @brief 매니페스트 경로를 반환합니다.
		 * @param SourceScenePath 처리에 사용할 소스 장면 경로입니다.
		 * @return 매니페스트 경로입니다.
		 */
		static std::filesystem::path GetManifestPath(const std::filesystem::path& SourceScenePath);
		/**
		 * @brief 영구 장면 경로를 반환합니다.
		 * @param SourceScenePath 처리에 사용할 소스 장면 경로입니다.
		 * @return 영구 장면 경로입니다.
		 */
		static std::filesystem::path GetPersistentScenePath(const std::filesystem::path& SourceScenePath);
		/**
		 * @brief 셀 상대 경로를 구성합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 셀 상대 경로입니다.
		 */
		static Core::FString MakeCellRelativePath(const Engine::FCellIndex& Index);

		// 원본 씬 파일과 파티션 설정의 결합 해시를 계산해 구버전 빌드를 판별
		/**
		 * @brief 소스 시그니처를 계산합니다.
		 * @param SourceScenePath 처리에 사용할 소스 장면 경로입니다.
		 * @param Settings 처리에 사용할 설정입니다.
		 * @return 소스 시그니처입니다.
		 */
		static Uint64 ComputeSourceSignature(const std::filesystem::path& SourceScenePath, const Engine::FWorldPartitionSettings& Settings);

		/**
		 * @brief 대상 파일을 저장합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SaveToFile(const std::filesystem::path& Path, Core::FString& OutError) const;
		/**
		 * @brief 시작 파일을 읽어 들입니다.
		 * @param Path 작업 대상 경로입니다.
		 * @param OutError 실패 원인을 돌려받을 문자열입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool LoadFromFile(const std::filesystem::path& Path, Core::FString& OutError);
	};

}
