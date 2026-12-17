//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

namespace QAccelPlot {

class Axis;

namespace Internal {

/// \brief Returns \a viewport kept inside the limits [\a lowerBound, \a upperBound] of an axis with \a logScale.
///
/// A NaN bound is unset. A viewport range whose span fits within the limits keeps its span and is shifted inside
/// them; one whose span exceeds the limits becomes the limits. Spans are measured in \c log10 space with \a logScale,
/// where a bound at or below zero is ignored. Equal bounds give the range \c dataFitRange() fits to that value.
/// Inverted bounds, and a viewport range that is not finite or, with \a logScale, not positive, leave \a viewport
/// unchanged. Keeps the direction of a reversed range.
[[nodiscard]] Range limitedRange(const Range& viewport, double lowerBound, double upperBound, bool logScale);

/// \brief Returns \a viewport kept inside the limits of \a axis, as \c limitedRange() does with its bounds and scale.
[[nodiscard]] Range limitedRange(const Axis* axis, const Range& viewport);

/// \brief Returns the interval the limits of \a axis keep its viewport range inside, never reversed.
///
/// An end without an effective bound is NaN: unset, at or below zero on a log axis, or both ends while the bounds are
/// inverted. Equal bounds give the range \c dataFitRange() fits to that value, which \c limitedRange() pins to.
[[nodiscard]] Range effectiveLimits(const Axis* axis);

} // namespace Internal
} // namespace QAccelPlot
