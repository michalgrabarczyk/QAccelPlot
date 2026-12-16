//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot::Internal {

/// \brief Default \c hoverRadius of the series and annotations that pick marks: pixels beyond the drawn edge.
constexpr auto kDefaultHoverRadius = qreal{6.0};

/// \brief Returns whether items may accept hover events: \c false only when \c QACCELPLOT_HOVER_ENABLED is 0.
bool hoverAllowedByEnvironment();

} // namespace QAccelPlot::Internal
