/**
 * @file
 * @brief Recast 타일과 Detour 질의를 사용해 이동 가능한 영역 및 경로를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Literals/QuantityTypes.h"
#include "Engine/Navigation/ANavigationData.h"

#include <memory>

#include "ARecastNavMesh.generated.h"

class dtNavMesh;

namespace Serialization {
    class FMemoryArchive;
}

namespace Engine {

    class FPImplRecastNavMesh;

    /** @brief Recast 타일과 Detour 질의를 사용해 이동 가능한 영역 및 경로를 관리합니다. */
    UCLASS()
    class ARecastNavMesh final : public Engine::ANavigationData {
        GENERATED_BODY()

    public:
        /** @brief Recast 내비게이션 메시에서 사용하는 베이크된 내비게이션 메시의 타입 별칭입니다. */
        using FBakedNavMesh = std::shared_ptr<const dtNavMesh>;

    public:
        /** @brief Recast 내비게이션 메시를 기본 초기 상태로 구성합니다. */
        ARecastNavMesh();
        /** @brief Recast 내비게이션 메시의 수명을 종료합니다. */
        ~ARecastNavMesh() override;

    public:
        /**
         * @brief 에이전트 반경을 반환합니다.
         * @return 에이전트 반경입니다.
         */
        Core::FLength GetAgentRadius() const;
        /**
         * @brief 에이전트 높이를 반환합니다.
         * @return 에이전트 높이입니다.
         */
        Core::FLength GetAgentHeight() const;
        /**
         * @brief 최대 단차 높이를 반환합니다.
         * @return 최대 단차 높이입니다.
         */
        Core::FLength GetMaxStepHeight() const;
        /**
         * @brief 최대 경사 각도를 반환합니다.
         * @return 최대 경사 각도입니다.
         */
        Core::FAngle GetMaxSlopeAngle() const;

        /**
         * @brief 셀 크기를 반환합니다.
         * @return 셀 크기입니다.
         */
        Core::FLength GetCellSize() const;
        /**
         * @brief 셀 높이를 반환합니다.
         * @return 셀 높이입니다.
         */
        Core::FLength GetCellHeight() const;
        /**
         * @brief 타일 크기 입력 셀 목록을 반환합니다.
         * @return 타일 크기 입력 셀 목록입니다.
         */
        Int32 GetTileSizeInCells() const;

        /**
         * @brief 내비게이션을 빌드합니다.
         * @param Bounds 처리에 사용할 경계입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool BuildNavigation(const Core::TArray<FBox>& Bounds, Core::FString& Error) override;
        bool PostDuplicate(const CoreUObject::UObject* Source, const CoreUObject::FObjectDuplicationContext* Context) override;
        /**
         * @brief 경로를 찾습니다.
         * @param Start 처리에 사용할 시작입니다.
         * @param Goal 처리에 사용할 Goal입니다.
         * @return 경로입니다.
         */
        Engine::FNavigationPath FindPath(const FVector& Start, const FVector& Goal) const override;
        /**
         * @brief 내비게이션을 그립니다.
         * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
         */
        void DrawNavigation(Engine::FPrimitiveDrawInterface& DrawInterface) const override;

        /**
         * @brief 베이크된 내비게이션 메시를 반환합니다.
         * @return 베이크된 내비게이션 메시입니다.
         */
        Engine::ARecastNavMesh::FBakedNavMesh GetBakedNavMesh() const;
        /**
         * @brief 베이크된 내비게이션 메시를 설정합니다.
         * @param Mesh 처리에 사용할 메시입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetBakedNavMesh(Engine::ARecastNavMesh::FBakedNavMesh Mesh, Core::FString& Error);
        /**
         * @brief 베이크된 내비게이션 메시를 아카이브에 기록하거나 복원합니다.
         * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
         */
        void SerializeBakedNavMesh(Serialization::FMemoryArchive& Archive);

    private:
        /** @brief 에이전트 반경입니다. */
        UPROPERTY(Edit, Serialize, Category = "Agent")
        Core::FLength mAgentRadius{};

        /** @brief 에이전트 높이입니다. */
        UPROPERTY(Edit, Serialize, Category = "Agent")
        Core::FLength mAgentHeight{};

        /** @brief 최대 단차 높이입니다. */
        UPROPERTY(Edit, Serialize, Category = "Agent")
        Core::FLength mMaxStepHeight{};

        /** @brief 최대 경사 각도입니다. */
        UPROPERTY(Edit, Serialize, Category = "Agent", Meta = (DisplayUnit = "deg"))
        Core::FAngle mMaxSlopeAngle{};

        /** @brief 셀 크기입니다. */
        UPROPERTY(Edit, Serialize, Category = "Generation")
        Core::FLength mCellSize{};

        /** @brief 셀 높이입니다. */
        UPROPERTY(Edit, Serialize, Category = "Generation")
        Core::FLength mCellHeight{};

        /** @brief 타일 크기 입력 셀 목록입니다. */
        UPROPERTY(Edit, Serialize, Category = "Generation")
        Int32 mTileSizeInCells{};

        /** @brief Recast 내비게이션 메시에서 수명을 관리하는 구현 객체입니다. */
        std::unique_ptr<Engine::FPImplRecastNavMesh> mImpl{};
    };

}
