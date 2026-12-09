/**
 * @file
 * @brief 월드 파티션 셀의 좌표, 경계 및 스트리밍 상태에 사용하는 타입을 정의합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Guid.h"
#include "Core/Math/FBox.h"
#include "Core/Math/FTransform.h"
#include "Core/Math/FVector.h"
#include "Core/Types.h"

#include <cstddef>

namespace Engine {

	// 평면 균일 격자의 셀 정수 좌표
	/** @brief 수평 월드 파티션 격자의 셀을 식별하는 정수 좌표입니다. */
	struct FCellIndex {
		/** @brief 수평 격자의 X축 셀 번호입니다. */
		Int32 X{};
		/** @brief 수평 격자의 Y축 셀 번호입니다. */
		Int32 Y{};

		/**
		 * @brief 셀 좌표의 값을 피연산자와 비교합니다.
		 * @param Other 연산에 사용할 피연산자입니다.
		 * @return 두 값의 비교 결과입니다.
		 */
		bool operator==(const Engine::FCellIndex& Other) const = default;
	};

	// 셀 좌표에 대한 공간 해시 함수
	/** @brief 셀 좌표를 해시 컨테이너에서 사용할 키로 변환합니다. */
	struct FCellIndexHash {
		/**
		 * @brief 전달받은 키를 해시 값으로 변환합니다.
		 * @param Key 처리에 사용할 키입니다.
		 * @return 키를 변환한 해시 값입니다.
		 */
		std::size_t operator()(const Engine::FCellIndex& Key) const noexcept {
			return static_cast<std::size_t>((static_cast<Uint32>(Key.X) * 73856093u) ^ (static_cast<Uint32>(Key.Y) * 19349663u));
		}
	};

	// 월드 파티션 빌드 상태
	/** @brief 현재 월드 설정과 파티션 빌드 결과의 일치 여부를 포함한 빌드 상태입니다. */
	enum class EWorldPartitionBuildStatus : Uint8 {
		/** @brief 이 월드에서는 파티션 데이터 빌드를 사용하지 않습니다. */
		Disabled,
		/** @brief 현재 파티션 설정의 빌드 결과가 없습니다. */
		NotBuilt,
		/** @brief 저장된 빌드 결과를 다시 생성해야 합니다. */
		Dirty,
		/** @brief 셀 데이터와 매니페스트를 만드는 중입니다. */
		Building,
		/** @brief 현재 빌드 결과를 스트리밍에 사용할 수 있습니다. */
		Ready,
		/** @brief 셀 데이터 또는 매니페스트 빌드에 실패했습니다. */
		Failed
	};

	// 런타임 셀의 스트리밍 상태 머신 단계
	/** @brief 런타임 셀이 월드에 등록되기까지 거치는 스트리밍 단계입니다. */
	enum class EWorldPartitionCellState : Uint8 {
		/** @brief 셀의 액터 데이터를 메모리에 올리지 않은 상태입니다. */
		Unloaded,
		/** @brief 셀 파일을 읽고 액터 데이터를 준비하는 중입니다. */
		Loading,
		/** @brief 셀 데이터를 메모리에 올렸으며 활성화 대기 중입니다. */
		Loaded,
		/** @brief 셀에 속한 액터를 월드에 등록하는 중입니다. */
		Activating,
		/** @brief 셀의 액터가 월드에 등록된 상태입니다. */
		Activated,
		/** @brief 셀의 액터를 월드에서 비활성화하는 중입니다. */
		Deactivating,
		/** @brief 셀에서 로드한 데이터를 해제하는 중입니다. */
		Unloading,
		/** @brief 셀 로드 또는 상태 전환에 실패했습니다. */
		Failed
	};

	// 월드 설정에 저장되는 파티션 격자 및 스트리밍 매개변수
	/** @brief 레벨에 저장되는 격자 크기, 스트리밍 반경 및 예산입니다. */
	struct FWorldPartitionSettings {
		/** @brief 활성화되어 있는지 나타냅니다. */
		bool mEnabled{};
		/** @brief 월드 파티션 설정에 적용되는 격자 원점 벡터입니다. */
		FVector mGridOrigin{};
		/** @brief 월드 XY 평면의 정사각형 셀 한 변의 길이입니다. */
		float mCellSize{128.0f};
		/** @brief 활성화 반경입니다. */
		float mActivationRange{256.0f};
		/** @brief 로드 반경입니다. */
		float mLoadRange{384.0f};
		/** @brief 언로드 반경입니다. */
		float mUnloadRange{512.0f};
		/** @brief 한 프레임의 셀 스트리밍 처리에 배정한 시간 예산입니다. 단위는 밀리초입니다. */
		float mStreamingBudgetMs{3.0f};
		/** @brief 동시에 진행할 수 있는 셀 로딩 작업의 최대 개수입니다. */
		Int32 mMaxConcurrentLoadJobs{4};

		/**
		 * @brief 월드 파티션 설정의 값을 피연산자와 비교합니다.
		 * @param Other 연산에 사용할 피연산자입니다.
		 * @return 두 값의 비교 결과입니다.
		 */
		bool operator==(const Engine::FWorldPartitionSettings& Other) const = default;
	};

	// 에디터 액터의 빌드 시점 공간 분류 메타데이터
	/** @brief 액터의 공간 분류와 셀 간 참조를 계산할 때 사용하는 메타데이터입니다. */
	struct FWorldPartitionActorDesc {
		/** @brief 액터 GUID입니다. */
		Core::FGuid mActorGuid{};
		/** @brief 월드 파티션 액터 설명에 사용하는 액터 이름 문자열입니다. */
		Core::FString mActorName{};
		/** @brief 월드 파티션 액터 설명에 사용하는 클래스 이름 문자열입니다. */
		Core::FString mClassName{};
		/** @brief 월드 파티션 액터 설명에 사용하는 변환입니다. */
		FTransform mTransform{};
		/** @brief 월드 파티션 액터 설명에 사용하는 경계입니다. */
		FBox mBounds{};
		/** @brief 유효 경계 존재하는지 나타냅니다. */
		bool mHasValidBounds{};
		/** @brief 공간적으로 로드된 상태인지 나타냅니다. */
		bool mIsSpatiallyLoaded{true};
		/** @brief 빌드 중 이 액터를 저장하기로 결정한 셀의 좌표입니다. */
		Engine::FCellIndex mOwnerCell{};
		/** @brief 파티션 빌드에서 이 액터가 참조한 액터의 GUID 목록입니다. */
		Core::TArray<Core::FGuid> mReferencedActors{};
	};

	// 런타임에 로드 전에도 유지되는 셀 메타데이터
	/** @brief 셀 로드 전에 참조할 수 있는 경계, 파일과 액터 의존 정보입니다. */
	struct FWorldPartitionCellDesc {
		/** @brief 월드 파티션 셀 설명에 사용하는 인덱스입니다. */
		Engine::FCellIndex mIndex{};
		/** @brief 월드 파티션 셀 설명에 사용하는 경계입니다. */
		FBox mBounds{};
		/** @brief 월드 파티션 셀 설명에 사용하는 파일 경로 문자열입니다. */
		Core::FString mFilePath{};
		/** @brief 액터 개수입니다. */
		Uint32 mActorCount{};
		/** @brief 월드 파티션 셀 설명에서 사용하는 액터 GUID 목록입니다. */
		Core::TArray<Core::FGuid> mActorGuids{};
		/** @brief 이 셀의 액터를 활성화하기 전에 준비해야 하는 다른 셀의 좌표 목록입니다. */
		Core::TArray<Engine::FCellIndex> mDependencies{};
	};

	// 스트리밍 범위 평가에 사용되는 기준 위치와 반경 정보
	/** @brief 셀 상태를 평가할 기준 위치, 반경 및 우선순위입니다. */
	struct FStreamingSource {
		/** @brief 스트리밍 소스에 사용하는 이름 문자열입니다. */
		Core::FString mName{};
		/** @brief 스트리밍 소스에 적용되는 위치 벡터입니다. */
		FVector mPosition{};
		/** @brief 이 스트리밍 소스가 셀을 월드에 활성화 상태로 유지하는 거리입니다. */
		float mActivationRange{256.0f};
		/** @brief 이 스트리밍 소스에서 셀 파일의 로딩을 요청하는 거리입니다. */
		float mLoadRange{384.0f};
		/** @brief 로드된 셀을 메모리에 유지할 최대 거리입니다. */
		float mUnloadRange{512.0f};
		/** @brief 우선순위입니다. */
		Int32 mPriority{};
		/** @brief 활성화되어 있는지 나타냅니다. */
		bool mEnabled{true};
	};

}
