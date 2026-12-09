/**
 * @file FVehicleManager.h
 * @brief 물리 장면의 차량 인스턴스와 서스펜션 쿼리를 관리합니다.
 * @ingroup PhysicsRuntime
 */

#pragma once

#include "Core/Types.h"
#include "Core/Literals/QuantityTypes.h"

#include <memory>
#include <span>

namespace physx {
    class PxScene;
    class PxShape;
    class PxVehicleWheelsSimData;
    struct PxWheelQueryResult;
}

namespace PhysicsRuntime {

    struct FBodyInstance;
    class FPhysicsRuntime;
    class FPhysicsScene;

    /** @brief 장면에 등록된 차체의 차량 구동과 바퀴 결과를 관리합니다. */
    class FVehicleManager {
    public:
        /**
         * @brief 전달받은 장면 정보로 차량 관리자를 초기화합니다.
         * @param Scene 처리에 사용할 장면입니다.
         * @param Runtime 처리에 사용할 런타임입니다.
         */
        FVehicleManager(physx::PxScene& Scene, FPhysicsRuntime& Runtime);
        /** @brief 차량 관리자의 수명을 종료합니다. */
        ~FVehicleManager();

        /** @brief 장면에 속한 동적 바디에 NoDrive 차량을 한 대 등록합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RegisterNoDrive(const FBodyInstance& Body, const physx::PxVehicleWheelsSimData& Wheels);

        /** @brief 전좌·전우·후좌·후우 바퀴로 4륜 구동 차량을 등록합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RegisterDrive4W(const FBodyInstance& Body, const physx::PxVehicleWheelsSimData& Wheels);

        /**
         * @brief 좌·우 쌍을 앞에서부터 나열한 4개 이상 짝수 바퀴로 스키드 스티어 탱크를 등록합니다.
         * @details 모든 바퀴가 구동되고 조향하지 않습니다. 조향 입력은 좌우 추력 차이로 바뀌며, 가속 0에서 조향만 주면 제자리에서 회전합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RegisterDriveTank(const FBodyInstance& Body, const physx::PxVehicleWheelsSimData& Wheels);

        /**
         * @brief 앞바퀴(0)가 조향하고 뒷바퀴(1)가 구동하는 2륜 차량을 등록합니다.
         * @details 매 물리 스텝 차체에 롤 안정화 토크를 가해 직진·정지 중에는 서 있고, 회전할 때는 안쪽으로 기울게 합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool RegisterDrive2W(const FBodyInstance& Body, const physx::PxVehicleWheelsSimData& Wheels);

        /** @brief 엔진이 있는 차량에 다음 물리 스텝부터 사용할 입력입니다. 음수 가속은 후진 요청입니다. NoDrive는 거부합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Throttle 처리에 사용할 가속 페달입니다.
         * @param Brake 처리에 사용할 브레이크입니다.
         * @param Steering 처리에 사용할 조향입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetDriveInput(const FBodyInstance& Body, float Throttle, float Brake, float Steering);

        /** @brief 엔진이 있는 차량의 엔진, 변속기, 입력과 강체 속도를 초기화합니다. 차체 위치는 보존합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool ResetDrive(const FBodyInstance& Body);

        /** @brief 전진 기어 번호를 반환합니다. 후진은 -1, 중립·NoDrive·미등록 상태는 0입니다.
         * @param Body 처리에 사용할 바디입니다.
         * @return 구동 Gear입니다.
         */
        Int32 GetDriveGear(const FBodyInstance& Body) const;

        /** @brief 바디가 유지된 상태에서 해당 차량 인스턴스와 제약을 해제합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool UnregisterVehicle(const FBodyInstance& Body);

        /** @brief 다음 스텝부터 바퀴에 적용할 구동 토크(N·m)를 지정합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @param Torque 처리에 사용할 토크입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetDriveTorque(const FBodyInstance& Body, Uint32 WheelIndex, Core::FTorque Torque);

        /** @brief 다음 스텝부터 바퀴에 적용할 제동 토크(N·m)를 지정합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @param Torque 처리에 사용할 토크입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetBrakeTorque(const FBodyInstance& Body, Uint32 WheelIndex, Core::FTorque Torque);

        /** @brief 다음 스텝부터 바퀴에 적용할 조향각(라디안)을 지정합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @param Angle 처리에 사용할 각도입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool SetSteerAngle(const FBodyInstance& Body, Uint32 WheelIndex, Core::FAngle Angle);

        /** @brief 마지막 업데이트의 바퀴 결과를 빌립니다. 스텝 진행이나 장면 구성 변경 전에 사용합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @return 바퀴 질의 결과 목록입니다.
         */
        std::span<const physx::PxWheelQueryResult> GetWheelQueryResults(const FBodyInstance& Body) const;

        /**
         * @brief 차량 개수를 반환합니다.
         * @return 차량 개수입니다.
         */
        Index_t GetVehicleCount() const;

        /** @brief 지정한 형상을 서스펜션 레이가 검사할 주행면으로 표시하거나 해제합니다.
         * @param Shape 처리에 사용할 형상입니다.
         * @param Drivable Drivable 여부를 지정합니다.
         */
        static void SetDrivableSurface(physx::PxShape& Shape, bool Drivable);

    private:
        /** @brief 물리 장면에서 차량 관리자의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class FPhysicsScene;

        struct FVehicle;
        struct FWheelControl;
        struct FRaycastBatch;

        /**
         * @brief 차량을 찾습니다.
         * @param Body 처리에 사용할 바디입니다.
         * @return 차량의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        FVehicle* FindVehicle(const FBodyInstance& Body);
        /**
         * @brief 차량을 찾습니다.
         * @param Body 처리에 사용할 바디입니다.
         * @return 차량의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        const FVehicle* FindVehicle(const FBodyInstance& Body) const;
        /**
         * @brief 바퀴 제어를 찾습니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param WheelIndex 처리에 사용할 바퀴 인덱스입니다.
         * @return 바퀴 제어의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
         */
        FWheelControl* FindWheelControl(const FBodyInstance& Body, Uint32 WheelIndex);
        /**
         * @brief 차량을 준비합니다.
         * @param Body 처리에 사용할 바디입니다.
         * @param Wheels 처리에 사용할 바퀴 목록입니다.
         * @param Vehicle 처리에 사용할 차량입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool PrepareVehicle(const FBodyInstance& Body, const physx::PxVehicleWheelsSimData& Wheels, FVehicle& Vehicle);
        /**
         * @brief 레이캐스트 Capacity를 준비합니다.
         * @param WheelCount 처리에 사용할 바퀴 개수입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool EnsureRaycastCapacity(Uint32 WheelCount);
        /**
         * @brief 단계에 필요한 상태를 한 단계 갱신합니다.
         * @param StepTime 처리에 사용할 단계 시간입니다.
         */
        void Step(Core::FTime StepTime);

        // 장면과 런타임은 차량 및 쿼리보다 오래 유지됩니다.
        /** @brief 차량 관리자에 사용하는 장면입니다. */
        physx::PxScene& mScene;
        /** @brief 차량 관리자에 사용하는 런타임입니다. */
        FPhysicsRuntime& mRuntime;
        /** @brief 차량 관리자에서 수명을 관리하는 레이캐스트 배치 객체입니다. */
        std::unique_ptr<FRaycastBatch> mRaycastBatch{};
        /** @brief 차량 관리자에서 사용하는 차량 목록입니다. */
        Core::TArray<FVehicle> mVehicles{};
    };

}
