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

/// \brief Returns the viewport range that fits \a dataRange on an axis with \a logScale.
///
/// A log scale raises a bound that is not positive. Flat data, where \c min equals \c max, gets a
/// small range around its value instead of a zero span.
[[nodiscard]] Range dataFitRange(const Range& dataRange, bool logScale);

} // namespace QAccelPlot::Internal
