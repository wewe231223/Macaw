/**
 * @file FWorldSerializer.h
 * @brief 월드 액터와 컴포넌트의 직렬화 및 객체 참조 복원에 대한 선언입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Core/Guid.h"
#include "Core/GuidHash.h"
#include "Core/ReflectionMacros.h"

#include <memory>
#include <utility>

namespace Core {
    class FArchive;
}

namespace CoreUObject {
	class UObject;
}

namespace Engine {

    class FWorldContext;
    class AActor;
	class ULevel;
	class USceneComponent;
	class UWorld;

	// 프레임 분할 점진적 월드 로드가 유지하는 중간 직렬화 상태
	/** @brief 월드 데이터 로딩을 다음 프레임에 이어서 처리할 위치를 보관합니다. */
	struct FWorldIncrementalLoadState {
		/** @brief 월드 증분 로드 상태를 기본 초기 상태로 구성합니다. */
		FWorldIncrementalLoadState();
		/** @brief 월드 증분 로드 상태의 수명을 종료합니다. */
		~FWorldIncrementalLoadState();
		/** @brief 원본의 상태를 이동하여 월드 증분 로드 상태를 초기화합니다. */
		FWorldIncrementalLoadState(Engine::FWorldIncrementalLoadState&&) noexcept;
		/**
		 * @brief 오른쪽 피연산자의 상태를 월드 증분 로드 상태에 대입합니다.
		 * @return 대입 후 현재 객체의 참조입니다.
		 */
		Engine::FWorldIncrementalLoadState& operator=(Engine::FWorldIncrementalLoadState&&) noexcept;

		/** @brief 객체 목록 항목을 키로 조회하는 매핑입니다. */
		Core::TMap<Core::FGuid, CoreUObject::UObject*, Core::FGuidHash> mObjects{};
		/** @brief 월드 증분 로드 상태에서 사용하는 Attachments 목록입니다. */
		Core::TArray<std::pair<Engine::USceneComponent*, Core::FGuid>> mAttachments{};
		/** @brief 월드 증분 로드 상태에서 사용하는 대기 중인 액터 목록입니다. */
		Core::TArray<std::unique_ptr<Engine::AActor>> mPendingActors{};
		/** @brief 전체 액터 목록입니다. */
		Uint32 mTotalActors{};
		/** @brief Deserialized 액터 목록입니다. */
		Uint32 mDeserializedActors{};
		/** @brief 등록된 액터 목록입니다. */
		Uint32 mRegisteredActors{};
		/** @brief 액터 목록 배열 열기 여부를 나타냅니다. */
		bool mActorsArrayOpen{};
		/** @brief 레벨 객체 열기 여부를 나타냅니다. */
		bool mLevelObjectOpen{};
		/** @brief 월드 객체 열기 여부를 나타냅니다. */
		bool mWorldObjectOpen{};
		/** @brief 참조 목록 Bound 여부를 나타냅니다. */
		bool mReferencesBound{};
	};

    /**
     * @brief 월드 액터와 컴포넌트의 직렬화 및 객체 참조 복원을 담당합니다.
     */
    class FWorldSerializer {
    public:
        /**
         * @brief 월드의 액터·컴포넌트와 활성 카메라·입력 대상 참조를 직렬화합니다.
         * @param[in,out] Archive 모드에 따라 값을 읽거나 쓸 아카이브입니다.
         * @param[in] Context 직렬화할 월드 컨텍스트입니다.
         */
        static void Serialize(Core::FArchive& Archive, const Engine::FWorldContext* Context);

		// 원본 월드를 수정하지 않고 지정한 영속 액터 목록만 씬 형식으로 저장
		/**
		 * @brief 필터링된 월드를 아카이브에 기록하거나 복원합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param Actors 처리에 사용할 액터 목록입니다.
		 */
		static void SerializeFilteredWorld(Core::FArchive& Archive, const Engine::FWorldContext* Context, const Core::TArray<Engine::AActor*>& Actors);

        /**
         * @brief 액터 목록과 소유 컴포넌트 및 객체 식별자를 아카이브에 저장합니다.
         * @param[in,out] Archive 모드에 따라 값을 읽거나 쓸 아카이브입니다.
         * @param[in] Actors 직렬화하거나 수집할 액터 목록입니다.
         */
        static void SaveActors(Core::FArchive& Archive, const Core::TArray<Engine::AActor*>& Actors);

        /**
         * @brief 아카이브에서 액터와 컴포넌트를 생성하고 내부 객체 참조를 복원합니다.
         * @param[in,out] Archive 모드에 따라 값을 읽거나 쓸 아카이브입니다.
         * @return 로드한 액터들의 단독 소유 목록이며 오류는 아카이브에서 조회합니다.
         */
        static Core::TArray<std::unique_ptr<Engine::AActor>> LoadActors(Core::FArchive& Archive);

		// 점진적 월드 로드를 시작하고 전체 액터 수를 확보
		/**
		 * @brief 증분 로드를 시작합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param State 처리한 상태를 기록할 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool BeginIncrementalLoad(Core::FArchive& Archive, const Engine::FWorldContext* Context, Engine::FWorldIncrementalLoadState& State);

		// 셀 아카이브의 액터 배열 점진적 로드를 시작
		/**
		 * @brief 액터 목록 증분 로드를 시작합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param State 처리한 상태를 기록할 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool BeginActorsIncrementalLoad(Core::FArchive& Archive, Engine::FWorldIncrementalLoadState& State);

		// 다음 액터 하나의 직렬화 데이터를 역직렬화
		/**
		 * @brief 단계 Deserialize 액터에 필요한 상태를 한 단계 갱신합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @param OutActorLabel 액터 레이블을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool StepDeserializeActor(Core::FArchive& Archive, Engine::FWorldIncrementalLoadState& State, Core::FString& OutActorLabel);

		// 역직렬화된 모든 액터의 계층 부착과 객체 참조 바인딩 마무리
		/**
		 * @brief 월드 직렬화기의 Finalize Deserialized 액터 목록 동작을 처리합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool FinalizeDeserializedActors(Core::FArchive& Archive, Engine::FWorldIncrementalLoadState& State);

		// 기존 월드의 객체 맵을 합쳐 크로스 레벨 객체 참조와 부착 관계를 복원
		/**
		 * @brief 월드 직렬화기에서 계산하거나 보관한 Finalize 액터 목록 포함 월드 컨텍스트를 반환합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param World 작업을 수행할 월드입니다.
		 * @param State 처리한 상태를 기록할 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool FinalizeActorsWithWorldContext(Core::FArchive& Archive, const Engine::UWorld* World, Engine::FWorldIncrementalLoadState& State);

		// 다음 액터 하나를 영속 레벨에 등록하며 관련 에셋을 로드
		/**
		 * @brief 단계 등록 액터에 필요한 상태를 한 단계 갱신합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @param OutActorLabel 액터 레이블을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool StepRegisterActor(Core::FArchive& Archive, const Engine::FWorldContext* Context, Engine::FWorldIncrementalLoadState& State, Core::FString& OutActorLabel);

		// 다음 액터 하나를 지정한 대상 레벨에 등록
		/**
		 * @brief 단계 등록 액터 대상 레벨에 필요한 상태를 한 단계 갱신합니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param TargetLevel 처리에 사용할 대상 레벨입니다.
		 * @param State 작업에서 참고할 상태입니다.
		 * @param OutActorLabel 액터 레이블을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool StepRegisterActorToLevel(Core::FArchive& Archive, Engine::ULevel* TargetLevel, Engine::FWorldIncrementalLoadState& State, Core::FString& OutActorLabel);

		// 월드 참조와 월드 설정을 복원하고 컨테이너 닫기
		/**
		 * @brief 증분 로드를 마칩니다.
		 * @param Archive 읽기 또는 쓰기 방향과 저장 형식을 결정하는 직렬화 아카이브입니다.
		 * @param Context 처리에 사용할 컨텍스트입니다.
		 * @param State 처리한 상태를 기록할 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		static bool EndIncrementalLoad(Core::FArchive& Archive, const Engine::FWorldContext* Context, Engine::FWorldIncrementalLoadState& State);
    };

}
