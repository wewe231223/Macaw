/**
 * @file
 * @brief 게임 인스턴스 수명을 따르는 서브시스템의 기반 타입을 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Subsystem/USubsystem.h"
#include "UGameInstanceSubsystem.generated.h"

namespace Engine {

	class UGameInstance;
	class UWorld;

	// 게임 인스턴스 수명 동안 유지되는 세션 단위 서브시스템 기반 클래스
	/** @brief 게임 인스턴스 수명을 따르는 서브시스템의 기반 타입을 제공합니다. */
	UCLASS(Abstract)
	class UGameInstanceSubsystem : public Engine::USubsystem {
		GENERATED_BODY()

	public:
		// 소유 게임 인스턴스 조회
		/**
		 * @brief 게임 인스턴스를 반환합니다.
		 * @return 게임 인스턴스의 주소입니다.
		 */
		Engine::UGameInstance* GetGameInstance() const;

		// 현재 월드가 교체되었을 때 호출되는 확장 지점
		/**
		 * @brief 월드 변경 사항 이벤트가 전달되었을 때 처리합니다.
		 * @param PreviousWorld 처리에 사용할 이전 월드입니다.
		 * @param NextWorld 처리에 사용할 다음 월드입니다.
		 */
		virtual void OnWorldChanged(Engine::UWorld* PreviousWorld, Engine::UWorld* NextWorld);

		// 매 프레임 세션 단위 갱신 확장 지점
		/**
		 * @brief 프레임 동안 경과한 시간을 반영하여 상태를 갱신합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		virtual void Tick(float DeltaTime);
	};

}
