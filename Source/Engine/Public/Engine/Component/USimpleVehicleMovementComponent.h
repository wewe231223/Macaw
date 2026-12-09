/**
 * @file USimpleVehicleMovementComponent.h
 * @brief 바퀴별 구동과 정적 메시 표시를 연결합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Component/UVehicleMovementComponent.h"
#include "USimpleVehicleMovementComponent.generated.h"

namespace Engine {

    /** @brief NoDrive 차량에 바퀴별 입력을 전달합니다. 조작값은 다음 입력 또는 바디 재등록까지 유지됩니다. */
    UCLASS()
    class USimpleVehicleMovementComponent : public Engine::UVehicleMovementComponent {
        GENERATED_BODY()

    public:
        /** @brief 등록된 바퀴의 구동 토크(N·m)를 지정합니다. 음수는 역방향 토크입니다.
         * @param Torque 처리에 사용할 토크입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetDriveTorque(Core::FTorque Torque, Uint32 WheelIndex);

        /** @brief 등록된 바퀴의 제동 토크(N·m)를 0 이상으로 지정합니다.
         * @param Torque 처리에 사용할 토크입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetBrakeTorque(Core::FTorque Torque, Uint32 WheelIndex);

        /** @brief 등록된 바퀴의 조향각을 지정합니다.
         * @param Angle 처리에 사용할 각도입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetSteerAngle(Core::FAngle Angle, Uint32 WheelIndex);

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
