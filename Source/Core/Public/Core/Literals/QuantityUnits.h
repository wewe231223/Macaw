/**
 * @file
 * @brief 물리량을 표시하거나 편집할 때 사용하는 단위 정보를 선언합니다.
 * @ingroup Core
 */

#pragma once

#include "Core/Literals/FDimension.h"

#include <numbers>
#include <optional>
#include <string_view>

namespace Core {

    /** @brief 편집기에 표시할 물리량 단위 이름과 환산 정보를 담습니다. */
    struct FQuantityUnit {
    public:
        /** @brief 물리량 단위에 사용하는 Symbol 문자열입니다. */
        std::string_view mSymbol{};
        /** @brief Dimension입니다. */
        Core::FDimension mDimension{};
        /** @brief 물리량 단위에 사용하는 스케일입니다. */
        long double mScale{1.0L};
        /** @brief 물리량 단위에 사용하는 Alias 문자열입니다. */
        std::string_view mAlias{};
    };

    /** @brief 물리량 단위 목록 관련 타입과 연산을 묶습니다. */
    namespace QuantityUnits {

        /** @brief 물리량 단위 목록에서 사용하는 Radians 당 Degree 상수입니다. */
        inline constexpr long double RadiansPerDegree{std::numbers::pi_v<long double> / 180.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Radians 당 Turn 상수입니다. */
        inline constexpr long double RadiansPerTurn{2.0L * std::numbers::pi_v<long double>};

        /** @brief 무차원 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Scalar{"", Core::Dim::None, 1.0L};
        /** @brief 밀리미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Millimeter{"mm", Core::Dim::Length, 0.001L};
        /** @brief 센티미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Centimeter{"cm", Core::Dim::Length, 0.01L};
        /** @brief 미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Meter{"m", Core::Dim::Length, 1.0L};
        /** @brief 킬로미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Kilometer{"km", Core::Dim::Length, 1000.0L};
        /** @brief 제곱미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit SquareMeter{"m2", Core::Dim::Area, 1.0L};
        /** @brief 세제곱미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit CubicMeter{"m3", Core::Dim::Volume, 1.0L};
        /** @brief 미터의 역수 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit PerMeter{"1/m", Core::Dim::None - Core::Dim::Length, 1.0L};
        /** @brief 그램 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Gram{"g", Core::Dim::Mass, 0.001L};
        /** @brief 킬로그램 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Kilogram{"kg", Core::Dim::Mass, 1.0L};
        /** @brief 톤 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Tonne{"t", Core::Dim::Mass, 1000.0L};
        /** @brief 세제곱미터당 킬로그램 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit KilogramPerCubicMeter{"kg/m3", Core::Dim::Mass - Core::Dim::Volume, 1.0L};
        /** @brief 밀리초 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Millisecond{"ms", Core::Dim::Time, 0.001L};
        /** @brief 초 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Second{"s", Core::Dim::Time, 1.0L};
        /** @brief 분 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Minute{"min", Core::Dim::Time, 60.0L};
        /** @brief 시간 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Hour{"h", Core::Dim::Time, 3600.0L};
        /** @brief 초당 미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit MeterPerSecond{"m/s", Core::Dim::Speed, 1.0L, "mps"};
        /** @brief 시간당 킬로미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit KilometerPerHour{"km/h", Core::Dim::Speed, 1000.0L / 3600.0L, "kmh"};
        /** @brief 초 제곱당 미터 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit MeterPerSecondSquared{"m/s2", Core::Dim::Acceleration, 1.0L, "mps2"};
        /** @brief 뉴턴 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Newton{"N", Core::Dim::Force, 1.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Kilonewton 상수입니다. */
        inline constexpr Core::FQuantityUnit Kilonewton{"kN", Core::Dim::Force, 1000.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Joule 상수입니다. */
        inline constexpr Core::FQuantityUnit Joule{"J", Core::Dim::Energy, 1.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Kilojoule 상수입니다. */
        inline constexpr Core::FQuantityUnit Kilojoule{"kJ", Core::Dim::Energy, 1000.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Watt 상수입니다. */
        inline constexpr Core::FQuantityUnit Watt{"W", Core::Dim::Power, 1.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Kilowatt 상수입니다. */
        inline constexpr Core::FQuantityUnit Kilowatt{"kW", Core::Dim::Power, 1000.0L};
        /** @brief 헤르츠 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Hertz{"Hz", Core::Dim::Frequency, 1.0L};
        /** @brief 물리량 단위 목록에서 사용하는 당 초 상수입니다. */
        inline constexpr Core::FQuantityUnit PerSecond{"1/s", Core::Dim::Frequency, 1.0L};
        /** @brief 라디안 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Radian{"rad", Core::Dim::Angle, 1.0L};
        /** @brief 도 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit Degree{"deg", Core::Dim::Angle, RadiansPerDegree, "\xC2\xB0"};
        /** @brief 물리량 단위 목록에서 사용하는 Turn 상수입니다. */
        inline constexpr Core::FQuantityUnit Turn{"turn", Core::Dim::Angle, RadiansPerTurn};
        /** @brief 초당 라디안 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit RadianPerSecond{"rad/s", Core::Dim::AngularSpeed, 1.0L, "radps"};
        /** @brief 초당 도 단위를 기본 단위로 환산하는 정의입니다. */
        inline constexpr Core::FQuantityUnit DegreePerSecond{"deg/s", Core::Dim::AngularSpeed, RadiansPerDegree, "degps"};
        /** @brief 물리량 단위 목록에서 사용하는 Revolution 당 Minute 상수입니다. */
        inline constexpr Core::FQuantityUnit RevolutionPerMinute{"rpm", Core::Dim::AngularSpeed, RadiansPerTurn / 60.0L};
        /** @brief 물리량 단위 목록에서 사용하는 Radian 당 초 제곱 상수입니다. */
        inline constexpr Core::FQuantityUnit RadianPerSecondSquared{"rad/s2", Core::Dim::AngularAcceleration, 1.0L, "radps2"};
        /** @brief 물리량 단위 목록에서 사용하는 Degree 당 초 제곱 상수입니다. */
        inline constexpr Core::FQuantityUnit DegreePerSecondSquared{"deg/s2", Core::Dim::AngularAcceleration, RadiansPerDegree, "degps2"};

    }

    Core::FQuantityUnit GetBaseQuantityUnit(Core::FDimension Dimension);
    const Core::FQuantityUnit* FindQuantityUnit(std::string_view Symbol, Core::FDimension Dimension);

    std::optional<float> ToQuantityBase(long double Value, const Core::FQuantityUnit& Unit);
    std::optional<float> FromQuantityBase(float Value, const Core::FQuantityUnit& Unit);
    std::optional<float> ParseQuantity(std::string_view Text, const Core::FQuantityUnit& DefaultUnit);

}
