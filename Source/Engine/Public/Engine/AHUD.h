/**
 * @file
 * @brief 플레이어의 화면에 표시할 HUD를 구성하는 액터의 공통 동작을 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector2.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/AActor.h"

#include <memory>

#include "AHUD.generated.h"

namespace Engine {

	class APlayerController;
	class UUserWidget;
	struct FWidgetDrawList;

	// 월드 단위 인게임 HUD 위젯을 소유하고 그리기 커맨드를 수집하는 액터
	/** @brief 플레이어의 화면에 표시할 HUD를 구성하는 액터의 공통 동작을 제공합니다. */
	UCLASS()
	class AHUD : public Engine::AActor {
		GENERATED_BODY()

	public:
		/** @brief AHUD를 기본 초기 상태로 구성합니다. */
		AHUD();
		/** @brief AHUD의 수명을 종료합니다. */
		~AHUD() override;

	public:
		void BeginPlay() override;
		void Tick(float DeltaTime) override;
		void EndPlay() override;

		/**
		 * @brief 소유하는 플레이어 컨트롤러를 반환합니다.
		 * @return 소유하는 플레이어 컨트롤러의 주소입니다.
		 */
		Engine::APlayerController* GetOwningPlayerController() const;
		/**
		 * @brief 소유하는 플레이어 컨트롤러를 설정합니다.
		 * @param Controller 처리에 사용할 컨트롤러입니다.
		 */
		void SetOwningPlayerController(Engine::APlayerController* Controller);

		/**
		 * @brief HUD 표시 상태인지 확인합니다.
		 * @return HUD 표시 조건을 만족하면 true입니다.
		 */
		bool IsHUDVisible() const;
		/**
		 * @brief HUD 표시를 설정합니다.
		 * @param Visible 표시 여부를 지정합니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool SetHUDVisible(bool Visible);

		// 위젯 소유권을 등록하고 뷰포트 표시 계층에 추가
		/**
		 * @brief 위젯을 추가합니다.
		 * @param Widget 소유권을 전달할 위젯 객체입니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool AddWidget(std::unique_ptr<Engine::UUserWidget> Widget, Int32 ZOrder = 0);
		/**
		 * @brief 위젯 시작 에셋을 추가합니다.
		 * @param AssetPath 처리에 사용할 에셋 경로입니다.
		 * @param ZOrder 명령의 앞뒤 표시 순서를 정하는 값입니다.
		 * @return 추가 위젯 시작 에셋의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::UUserWidget* AddWidgetFromAsset(const Core::FString& AssetPath, Int32 ZOrder = 0);
		/**
		 * @brief 위젯을 제거합니다.
		 * @param Widget 처리에 사용할 위젯입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RemoveWidget(Engine::UUserWidget* Widget);
		/** @brief 위젯 목록을 비웁니다. */
		void ClearWidgets();

		/**
		 * @brief 위젯 목록을 반환합니다.
		 * @return 위젯 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TArray<std::unique_ptr<Engine::UUserWidget>>& GetWidgets() const;

		// 현재 HUD에 등록된 가시 위젯을 드로우 리스트에 수집
		/**
		 * @brief HUD 그리기 명령 목록을 수집합니다.
		 * @param OutDrawList 그리기목록을 돌려받을 출력 인수입니다.
		 * @param ViewportSize 처리에 사용할 뷰포트 크기입니다.
		 */
		virtual void CollectHUDDrawCommands(Engine::FWidgetDrawList& OutDrawList, const FVector2& ViewportSize) const;

		// 포인터 이동 및 클릭 입력을 활성 위젯에 전달
		/**
		 * @brief 포인터 이동을 처리합니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @param ViewportSize 처리에 사용할 뷰포트 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool HandlePointerMove(const FVector2& PointerPosition, const FVector2& ViewportSize);
		/**
		 * @brief 포인터 누름을 처리합니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @param ViewportSize 처리에 사용할 뷰포트 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool HandlePointerDown(const FVector2& PointerPosition, const FVector2& ViewportSize);
		/**
		 * @brief 포인터 뗌을 처리합니다.
		 * @param PointerPosition 처리에 사용할 포인터 위치입니다.
		 * @param ViewportSize 처리에 사용할 뷰포트 크기입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		virtual bool HandlePointerUp(const FVector2& PointerPosition, const FVector2& ViewportSize);

	private:
		/** @brief HUD 표시할지 지정합니다. */
		UPROPERTY(Edit, Serialize, Category = "HUD", Getter = IsHUDVisible, Setter = SetHUDVisible)
		bool mShowHUD{true};

		/** @brief 플레이어 소유자 객체를 가리키는 비소유 참조입니다. */
		CoreUObject::TObjectRef<Engine::APlayerController> mPlayerOwner{};
		/** @brief AHUD에서 사용하는 위젯 목록입니다. */
		Core::TArray<std::unique_ptr<Engine::UUserWidget>> mWidgets{};
	};

}
