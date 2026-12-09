/**
 * @file
 * @brief 길이와 시간 등 물리량 단위 변환에 사용하는 기반 연산을 제공합니다.
 * @ingroup Core
 */

#include "Core/Literals/QuantityUnits.h"

#include <charconv>
#include <cmath>
#include <limits>

using namespace Core::QuantityUnits;

namespace Core {

    /** @brief 물리량 단위 목록 구현에서만 사용하는 보조 선언을 묶습니다. */
    namespace {

        /** @brief 물리량 단위 목록에서 사용하는 Known 단위 목록 상수입니다. */
        constexpr const Core::FQuantityUnit* KnownUnits[]{
            &Scalar, &Millimeter, &Centimeter, &Meter, &Kilometer, &SquareMeter, &CubicMeter, &PerMeter,
            &Gram, &Kilogram, &Tonne, &KilogramPerCubicMeter, &Millisecond, &Second, &Minute, &Hour,
            &MeterPerSecond, &KilometerPerHour, &MeterPerSecondSquared, &Newton, &Kilonewton, &Joule,
            &Kilojoule, &Watt, &Kilowatt, &Hertz, &PerSecond, &Radian, &Degree, &Turn, &RadianPerSecond, &DegreePerSecond,
            &RevolutionPerMinute, &RadianPerSecondSquared, &DegreePerSecondSquared
        };

        /**
         * @brief 물리량 단위 목록의 Trim 동작을 처리합니다.
         * @param Text 처리에 사용할 텍스트입니다.
         * @return Trim입니다.
         */
        std::string_view Trim(std::string_view Text) {
            const auto Start{Text.find_first_not_of(" \t\n\r")};

            if (Start == std::string_view::npos) {
                return {};
            }

            return Text.substr(Start, Text.find_last_not_of(" \t\n\r") - Start + 1);
        }

        /**
         * @brief 물리량 단위 목록에서 계산하거나 보관한 대상 유한 실수를 반환합니다.
         * @param Value 처리에 사용할 값입니다.
         * @return 대상 유한 실수 값입니다. 결과가 없으면 빈 값입니다.
         */
        std::optional<float> ToFiniteFloat(long double Value) {
            if (!std::isfinite(Value) || std::abs(Value) > std::numeric_limits<float>::max()) {
                return std::nullopt;
            }

            return static_cast<float>(Value);
        }

    }

    /**
     * @brief 기준 물리량 단위를 반환합니다.
     * @param Dimension 처리에 사용할 Dimension입니다.
     * @return 기준 물리량 단위입니다.
     */
    Core::FQuantityUnit GetBaseQuantityUnit(Core::FDimension Dimension) {
        for (const Core::FQuantityUnit* Unit : KnownUnits) {
            if (Unit->mDimension == Dimension && Unit->mScale == 1.0L) {
                return *Unit;
            }
        }

        return {{}, Dimension, 1.0L};
    }

    /**
     * @brief 물리량 단위를 찾습니다.
     * @param Symbol 처리에 사용할 Symbol입니다.
     * @param Dimension 처리에 사용할 Dimension입니다.
     * @return 물리량 단위의 주소이며 찾거나 구성할 수 없으면 nullptr입니다.
     */
    const Core::FQuantityUnit* FindQuantityUnit(std::string_view Symbol, Core::FDimension Dimension) {
        for (const Core::FQuantityUnit* Unit : KnownUnits) {
            if (Unit->mDimension == Dimension && (Unit->mSymbol == Symbol || (!Unit->mAlias.empty() && Unit->mAlias == Symbol))) {
                return Unit;
            }
        }

        return nullptr;
    }

    /**
     * @brief 코어의 대상 물리량 기준 동작을 처리합니다.
     * @param Value 처리에 사용할 값입니다.
     * @param Unit 처리에 사용할 단위입니다.
     * @return 대상 물리량 기준 값입니다. 결과가 없으면 빈 값입니다.
     */
    std::optional<float> ToQuantityBase(long double Value, const Core::FQuantityUnit& Unit) {
        return ToFiniteFloat(Value * Unit.mScale);
    }

    /**
     * @brief 코어의 시작 물리량 기준 동작을 처리합니다.
     * @param Value 처리에 사용할 값입니다.
     * @param Unit 처리에 사용할 단위입니다.
     * @return 시작 물리량 기준 값입니다. 결과가 없으면 빈 값입니다.
     */
    std::optional<float> FromQuantityBase(float Value, const Core::FQuantityUnit& Unit) {
        return ToFiniteFloat(static_cast<long double>(Value) / Unit.mScale);
    }

    /**
     * @brief 코어에서 계산하거나 보관한 파싱 물리량을 반환합니다.
     * @param Text 처리에 사용할 텍스트입니다.
     * @param DefaultUnit 처리에 사용할 기본 단위입니다.
     * @return 파싱 물리량입니다. 결과가 없으면 빈 값입니다.
     */
    std::optional<float> ParseQuantity(std::string_view Text, const Core::FQuantityUnit& DefaultUnit) {
        Text = Trim(Text);

        if (Text.starts_with('+')) {
            Text.remove_prefix(1);

            if (Text.starts_with('-')) {
                return std::nullopt;
            }
        }

        if (Text.empty()) {
            return std::nullopt;
        }

        long double Number{};
        const auto Result{std::from_chars(Text.data(), Text.data() + Text.size(), Number)};

        if (Result.ec != std::errc{}) {
            return std::nullopt;
        }

        const std::string_view Symbol{Trim(Text.substr(static_cast<std::size_t>(Result.ptr - Text.data())))};
        const Core::FQuantityUnit* Unit{Symbol.empty() ? &DefaultUnit : Core::FindQuantityUnit(Symbol, DefaultUnit.mDimension)};

        return Unit != nullptr ? Core::ToQuantityBase(Number, *Unit) : std::nullopt;
    }

}
