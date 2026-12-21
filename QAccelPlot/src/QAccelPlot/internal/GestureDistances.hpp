//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot::Internal {

/// \brief Default \c PlotRectangleZoom::minimumSize, in logical pixels.
constexpr auto kRectangleZoomMinimumSize = qreal{6.0};

/// \brief Farthest a click on a heatmap cell may move, in logical pixels.
///
/// Below \c kRectangleZoomMinimumSize, so a toggle click doesn't zoom.
constexpr auto kCellClickDistance = qreal{4.0};
static_assert(kCellClickDistance < kRectangleZoomMinimumSize, "a cell click must not reach rectangle zoom's minimum size");

} // namespace QAccelPlot::Internal
