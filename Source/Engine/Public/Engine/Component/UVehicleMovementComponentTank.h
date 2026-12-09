/**
 * @file UVehicleMovementComponentTank.h
 * @brief 좌우 궤도 추력 차이로 선회하는 스키드 스티어 탱크입니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Component/UVehicleMovementComponent.h"
#include "UVehicleMovementComponentTank.generated.h"

namespace Engine {

    /**
     * @brief 바퀴는 좌·우 쌍을 앞에서부터 나열하며(0 전좌, 1 전우, 2 둘째 좌, ...) 4개 이상 짝수여야 합니다.
     * @details 모든 바퀴가 구동되고 조향하지 않습니다. `SetDriveInput()`의 조향은 좌우 추력 차이로 바뀌어,
     *          전진 중 양수면 +Y(우측)로 선회하고, 후진 중에는 자동차처럼 반대로 돕니다.
     *          가속 0에서 조향만 주면 1단 기어로 제자리 회전합니다.
     */
    UCLASS()
    class UVehicleMovementComponentTank : public Engine::UVehicleMovementComponent {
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
