/**
 * @file
 * @brief 월드 충돌 지오메트리로 Recast 내비게이션 타일을 생성합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FBox.h"
#include "Core/Types.h"

#include <recastnavigation/DetourNavMesh.h>

#include <memory>
#include <set>
#include <span>
#include <utility>

struct FMatrix;
struct FQuat;
struct FTransform;

namespace PhysicsRuntime {
    struct FKBoxElem;
    struct FKConvexElem;
    struct FHeightFieldData;
    class FPhysicsRuntime;
}

namespace Engine {

    class ARecastNavMesh;
    class UWorld;

    /** @brief 엔진에서 사용하는 Detour 내비게이션 메시 Ptr의 타입 별칭입니다. */
    using FDetourNavMeshPtr = std::unique_ptr<dtNavMesh, decltype(&dtFreeNavMesh)>;

    /** @brief 빌드 영역을 타일로 분할하고 기존 메시의 타일 데이터를 갱신합니다. */
    class FRecastNavMeshGenerator {
    private:
        struct FRecastGeometry;
        struct FRecastHeightField;
        struct FRecastBuildSettings;
        class FRecastTileGenerator;

    public:
        /**
         * @brief Recast 내비게이션 메시 생성기를 빌드합니다.
         * @param World 작업을 수행할 월드입니다.
         * @param NavData 처리에 사용할 내비게이션 데이터입니다.
         * @param Bounds 처리에 사용할 경계입니다.
         * @param OutMesh 메시를 돌려받을 출력 인수입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool Build(const Engine::UWorld& World, const Engine::ARecastNavMesh& NavData, const Core::TArray<FBox>& Bounds, Engine::FDetourNavMeshPtr& OutMesh, Core::FString& Error);

    private:
        /**
         * @brief 빌드를 구성합니다.
         * @param NavData 처리에 사용할 내비게이션 데이터입니다.
         * @param Settings 처리한 설정을 기록할 인수입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool ConfigureBuild(const Engine::ARecastNavMesh& NavData, FRecastBuildSettings& Settings, Core::FString& Error);
        /**
         * @brief 타일 목록을 수집합니다.
         * @param Bounds 처리에 사용할 경계입니다.
         * @param TileWorldSize 처리에 사용할 타일 월드 크기입니다.
         * @param Tiles 처리에 사용할 타일 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool CollectTiles(const Core::TArray<FBox>& Bounds, float TileWorldSize, std::set<std::pair<int, int>>& Tiles);

        /**
         * @brief Recast 지오메트리를 수집합니다.
         * @param World 작업을 수행할 월드입니다.
         * @param Geometry 처리에 사용할 지오메트리입니다.
         * @param HeightFields 처리에 사용할 높이장 목록입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool CollectRecastGeometry(const Engine::UWorld& World, Core::TArray<FRecastGeometry>& Geometry, Core::TArray<FRecastHeightField>& HeightFields, Core::FString& Error);

        /**
         * @brief 지오메트리를 뒤에 추가합니다.
         * @param Positions 처리에 사용할 위치 목록입니다.
         * @param Indices 처리에 사용할 인덱스입니다.
         * @param Interior 처리에 사용할 Interior입니다.
         * @param Geometry 처리에 사용할 지오메트리입니다.
         */
        static void AppendGeometry(std::span<const FVector> Positions, std::span<const int> Indices, const FVector& Interior, Core::TArray<FRecastGeometry>& Geometry);
        /**
         * @brief 상자를 뒤에 추가합니다.
         * @param Element 처리에 사용할 Element입니다.
         * @param Transform 처리에 사용할 변환입니다.
         * @param Geometry 처리에 사용할 지오메트리입니다.
         */
        static void AppendBox(const PhysicsRuntime::FKBoxElem& Element, const FTransform& Transform, Core::TArray<FRecastGeometry>& Geometry);
        /**
         * @brief Round 형상을 뒤에 추가합니다.
         * @param Radius 처리에 사용할 반경입니다.
         * @param HalfLength 처리에 사용할 절반 길이입니다.
         * @param Center 처리에 사용할 중심입니다.
         * @param Rotation 처리에 사용할 회전입니다.
         * @param Transform 처리에 사용할 변환입니다.
         * @param Geometry 처리에 사용할 지오메트리입니다.
         */
        static void AppendRoundShape(float Radius, float HalfLength, const FVector& Center, const FQuat& Rotation, const FTransform& Transform, Core::TArray<FRecastGeometry>& Geometry);
        /**
         * @brief Convex를 뒤에 추가합니다.
         * @param Element 처리에 사용할 Element입니다.
         * @param Transform 처리에 사용할 변환입니다.
         * @param Runtime 처리에 사용할 런타임입니다.
         * @param Geometry 처리에 사용할 지오메트리입니다.
         */
        static void AppendConvex(const PhysicsRuntime::FKConvexElem& Element, const FTransform& Transform, const PhysicsRuntime::FPhysicsRuntime& Runtime, Core::TArray<FRecastGeometry>& Geometry);
        /**
         * @brief 높이장을 뒤에 추가합니다.
         * @param Data 처리에 사용할 데이터입니다.
         * @param LocalToWorld 처리에 사용할 로컬에서 월드로의 변환입니다.
         * @param HeightFields 처리에 사용할 높이장 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        static bool AppendHeightField(const PhysicsRuntime::FHeightFieldData& Data, const FMatrix& LocalToWorld, Core::TArray<FRecastHeightField>& HeightFields);
    };

}
