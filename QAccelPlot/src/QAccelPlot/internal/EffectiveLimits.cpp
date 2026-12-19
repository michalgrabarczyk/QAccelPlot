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

// Difference from the current range, relative to the span, that withoutRoundingCreep() treats as rounding.
constexpr auto kSettleTolerance = 1e-9;
// Bisection steps that narrow the search for a log-scale widened range to well below double precision.
constexpr auto kBisectionSteps = 200;

/// \brief Returns whether \a bound limits an axis with \a logScale: it is set and, with \a logScale, positive.
bool isEffective(const double bound, const bool logScale)
{
    return std::isfinite(bound) && (!logScale || bound > 0.0);
}

/// \brief The ends of a range in increasing order, with whether the range runs from high to low.
struct OrderedRange {
    double low;    ///< \brief The smaller end.
    double high;   ///< \brief The larger end.
    bool reversed; ///< \brief Whether \c min is above \c max.
};

/// \brief Returns the ends of \a range in increasing order.
OrderedRange ordered(const Range& range)
{
    return OrderedRange{std::min(range.min, range.max), std::max(range.min, range.max), range.min > range.max};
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

double dataLengthOf(const Range& range)
{
    return std::abs(range.max - range.min);
}

Range withoutRoundingCreep(const Range& requested, const Range& result, const Range& current)
{
    const auto length = dataLengthOf(result);
    if (!(dataLengthOf(requested) < length)) {
        return result;
    }
    const auto tolerance = kSettleTolerance * length;
    return std::abs(result.min - current.min) <= tolerance && std::abs(result.max - current.max) <= tolerance ? current : result;
}

EffectiveLimits::EffectiveLimits(const double lowerBound, const double upperBound, const double minSpan, const bool logScale)
{
    scale_.logarithmic = logScale;
    if (minSpan > 0.0 && std::isfinite(minSpan)) {
        minSpan_ = minSpan;
    }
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
    : EffectiveLimits(axis->limits()->lowerBound(), axis->limits()->upperBound(), axis->limits()->minSpan(), axis->logScale())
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

Range EffectiveLimits::limited(const Range& viewport, const double fixedRatio) const
{
    const auto reversed = viewport.min > viewport.max;
    if (canLimit(viewport) && (pinned_ || minSpan_ >= dataLength())) {
        return directed(interval_.min, interval_.max, reversed);
    }
    const auto shifted = shiftedInside(widened(viewport, fixedRatio));
    // Shifting down in log10 space shrinks the span in data units, so the range grows again from the upper bound.
    const auto high = ordered(shifted).high;
    if (scale_.logarithmic && high == interval_.max && dataLengthOf(shifted) < minSpan_ && high - minSpan_ > 0.0) {
        return directed(high - minSpan_, high, reversed);
    }
    return shifted;
}

Range EffectiveLimits::widened(const Range& viewport, const double fixedRatio) const
{
    if (!(dataLengthOf(viewport) < minSpan_) || !isUsable(viewport)) {
        return viewport;
    }
    const auto [low, high, reversed] = ordered(viewport);
    // The fixed value's position measured from low.
    const auto fixedPosition = std::clamp(reversed ? 1.0 - fixedRatio : fixedRatio, 0.0, 1.0);
    auto newLow = scale_.logarithmic ? logWidenedLow(low, high, fixedPosition) : low + (high - low) * fixedPosition - minSpan_ * fixedPosition;
    if (std::isnan(newLow)) {
        newLow = low;
    }
    return directed(newLow, newLow + minSpan_, reversed);
}

Range EffectiveLimits::shiftedInside(const Range& viewport) const
{
    if (!canLimit(viewport)) {
        return viewport;
    }
    const auto hasLower = !std::isnan(interval_.min);
    const auto hasUpper = !std::isnan(interval_.max);
    auto [low, high, reversed] = ordered(viewport);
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
    return isUsable(viewport);
}

bool EffectiveLimits::isUsable(const Range& viewport) const
{
    return std::isfinite(viewport.min) && std::isfinite(viewport.max) && (!scale_.logarithmic || (viewport.min > 0.0 && viewport.max > 0.0));
}

double EffectiveLimits::logWidenedLow(const double low, const double high, const double fixedPosition) const
{
    const auto logFixed = std::log10(low) + (std::log10(high) - std::log10(low)) * fixedPosition;
    const auto fixed = std::pow(10.0, logFixed);
    if (fixedPosition <= 0.0) {
        return fixed;
    }
    if (fixedPosition >= 1.0) {
        return fixed - minSpan_ > 0.0 ? fixed - minSpan_ : std::numeric_limits<double>::quiet_NaN();
    }
    // With the fixed value at fixedPosition p in log10 space, the largest value is fixed^(1/p) / low^((1-p)/p), so
    // the span shrinks as the smallest value grows. Search log10(low) between a value wide enough and the fixed value.
    const auto highFor = [logFixed, fixedPosition](const double logLow) { return std::pow(10.0, (logFixed - (1.0 - fixedPosition) * logLow) / fixedPosition); };
    auto wide = (logFixed - fixedPosition * std::log10(fixed + minSpan_)) / (1.0 - fixedPosition);
    auto narrow = logFixed;
    if (!(std::pow(10.0, wide) > 0.0) || !std::isfinite(highFor(wide))) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    for (auto step = 0; step < kBisectionSteps && wide < narrow; ++step) {
        const auto middle = (wide + narrow) / 2.0;
        if (middle <= wide || middle >= narrow) {
            break;
        }
        (highFor(middle) - std::pow(10.0, middle) >= minSpan_ ? wide : narrow) = middle;
    }
    return std::pow(10.0, wide);
}

} // namespace QAccelPlot::Internal
