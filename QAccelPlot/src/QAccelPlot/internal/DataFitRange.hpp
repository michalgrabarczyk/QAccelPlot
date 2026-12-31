//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

namespace QAccelPlot::Internal {

/// \brief The ends of a data range that a fit leaves room beyond.
struct FitRoom {
    bool below{false}; ///< \brief Whether to leave room below the smallest value.
    bool above{false}; ///< \brief Whether to leave room above the largest value.
};

/// \brief Returns the viewport range that fits \a dataRange on an axis with \a logScale, with \a room and \a padding.
///
/// A log scale raises a bound that is not positive. Flat data, where \c min equals \c max, gets a
/// small range around its value instead of a zero span. Room is a tenth of the data range's span, or a
/// decade on a log scale. \a padding is the space beyond both ends as a fraction of the span, in \c log10 space on a
/// log scale; at an end with room, the larger one counts. The range around flat data already has space, so it gets
/// neither. The range is finite for any finite \a padding from 0 up.
[[nodiscard]] Range dataFitRange(const Range& dataRange, bool logScale, const FitRoom& room = {}, double padding = 0.0);

} // namespace QAccelPlot::Internal
