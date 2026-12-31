//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/DataFitRange.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

#include <QtGlobal>

namespace QAccelPlot::Internal {

namespace {

// Smallest positive value a log-scale range starts at when the data minimum is not positive.
constexpr auto kLogScaleMinPositiveValue = 1e-10;
// Factor that turns one positive value into a log-scale range, such as a maximum above a clamped minimum.
constexpr auto kLogScaleRangeFactor = 10.0;
// Fraction of the value's own magnitude used as the linear half-range around a single value.
constexpr auto kFlatLinearRangeFraction = 0.1;
// Half-range used to synthesize a linear viewport when the value is exactly zero, where a
// magnitude-relative range would degenerate to zero width.
constexpr auto kFlatLinearZeroHalfRange = 1.0;
// Fraction of a linear data range's span left as room beyond an end.
constexpr auto kLinearRoomFraction = 0.1;

// Returns the positive value divided by factor, kept positive.
double dividedBy(const double value, const double factor)
{
    return std::max(std::numeric_limits<double>::denorm_min(), value / factor);
}

// Returns the positive value multiplied by factor, kept finite.
double multipliedBy(const double value, const double factor)
{
    return std::min(std::numeric_limits<double>::max(), value * factor);
}

// Returns the log-scale range from minimum to maximum, both positive, with room and padding.
Range withLogSpace(const double minimum, const double maximum, const FitRoom& room, const double padding)
{
    const auto paddingFactor = std::pow(10.0, padding * (std::log10(maximum) - std::log10(minimum)));
    const auto roomFactor = std::max(kLogScaleRangeFactor, paddingFactor);
    return {dividedBy(minimum, room.below ? roomFactor : paddingFactor), multipliedBy(maximum, room.above ? roomFactor : paddingFactor)};
}

// Returns the linear dataRange with room and padding.
Range withLinearSpace(const Range& dataRange, const FitRoom& room, const double padding)
{
    // Halved first, so the span of a huge range does not overflow.
    const auto halfSpan = 0.5 * dataRange.max - 0.5 * dataRange.min;
    const auto spaceFor = [halfSpan](const double fraction) { return 2.0 * (fraction * halfSpan); };
    const auto paddingSpace = spaceFor(padding);
    const auto roomSpace = spaceFor(std::max(kLinearRoomFraction, padding));
    return {std::max(std::numeric_limits<double>::lowest(), dataRange.min - (room.below ? roomSpace : paddingSpace)),
        std::min(std::numeric_limits<double>::max(), dataRange.max + (room.above ? roomSpace : paddingSpace))};
}

} // namespace

Range dataFitRange(const Range& dataRange, const bool logScale, const FitRoom& room, const double padding)
{
    const auto dataMin = dataRange.min;
    const auto dataMax = dataRange.max;
    if (dataMin < dataMax) {
        if (logScale) {
            const auto minimum = dataMin > 0 ? dataMin : kLogScaleMinPositiveValue;
            const auto maximum = dataMax > minimum ? dataMax : minimum * kLogScaleRangeFactor;
            return withLogSpace(minimum, maximum, room, padding);
        }
        return withLinearSpace(dataRange, room, padding);
    }

    // Flat data (a constant series or a single point): dataMin == dataMax would
    // otherwise give a zero-width viewport. Synthesize a small range around the value instead.
    if (logScale) {
        const auto center = dataMin > 0 ? dataMin : kLogScaleMinPositiveValue;
        return {dividedBy(center, kLogScaleRangeFactor), multipliedBy(center, kLogScaleRangeFactor)};
    }
    const auto half
        = dataMin != 0.0 ? std::max(std::numeric_limits<qreal>::denorm_min(), std::abs(dataMin) * kFlatLinearRangeFraction) : kFlatLinearZeroHalfRange;
    return {std::max(std::numeric_limits<qreal>::lowest(), dataMin - half), std::min(std::numeric_limits<qreal>::max(), dataMin + half)};
}

} // namespace QAccelPlot::Internal
