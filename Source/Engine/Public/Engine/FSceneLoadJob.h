/**
 * @file
 * @brief 레벨 로딩을 단계적으로 수행하고 진행 상태와 오류를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "Engine/EWorldType.h"
#include "Engine/FWorldSerializer.h"

#include <atomic>
#include <filesystem>
#include <memory>
#include <thread>

namespace Asset {
	class FAssetManager;
}

namespace PhysicsRuntime {
	class FClothingSystemRuntimeModuleNv;
	class FPhysicsRuntime;
}

namespace Serialization {
	class FJsonArchive;
}

namespace Engine {

	class FProject;
	class FWorldContext;

	// 점진적 맵 로딩 작업의 현재 단계
	/** @brief 장면 로딩 작업의 예약, 처리 및 완료 상태입니다. */
	enum class ESceneLoadJobState : Uint8 {
		/** @brief 대기 중입니다. */
		Idle,
		/** @brief Parsing 비동기에 해당하는 장면 로드 작업 상태입니다. */
		ParsingAsync,
		/** @brief Preparing 월드에 해당하는 장면 로드 작업 상태입니다. */
		PreparingWorld,
		/** @brief Deserializing 액터 목록에 해당하는 장면 로드 작업 상태입니다. */
		DeserializingActors,
		/** @brief Registering 액터 목록에 해당하는 장면 로드 작업 상태입니다. */
		RegisteringActors,
		/** @brief 준비됨에 해당하는 장면 로드 작업 상태입니다. */
		Ready,
		/** @brief 작업을 진행하는 중 오류가 발생했습니다. */
		Failed
	};

	// 워커 스레드 파일 파싱과 프레임 분할 액터·에셋 등록으로 실제 로딩 진행률을 제공하는 씬 로더
	/** @brief 레벨 로딩을 단계적으로 수행하고 진행 상태와 오류를 관리합니다. */
	class FSceneLoadJob {
	public:
		/** @brief 장면 로드 작업을 기본 초기 상태로 구성합니다. */
		FSceneLoadJob();
		/** @brief 장면 로드 작업의 수명을 종료합니다. */
		~FSceneLoadJob();

		/** @brief 장면 로드 작업의 복사 생성을 금지합니다. */
		FSceneLoadJob(const Engine::FSceneLoadJob&) = delete;
		/**
		 * @brief 오른쪽 피연산자의 상태를 장면 로드 작업에 대입합니다.
		 * @return 대입 후 현재 객체의 참조입니다.
		 */
		Engine::FSceneLoadJob& operator=(const Engine::FSceneLoadJob&) = delete;

	public:
		// 대상 씬 경로에 대한 점진적 로딩 시작
		/**
		 * @brief 장면 로드 작업을 시작합니다.
		 * @param ResolvedPath 처리에 사용할 Resolved 경로입니다.
		 * @param Project 처리에 사용할 프로젝트입니다.
		 * @param Assets 처리에 사용할 에셋 목록입니다.
		 * @param PhysicsRuntime 처리에 사용할 물리 런타임입니다.
		 * @param ClothingSystem 처리에 사용할 클로딩 시스템입니다.
		 * @param WorldType 처리에 사용할 월드 타입입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool Start(const std::filesystem::path& ResolvedPath, Engine::FProject* Project, Asset::FAssetManager* Assets, PhysicsRuntime::FPhysicsRuntime* PhysicsRuntime, PhysicsRuntime::FClothingSystemRuntimeModuleNv* ClothingSystem, Engine::EWorldType WorldType);

		// 프레임당 시간 예산 내에서 다음 로딩 단계를 진행
		/**
		 * @brief 단계에 필요한 상태를 한 단계 갱신합니다.
		 * @param BudgetMilliseconds 처리에 사용할 예산 Milliseconds입니다.
		 */
		void Step(float BudgetMilliseconds);

		// 진행 중인 로딩과 워커 스레드를 안전하게 중단
		/** @brief 장면 로드 작업을 취소합니다. */
		void Cancel();

		/**
		 * @brief 상태를 반환합니다.
		 * @return 상태입니다.
		 */
		Engine::ESceneLoadJobState GetState() const;
		/**
		 * @brief 활성 상태인지 확인합니다.
		 * @return 활성 조건을 만족하면 true입니다.
		 */
		bool IsActive() const;
		/**
		 * @brief 준비됨 상태인지 확인합니다.
		 * @return 준비됨 조건을 만족하면 true입니다.
		 */
		bool IsReady() const;
		/**
		 * @brief 실패가 있는지 확인합니다.
		 * @return 실패가 있으면 true입니다.
		 */
		bool HasFailed() const;

		// 실제 파싱·역직렬화·등록 완료 비율을 반환
		/**
		 * @brief 진행률을 반환합니다.
		 * @return 진행률입니다.
		 */
		float GetProgress() const;
		/**
		 * @brief 상태 텍스트를 반환합니다.
		 * @return 상태 텍스트에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetStatusText() const;
		/**
		 * @brief 오류를 반환합니다.
		 * @return 오류에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetError() const;

		// 완료된 월드 컨텍스트 소유권 이전
		/**
		 * @brief 장면 로드 작업의 획득 컨텍스트 동작을 처리합니다.
		 * @return 호출자가 소유권을 받는 획득 컨텍스트 객체입니다.
		 */
		std::unique_ptr<Engine::FWorldContext> TakeContext();

	private:
		/** @brief 장면 로드 작업의 Join Worker 동작을 처리합니다. */
		void JoinWorker();
		/**
		 * @brief 장면 로드 작업의 Fail 동작을 처리합니다.
		 * @param Message 처리에 사용할 메시지입니다.
		 */
		void Fail(const Core::FString& Message);

	private:
		/** @brief Resolved 경로입니다. */
		std::filesystem::path mResolvedPath{};
		/** @brief 파티션 매니페스트 경로입니다. */
		std::filesystem::path mPartitionManifestPath{};
		/** @brief 영구 JSON 사용할지 지정합니다. */
		bool mUsePersistentJson{};
		/** @brief 프로젝트에 접근하는 포인터입니다. */
		Engine::FProject* mProject{};
		/** @brief 에셋 목록에 접근하는 포인터입니다. */
		Asset::FAssetManager* mAssets{};
		/** @brief 물리 런타임에 접근하는 포인터입니다. */
		PhysicsRuntime::FPhysicsRuntime* mPhysicsRuntime{};
		/** @brief 클로딩 시스템에 접근하는 포인터입니다. */
		PhysicsRuntime::FClothingSystemRuntimeModuleNv* mClothingSystem{};
		/** @brief 월드 타입입니다. */
		Engine::EWorldType mWorldType{Engine::EWorldType::Game};

		/** @brief 장면 로드 작업에서 수명을 관리하는 아카이브 객체입니다. */
		std::unique_ptr<Serialization::FJsonArchive> mArchive{};
		/** @brief 장면 로드 작업에서 수명을 관리하는 로드된 컨텍스트 객체입니다. */
		std::unique_ptr<Engine::FWorldContext> mLoadedContext{};
		/** @brief 로드 상태입니다. */
		Engine::FWorldIncrementalLoadState mLoadState{};

		/** @brief 파싱 Thread입니다. */
		std::jthread mParseThread{};
		/** @brief 파싱 Finished 여부를 나타냅니다. */
		std::atomic<bool> mParseFinished{};
		/** @brief 파싱 성공 여부를 나타냅니다. */
		bool mParseSucceeded{};
		/** @brief 장면 로드 작업에 사용하는 파싱 오류 문자열입니다. */
		Core::FString mParseError{};

		/** @brief 장면 로드 작업에 사용하는 상태입니다. */
		Engine::ESceneLoadJobState mState{Engine::ESceneLoadJobState::Idle};
		/** @brief 장면 로드 작업에 사용하는 진행률입니다. */
		float mProgress{};
		/** @brief 장면 로드 작업에 사용하는 상태 텍스트 문자열입니다. */
		Core::FString mStatusText{};
		/** @brief 장면 로드 작업에 사용하는 오류 문자열입니다. */
		Core::FString mError{};
	};

}
