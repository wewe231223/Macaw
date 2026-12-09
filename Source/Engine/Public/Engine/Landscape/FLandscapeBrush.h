/**
 * @file
 * @brief 지형 편집 위치와 반경으로 브러시가 영향을 주는 영역을 계산합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector2.h"
#include "Core/Types.h"

#include <cmath>

namespace Engine {
    /** @brief 지형 편집 위치와 반경으로 브러시가 영향을 주는 영역을 계산합니다. */
    class FLandscapeBrush {
    public:
        /** @brief 연산에 포함할 높이 샘플의 격자 범위를 나타냅니다. */
        struct FSampleBounds {
            /** @brief 최소 X입니다. */
            Int32 mMinX{};
            /** @brief 최소 Y입니다. */
            Int32 mMinY{};
            /** @brief 최대 X입니다. */
            Int32 mMaxX{-1};
            /** @brief 최대 Y입니다. */
            Int32 mMaxY{-1};
        };

    public:
        /** @brief 지형 브러시를 기본 초기 상태로 구성합니다. */
        FLandscapeBrush() = default;

    public:
        /**
         * @brief 반경 입력 미터 목록을 반환합니다.
         * @return 반경 입력 미터 목록입니다.
         */
        float GetRadiusInMeters() const;
        /**
         * @brief 반경 입력 사각형 목록을 반환합니다.
         * @return 반경 입력 사각형 목록입니다.
         */
        float GetRadiusInQuads() const;
        /**
         * @brief 내부 반경 입력 사각형 목록을 반환합니다.
         * @return 내부 반경 입력 사각형 목록입니다.
         */
        float GetInnerRadiusInQuads() const;
        /**
         * @brief 반경 입력 미터 목록을 설정합니다.
         * @param Radius 처리에 사용할 반경입니다.
         */
        void SetRadiusInMeters(float Radius);

        /**
         * @brief Falloff를 반환합니다.
         * @return Falloff입니다.
         */
        float GetFalloff() const;
        /**
         * @brief Falloff를 설정합니다.
         * @param Falloff 처리에 사용할 Falloff입니다.
         */
        void SetFalloff(float Falloff);

        /**
         * @brief 샘플 경계를 반환합니다.
         * @param Center 처리에 사용할 중심입니다.
         * @param SizeX 처리에 사용할 크기 X입니다.
         * @param SizeY 처리에 사용할 크기 Y입니다.
         * @return 샘플 경계입니다.
         */
        FSampleBounds GetSampleBounds(const FVector2& Center, Int32 SizeX, Int32 SizeY) const;

        /**
         * @brief 지형 브러시의 방문 샘플 목록 동작을 처리합니다.
         * @param Center 처리에 사용할 중심입니다.
         * @param SizeX 처리에 사용할 크기 X입니다.
         * @param SizeY 처리에 사용할 크기 Y입니다.
         * @param Visitor 처리에 사용할 Visitor입니다.
         */
        template <typename FVisitor>
        void VisitSamples(const FVector2& Center, Int32 SizeX, Int32 SizeY, FVisitor&& Visitor) const;

    private:
        /** @brief 반경 입력 미터 목록입니다. */
        float mRadiusInMeters{12.0f};
        /** @brief Falloff입니다. */
        float mFalloff{0.6f};
    };

    template <typename FVisitor>
    void FLandscapeBrush::VisitSamples(const FVector2& Center, Int32 SizeX, Int32 SizeY, FVisitor&& Visitor) const {
        const FSampleBounds Bounds{GetSampleBounds(Center, SizeX, SizeY)};
        const float Radius{GetRadiusInQuads()};
        const float InnerRadius{GetInnerRadiusInQuads()};

        for (Int32 Y{Bounds.mMinY}; Y <= Bounds.mMaxY; ++Y) {
            for (Int32 X{Bounds.mMinX}; X <= Bounds.mMaxX; ++X) {
                const float Distance{std::hypot(static_cast<float>(X) - Center.x, static_cast<float>(Y) - Center.y)};
                if (Distance >= Radius) {
                    continue;
                }

                const float Alpha{Distance <= InnerRadius ? 1.0f : (Radius - Distance) / (Radius - InnerRadius)};
                const float Weight{Alpha * Alpha * (3.0f - 2.0f * Alpha)};
                Visitor(X, Y, Weight);
            }
        }
    }
}
