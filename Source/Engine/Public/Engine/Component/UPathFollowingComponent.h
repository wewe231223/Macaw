/**
 * @file
 * @brief 내비게이션 경로의 웨이포인트 진행과 이동 컴포넌트 입력을 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/Component/UActorComponent.h"
#include "UPathFollowingComponent.generated.h"

namespace Engine {

	class ACharacter;
	class FPrimitiveDrawInterface;

	/** @brief 이동 요청을 수행하는 경로 추종 컴포넌트의 상태입니다. */
	enum class EPathFollowingStatus : Uint8 {
		/** @brief 대기 중입니다. */
		Idle,
		/** @brief Moving에 해당하는 경로추종 상태입니다. */
		Moving,
		/** @brief Arrived에 해당하는 경로추종 상태입니다. */
		Arrived,
		/** @brief Blocked에 해당하는 경로추종 상태입니다. */
		Blocked
	};

	/** @brief 내비게이션 경로의 웨이포인트 진행과 이동 컴포넌트 입력을 관리합니다. */
	UCLASS()
	class UPathFollowingComponent final : public Engine::UActorComponent {
		GENERATED_BODY()

	public:
		/** @brief 경로추종 컴포넌트를 기본 초기 상태로 구성합니다. */
		UPathFollowingComponent();

	public:
		/**
		 * @brief 이동을 요청합니다.
		 * @param Character 처리에 사용할 캐릭터입니다.
		 * @param Goal 처리에 사용할 Goal입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RequestMove(Engine::ACharacter& Character, const FVector& Goal);
		/**
		 * @brief 경로추종 컴포넌트를 진행합니다.
		 * @param Character 처리에 사용할 캐릭터입니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 * @return Advance입니다.
		 */
		Engine::EPathFollowingStatus Advance(Engine::ACharacter& Character, float DeltaTime);
		/** @brief 이동을 취소합니다. */
		void CancelMove();

		/**
		 * @brief 이동 경로를 그립니다.
		 * @param DrawInterface 처리에 사용할 그리기 인터페이스입니다.
		 * @param Thickness 처리에 사용할 두께입니다.
		 */
		void DrawMovementPath(Engine::FPrimitiveDrawInterface& DrawInterface, float Thickness) const;

	private:
		/** @brief Moving 캐릭터 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::ACharacter> mMovingCharacter{};
		/** @brief 경로추종 컴포넌트에서 사용하는 점 목록입니다. */
		Core::TArray<FVector> mPoints{};
		/** @brief 점 인덱스입니다. */
		Index_t mPointIndex{};
		/** @brief Best 거리입니다. */
		float mBestDistance{};
		/** @brief 시간 제외 진행률입니다. */
		float mTimeWithoutProgress{};
	};

}
