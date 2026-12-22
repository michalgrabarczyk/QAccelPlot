//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/internal/RangeGesture.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot::Internal {

namespace {

// Effective zoom factor for a factor of 0 or below: prevents a zero or negative range.
constexpr auto kMinEffectiveZoomFactor = qreal{0.01};
// Effective zoom factor for a factor of 1 or above: prevents a no-op zoom.
constexpr auto kMaxEffectiveZoomFactor = qreal{0.99};
// Smallest span a zoom-in keeps, relative to the larger bound. Far above double precision, so a
// zoom-out step still moves the bounds.
constexpr auto kMinRelativeSpan = qreal{1e-12};

bool usesLogSpace(const Range& range, const bool logarithmic)
{
    return logarithmic && range.min > 0.0 && range.max > 0.0;
}

// True when \a range has finite bounds whose span exceeds the largest double.
bool spanOverflows(const Range& range)
{
    return std::isfinite(range.min) && std::isfinite(range.max) && !std::isfinite(range.max - range.min);
}

// Returns \a range with both bounds multiplied by \a factor. Halving and doubling bounds this large is exact.
Range scaled(const Range& range, const qreal factor)
{
    return {range.min * factor, range.max * factor};
}

// Shifts \a range, whose span is finite, by \a fraction of its span.
Range shiftedLinear(const Range& range, const qreal fraction)
{
    const auto shift = fraction * (range.max - range.min);
    return {range.min + shift, range.max + shift};
}

// Scales the span of \a range, which is finite, by \a factor around the relative position \a pivot.
Range zoomedLinear(const Range& range, const qreal factor, const qreal pivot)
{
    const auto span = range.max - range.min;
    const auto pivotValue = range.min + span * pivot;
    const auto newSpan = span * factor;
    return {pivotValue - newSpan * pivot, pivotValue + newSpan * (1.0 - pivot)};
}

// Returns \a result, or \a range when a bound of \a result left the range of a double: it is not
// finite, or in log space it reached zero. Also returns \a range when the bounds rounded together.
Range usableOr(const Range& result, const Range& range, const bool logSpace)
{
    const auto finite = std::isfinite(result.min) && std::isfinite(result.max);
    const auto positive = result.min > 0.0 && result.max > 0.0;
    return finite && (positive || !logSpace) && result.min != result.max ? result : range;
}

// True when the span between \a a and \a b is wide enough for a zoom-out step to move them.
bool wideEnough(const qreal a, const qreal b)
{
    const auto span = std::abs(b - a);
    return span >= std::numeric_limits<qreal>::min() && span >= kMinRelativeSpan * std::max(std::abs(a), std::abs(b));
}

// True when a zoom-out step can move the bounds of \a range. In log space, this must hold for the
// log10 bounds as well.
bool zoomable(const Range& range, const bool logSpace)
{
    return wideEnough(range.min, range.max) && (!logSpace || wideEnough(std::log10(range.min), std::log10(range.max)));
}

// Returns the zoom \a result, or \a range when \a result is unusable or a zoom-in made it too
// narrow to zoom out of again.
Range zoomResultOr(const Range& result, const Range& range, const qreal factor, const bool logSpace)
{
    if (factor < 1.0 && !zoomable(result, logSpace)) {
        return range;
    }
    return usableOr(result, range, logSpace);
}

} // namespace

Range pannedRange(const Range& range, const qreal fraction, const bool logarithmic)
{
    // A round trip through log10 may not return the same bounds.
    if (fraction == 0.0) {
        return range;
    }
    if (usesLogSpace(range, logarithmic)) {
        const auto logMin = std::log10(range.min);
        const auto logMax = std::log10(range.max);
        const auto logShift = fraction * (logMax - logMin);
        return usableOr({std::pow(10.0, logMin + logShift), std::pow(10.0, logMax + logShift)}, range, true);
    }
    if (spanOverflows(range)) {
        // Shift the half range, whose span is finite, and scale the result back.
        return usableOr(scaled(shiftedLinear(scaled(range, 0.5), fraction), 2.0), range, false);
    }
    return usableOr(shiftedLinear(range, fraction), range, false);
}

Range zoomedRange(const Range& range, const qreal factor, const qreal pivot, const bool logarithmic)
{
    if (usesLogSpace(range, logarithmic)) {
        const auto logMin = std::log10(range.min);
        const auto logSpan = std::log10(range.max) - logMin;
        const auto logPivotValue = logMin + logSpan * pivot;
        const auto newLogSpan = logSpan * factor;
        return zoomResultOr(
            {std::pow(10.0, logPivotValue - newLogSpan * pivot), std::pow(10.0, logPivotValue + newLogSpan * (1.0 - pivot))}, range, factor, true);
    }
    if (spanOverflows(range)) {
        // Zoom the half range, whose span is finite, and scale the result back.
        return zoomResultOr(scaled(zoomedLinear(scaled(range, 0.5), factor, pivot), 2.0), range, factor, false);
    }
    return zoomResultOr(zoomedLinear(range, factor, pivot), range, factor, false);
}

qreal wheelZoomFactor(const qreal zoomScaleFactor, const bool zoomingIn, const qreal steps)
{
    auto zoomInFactor = zoomScaleFactor;
    if (zoomScaleFactor <= 0.0) {
        zoomInFactor = kMinEffectiveZoomFactor;
    } else if (zoomScaleFactor >= 1.0) {
        zoomInFactor = kMaxEffectiveZoomFactor;
    }
    return std::pow(zoomingIn ? zoomInFactor : 1.0 / zoomInFactor, steps);
}

} // namespace QAccelPlot::Internal
