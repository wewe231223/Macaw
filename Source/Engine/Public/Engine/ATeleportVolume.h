/**
 * @file
 * @brief 볼륨과 겹친 액터를 목적지로 이동하고 필요한 스트리밍 상태를 준비합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FRotator.h"
#include "Core/Math/FTransform.h"
#include "Core/Math/FVector.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/AActor.h"
#include "Engine/Component/UPrimitiveComponent.h"
#include "ATeleportVolume.generated.h"

namespace Engine {

	class UBoxComponent;

	// 같은 맵 내에서 원거리 목적지 셀을 먼저 로드한 뒤 플레이어나 차량을 순간이동시키는 볼륨 액터
	/** @brief 볼륨과 겹친 액터를 목적지로 이동하고 필요한 스트리밍 상태를 준비합니다. */
	UCLASS()
	class ATeleportVolume final : public Engine::AActor {
		GENERATED_BODY()

	public:
		/** @brief 텔레포트 볼륨을 기본 초기 상태로 구성합니다. */
		ATeleportVolume();
		/** @brief 텔레포트 볼륨의 수명을 종료합니다. */
		~ATeleportVolume() override;

	public:
		bool InitializeDefaultComponents() override;
		void BeginPlay() override;
		void Tick(float DeltaTime) override;
		void EndPlay() override;

		/**
		 * @brief 대상 플레이어 시작점 태그를 반환합니다.
		 * @return 대상 플레이어 시작점 태그에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetTargetPlayerStartTag() const;
		/**
		 * @brief 대상 플레이어 시작점 태그를 설정합니다.
		 * @param Tag 처리에 사용할 태그입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetPlayerStartTag(const Core::FString& Tag);

		/**
		 * @brief 대상 액터 이름을 반환합니다.
		 * @return 대상 액터 이름에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetTargetActorName() const;
		/**
		 * @brief 대상 액터 이름을 설정합니다.
		 * @param Name 작업 대상의 이름입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetActorName(const Core::FString& Name);

		/**
		 * @brief 대상 위치를 반환합니다.
		 * @return 대상 위치에 대한 읽기 전용 참조입니다.
		 */
		const FVector& GetTargetLocation() const;
		/**
		 * @brief 대상 위치를 설정합니다.
		 * @param Location 처리에 사용할 위치입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetLocation(const FVector& Location);

		/**
		 * @brief 대상 회전을 반환합니다.
		 * @return 대상 회전에 대한 읽기 전용 참조입니다.
		 */
		const FRotator& GetTargetRotation() const;
		/**
		 * @brief 대상 회전을 설정합니다.
		 * @param Rotation 처리에 사용할 회전입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTargetRotation(const FRotator& Rotation);

		/**
		 * @brief 도착 Z 오프셋을 반환합니다.
		 * @return 도착 Z 오프셋입니다.
		 */
		float GetArrivalZOffset() const;
		/**
		 * @brief 도착 Z 오프셋을 설정합니다.
		 * @param Offset 처리에 사용할 오프셋입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetArrivalZOffset(float Offset);

		/**
		 * @brief 순간이동 시 목적지 회전을 액터에 적용하도록 설정했는지 확인합니다.
		 * @return 목적지의 회전을 사용하도록 설정했으면 true입니다.
		 */
		bool ShouldApplyTargetRotation() const;
		/**
		 * @brief 순간이동 시 목적지 회전을 적용할지 설정합니다.
		 * @param Apply 적용 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetApplyTargetRotation(bool Apply);

		/**
		 * @brief 순간이동 후 액터의 이동 속도를 초기화하도록 설정했는지 확인합니다.
		 * @return 도착 후 속도 초기화를 사용하면 true입니다.
		 */
		bool ShouldResetVelocity() const;
		/**
		 * @brief 순간이동 후 액터의 이동 속도를 초기화할지 설정합니다.
		 * @param Reset 초기화 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetResetVelocity(bool Reset);

		/**
		 * @brief 폰 전용 상태인지 확인합니다.
		 * @return 폰 전용 조건을 만족하면 true입니다.
		 */
		bool IsPawnOnly() const;
		/**
		 * @brief 폰 전용을 설정합니다.
		 * @param PawnOnly 폰 전용 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetPawnOnly(bool PawnOnly);

		/**
		 * @brief 이 볼륨에서 순간이동을 시작할 수 있도록 활성화했는지 확인합니다.
		 * @return 볼륨에서 순간이동을 허용하면 true입니다.
		 */
		bool IsTeleportEnabled() const;
		/**
		 * @brief 텔레포트 활성화를 설정합니다.
		 * @param Enabled 이 기능의 활성화 여부입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetTeleportEnabled(bool Enabled);

		/**
		 * @brief 순간이동 후 볼륨을 다시 사용하기까지의 대기 시간을 반환합니다.
		 * @return 대기 시간입니다. 단위는 초입니다.
		 */
		float GetCooldownSeconds() const;
		/**
		 * @brief 순간이동 간 최소 대기 시간을 설정합니다.
		 * @param Seconds 0 이상의 유한한 초 단위 값입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetCooldownSeconds(float Seconds);

		/**
		 * @brief 목적지 준비 중 로딩 화면을 표시하도록 설정했는지 확인합니다.
		 * @return 목적지 스트리밍 동안 로딩 화면을 사용하면 true입니다.
		 */
		bool ShouldUseLoadingScreen() const;
		/**
		 * @brief 목적지 주변의 셀을 준비할 때 로딩 화면을 표시할지 설정합니다.
		 * @param UseLoadingScreen 로딩 화면을 사용할지 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetUseLoadingScreen(bool UseLoadingScreen);

		/**
		 * @brief 로딩 위젯 에셋 경로를 반환합니다.
		 * @return 로딩 위젯 에셋 경로에 대한 읽기 전용 참조입니다.
		 */
		const Core::FString& GetLoadingWidgetAssetPath() const;
		/**
		 * @brief 로딩 위젯 에셋 경로를 설정합니다.
		 * @param Path 작업 대상 경로입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetLoadingWidgetAssetPath(const Core::FString& Path);

		/**
		 * @brief 트리거 상자를 반환합니다.
		 * @return 트리거 상자의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::UBoxComponent* GetTriggerBox() const;

		// 양방향 포탈 도착 직후 재진입을 막기 위해 도착 볼륨의 쿨다운을 설정
		/** @brief 다른 볼륨에서 도착했을 때 바로 역방향으로 순간이동하지 않도록 대기 시간을 확보합니다. */
		void NotifyIncomingArrival();

	private:
		/**
		 * @brief 시작 겹침을 처리합니다.
		 * @param OverlappedComponent 처리에 사용할 Overlapped 컴포넌트입니다.
		 * @param OtherActor 처리에 사용할 비교 대상 액터입니다.
		 * @param OtherComponent 처리에 사용할 비교 대상 컴포넌트입니다.
		 */
		void HandleBeginOverlap(Engine::UPrimitiveComponent* OverlappedComponent, Engine::AActor* OtherActor, Engine::UPrimitiveComponent* OtherComponent);
		/**
		 * @brief 목적지를 해석합니다.
		 * @param OutTransform 변환을 돌려받을 출력 인수입니다.
		 * @param OutTargetVolume 대상 볼륨을 돌려받을 출력 인수입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool ResolveDestination(FTransform& OutTransform, Engine::ATeleportVolume*& OutTargetVolume) const;
		/**
		 * @brief 액터 모션을 초기 상태로 되돌립니다.
		 * @param TargetActor 처리에 사용할 대상 액터입니다.
		 */
		void ResetActorMotion(Engine::AActor& TargetActor) const;
		/** @brief 텔레포트 볼륨의 Complete 대기 중인 텔레포트 동작을 처리합니다. */
		void CompletePendingTeleport();
		/** @brief 대기 중인 텔레포트를 취소합니다. */
		void CancelPendingTeleport();

	private:
		/** @brief 텔레포트 볼륨에 사용하는 대상 플레이어 시작점 태그 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = GetTargetPlayerStartTag, Setter = SetTargetPlayerStartTag)
		Core::FString mTargetPlayerStartTag{};

		/** @brief 텔레포트 볼륨에 사용하는 대상 액터 이름 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = GetTargetActorName, Setter = SetTargetActorName)
		Core::FString mTargetActorName{};

		/** @brief 텔레포트 볼륨에 적용되는 대상 위치 벡터입니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = GetTargetLocation, Setter = SetTargetLocation)
		FVector mTargetLocation{};

		/** @brief 대상 회전입니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = GetTargetRotation, Setter = SetTargetRotation)
		FRotator mTargetRotation{};

		/** @brief 도착 Z 오프셋입니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = GetArrivalZOffset, Setter = SetArrivalZOffset)
		float mArrivalZOffset{0.5f};

		/** @brief 적용 대상 회전 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = ShouldApplyTargetRotation, Setter = SetApplyTargetRotation)
		bool mApplyTargetRotation{true};

		/** @brief 초기화 속도 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = ShouldResetVelocity, Setter = SetResetVelocity)
		bool mResetVelocity{true};

		/** @brief 폰 전용 여부를 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = IsPawnOnly, Setter = SetPawnOnly)
		bool mPawnOnly{true};

		/** @brief 활성화되어 있는지 나타냅니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = IsTeleportEnabled, Setter = SetTeleportEnabled)
		bool mEnabled{true};

		/** @brief 재사용대기시간 초입니다. */
		UPROPERTY(Edit, Serialize, Category = "Teleport", Getter = GetCooldownSeconds, Setter = SetCooldownSeconds)
		float mCooldownSeconds{2.0f};

		/** @brief 로딩 화면 사용할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "Loading UI", Getter = ShouldUseLoadingScreen, Setter = SetUseLoadingScreen)
		bool mUseLoadingScreen{true};

		/** @brief 텔레포트 볼륨에 사용하는 로딩 위젯 에셋 경로 문자열입니다. */
		UPROPERTY(Edit, Serialize, Category = "Loading UI", Meta = (AssetType = "Widget", EmptyLabel = "Default Loading Screen"), Getter = GetLoadingWidgetAssetPath, Setter = SetLoadingWidgetAssetPath)
		Core::FString mLoadingWidgetAssetPath{};

		/** @brief 겹침 핸들입니다. */
		CoreUObject::FDelegateHandle mOverlapHandle{};
		/** @brief 재사용대기시간 Remaining입니다. */
		float mCooldownRemaining{};
		/** @brief 텔레포트 입력 진행률 여부를 나타냅니다. */
		bool mTeleportInProgress{};
		/** @brief 대기 중인 Elapsed입니다. */
		float mPendingElapsed{};
		/** @brief 대기 중인 액터 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::AActor> mPendingActor{};
		/** @brief 대기 중인 대상 볼륨 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::ATeleportVolume> mPendingTargetVolume{};
		/** @brief 대기 중인 변환입니다. */
		FTransform mPendingTransform{};
		/** @brief 텔레포트 볼륨에 사용하는 대기 중인 소스 이름 문자열입니다. */
		Core::FString mPendingSourceName{};
		/** @brief 텔레포트 볼륨에 사용하는 Grace 소스 이름 문자열입니다. */
		Core::FString mGraceSourceName{};
		/** @brief Grace 소스 Remaining입니다. */
		float mGraceSourceRemaining{};
		/** @brief 셀 목록 준비됨 Elapsed입니다. */
		float mCellsReadyElapsed{};
		/** @brief 도착 Settle 프레임 목록입니다. */
		Uint32 mArrivalSettleFrames{};
		/** @brief 대기 중인 Used 로딩 화면 여부를 나타냅니다. */
		bool mPendingUsedLoadingScreen{};
	};

}
