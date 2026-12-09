/**
 * @file
 * @brief 지형 머티리얼 레이어 가중치와 채널 배치를 나타냅니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"
#include "CoreUObject/TObjectRef.h"

#include <memory>

namespace Asset {
    class UMaterial;
    class UTexture2D;
}

namespace Engine {

    /** @brief 엔진에서 사용하는 지형 가중치 맵 채널 개수 상수입니다. */
    inline constexpr Index_t LandscapeWeightmapChannelCount{4};

    /** @brief 타일이 보유하는 가중치 텍스처와 머티리얼 레이어의 채널 배치입니다. */
    struct FLandscapeWeightmapData {
        /** @brief 여러 사용자가 수명을 공유하는 텍스처 리소스입니다. */
        std::shared_ptr<Asset::UTexture2D> mTexture{};
        /** @brief 머티리얼 객체를 가리키는 비소유 참조입니다. */
        CoreUObject::TObjectRef<Asset::UMaterial> mMaterial{};
        Core::TStaticArray<Uint32, LandscapeWeightmapChannelCount> mChannelsByMaterialLayer{}; ///< 머티리얼 순서에 대응하는 RGBA 인덱스입니다.
    };

}
