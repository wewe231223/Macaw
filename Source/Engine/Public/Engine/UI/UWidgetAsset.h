/**
 * @file
 * @brief 위젯 트리와 속성을 직렬화하는 UI 에셋 형식을 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector2.h"
#include "Core/Math/FVector4.h"
#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/UObject.h"
#include "Engine/UI/EProgressBarFillType.h"
#include "Engine/UI/FWidgetDrawList.h"

#include <memory>

#include "UWidgetAsset.generated.h"

namespace Asset {
	class FAssetManager;
}

namespace Engine {

	class UProgressBar;
	class UTextBlock;
	class UUserWidget;

	// UI 에셋 노드가 생성할 위젯 종류
	/** @brief UI 에셋에서 복원할 런타임 위젯 타입을 구분합니다. */
	UENUM()
	enum class EWidgetNodeType : Uint8 {
		/** @brief UI 에셋에서 이미지 위젯으로 복원하는 노드입니다. */
		Image,
		/** @brief UI 에셋에서 텍스트 블록 위젯으로 복원하는 노드입니다. */
		TextBlock,
		/** @brief UI 에셋에서 진행 막대 위젯으로 복원하는 노드입니다. */
		ProgressBar,
		/** @brief UI 에셋에서 버튼 위젯으로 복원하는 노드입니다. */
		Button
	};

	// 로딩 화면이나 HUD가 런타임 데이터를 자동 연결할 바인딩 역할
	/** @brief 외부 상태나 입력 동작과 연결할 위젯의 역할을 구분합니다. */
	UENUM()
	enum class EWidgetBindingRole : Uint8 {
		/** @brief 해당 동작을 적용하지 않습니다. */
		None,
		/** @brief 로딩 제목에 해당하는 위젯 바인딩 Role입니다. */
		LoadingTitle,
		/** @brief 로딩 상태에 해당하는 위젯 바인딩 Role입니다. */
		LoadingStatus,
		/** @brief 로딩 진행률에 해당하는 위젯 바인딩 Role입니다. */
		LoadingPercent,
		/** @brief 로딩 진행률에 해당하는 위젯 바인딩 Role입니다. */
		LoadingProgress
	};

	// 단일 UI 위젯 노드의 배치, 모양, 바인딩 직렬화 데이터
	/** @brief UI 에셋 트리 노드의 레이아웃, 스타일 및 자식 정보를 저장합니다. */
	struct FWidgetNodeData {
		/** @brief 위젯 노드 데이터에 사용하는 이름 문자열입니다. */
		Core::FString mName{"Widget"};
		/** @brief 위젯 노드 데이터에 사용하는 타입입니다. */
		Engine::EWidgetNodeType mType{Engine::EWidgetNodeType::Image};
		/** @brief 바인딩 Role입니다. */
		Engine::EWidgetBindingRole mBindingRole{Engine::EWidgetBindingRole::None};
		/** @brief 표시 여부를 나타냅니다. */
		bool mVisible{true};
		/** @brief 앞뒤 표시 순서입니다. */
		Int32 mZOrder{};

		/** @brief 앵커 최소입니다. */
		FVector2 mAnchorMin{0.0f, 0.0f};
		/** @brief 앵커 최대입니다. */
		FVector2 mAnchorMax{0.0f, 0.0f};
		/** @brief 오프셋 왼쪽입니다. */
		float mOffsetLeft{};
		/** @brief 오프셋 위입니다. */
		float mOffsetTop{};
		/** @brief 오프셋 오른쪽입니다. */
		float mOffsetRight{200.0f};
		/** @brief 오프셋 아래입니다. */
		float mOffsetBottom{48.0f};
		/** @brief 위젯 노드 데이터에 사용하는 정렬입니다. */
		FVector2 mAlignment{0.0f, 0.0f};

		/** @brief 위젯 노드 데이터에 사용하는 색상입니다. */
		FVector4 mColor{1.0f, 1.0f, 1.0f, 1.0f};
		/** @brief 배경 색상입니다. */
		FVector4 mBackgroundColor{0.11f, 0.14f, 0.19f, 0.95f};
		/** @brief 채우기 색상입니다. */
		FVector4 mFillColor{0.20f, 0.72f, 0.95f, 1.0f};
		/** @brief 테두리 색상입니다. */
		FVector4 mBorderColor{0.34f, 0.46f, 0.60f, 0.95f};
		/** @brief 테두리 두께입니다. */
		float mBorderThickness{2.0f};
		/** @brief 채우기 타입입니다. */
		Engine::EProgressBarFillType mFillType{Engine::EProgressBarFillType::LeftToRight};
		/** @brief 위젯 노드 데이터에 사용하는 진행률입니다. */
		float mPercent{0.5f};

		/** @brief 위젯 노드 데이터에 사용하는 텍스트 문자열입니다. */
		Core::FString mText{"Label"};
		/** @brief 글꼴 크기입니다. */
		float mFontSize{24.0f};
		/** @brief 가로 정렬입니다. */
		Engine::EWidgetHorizontalAlignment mHorizontalAlignment{Engine::EWidgetHorizontalAlignment::Left};
		/** @brief 세로 정렬입니다. */
		Engine::EWidgetVerticalAlignment mVerticalAlignment{Engine::EWidgetVerticalAlignment::Center};

		/** @brief 위젯 노드 데이터에 사용하는 텍스처 경로 문자열입니다. */
		Core::FString mTexturePath{};
	};

	// 위젯 에셋 인스턴스화 시 바인딩 역할별로 추출되는 런타임 위젯 참조 모음
	/** @brief UI 에셋에서 바인딩할 위젯 이름과 참조를 모읍니다. */
	struct FWidgetAssetBindings {
		/** @brief 제목 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mTitleText{};
		/** @brief 상태 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mStatusText{};
		/** @brief 진행률 텍스트에 접근하는 포인터입니다. */
		Engine::UTextBlock* mPercentText{};
		/** @brief 진행 막대에 접근하는 포인터입니다. */
		Engine::UProgressBar* mProgressBar{};
	};

	// 콘텐츠 브라우저에서 편집하고 런타임에 인스턴스화하는 인게임 UI 위젯 에셋
	/** @brief 위젯 트리와 속성을 직렬화하는 UI 에셋 형식을 제공합니다. */
	UCLASS()
	class UWidgetAsset final : public CoreUObject::UObject {
		GENERATED_BODY()

	public:
		/** @brief 위젯 에셋을 기본 초기 상태로 구성합니다. */
		UWidgetAsset();
		/** @brief 위젯 에셋의 수명을 종료합니다. */
		~UWidgetAsset() override;

	public:
		// 기본 로딩 화면 구성으로 에셋 노드 목록 초기화
		/** @brief 기본 로딩 화면을 초기화합니다. */
		void InitializeDefaultLoadingScreen();

		// 직렬화로 깊은 복사본 생성
		/**
		 * @brief 위젯 에셋을 복제합니다.
		 * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
		 * @return 호출자가 소유권을 받는 복제 객체입니다.
		 */
		std::unique_ptr<Engine::UWidgetAsset> Duplicate(Core::FString& Error) const;

		// 저장된 노드 구성을 실제 런타임 UUserWidget 트리로 생성
		/**
		 * @brief 사용자 위젯을 생성합니다.
		 * @param Assets 처리에 사용할 에셋 목록입니다.
		 * @param OutBindings 바인딩 목록을 돌려받을 출력 인수입니다.
		 * @return 호출자가 소유권을 받는 사용자 위젯 객체입니다.
		 */
		std::unique_ptr<Engine::UUserWidget> CreateUserWidget(Asset::FAssetManager* Assets, Engine::FWidgetAssetBindings* OutBindings = nullptr) const;

		/**
		 * @brief 노드 목록을 반환합니다.
		 * @return 노드 목록에 대한 읽기 전용 참조입니다.
		 */
		const Core::TArray<Engine::FWidgetNodeData>& GetNodes() const;
		/**
		 * @brief Mutable 노드 목록을 반환합니다.
		 * @return 노드 목록에 대한 참조입니다.
		 */
		Core::TArray<Engine::FWidgetNodeData>& GetMutableNodes();
		/**
		 * @brief 노드를 반환합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 노드의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		Engine::FWidgetNodeData* GetNode(Index_t Index);
		/**
		 * @brief 노드를 반환합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 노드의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
		 */
		const Engine::FWidgetNodeData* GetNode(Index_t Index) const;
		/**
		 * @brief 노드를 추가합니다.
		 * @param Node 처리에 사용할 노드입니다.
		 * @return 추가 노드입니다.
		 */
		Index_t AddNode(const Engine::FWidgetNodeData& Node);
		/**
		 * @brief 노드를 제거합니다.
		 * @param Index 처리에 사용할 인덱스입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool RemoveNode(Index_t Index);
		/**
		 * @brief 노드를 이동합니다.
		 * @param FromIndex 처리에 사용할 시작 인덱스입니다.
		 * @param ToIndex 처리에 사용할 대상 인덱스입니다.
		 * @return 요청한 작업을 처리했으면 true입니다.
		 */
		bool MoveNode(Index_t FromIndex, Index_t ToIndex);

		void Serialize(Core::FArchive& Archive) override;

	private:
		/** @brief 위젯 에셋에서 사용하는 노드 목록입니다. */
		Core::TArray<Engine::FWidgetNodeData> mNodes{};
	};

}
