/**
 * @file
 * @brief UI 에셋을 불러오고 저장하며 경로별로 캐싱합니다.
 * @ingroup Engine
 */

#include "Engine/UI/WidgetAssets.h"
#include "Asset/FAssetManager.h"
#include "CoreUObject/Reflection/Cast.h"
#include "Engine/UI/UWidgetAsset.h"

namespace Engine {

	/**
	 * @brief 위젯 에셋 타입 목록을 등록합니다.
	 * @param Assets 처리에 사용할 에셋 목록입니다.
	 * @return 요청한 작업을 처리했으면 true입니다.
	 */
	bool RegisterWidgetAssetTypes(Asset::FAssetManager& Assets) {
		Asset::FAssetTypeHandler Handler{};

		Handler.mClass = Engine::UWidgetAsset::StaticClass();
		Handler.mDefaultName = "Widget";
		Handler.mInitialize = [](CoreUObject::UObject& Object) {
			static_cast<Engine::UWidgetAsset&>(Object).InitializeDefaultLoadingScreen();
		};

		return Assets.RegisterAssetType(Asset::EAssetType::Widget, std::move(Handler));
	}

	/**
	 * @brief 위젯 에셋을 읽어 들입니다.
	 * @param Assets 처리에 사용할 에셋 목록입니다.
	 * @param Path 작업 대상 경로입니다.
	 * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
	 * @return 위젯 에셋의 주소입니다.
	 */
	Engine::UWidgetAsset* LoadWidgetAsset(Asset::FAssetManager& Assets, const std::filesystem::path& Path, Core::FString& Error) {
		return CoreUObject::Cast<Engine::UWidgetAsset>(Assets.LoadRegisteredAsset(Path, Asset::EAssetType::Widget, Error));
	}

	/**
	 * @brief 위젯 에셋을 생성합니다.
	 * @param Assets 처리에 사용할 에셋 목록입니다.
	 * @param Directory 처리에 사용할 디렉터리입니다.
	 * @param Name 작업 대상의 이름입니다.
	 * @param Path 작업 대상 경로입니다.
	 * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
	 * @return 위젯 에셋의 주소입니다.
	 */
	Engine::UWidgetAsset* CreateWidgetAsset(Asset::FAssetManager& Assets, const std::filesystem::path& Directory, const Core::FString& Name, std::filesystem::path& Path, Core::FString& Error) {
		return CoreUObject::Cast<Engine::UWidgetAsset>(Assets.CreateRegisteredAsset(Directory, Name, Asset::EAssetType::Widget, Path, Error));
	}

}
