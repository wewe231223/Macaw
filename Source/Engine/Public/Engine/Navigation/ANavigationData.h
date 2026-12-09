/**
 * @file
 * @brief 경로 탐색과 내비게이션 데이터 갱신의 공통 액터 인터페이스를 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/AActor.h"
#include "Core/Math/FBox.h"
#include "Engine/Navigation/NavigationPath.h"
#include "ANavigationData.generated.h"

namespace Engine {

    class FPrimitiveDrawInterface;

    /** @brief 경로 탐색과 내비게이션 데이터 갱신의 공통 액터 인터페이스를 제공합니다. */
    UCLASS(Abstract)
    class ANavigationData : public Engine::AActor {
        GENERATED_BODY()

    public:
        /**
         * @brief 내비게이션을 빌드합니다.
         * @param Bounds 처리에 사용할 경계입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        virtual bool BuildNavigation(const Core::TArray<FBox>& Bounds, Core::FString& Error) = 0;
        /**
         * @brief 경로를 찾습니다.
         * @param Start 처리에 사용할 시작입니다.
         * @param Goal 처리에 사용할 Goal입니다.
         * @return 경로입니다.
         */
        virtual Engine::FNavigationPath FindPath(const FVector& Start, const FVector& Goal) const = 0;
        /**
         * @brief 내비게이션을 그립니다.
         * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
         */
        virtual void DrawNavigation(Engine::FPrimitiveDrawInterface& DrawInterface) const = 0;

    private:
        void OnWorldChanged(Engine::UWorld* PreviousWorld) override;
    };

}
