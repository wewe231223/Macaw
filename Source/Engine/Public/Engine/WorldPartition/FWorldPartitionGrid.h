/**
 * @file
 * @brief 월드 위치를 스트리밍 셀 좌표와 영역으로 변환합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/WorldPartition/FWorldPartitionTypes.h"

namespace Engine {

	// 평면 균일 격자와 공간 해시 기반 희소 셀 검색기
	/** @brief 월드 위치를 스트리밍 셀 좌표와 영역으로 변환합니다. */
	class FWorldPartitionGrid {
	public:
		// 월드 좌표를 격자 셀 좌표로 변환
		/**
		 * @brief 셀 좌표를 계산합니다.
		 * @param Position 처리에 사용할 위치입니다.
		 * @param Origin 처리에 사용할 원점입니다.
		 * @param CellSize 처리에 사용할 셀 크기입니다.
		 * @return 셀 좌표입니다.
		 */
		static Engine::FCellIndex ComputeCellIndex(const FVector& Position, const FVector& Origin, float CellSize);

		// 셀 좌표에 대응하는 월드 공간 경계 상자를 계산
		/**
		 * @brief 셀 경계를 계산합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @param Origin 처리에 사용할 원점입니다.
		 * @param CellSize 처리에 사용할 셀 크기입니다.
		 * @param MinZ 처리에 사용할 최소 Z입니다.
		 * @param MaxZ 처리에 사용할 최대 Z입니다.
		 * @return 셀 경계입니다.
		 */
		static FBox ComputeCellBounds(const Engine::FCellIndex& Index, const FVector& Origin, float CellSize, float MinZ = -10000.0f, float MaxZ = 10000.0f);

		// 기준 위치에서 경계 상자까지의 평면 최단 거리 제곱을 계산
		/**
		 * @brief 거리 제곱 XY를 계산합니다.
		 * @param Point 처리에 사용할 점입니다.
		 * @param Bounds 처리에 사용할 경계입니다.
		 * @return 거리 제곱 XY입니다.
		 */
		static float ComputeDistanceSquaredXY(const FVector& Point, const FBox& Bounds);

	public:
		/**
		 * @brief 월드 파티션 격자를 구성합니다.
		 * @param Origin 처리에 사용할 원점입니다.
		 * @param CellSize 처리에 사용할 셀 크기입니다.
		 */
		void Configure(const FVector& Origin, float CellSize);
		/** @brief 월드 파티션 격자를 비웁니다. */
		void Clear();

		/**
		 * @brief 원점을 반환합니다.
		 * @return 원점에 대한 읽기 전용 참조입니다.
		 */
		const FVector& GetOrigin() const;
		/**
		 * @brief 셀 크기를 반환합니다.
		 * @return 셀 크기입니다.
		 */
		float GetCellSize() const;

		/**
		 * @brief 셀을 등록합니다.
		 * @param Desc 처리에 사용할 설명입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RegisterCell(const Engine::FWorldPartitionCellDesc& Desc);
		/**
		 * @brief 셀을 찾습니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 셀의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		const Engine::FWorldPartitionCellDesc* FindCell(const Engine::FCellIndex& Index) const;
		/**
		 * @brief 셀 Mutable를 찾습니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 셀 Mutable의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::FWorldPartitionCellDesc* FindCellMutable(const Engine::FCellIndex& Index);

		// 경계 상자와 겹치는 등록 셀 목록을 해시 조회로 반환
		/**
		 * @brief 월드 파티션 격자에서 계산하거나 보관한 질의 셀 목록 입력 상자 XY를 반환합니다.
		 * @param Bounds 처리에 사용할 경계입니다.
		 * @return 셀 목록 입력 상자 XY입니다.
		 */
		Core::TArray<Engine::FCellIndex> QueryCellsInBoxXY(const FBox& Bounds) const;

		// 반경 이내에 겹치는 등록 셀 목록을 해시 조회로 반환
		/**
		 * @brief 월드 파티션 격자에서 계산하거나 보관한 질의 셀 목록 입력 반경 XY를 반환합니다.
		 * @param Center 처리에 사용할 중심입니다.
		 * @param Radius 처리에 사용할 반경입니다.
		 * @return 셀 목록 입력 반경 XY입니다.
		 */
		Core::TArray<Engine::FCellIndex> QueryCellsInRadiusXY(const FVector& Center, float Radius) const;

		// 경계 상자와 겹치는 모든 이론상 셀 좌표를 반환
		/**
		 * @brief Overlapping 셀 인덱스를 반환합니다.
		 * @param Bounds 처리에 사용할 경계입니다.
		 * @return Overlapping 셀 인덱스입니다.
		 */
		Core::TArray<Engine::FCellIndex> GetOverlappingCellIndices(const FBox& Bounds) const;

		/**
		 * @brief 셀 목록을 반환합니다.
		 * @return 셀 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TMap<Engine::FCellIndex, Engine::FWorldPartitionCellDesc, Engine::FCellIndexHash>& GetCells() const;

	private:
		/** @brief 월드 파티션 격자에 적용되는 원점 벡터입니다. */
		FVector mOrigin{};
		/** @brief 셀 크기입니다. */
		float mCellSize{128.0f};
		// 셀 콘텐츠 바운드가 기본 격자 칸을 넘어선 최대 평면 여유 거리
		/** @brief 최대 경계 여백입니다. */
		float mMaxBoundsPadding{0.0f};
		/** @brief 셀 목록 항목을 키로 조회하는 매핑입니다. */
		Core::TMap<Engine::FCellIndex, Engine::FWorldPartitionCellDesc, Engine::FCellIndexHash> mCells{};
	};

}
