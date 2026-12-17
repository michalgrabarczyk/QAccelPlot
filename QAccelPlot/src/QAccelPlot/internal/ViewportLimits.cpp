//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/ViewportLimits.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/internal/DataFitRange.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot::Internal {

namespace {

/// \brief Returns \a value in the space spans are measured in: \c log10 space with \a logScale.
double toScale(const double value, const bool logScale)
{
    return logScale ? std::log10(value) : value;
}

/// \brief Returns the value at \a scaled in the space spans are measured in, the inverse of \c toScale().
double fromScale(const double scaled, const bool logScale)
{
    return logScale ? std::pow(10.0, scaled) : scaled;
}

/// \brief Returns whether \a bound limits an axis with \a logScale: it is set and, with \a logScale, positive.
bool isEffective(const double bound, const bool logScale)
{
    return std::isfinite(bound) && (!logScale || bound > 0.0);
}

/// \brief Returns the range from \a low to \a high, reversed when \a reversed.
Range directed(const double low, const double high, const bool reversed)
{
    return reversed ? Range{high, low} : Range{low, high};
}

}

Range limitedRange(const Range& viewport, const double lowerBound, const double upperBound, const bool logScale)
{
    const auto hasLower = isEffective(lowerBound, logScale);
    const auto hasUpper = isEffective(upperBound, logScale);
    const auto hasBoth = hasLower && hasUpper;
    if ((!hasLower && !hasUpper) || (hasBoth && lowerBound > upperBound && !nearlyEqual(lowerBound, upperBound))) {
        return viewport;
    }
    if (!std::isfinite(viewport.min) || !std::isfinite(viewport.max) || (logScale && (viewport.min <= 0.0 || viewport.max <= 0.0))) {
        return viewport;
    }
    const auto reversed = viewport.min > viewport.max;
    if (hasBoth && nearlyEqual(lowerBound, upperBound)) {
        const auto pinned = dataFitRange({lowerBound, lowerBound}, logScale);
        return directed(pinned.min, pinned.max, reversed);
    }
    auto low = std::min(viewport.min, viewport.max);
    auto high = std::max(viewport.min, viewport.max);
    const auto span = toScale(high, logScale) - toScale(low, logScale);
    if (hasBoth && span >= toScale(upperBound, logScale) - toScale(lowerBound, logScale)) {
        return directed(lowerBound, upperBound, reversed);
    }
    if (hasLower && low < lowerBound) {
        low = lowerBound;
        high = fromScale(toScale(lowerBound, logScale) + span, logScale);
    } else if (hasUpper && high > upperBound) {
        high = upperBound;
        low = fromScale(toScale(upperBound, logScale) - span, logScale);
    }
    return directed(low, high, reversed);
}

Range limitedRange(const Axis* axis, const Range& viewport)
{
    const auto* limits = axis->limits();
    return limitedRange(viewport, limits->lowerBound(), limits->upperBound(), axis->logScale());
}

Range effectiveLimits(const Axis* axis)
{
    constexpr auto nan = std::numeric_limits<double>::quiet_NaN();
    const auto* limits = axis->limits();
    const auto logScale = axis->logScale();
    const auto lower = isEffective(limits->lowerBound(), logScale) ? limits->lowerBound() : nan;
    const auto upper = isEffective(limits->upperBound(), logScale) ? limits->upperBound() : nan;
    if (std::isnan(lower) || std::isnan(upper)) {
        return Range{lower, upper};
    }
    if (nearlyEqual(lower, upper)) {
        return dataFitRange({lower, lower}, logScale);
    }
    return lower < upper ? Range{lower, upper} : Range{nan, nan};
}

} // namespace QAccelPlot::Internal
