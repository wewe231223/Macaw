/**
 * @file
 * @brief 브러시 입력에 따라 높이를 올리거나 내리고 평탄화 또는 평활화합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector2.h"

#include <optional>
#include <span>

namespace Engine {
    class FLandscapeBrush;
    class FLandscapeHeightEdit;

    /** @brief 브러시 입력에 따라 높이를 올리거나 내리고 평탄화 또는 평활화합니다. */
    class FLandscapeSculptTool {
    protected:
        /**
         * @brief 전달받은 강도 정보로 지형 스컬프 도구를 초기화합니다.
         * @param Strength 처리에 사용할 강도입니다.
         */
        explicit FLandscapeSculptTool(float Strength);

    public:
        /** @brief 지형 스컬프 도구의 수명을 종료합니다. */
        virtual ~FLandscapeSculptTool() = default;

    public:
        /**
         * @brief 강도를 반환합니다.
         * @return 강도입니다.
         */
        float GetStrength() const;
        /**
         * @brief 강도를 설정합니다.
         * @param Strength 처리에 사용할 강도입니다.
         */
        void SetStrength(float Strength);

        /**
         * @brief 스트로크를 시작합니다.
         * @param Height 처리에 사용할 높이입니다.
         */
        virtual void BeginStroke(float Height);
        /** @brief 스트로크를 마칩니다. */
        virtual void EndStroke();
        /**
         * @brief Inversion를 지원하는지 확인합니다.
         * @return 기본 구현에서는 false입니다.
         */
        virtual bool SupportsInversion() const;
        /**
         * @brief 지형 스컬프 도구를 적용합니다.
         * @param Edit 처리에 사용할 편집입니다.
         * @param Brush 처리에 사용할 브러시입니다.
         * @param Centers 처리에 사용할 중심 목록입니다.
         * @param Seconds 처리에 사용할 초입니다.
         * @param Lower 내리기 여부를 지정합니다.
         */
        virtual void Apply(Engine::FLandscapeHeightEdit& Edit, const Engine::FLandscapeBrush& Brush, std::span<const FVector2> Centers, float Seconds, bool Lower) const = 0;

    private:
        /** @brief 지형 스컬프 도구에 사용하는 강도입니다. */
        float mStrength{};
    };

    /** @brief 브러시 감쇠에 따라 지형 높이를 올리거나 내립니다. */
    class FLandscapeRaiseLowerTool final : public Engine::FLandscapeSculptTool {
    public:
        /** @brief 지형 올리기 내리기 도구를 기본 초기 상태로 구성합니다. */
        FLandscapeRaiseLowerTool();

    public:
        /**
         * @brief Inversion를 지원하는지 확인합니다.
         * @return 기본 구현에서는 true입니다.
         */
        bool SupportsInversion() const override;
        /**
         * @brief 지형 올리기 내리기 도구를 적용합니다.
         * @param Edit 처리에 사용할 편집입니다.
         * @param Brush 처리에 사용할 브러시입니다.
         * @param Centers 처리에 사용할 중심 목록입니다.
         * @param Seconds 처리에 사용할 초입니다.
         * @param Lower 내리기 여부를 지정합니다.
         */
        void Apply(Engine::FLandscapeHeightEdit& Edit, const Engine::FLandscapeBrush& Brush, std::span<const FVector2> Centers, float Seconds, bool Lower) const override;
    };

    /** @brief 주변 샘플 높이로 브러시 영역의 급격한 높이 차이를 줄입니다. */
    class FLandscapeSmoothTool final : public Engine::FLandscapeSculptTool {
    public:
        /** @brief 지형 평활화 도구를 기본 초기 상태로 구성합니다. */
        FLandscapeSmoothTool();

    public:
        /**
         * @brief 지형 평활화 도구를 적용합니다.
         * @param Edit 처리에 사용할 편집입니다.
         * @param Brush 처리에 사용할 브러시입니다.
         * @param Centers 처리에 사용할 중심 목록입니다.
         * @param Seconds 처리에 사용할 초입니다.
         * @param Lower 내리기 여부를 지정합니다.
         */
        void Apply(Engine::FLandscapeHeightEdit& Edit, const Engine::FLandscapeBrush& Brush, std::span<const FVector2> Centers, float Seconds, bool Lower) const override;
    };

    /** @brief 선택한 기준 높이 쪽으로 브러시 영역의 샘플을 이동합니다. */
    class FLandscapeFlattenTool final : public Engine::FLandscapeSculptTool {
    public:
        /** @brief 지형 평탄화 도구를 기본 초기 상태로 구성합니다. */
        FLandscapeFlattenTool();

    public:
        /**
         * @brief 스트로크를 시작합니다.
         * @param Height 처리에 사용할 높이입니다.
         */
        void BeginStroke(float Height) override;
        /** @brief 스트로크를 마칩니다. */
        void EndStroke() override;
        /**
         * @brief 지형 평탄화 도구를 적용합니다.
         * @param Edit 처리에 사용할 편집입니다.
         * @param Brush 처리에 사용할 브러시입니다.
         * @param Centers 처리에 사용할 중심 목록입니다.
         * @param Seconds 처리에 사용할 초입니다.
         * @param Lower 내리기 여부를 지정합니다.
         */
        void Apply(Engine::FLandscapeHeightEdit& Edit, const Engine::FLandscapeBrush& Brush, std::span<const FVector2> Centers, float Seconds, bool Lower) const override;

    private:
        /** @brief 대상 높이입니다. */
        std::optional<float> mTargetHeight{};
    };
}
