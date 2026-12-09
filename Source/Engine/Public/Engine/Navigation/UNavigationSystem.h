/**
 * @file
 * @brief 월드의 내비게이션 데이터, 빌드 요청 및 경로 질의를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FBox.h"
#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/Navigation/NavigationPath.h"
#include "Engine/Subsystem/UWorldSubsystem.h"
#include "UNavigationSystem.generated.h"

namespace Engine {

    class ANavigationData;
    class ANavMeshBoundsVolume;
    class FPrimitiveDrawInterface;

    /** @brief 월드의 내비게이션 데이터, 빌드 요청 및 경로 질의를 관리합니다. */
    UCLASS()
    class UNavigationSystem final : public Engine::UWorldSubsystem {
        GENERATED_BODY()

    public:
        /**
         * @brief 기본 내비게이션 데이터를 반환합니다.
         * @return 기본 내비게이션 데이터의 주소입니다.
         */
        Engine::ANavigationData* GetDefaultNavData() const;
        /**
         * @brief 기본 내비게이션 데이터를 준비합니다.
         * @return Ensure 기본 내비게이션 데이터의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        Engine::ANavigationData* EnsureDefaultNavData();

        /**
         * @brief 내비게이션 경계를 반환합니다.
         * @return 내비게이션 경계입니다.
         */
        Core::TArray<FBox> GetNavigationBounds() const;

        /**
         * @brief 내비게이션을 빌드합니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool BuildNavigation(Core::FString& Error);
        /**
         * @brief 경로를 찾습니다.
         * @param Start 처리에 사용할 시작입니다.
         * @param Goal 처리에 사용할 Goal입니다.
         * @return 경로입니다.
         */
        Engine::FNavigationPath FindPath(const FVector& Start, const FVector& Goal) const;

        /**
         * @brief 내비게이션을 그립니다.
         * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
         */
        void DrawNavigation(Engine::FPrimitiveDrawInterface& DrawInterface) const;
        /**
         * @brief 이동 경로 목록을 그립니다.
         * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
         * @param Thickness 처리에 사용할 두께입니다.
         */
        void DrawMovementPaths(Engine::FPrimitiveDrawInterface& DrawInterface, float Thickness) const;

    private:
        /** @brief 내비게이션데이터에서 내비게이션 시스템의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class ANavigationData;
        /** @brief 내비게이션 메시 경계 볼륨에서 내비게이션 시스템의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class ANavMeshBoundsVolume;

        /**
         * @brief 내비게이션 데이터를 등록합니다.
         * @param NavData 처리에 사용할 내비게이션 데이터입니다.
         */
        void RegisterNavData(Engine::ANavigationData& NavData);
        /**
         * @brief 내비게이션 데이터를 등록 해제합니다.
         * @param NavData 처리에 사용할 내비게이션 데이터입니다.
         */
        void UnregisterNavData(Engine::ANavigationData& NavData);

        /**
         * @brief 경계 볼륨을 등록합니다.
         * @param Volume 처리에 사용할 볼륨입니다.
         */
        void RegisterBoundsVolume(Engine::ANavMeshBoundsVolume& Volume);
        /**
         * @brief 경계 볼륨을 등록 해제합니다.
         * @param Volume 처리에 사용할 볼륨입니다.
         */
        void UnregisterBoundsVolume(Engine::ANavMeshBoundsVolume& Volume);

    private:
        /** @brief 내비게이션 시스템에서 사용하는 내비게이션 데이터 목록입니다. */
        Core::TArray<CoreUObject::TObjectRef<Engine::ANavigationData>> mNavData{};
        /** @brief 내비게이션 시스템에서 사용하는 경계 볼륨 목록입니다. */
        Core::TArray<CoreUObject::TObjectRef<Engine::ANavMeshBoundsVolume>> mBoundsVolumes{};
    };

}
