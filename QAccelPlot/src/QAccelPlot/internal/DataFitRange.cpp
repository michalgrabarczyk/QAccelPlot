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

// Fraction of the value's own magnitude used as the linear half-range around a single value.
constexpr auto kFlatLinearRangeFraction = 0.1;
// Half-range used to synthesize a linear viewport when the value is exactly zero, where a
// magnitude-relative range would degenerate to zero width.
constexpr auto kFlatLinearZeroHalfRange = 1.0;

} // namespace

Range dataFitRange(const Range& dataRange, const bool logScale)
{
    const auto dataMin = dataRange.min;
    const auto dataMax = dataRange.max;
    if (dataMin < dataMax) {
        if (logScale) {
            const auto minimum = dataMin > 0 ? dataMin : kLogScaleMinPositiveValue;
            return {minimum, dataMax > minimum ? dataMax : minimum * kLogScaleRangeFactor};
        }
        return {dataMin, dataMax};
    }

    // Flat data (a constant series or a single point): dataMin == dataMax would
    // otherwise give a zero-width viewport. Synthesize a small range around the value instead.
    if (logScale) {
        const auto center = dataMin > 0 ? dataMin : kLogScaleMinPositiveValue;
        return {std::max(std::numeric_limits<qreal>::denorm_min(), center / kLogScaleRangeFactor),
            std::min(std::numeric_limits<qreal>::max(), center * kLogScaleRangeFactor)};
    }
    const auto half
        = dataMin != 0.0 ? std::max(std::numeric_limits<qreal>::denorm_min(), std::abs(dataMin) * kFlatLinearRangeFraction) : kFlatLinearZeroHalfRange;
    return {std::max(std::numeric_limits<qreal>::lowest(), dataMin - half), std::min(std::numeric_limits<qreal>::max(), dataMin + half)};
}

} // namespace QAccelPlot::Internal
