/**
 * @file UPawnMovementComponent.h
 * @brief 소유 Pawn의 이동 대상과 입력에 접근합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Component/UMovementComponent.h"
#include "UPawnMovementComponent.generated.h"

namespace Engine {

    class APawn;

    /** @brief Pawn 입력을 전달하고 소유 Pawn의 공간 컴포넌트를 이동 대상으로 사용합니다. */
    UCLASS()
    class UPawnMovementComponent : public Engine::UMovementComponent {
        GENERATED_BODY()

    public:
        /** @brief 소유 Pawn의 컴포넌트를 지정하거나 nullptr로 이동 대상을 해제합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         */
        void SetUpdatedComponent(Engine::USceneComponent* Component) override;

        /** @brief 이 컴포넌트를 소유한 Pawn을 반환합니다.
         * @return 폰 소유자의 주소입니다.
         */
        Engine::APawn* GetPawnOwner() const;

        /** @brief 월드 공간의 이동 입력을 소유 Pawn에 누적합니다.
         * @param WorldVector 처리에 사용할 월드 벡터입니다.
         */
        void AddInputVector(const FVector& WorldVector);

        /**
         * @brief 대기 중인 입력 벡터를 반환합니다.
         * @return 대기 중인 입력 벡터입니다.
         */
        FVector GetPendingInputVector() const;
        /**
         * @brief 마지막 입력 벡터를 반환합니다.
         * @return 마지막 입력 벡터입니다.
         */
        FVector GetLastInputVector() const;
        /**
         * @brief 입력 벡터를 읽고 제거합니다.
         * @return Consume 입력 벡터입니다.
         */
        FVector ConsumeInputVector();

    protected:
        /**
         * @brief 자동으로 선택하거나 직렬화로 복원한 이동 대상을 검사합니다.
         * @param Component 처리에 사용할 컴포넌트입니다.
         * @return 사용 갱신됨 컴포넌트 조건을 만족하면 true입니다.
         */
        bool CanUseUpdatedComponent(const Engine::USceneComponent& Component) const override;
    };

}
