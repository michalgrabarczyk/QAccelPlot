//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

namespace QAccelPlot::Internal {

/// \brief Smallest positive value a log-scale viewport range starts at when its own bound is not positive.
inline constexpr auto kLogScaleMinPositiveValue = 1e-10;
/// \brief Factor that turns one positive value into a log-scale range, such as a maximum above a clamped minimum.
inline constexpr auto kLogScaleRangeFactor = 10.0;

/// \brief The ends of a data range that a fit leaves room beyond.
struct FitRoom {
    bool below{false}; ///< \brief Whether to leave room below the smallest value.
    bool above{false}; ///< \brief Whether to leave room above the largest value.
};

/// \brief Returns the viewport range that fits \a dataRange on an axis with \a logScale, with \a room.
///
/// A log scale raises a bound that is not positive. Flat data, where \c min equals \c max, gets a
/// small range around its value instead of a zero span. Room is a tenth of the data range's span, or a
/// decade on a log scale; the range around flat data already has it.
[[nodiscard]] Range dataFitRange(const Range& dataRange, bool logScale, const FitRoom& room = {});

} // namespace QAccelPlot::Internal
