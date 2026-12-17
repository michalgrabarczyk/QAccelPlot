//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/EffectiveLimits.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/internal/DataFitRange.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot::Internal {

namespace {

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

bool areInvertedBounds(const double lowerBound, const double upperBound)
{
    // NaN fails the comparison, so an unset bound never inverts the limits.
    return lowerBound > upperBound && !nearlyEqual(lowerBound, upperBound);
}

EffectiveLimits::EffectiveLimits(const double lowerBound, const double upperBound, const bool logScale)
{
    scale_.logarithmic = logScale;
    const auto hasLower = isEffective(lowerBound, logScale);
    const auto hasUpper = isEffective(upperBound, logScale);
    if (hasLower && hasUpper) {
        if (areInvertedBounds(lowerBound, upperBound)) {
            return;
        }
        if (nearlyEqual(lowerBound, upperBound)) {
            interval_ = dataFitRange({lowerBound, lowerBound}, logScale);
            pinned_ = true;
            return;
        }
    }
    if (hasLower) {
        interval_.min = lowerBound;
    }
    if (hasUpper) {
        interval_.max = upperBound;
    }
}

EffectiveLimits::EffectiveLimits(const Axis* axis)
    : EffectiveLimits(axis->limits()->lowerBound(), axis->limits()->upperBound(), axis->logScale())
{
}

Range EffectiveLimits::interval() const
{
    return interval_;
}

double EffectiveLimits::dataLength() const
{
    const auto length = interval_.max - interval_.min;
    return std::isfinite(length) ? length : std::numeric_limits<double>::infinity();
}

Range EffectiveLimits::limited(const Range& viewport) const
{
    if (pinned_ && canLimit(viewport)) {
        return directed(interval_.min, interval_.max, viewport.min > viewport.max);
    }
    return shiftedInside(viewport);
}

Range EffectiveLimits::shiftedInside(const Range& viewport) const
{
    if (!canLimit(viewport)) {
        return viewport;
    }
    const auto hasLower = !std::isnan(interval_.min);
    const auto hasUpper = !std::isnan(interval_.max);
    const auto reversed = viewport.min > viewport.max;
    auto low = std::min(viewport.min, viewport.max);
    auto high = std::max(viewport.min, viewport.max);
    const auto span = scale_.toMapped(high) - scale_.toMapped(low);
    if (hasLower && hasUpper && span >= scale_.toMapped(interval_.max) - scale_.toMapped(interval_.min)) {
        return directed(interval_.min, interval_.max, reversed);
    }
    if (hasLower && low < interval_.min) {
        low = interval_.min;
        high = scale_.fromMapped(scale_.toMapped(interval_.min) + span);
    } else if (hasUpper && high > interval_.max) {
        high = interval_.max;
        low = scale_.fromMapped(scale_.toMapped(interval_.max) - span);
    }
    return directed(low, high, reversed);
}

bool EffectiveLimits::canLimit(const Range& viewport) const
{
    if (std::isnan(interval_.min) && std::isnan(interval_.max)) {
        return false;
    }
    return std::isfinite(viewport.min) && std::isfinite(viewport.max) && (!scale_.logarithmic || (viewport.min > 0.0 && viewport.max > 0.0));
}

} // namespace QAccelPlot::Internal
