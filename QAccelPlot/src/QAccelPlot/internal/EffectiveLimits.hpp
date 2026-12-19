//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/axis/AxisMapping.hpp"

#include <limits>

namespace QAccelPlot {

class Axis;

namespace Internal {

/// \brief Position of a range's center along it, 0 at its min and 1 at its max: the value that stays put by default.
///
/// Every change of a viewport range widens or resizes around its center, except a wheel zoom, which keeps the value
/// under the cursor.
inline constexpr auto kCenterRatio = 0.5;

/// \brief Returns whether \a lowerBound is above \a upperBound, which makes both bounds of limits ineffective.
///
/// A NaN bound never inverts the limits, and nearly equal bounds pin the viewport range instead.
[[nodiscard]] bool areInvertedBounds(double lowerBound, double upperBound);

/// \brief Returns how many data units \a range covers, whatever its direction.
[[nodiscard]] double dataLengthOf(const Range& range);

/// \brief Returns \a current when \a result widened \a requested and differs from \a current by no more than rounding.
///
/// Otherwise returns \a result. Keeps a view at its smallest span from moving by a few ULPs on each zoom-in step.
/// Contain widens ranges too, so in an aspect-locked group it also drops a change of a widened range by less than
/// 1e-9 of its span, with or without a smallest span.
[[nodiscard]] Range withoutRoundingCreep(const Range& requested, const Range& result, const Range& current);

/// \brief The limits of an axis as they act on its viewport range, resolved once from the bounds, the smallest span,
/// and the scale.
///
/// A bound is ineffective while it is unset (NaN) or, on a log scale, at or below zero. Inverted bounds (see
/// \c areInvertedBounds()) make both ineffective. Equal bounds pin the viewport range to the range
/// \c dataFitRange() fits to that value.
class EffectiveLimits {
public:
    /// \brief Constructs limits that leave every viewport range unchanged.
    EffectiveLimits() = default;
    /// \brief Resolves the bounds \a lowerBound and \a upperBound and the smallest span \a minSpan of an axis with
    /// \a logScale; a NaN \a minSpan is unset.
    EffectiveLimits(double lowerBound, double upperBound, double minSpan, bool logScale);
    /// \brief Resolves the \c limits of \a axis for its scale.
    explicit EffectiveLimits(const Axis* axis);

    /// \brief Returns the interval the viewport range must stay inside, never reversed; a NaN end is unlimited.
    ///
    /// Equal bounds give the range the viewport range is pinned to.
    [[nodiscard]] Range interval() const;
    /// \brief Returns how many data units \c interval() spans, or infinity when an end is unlimited.
    [[nodiscard]] double dataLength() const;

    /// \brief Returns \a viewport kept inside the limits, pinned to \c interval() by equal bounds.
    ///
    /// Otherwise widened to the smallest span around the value at \a fixedRatio along it (see \c widened()), then
    /// shifted inside as \c shiftedInside(). The bounds win: when the smallest span is at least \c dataLength(),
    /// returns \c interval(). On a log scale, a range shifted down to the upper bound is widened again from it.
    [[nodiscard]] Range limited(const Range& viewport, double fixedRatio = kCenterRatio) const;
    /// \brief Returns \a viewport widened to the smallest span around the value at \a fixedRatio along it.
    ///
    /// \a fixedRatio is 0 at \c min and 1 at \c max. The span is measured in data units on every scale; on a log
    /// scale the range grows in \c log10 space, so it stays positive. When no positive range keeps the fixed value at
    /// \a fixedRatio, the range grows from its smallest value instead. A range already as wide, not finite, or, on a
    /// log scale, not positive is unchanged. Keeps the direction of a reversed range.
    [[nodiscard]] Range widened(const Range& viewport, double fixedRatio) const;
    /// \brief Returns \a viewport kept inside \c interval(), which equal bounds don't pin it to.
    ///
    /// A viewport range whose span fits within the interval keeps its span and is shifted inside it; one whose span
    /// exceeds the interval becomes the interval. Spans are measured in \c log10 space on a log scale. A viewport
    /// range that is not finite or, on a log scale, not positive is unchanged. Keeps the direction of a reversed range.
    [[nodiscard]] Range shiftedInside(const Range& viewport) const;

private:
    // Returns whether viewport can be kept inside the limits: they limit an end and viewport is a usable range.
    bool canLimit(const Range& viewport) const;
    // Returns whether viewport is finite and, on a log scale, positive.
    bool isUsable(const Range& viewport) const;
    // Returns the smallest value of the log-scale range from low to high widened to minSpan_ in log10 space around
    // the value at fixedPosition along it, 0 at low and 1 at high, or NaN when no positive range keeps that value.
    double logWidenedLow(double low, double high, double fixedPosition) const;

    Range interval_{std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
    // Maps values to the space spans are measured in; only its logarithmic flag is used.
    AxisMapping scale_;
    // Smallest span in data units; 0 when unset.
    double minSpan_{0.0};
    bool pinned_{false};
};

} // namespace Internal
} // namespace QAccelPlot
