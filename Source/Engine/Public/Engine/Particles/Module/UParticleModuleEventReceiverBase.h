/**
 * @file UParticleModuleEventReceiverBase.h
 * @brief 같은 컴포넌트의 에미터가 낸 이벤트를 받아 행동하는 모듈의 공통 부분입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/FName.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleEventTypes.h"
#include "UParticleModuleEventReceiverBase.generated.h"

namespace Engine {

    /**
     * @brief 종류와 이름으로 받을 이벤트를 고르고, 무엇을 할지는 하위 클래스가 ProcessEvent에서 정합니다.
     */
    UCLASS(Abstract)
    class UParticleModuleEventReceiverBase : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 이벤트 수신자 기준을 기본 초기 상태로 구성합니다. */
        UParticleModuleEventReceiverBase();

        /** @brief 파티클 모듈 이벤트 수신자 기준의 수명을 종료합니다. */
        ~UParticleModuleEventReceiverBase() override;

    public:
        /**
         * @brief 이미터가 모듈을 분류할 때 사용하는 유형을 반환합니다.
         * @return 모듈 타입입니다.
         */
        Engine::EParticleModuleType GetModuleType() const override;

        /**
         * @brief 받을 이름을 FName으로 바꿔 둡니다.
         */
        void BakeDistributions() override;

        /**
         * @brief 종류(Any면 모두)와 이름(비어 있으면 모두)이 맞으면 true입니다.
         * @param Event 처리에 사용할 이벤트입니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool WillProcessEvent(const Engine::FParticleEventData& Event) const;

        /**
         * @brief 배달할 때 이 모듈을 가진 에미터 인스턴스로 부릅니다.
         * @param Owner 처리에 사용할 소유자입니다.
         * @param Event 처리에 사용할 이벤트입니다.
         */
        virtual void ProcessEvent(Engine::FParticleEmitterInstance& Owner, const Engine::FParticleEventData& Event) const;

        /**
         * @brief 이벤트 생성기 타입을 반환합니다.
         * @return 이벤트 생성기 타입입니다.
         */
        Engine::EParticleEventType GetEventGeneratorType() const;

        /**
         * @brief 이벤트 이름을 반환합니다.
         * @return 이벤트 이름에 대한 읽기 전용 참조입니다.
         */
        const Core::FString& GetEventName() const;

    private:
        /** @brief 이벤트 생성기 타입입니다. */
        UPROPERTY(Edit, Serialize, Category = "Source")
        Engine::EParticleEventType mEventGeneratorType{Engine::EParticleEventType::Any};

        /** @brief 파티클 모듈 이벤트 수신자 기준에 사용하는 이벤트 이름 문자열입니다. */
        UPROPERTY(Edit, Serialize, Category = "Source")
        Core::FString mEventName{};

        /** @brief Cached 이벤트 이름입니다. */
        Core::FName mCachedEventName{};
    };

}
