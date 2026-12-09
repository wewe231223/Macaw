/**
 * @file FWorldContext.h
 * @brief 하나의 월드와 엔진 식별자를 연결하는 수명 경계입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "Engine/ELevelTransitionMode.h"
#include "Engine/EWorldType.h"
#include "Engine/FWorldHandle.h"
#include "Engine/FEditorCameraState.h"

namespace Engine {

	class FSceneLoadJob;
    class UGameInstance;
    class UWorld;
    class UEngine;

	// 레벨 전환 상태 머신의 현재 단계
	/** @brief 새 레벨을 준비하고 월드에 적용하는 전환 단계를 구분합니다. */
	enum class ELevelTransitionPhase : Uint8 {
		/** @brief 대기 중입니다. */
		Idle = 0,
		/** @brief 대기 중인 로딩 화면에 해당하는 레벨 전환 Phase입니다. */
		PendingLoadingScreen = 1,
		/** @brief 장면로딩 비동기에 해당하는 레벨 전환 Phase입니다. */
		LoadingSceneAsync = 2
	};

	// 레벨 전환 요청에 필요한 전환 방식과 목적지 및 로딩창 설정
	/** @brief 대상 레벨과 로딩 화면 등의 전환 요청 설정을 보관합니다. */
	struct FLevelTransitionRequest {
		/** @brief 레벨 전환 요청에 사용하는 모드입니다. */
		Engine::ELevelTransitionMode mMode{Engine::ELevelTransitionMode::Direct};
		/** @brief 레벨 전환 요청에 사용하는 대상 장면 경로 문자열입니다. */
		Core::FString mTargetScenePath{};
		/** @brief 레벨 전환 요청에 사용하는 대상 플레이어 시작점 태그 문자열입니다. */
		Core::FString mTargetPlayerStartTag{};
		/** @brief 레벨 전환 요청에 사용하는 로딩 제목 문자열입니다. */
		Core::FString mLoadingTitle{};
		/** @brief 레벨 전환 요청에 사용하는 로딩 부제 문자열입니다. */
		Core::FString mLoadingSubtitle{};
		/** @brief 레벨 전환 요청에 사용하는 로딩 위젯 에셋 경로 문자열입니다. */
		Core::FString mLoadingWidgetAssetPath{};
	};

	// 월드 컨텍스트가 전환 동안 유지하는 세션 진행 상태
	/** @brief 현재 레벨 전환 요청의 진행 상태와 작업 결과를 보관합니다. */
	struct FLevelTransitionState {
		/** @brief Phase입니다. */
		Engine::ELevelTransitionPhase mPhase{Engine::ELevelTransitionPhase::Idle};
		/** @brief 레벨 전환 상태에 사용하는 현재 장면 경로 문자열입니다. */
		Core::FString mCurrentScenePath{};
		/** @brief 레벨 전환 상태에 사용하는 마지막 장면 경로 문자열입니다. */
		Core::FString mLastScenePath{};
		/** @brief 대기 중인 요청입니다. */
		Engine::FLevelTransitionRequest mPendingRequest{};
		/** @brief 전환 프레임 목록 Rendered입니다. */
		Uint32 mTransitionFramesRendered{};
		/** @brief 마지막 단계 프레임 갱신입니다. */
		Uint64 mLastStepTick{};
		/** @brief 레벨 전환 상태에 사용하는 로딩 제목 문자열입니다. */
		Core::FString mLoadingTitle{};
		/** @brief 레벨 전환 상태에 사용하는 로딩 부제 문자열입니다. */
		Core::FString mLoadingSubtitle{};
		/** @brief 레벨 전환 상태에 사용하는 로딩 위젯 에셋 경로 문자열입니다. */
		Core::FString mLoadingWidgetAssetPath{};
		/** @brief 복원 일시 정지 여부를 나타냅니다. */
		bool mRestorePaused{};
	};

    /**
     * @brief 하나의 월드와 엔진 식별자를 연결하는 수명 경계입니다.
     * @ingroup Engine
     */
    class FWorldContext {
    public:
        /**
         * @brief FWorldContext의 초기 상태와 전달받은 의존성을 구성합니다.
         */
        /**
         * @brief 지정한 용도의 월드와 영속 레벨을 생성합니다.
         * @param[in] Type 소유 월드의 편집 또는 실행 용도입니다.
         */
        explicit FWorldContext(Engine::EWorldType Type = Engine::EWorldType::Editor);

        /**
         * @brief 객체의 수명을 끝내고 소유한 리소스를 정리합니다.
         */
        ~FWorldContext();

    public:
        /**
         * @brief 현재 소속되거나 관리하는 월드의 비소유 주소를 반환합니다.
         * @return 조회한 값의 비소유 주소이며, 해당 값이 없으면 nullptr입니다.
         */
        Engine::UWorld* GetWorld() const;

		// 월드가 분리된 상태에서도 유지되는 컨텍스트의 월드 용도를 반환
		/**
		 * @brief 월드 타입을 반환합니다.
		 * @return 월드 타입입니다.
		 */
		Engine::EWorldType GetWorldType() const;

        /**
         * @brief 엔진에 등록된 컨텍스트의 월드 핸들을 반환합니다.
         * @return 엔진 등록 전에는 무효인 비소유 핸들입니다.
         */
        Engine::FWorldHandle GetHandle() const;

        /**
         * @brief 장면의 편집 카메라 상태를 반환합니다.
         * @return 수정 가능한 원근 카메라 상태입니다.
         */
        Engine::FEditorCameraState& GetEditorCamera();

        /**
         * @brief 장면의 편집 카메라 상태를 반환합니다.
         * @return 읽기 전용 원근 카메라 상태입니다.
         */
        const Engine::FEditorCameraState& GetEditorCamera() const;

		// 컨텍스트가 유지 중인 레벨 전환 상태 조회
		/**
		 * @brief 전환 상태를 반환합니다.
		 * @return 전환 상태에 대한 참조입니다.
		 */
		Engine::FLevelTransitionState& GetTransitionState();
		/**
		 * @brief 전환 상태를 반환합니다.
		 * @return 전환 상태에 대한 읽기 전용 참조입니다.
		 */
		const Engine::FLevelTransitionState& GetTransitionState() const;

		// 전환 상태를 대기 상태로 초기화
		/** @brief 전환 상태를 초기 상태로 되돌립니다. */
		void ResetTransitionState();

		// 점진적 맵 로딩 작업 조회 및 제어
		/**
		 * @brief 장면 로드 작업을 반환합니다.
		 * @return 장면 로드 작업의 주소입니다.
		 */
		Engine::FSceneLoadJob* GetSceneLoadJob() const;
		/**
		 * @brief 장면 로드 작업을 설정합니다.
		 * @param Job 소유권을 전달할 작업 객체입니다.
		 */
		void SetSceneLoadJob(std::unique_ptr<Engine::FSceneLoadJob> Job);
		/** @brief 장면 로드 작업을 취소합니다. */
		void CancelSceneLoadJob();
		/**
		 * @brief 장면로딩 상태인지 확인합니다.
		 * @return 장면로딩 조건을 만족하면 true입니다.
		 */
		bool IsLoadingScene() const;

		// 세션 동안 유지되는 게임 인스턴스 조회 및 생명주기 제어
		/**
		 * @brief 게임 인스턴스를 반환합니다.
		 * @return 게임 인스턴스의 주소입니다.
		 */
		Engine::UGameInstance* GetGameInstance() const;
		/**
		 * @brief 게임 인스턴스를 초기화합니다.
		 * @return 초기화 게임 인스턴스의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::UGameInstance* InitializeGameInstance();
		/** @brief 게임 인스턴스를 정리합니다. */
		void ShutdownGameInstance();

    private:
        /**
         * @brief 엔진이 월드 컨텍스트의 수명과 내부 갱신을 관리하도록 허용합니다.
         */
        friend class UEngine;

        /**
         * @brief 엔진이 발급한 식별자를 컨텍스트와 월드에 함께 반영합니다.
         * @param[in] Handle 엔진 슬롯과 발급 세대를 결합한 핸들입니다.
         */
        void SetHandle(Engine::FWorldHandle Handle);

		// 컨텍스트 핸들을 유지한 채 내부 월드 소유권 교체
		/**
		 * @brief 월드 컨텍스트에서 계산하거나 보관한 Swap 월드를 반환합니다.
		 * @param NextWorld 소유권을 전달할 다음 월드 객체입니다.
		 * @return 호출자가 소유권을 받는 Swap 월드 객체입니다.
		 */
		std::unique_ptr<Engine::UWorld> SwapWorld(std::unique_ptr<Engine::UWorld> NextWorld);

		// 선해제 전환을 위해 현재 월드 소유권을 분리하고 새 월드를 장착
		/**
		 * @brief 월드를 분리합니다.
		 * @return 호출자가 소유권을 받는 Detach 월드 객체입니다.
		 */
		std::unique_ptr<Engine::UWorld> DetachWorld();
		/**
		 * @brief 월드를 연결합니다.
		 * @param NextWorld 소유권을 전달할 다음 월드 객체입니다.
		 */
		void AttachWorld(std::unique_ptr<Engine::UWorld> NextWorld);

    private:
        /**
         * @brief 컨텍스트가 소유한 월드입니다.
         */
        std::unique_ptr<Engine::UWorld> mWorld{};

		// 월드 분리 중에도 유지되는 컨텍스트 용도
		/** @brief 월드 타입입니다. */
		Engine::EWorldType mWorldType{Engine::EWorldType::Editor};

		// 컨텍스트 수명 동안 레벨 전환을 가로질러 유지되는 게임 인스턴스
		/** @brief 월드 컨텍스트에서 수명을 관리하는 게임 인스턴스 객체입니다. */
		std::unique_ptr<Engine::UGameInstance> mGameInstance{};

        /**
         * @brief 컨텍스트와 소유 월드가 함께 사용하는 엔진 발급 식별자입니다.
         */
        Engine::FWorldHandle mHandle{};

        /**
         * @brief 장면 파일에 저장하는 원근 편집 카메라입니다.
         */
        Engine::FEditorCameraState mEditorCamera{};

		// 전환 전후로 유지되는 세션 전환 상태
		/** @brief 전환 상태입니다. */
		Engine::FLevelTransitionState mTransitionState{};

		// 프레임 분할 맵 로딩 작업 소유 포인터
		/** @brief 월드 컨텍스트에서 수명을 관리하는 장면 로드 작업 객체입니다. */
		std::unique_ptr<Engine::FSceneLoadJob> mSceneLoadJob{};
    };

}
