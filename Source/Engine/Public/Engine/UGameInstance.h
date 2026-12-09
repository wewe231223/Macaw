/**
 * @file
 * @brief 월드를 바꿔도 유지되는 게임 상태와 서브시스템을 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/UObject.h"
#include "Engine/Subsystem/FSubsystemCollection.h"
#include "Engine/Subsystem/UGameInstanceSubsystem.h"

#include <concepts>

#include "UGameInstance.generated.h"

namespace Engine {

	class UWorld;

	// 레벨 전환을 가로질러 세션 전체 수명 동안 유지되는 게임 인스턴스
	/** @brief 월드를 바꿔도 유지되는 게임 상태와 서브시스템을 관리합니다. */
	UCLASS()
	class UGameInstance : public CoreUObject::UObject {
		GENERATED_BODY()

	public:
		/** @brief 게임 인스턴스를 기본 초기 상태로 구성합니다. */
		UGameInstance();
		/** @brief 게임 인스턴스의 수명을 종료합니다. */
		~UGameInstance() override;

	public:
		// 세션 시작 시 게임 인스턴스와 하위 서브시스템 초기화
		/** @brief 게임 인스턴스의 초기화 동작을 처리합니다. */
		virtual void Init();

		// 세션 종료 시 하위 서브시스템과 상태 정리
		/** @brief 게임 인스턴스를 정리합니다. */
		virtual void Shutdown();

		// 매 프레임 게임 인스턴스 및 서브시스템 갱신
		/**
		 * @brief 프레임 동안 경과한 시간을 반영하여 상태를 갱신합니다.
		 * @param DeltaTime 이전 갱신 이후 경과한 시간입니다. 단위는 초입니다.
		 */
		virtual void Tick(float DeltaTime);

		// 월드 교체 완료 시 현재 월드 갱신 및 서브시스템 통지
		/**
		 * @brief 월드 변경 사항 이벤트가 전달되었을 때 처리합니다.
		 * @param PreviousWorld 처리에 사용할 이전 월드입니다.
		 * @param NextWorld 처리에 사용할 다음 월드입니다.
		 */
		virtual void OnWorldChanged(Engine::UWorld* PreviousWorld, Engine::UWorld* NextWorld);

		// 현재 연결된 활성 월드 반환
		/**
		 * @brief 월드를 반환합니다.
		 * @return 월드의 주소입니다.
		 */
		Engine::UWorld* GetWorld() const;

		// 현재 연결된 월드 설정
		/**
		 * @brief 현재 월드를 설정합니다.
		 * @param World 작업을 수행할 월드입니다.
		 */
		void SetCurrentWorld(Engine::UWorld* World);

		// 초기화 완료 여부 반환
		/**
		 * @brief Initialized 상태인지 확인합니다.
		 * @return Initialized 조건을 만족하면 true입니다.
		 */
		bool IsInitialized() const;

		// 세션에 기록된 선택 플레이어 폰 클래스 이름 조회 및 설정
		/**
		 * @brief 선택 플레이어 폰 클래스 이름을 반환합니다.
		 * @return 선택 플레이어 폰 클래스 이름에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetSelectedPlayerPawnClassName() const;
		/**
		 * @brief 선택 플레이어 폰 클래스 이름을 설정합니다.
		 * @param ClassName 처리에 사용할 클래스 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetSelectedPlayerPawnClassName(const Core::FString& ClassName);

		// 다음 레벨 스폰에 사용할 플레이어 스타트 태그 재정의 조회 및 설정
		/**
		 * @brief 플레이어 시작점 태그 재정의를 반환합니다.
		 * @return 플레이어 시작점 태그 재정의에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetPlayerStartTagOverride() const;
		/**
		 * @brief 플레이어 시작점 태그 재정의를 설정합니다.
		 * @param Tag 처리에 사용할 태그입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPlayerStartTagOverride(const Core::FString& Tag);

		// 레벨 간 유지할 범용 세션 키 값 저장 및 조회
		/**
		 * @brief 세션 값을 설정합니다.
		 * @param Key 처리에 사용할 키입니다.
		 * @param Value 세션 값에 적용할 새 값입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetSessionValue(const Core::FString& Key, const Core::FString& Value);
		/**
		 * @brief 조회 세션 값 작업을 시도합니다.
		 * @param Key 처리에 사용할 키입니다.
		 * @param OutValue 값을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool TryGetSessionValue(const Core::FString& Key, Core::FString& OutValue) const;
		/**
		 * @brief 세션 값을 제거합니다.
		 * @param Key 처리에 사용할 키입니다.
		 */
		void RemoveSessionValue(const Core::FString& Key);
		/** @brief 세션 값 목록을 비웁니다. */
		void ClearSessionValues();

		// 타입별 게임 인스턴스 서브시스템 조회
		/**
		 * @brief 서브시스템을 반환합니다.
		 * @return 서브시스템의 주소입니다.
		 */
		template <typename T>
			requires std::derived_from<T, Engine::UGameInstanceSubsystem>
		T* GetSubsystem() const;

	private:
		/** @brief 서브시스템 목록입니다. */
		Engine::FSubsystemCollection mSubsystems{};
		/** @brief 현재 월드에 접근하는 포인터입니다. */
		Engine::UWorld* mCurrentWorld{};
		/** @brief 게임 인스턴스에 사용하는 선택 플레이어 폰 클래스 이름 문자열입니다. */
		Core::FString mSelectedPlayerPawnClassName{};
		/** @brief 게임 인스턴스에 사용하는 플레이어 시작점 태그 재정의 문자열입니다. */
		Core::FString mPlayerStartTagOverride{};
		/** @brief 세션 값 목록 항목을 키로 조회하는 매핑입니다. */
		Core::TMap<Core::FString, Core::FString> mSessionValues{};
		/** @brief Initialized 여부를 나타냅니다. */
		bool mInitialized{};
	};

	template <typename T>
		requires std::derived_from<T, Engine::UGameInstanceSubsystem>
	T* UGameInstance::GetSubsystem() const {
		return mSubsystems.Get<T>();
	}

}
