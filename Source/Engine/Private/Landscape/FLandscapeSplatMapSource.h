/**
 * @file
 * @brief 지형의 영역별 레이어 블렌딩 맵과 갱신 상태를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Landscape/FLandscapeWeightmapData.h"

namespace Asset {
    class FAssetManager;
}

namespace Engine {

    /** @brief 전체 지형의 RGBA 가중치 원본을 읽어 컴포넌트별 텍스처를 생성합니다. */
    class FLandscapeSplatMapSource {
    public:
        /**
         * @brief 지형 스플랫 맵 소스를 읽어 들입니다.
         * @param Assets 처리에 사용할 에셋 목록입니다.
         * @param Path 작업 대상 경로입니다.
         * @param Error 오류가 발생했을 때 원인을 기록할 문자열입니다.
         * @return 로드입니다.
         */
        static std::shared_ptr<Engine::FLandscapeSplatMapSource> Load(Asset::FAssetManager& Assets, const Core::FString& Path, Core::FString& Error);
        /**
         * @brief 가중치 맵을 베이크합니다.
         * @param TileX 처리에 사용할 타일 X입니다.
         * @param TileY 처리에 사용할 타일 Y입니다.
         * @param TileQuads 처리에 사용할 타일 사각형 목록입니다.
         * @param TotalQuadsX 처리에 사용할 전체 사각형 목록 X입니다.
         * @param TotalQuadsY 처리에 사용할 전체 사각형 목록 Y입니다.
         * @return 베이크 가중치 맵입니다.
         */
        std::shared_ptr<Asset::UTexture2D> BakeWeightmap(Uint32 TileX, Uint32 TileY, Uint32 TileQuads, Uint64 TotalQuadsX, Uint64 TotalQuadsY) const;

    private:
        /**
         * @brief 지형 스플랫 맵 소스를 샘플링합니다.
         * @param GlobalX 처리에 사용할 전역 X입니다.
         * @param GlobalY 처리에 사용할 전역 Y입니다.
         * @param TotalQuadsX 처리에 사용할 전체 사각형 목록 X입니다.
         * @param TotalQuadsY 처리에 사용할 전체 사각형 목록 Y입니다.
         * @return 샘플입니다.
         */
        Core::TStaticArray<Uint8, LandscapeWeightmapChannelCount> Sample(Uint64 GlobalX, Uint64 GlobalY, Uint64 TotalQuadsX, Uint64 TotalQuadsY) const;

        /** @brief 지형 스플랫 맵 소스에 사용하는 너비입니다. */
        Uint32 mWidth{};
        /** @brief 지형 스플랫 맵 소스에 사용하는 높이입니다. */
        Uint32 mHeight{};
        Core::TArray<Uint8> mPixels{}; ///< 원본 픽셀을 행 우선 RGBA 바이트 순서로 보관합니다.
    };

}
