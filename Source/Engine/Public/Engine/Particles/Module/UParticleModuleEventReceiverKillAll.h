/**
 * @file UParticleModuleEventReceiverKillAll.h
 * @brief 이벤트를 받으면 이 에미터의 파티클을 모두 지우는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/Particles/Module/UParticleModuleEventReceiverBase.h"
#include "UParticleModuleEventReceiverKillAll.generated.h"

namespace Engine {

    /**
     * @brief 보호막이 맞으면 빛 효과를 바로 끌 때처럼 씁니다.
     */
    UCLASS()
    class UParticleModuleEventReceiverKillAll final : public Engine::UParticleModuleEventReceiverBase {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 이벤트 수신자 제거 전체를 기본 초기 상태로 구성합니다. */
        UParticleModuleEventReceiverKillAll();

        /** @brief 파티클 모듈 이벤트 수신자 제거 전체의 수명을 종료합니다. */
        ~UParticleModuleEventReceiverKillAll() override;

    public:
        /**
         * @brief 배달할 때 이 모듈을 가진 에미터 인스턴스로 부릅니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        void ProcessEvent(Engine::FParticleEmitterInstance& Owner, const Engine::FParticleEventData& Event) const override;

    private:
        /**
         * @brief true면 지운 뒤 이 에미터의 생성도 멈춥니다. 컴포넌트를 다시 활성화하면 재개합니다.
         */
        UPROPERTY(Edit, Serialize, Category = "Kill")
        bool mStopSpawning{};
    };

}
