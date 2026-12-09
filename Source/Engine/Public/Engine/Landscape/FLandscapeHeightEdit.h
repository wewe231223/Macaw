/**
 * @file
 * @brief 브러시가 적용된 높이 샘플을 지형 컴포넌트에 반영합니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/Landscape/FLandscapeHeightmapRegion.h"

#include <cstdint>

namespace Engine {
    class ALandscape;
    class FLandscapeHeightmapSource;

    /** @brief 브러시가 적용된 높이 샘플을 지형 컴포넌트에 반영합니다. */
    class FLandscapeHeightEdit {
    private:
        /** @brief 지형에서 지형 높이 편집의 내부 상태에 접근할 수 있도록 허용합니다. */
        friend class ALandscape;

    private:
        /**
         * @brief 전달받은 지형 정보로 지형 높이 편집을 초기화합니다.
         * @param Landscape 처리에 사용할 지형입니다.
         * @param Source 처리에 사용할 소스입니다.
         * @param SizeX 처리에 사용할 크기 X입니다.
         * @param SizeY 처리에 사용할 크기 Y입니다.
         * @param FlipY 뒤집기 Y 여부를 지정합니다.
         */
        FLandscapeHeightEdit(Engine::ALandscape& Landscape, const Engine::FLandscapeHeightmapSource* Source, Int32 SizeX, Int32 SizeY, bool FlipY);

    public:
        /**
         * @brief 크기 X를 반환합니다.
         * @return 크기 X입니다.
         */
        Int32 GetSizeX() const;
        /**
         * @brief 크기 Y를 반환합니다.
         * @return 크기 Y입니다.
         */
        Int32 GetSizeY() const;
        /**
         * @brief 높이를 읽습니다.
         * @param X X축 값입니다.
         * @param Y Y축 값입니다.
         * @return 높이입니다.
         */
        float ReadHeight(std::int64_t X, std::int64_t Y) const;
        /**
         * @brief 높이를 추가합니다.
         * @param X X축 값입니다.
         * @param Y Y축 값입니다.
         * @param Delta 처리에 사용할 변화량입니다.
         */
        void AddHeight(Int32 X, Int32 Y, double Delta);
        /**
         * @brief 지형 높이 편집의 블렌딩 높이 동작을 처리합니다.
         * @param X X축 값입니다.
         * @param Y Y축 값입니다.
         * @param TargetHeight 처리에 사용할 대상 높이입니다.
         * @param Alpha 처리에 사용할 알파입니다.
         */
        void BlendHeight(Int32 X, Int32 Y, double TargetHeight, double Alpha);

    private:
        /**
         * @brief 지형 높이 편집의 Modify 높이 동작을 처리합니다.
         * @param X X축 값입니다.
         * @param Y Y축 값입니다.
         * @param Amount 처리에 사용할 Amount입니다.
         * @param TargetHeight 처리에 사용할 대상 높이입니다.
         */
        void ModifyHeight(Int32 X, Int32 Y, double Amount, const double* TargetHeight);
        /**
         * @brief 지형 높이 편집을 남은 항목을 처리합니다.
         * @return 요청한 작업을 처리했으면 true입니다.
         */
        bool Flush();

    private:
        /** @brief 지형 높이 편집에 사용하는 지형입니다. */
        Engine::ALandscape& mLandscape;
        /** @brief 소스에 접근하는 포인터입니다. */
        const Engine::FLandscapeHeightmapSource* mSource{};
        /** @brief Encoding입니다. */
        Engine::FLandscapeHeightEncoding mEncoding{};
        /** @brief 크기 X입니다. */
        Int32 mSizeX{};
        /** @brief 크기 Y입니다. */
        Int32 mSizeY{};
        /** @brief 뒤집기 Y 여부를 나타냅니다. */
        bool mFlipY{};
        /** @brief 최소 X입니다. */
        Int32 mMinX{};
        /** @brief 최소 Y입니다. */
        Int32 mMinY{};
        /** @brief 최대 X입니다. */
        Int32 mMaxX{-1};
        /** @brief 최대 Y입니다. */
        Int32 mMaxY{-1};
    };
}
