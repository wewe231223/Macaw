/**
 * @file UVehicleMovementComponent4W.h
 * @brief 엔진, 자동 변속기, 차동장치가 있는 4륜 구동 차량입니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Component/UVehicleMovementComponent.h"
#include "UVehicleMovementComponent4W.generated.h"

namespace Engine {

    /** @brief 바퀴는 전좌·전우·후좌·후우 순서이며 앞바퀴가 조향합니다. */
    UCLASS()
    class UVehicleMovementComponent4W : public Engine::UVehicleMovementComponent {
        GENERATED_BODY()

    protected:
        /**
         * @brief 준비된 바퀴 설정으로 파생 클래스의 구동 방식을 장면에 등록합니다.
         * @param Manager 처리에 사용할 관리자입니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool CreateVehicle(PhysicsRuntime::FVehicleManager& Manager, const PhysicsRuntime::FBodyInstance& Body,
                           const physx::PxVehicleWheelsSimData& Wheels) override;
    };

}
