/**
 * @file UVehicleMovementComponent2W.h
 * @brief 앞바퀴로 조향하고 뒷바퀴로 구동하는 2륜 차량입니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Component/UVehicleMovementComponent.h"
#include "UVehicleMovementComponent2W.generated.h"

namespace Engine {

    /**
     * @brief 바퀴는 앞(0)·뒤(1) 순서입니다.
     * @details 차체가 쓰러지지 않도록 물리 스텝마다 롤 안정화 토크를 가합니다. 직진·정지 중에는 서 있고, 회전할 때는 안쪽으로 기웁니다.
     */
    UCLASS()
    class UVehicleMovementComponent2W : public Engine::UVehicleMovementComponent {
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
