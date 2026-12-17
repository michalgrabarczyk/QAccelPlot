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

/// \brief Returns whether \a lowerBound is above \a upperBound, which makes both bounds of limits ineffective.
///
/// A NaN bound never inverts the limits, and nearly equal bounds pin the viewport range instead.
[[nodiscard]] bool areInvertedBounds(double lowerBound, double upperBound);

/// \brief The limits of an axis as they act on its viewport range, resolved once from the bounds and the scale.
///
/// A bound is ineffective while it is unset (NaN) or, on a log scale, at or below zero. Inverted bounds (see
/// \c areInvertedBounds()) make both ineffective. Equal bounds pin the viewport range to the range
/// \c dataFitRange() fits to that value.
class EffectiveLimits {
public:
    /// \brief Constructs limits that leave every viewport range unchanged.
    EffectiveLimits() = default;
    /// \brief Resolves the bounds \a lowerBound and \a upperBound of an axis with \a logScale.
    EffectiveLimits(double lowerBound, double upperBound, bool logScale);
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
    /// Otherwise as \c shiftedInside().
    [[nodiscard]] Range limited(const Range& viewport) const;
    /// \brief Returns \a viewport kept inside \c interval(), which equal bounds don't pin it to.
    ///
    /// A viewport range whose span fits within the interval keeps its span and is shifted inside it; one whose span
    /// exceeds the interval becomes the interval. Spans are measured in \c log10 space on a log scale. A viewport
    /// range that is not finite or, on a log scale, not positive is unchanged. Keeps the direction of a reversed range.
    [[nodiscard]] Range shiftedInside(const Range& viewport) const;

private:
    // Returns whether viewport can be kept inside the limits: they limit an end and viewport is a usable range.
    bool canLimit(const Range& viewport) const;

    Range interval_{std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
    // Maps values to the space spans are measured in; only its logarithmic flag is used.
    AxisMapping scale_;
    bool pinned_{false};
};

} // namespace Internal
} // namespace QAccelPlot
