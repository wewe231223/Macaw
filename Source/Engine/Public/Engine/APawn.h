/**
 * @file APawn.h
 * @brief 조작 입력을 누적하고 소비하는 액터입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Engine/AActor.h"
#include "APawn.generated.h"

namespace Engine {

    /** @brief 이동 컴포넌트와 공유하는 런타임 입력을 보관합니다. */
    UCLASS()
    class APawn : public Engine::AActor {
        GENERATED_BODY()

    public:
        /** @brief 월드 방향에 배율을 곱해 대기 입력에 더합니다. 합계는 유한한 경우에만 저장합니다.
         * @param WorldDirection 처리에 사용할 월드 방향입니다.
         * @param ScaleValue 처리에 사용할 스케일 값입니다.
         */
        void AddMovementInput(const FVector& WorldDirection, float ScaleValue = 1.0f);

        /** @brief 아직 소비하지 않은 입력의 합을 반환합니다.
         * @return 대기 중인 이동 입력입니다.
         */
        FVector GetPendingMovementInputVector() const;

        /** @brief 마지막 소비 시 반환한 입력을 조회합니다.
         * @return 마지막 이동 입력입니다.
         */
        FVector GetLastMovementInputVector() const;

        /** @brief 대기 입력을 반환하고 마지막 입력으로 저장한 뒤 대기 입력을 비웁니다.
         * @return Consume 이동 입력 벡터입니다.
         */
        FVector ConsumeMovementInputVector();

		// 플레이어 시작 시 이 폰을 자동으로 빙의할지 반환
		/**
		 * @brief 자동 폰 소유 플레이어가 필요한 시점인지 확인합니다.
		 * @return 자동 폰 소유 플레이어 조건을 만족하면 true입니다.
		 */
		bool ShouldAutoPossessPlayer() const;

		// 플레이어 시작 시 자동 빙의 여부를 설정
		/**
		 * @brief 자동 폰 소유 플레이어를 설정합니다.
		 * @param AutoPossess 자동 폰 소유 여부를 지정합니다.
		 */
		void SetAutoPossessPlayer(bool AutoPossess);

        void EndPlay() override;

    private:
		/** @brief 자동 폰 소유 플레이어 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Pawn", Getter = ShouldAutoPossessPlayer, Setter = SetAutoPossessPlayer)
		bool mAutoPossessPlayer{};

        /** @brief 대기 중인 이동 입력입니다. */
        FVector mPendingMovementInput{};
        /** @brief 마지막 이동 입력입니다. */
        FVector mLastMovementInput{};
    };

}
