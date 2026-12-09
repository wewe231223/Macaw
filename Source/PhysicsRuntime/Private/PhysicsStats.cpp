/**
 * @file PhysicsStats.cpp
 * @brief 물리 시뮬레이션 처리 시간과 바디·접촉 개수 통계를 정의합니다.
 * @ingroup PhysicsRuntime
 */

#include "Core/Types.h"
#include "PhysicsRuntime/PhysicsStats.h"

namespace PhysicsRuntime {

    namespace PhysicsStats {
        Core::FStat Simulate{"physics", "Simulate CPU (incl. fetch)", Core::EStatUnit::Milliseconds};
        /** @brief Fetch 결과 목록입니다. */
        Core::FStat FetchResults{"physics", "Fetch results CPU (incl. wait)", Core::EStatUnit::Milliseconds};
        /** @brief 차량 갱신입니다. */
        Core::FStat VehicleUpdate{"physics", "Vehicle update CPU (incl. suspension)", Core::EStatUnit::Milliseconds};
        Core::FStat Dispatch{"physics", "Result dispatch CPU", Core::EStatUnit::Milliseconds};
        Core::FStat Steps{"physics", "Simulation steps"};
        Core::FStat Contacts{"physics", "New contacts"};
        /** @brief 활성 동적 바디 목록입니다. */
        Core::FStat ActiveDynamicBodies{"physics", "Active dynamic bodies (step sum)"};
        /** @brief 활성 Kinematic 바디 목록입니다. */
        Core::FStat ActiveKinematicBodies{"physics", "Active kinematic bodies (step sum)"};
        /** @brief 활성 제약 목록입니다. */
        Core::FStat ActiveConstraints{"physics", "Active constraints (step sum)"};
        /** @brief Discrete Contact Pairs입니다. */
        Core::FStat DiscreteContactPairs{"physics", "Discrete pairs processed (step sum)"};
        Core::FStat DynamicBodies{"physics", "Dynamic bodies (last scene)", Core::EStatUnit::Count, Core::EStatMode::Gauge};
        Core::FStat StaticBodies{"physics", "Static bodies (last scene)", Core::EStatUnit::Count, Core::EStatMode::Gauge};

        /** @brief 스윕 Queries입니다. */
        Core::FStat SweepQueries{"physicsquery", "Sweep queries"};
        /** @brief 스윕 질의 시간입니다. */
        Core::FStat SweepQueryTime{"physicsquery", "Sweep query CPU", Core::EStatUnit::Milliseconds};
        /** @brief 겹침 Queries입니다. */
        Core::FStat OverlapQueries{"physicsquery", "Overlap queries"};
        /** @brief 겹침 질의 시간입니다. */
        Core::FStat OverlapQueryTime{"physicsquery", "Overlap query CPU", Core::EStatUnit::Milliseconds};
        /** @brief 겹침 갱신입니다. */
        Core::FStat OverlapUpdate{"physicsquery", "Overlap event update CPU (inclusive)", Core::EStatUnit::Milliseconds};
        /** @brief 겹침 Pairs입니다. */
        Core::FStat OverlapPairs{"physicsquery", "Overlapping component pairs"};

        /** @brief Articulated 설정입니다. */
        Core::FStat ArticulatedSetup{"ragdoll", "Physics asset setup CPU", Core::EStatUnit::Milliseconds};
        /** @brief Kinematic 동기화입니다. */
        Core::FStat KinematicSync{"ragdoll", "Kinematic bone sync CPU", Core::EStatUnit::Milliseconds};
        /** @brief Kinematic 본 갱신 목록입니다. */
        Core::FStat KinematicBoneUpdates{"ragdoll", "Kinematic bone updates"};
        /** @brief 래그돌 컴포넌트 목록입니다. */
        Core::FStat RagdollComponents{"ragdoll", "Ticked ragdoll components"};
        /** @brief Simulated 본 바디 목록입니다. */
        Core::FStat SimulatedBoneBodies{"ragdoll", "Simulated bodies on ticked components"};
        /** @brief 포즈 블렌딩입니다. */
        Core::FStat PoseBlend{"ragdoll", "Physics pose blend CPU", Core::EStatUnit::Milliseconds};
        /** @brief Blended 본 목록입니다. */
        Core::FStat BlendedBones{"ragdoll", "Bones blended with physics"};
        /** @brief 애니메이션 강체 바디입니다. */
        Core::FStat AnimRigidBody{"ragdoll", "AnimGraph rigid body CPU (inclusive)", Core::EStatUnit::Milliseconds};

        Core::FStat ClothSimulate{"cloth", "Cloth simulate CPU", Core::EStatUnit::Milliseconds};
        /** @brief 천 Solve입니다. */
        Core::FStat ClothSolve{"cloth", "Cloth solver CPU", Core::EStatUnit::Milliseconds};
        Core::FStat ClothSkinPhysMesh{"cloth", "Cloth skin physics mesh CPU", Core::EStatUnit::Milliseconds};
        Core::FStat ClothUpdateCollisions{"cloth", "Cloth update collisions CPU", Core::EStatUnit::Milliseconds};
        /** @brief 천 Writeback입니다. */
        Core::FStat ClothWriteback{"cloth", "Cloth result writeback CPU", Core::EStatUnit::Milliseconds};
        Core::FStat ClothParticles{"cloth", "Cloth particles"};
    }

}
