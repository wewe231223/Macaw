/**
 * @file UParticleModuleEventGenerator.h
 * @brief 어떤 사건을 어떤 이름의 이벤트로 내보낼지 정하는 모듈입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/FName.h"
#include "Engine/Particles/UParticleModule.h"
#include "Engine/Particles/FParticleEventTypes.h"
#include "UParticleModuleEventGenerator.generated.h"

namespace Engine {

    /**
     * @brief 내보낼 이벤트 하나의 설정입니다.
     */
    USTRUCT()
    struct FParticleEventGeneratorInfo {
        GENERATED_BODY()

    public:
        /** @brief 파티클 이벤트 생성기 정보에 사용하는 타입입니다. */
        UPROPERTY(Edit, Serialize)
        Engine::EParticleEventType mType{Engine::EParticleEventType::Collision};

        /**
         * @brief Receiver가 이 이름으로 골라 받습니다.
         */
        UPROPERTY(Edit, Serialize)
        Core::FString mCustomName{};

        /**
         * @brief N번째 사건마다 하나만 보냅니다. 1 이하면 매번입니다.
         */
        UPROPERTY(Edit, Serialize)
        Int32 mFrequency{1};

        /**
         * @brief Collision 전용입니다. 그 파티클의 첫 충돌만 보냅니다.
         */
        UPROPERTY(Edit, Serialize)
        bool mFirstTimeOnly{};

        /**
         * @brief Collision 전용입니다. 마지막 충돌(최대 충돌 횟수 도달)만 보냅니다.
         */
        UPROPERTY(Edit, Serialize)
        bool mLastTimeOnly{};

        /** @brief Custom 데이터입니다. */
        UPROPERTY(Edit, Serialize)
        Int32 mCustomData{};
    };

    /**
     * @brief 파티클을 직접 바꾸지 않습니다. 에미터 인스턴스가 생성·제거·충돌·Burst를 처리할 때 이 설정을 보고 컴포넌트에 보고합니다.
     */
    UCLASS()
    class UParticleModuleEventGenerator final : public Engine::UParticleModule {
        GENERATED_BODY()

    public:
        /** @brief 파티클 모듈 이벤트 생성기를 기본 초기 상태로 구성합니다. */
        UParticleModuleEventGenerator();

        /** @brief 파티클 모듈 이벤트 생성기의 수명을 종료합니다. */
        ~UParticleModuleEventGenerator() override;

    public:
        /**
         * @brief 이미터가 모듈을 분류할 때 사용하는 유형을 반환합니다.
         * @return 모듈 타입입니다.
         */
        Engine::EParticleModuleType GetModuleType() const override;

        /**
         * @brief 이벤트 이름을 FName으로 바꿔 둡니다.
         */
        void BakeDistributions() override;

        /**
         * @brief 이벤트가 있는지 확인합니다.
         * @param Type 처리에 사용할 타입입니다.
         * @return 이벤트가 있으면 true입니다.
         */
        bool HasEvent(Engine::EParticleEventType Type) const;

        /**
         * @brief 이벤트 목록을 반환합니다.
         * @return 이벤트 목록에 대한 읽기 전용 참조입니다.
         */
        const Core::TArray<Engine::FParticleEventGeneratorInfo>& GetEvents() const;

        /**
         * @brief Events[Index]의 이름입니다. 범위 밖이면 빈 이름입니다.
         * @param Index 처리에 사용할 인덱스입니다.
         * @return 이벤트 이름입니다.
         */
        Core::FName GetEventName(Index_t Index) const;

        /**
         * @brief 이벤트를 추가합니다.
         * @param Info 처리에 사용할 정보입니다.
         */
        void AddEvent(const Engine::FParticleEventGeneratorInfo& Info);

    private:
        /** @brief 파티클 모듈 이벤트 생성기에서 사용하는 이벤트 목록입니다. */
        UPROPERTY(Edit, Serialize, Category = "Events")
        Core::TArray<Engine::FParticleEventGeneratorInfo> mEvents{};

        /** @brief 파티클 모듈 이벤트 생성기에서 사용하는 이벤트 이름 목록입니다. */
        Core::TArray<Core::FName> mEventNames{};
    };

}
