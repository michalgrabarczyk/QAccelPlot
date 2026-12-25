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

// Returns a decade below the positive value.
double decadeBelow(const double value)
{
    return std::max(std::numeric_limits<double>::denorm_min(), value / kLogScaleRangeFactor);
}

// Returns a decade above the positive value.
double decadeAbove(const double value)
{
    return std::min(std::numeric_limits<double>::max(), value * kLogScaleRangeFactor);
}

} // namespace

Range dataFitRange(const Range& dataRange, const bool logScale, const FitRoom& room)
{
    const auto dataMin = dataRange.min;
    const auto dataMax = dataRange.max;
    if (dataMin < dataMax) {
        if (logScale) {
            const auto minimum = dataMin > 0 ? dataMin : kLogScaleMinPositiveValue;
            const auto maximum = dataMax > minimum ? dataMax : minimum * kLogScaleRangeFactor;
            return {room.below ? decadeBelow(minimum) : minimum, room.above ? decadeAbove(maximum) : maximum};
        }
        // Scaled first, so the span of a huge range does not overflow.
        const auto linearRoom = kLinearRoomFraction * dataMax - kLinearRoomFraction * dataMin;
        return {room.below ? std::max(std::numeric_limits<double>::lowest(), dataMin - linearRoom) : dataMin,
            room.above ? std::min(std::numeric_limits<double>::max(), dataMax + linearRoom) : dataMax};
    }

    // Flat data (a constant series or a single point): dataMin == dataMax would
    // otherwise give a zero-width viewport. Synthesize a small range around the value instead.
    if (logScale) {
        const auto center = dataMin > 0 ? dataMin : kLogScaleMinPositiveValue;
        return {decadeBelow(center), decadeAbove(center)};
    }
    const auto half
        = dataMin != 0.0 ? std::max(std::numeric_limits<qreal>::denorm_min(), std::abs(dataMin) * kFlatLinearRangeFraction) : kFlatLinearZeroHalfRange;
    return {std::max(std::numeric_limits<qreal>::lowest(), dataMin - half), std::min(std::numeric_limits<qreal>::max(), dataMin + half)};
}

} // namespace QAccelPlot::Internal
