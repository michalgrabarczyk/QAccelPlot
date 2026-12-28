//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/formatters/TickLabelFormatter.hpp"

#include <QList>
#include <QString>

namespace QAccelPlot {

/// \brief A single major tick: its data-space value and its formatted label.
struct AxisTick {
    qreal value{0.0};  ///< \brief Data-space tick value.
    QString label;     ///< \brief Formatted tick label.
    bool bound{false}; ///< \brief Whether the tick is a bound tick, at a viewport bound, whose label is aligned inward.
};

/// \brief The visible tick and subtick values, with formatted labels, for one axis viewport.
///
/// Holds data-space values and label text only; no pixel geometry. Placement (padding, font metrics,
/// rotation, value-to-pixel mapping) is resolved in \c Axis::paint().
///
/// Built on the GUI thread by \c AxisTickPainter::computeTicks(), because label formatting may call
/// into the QML/JS engine, and consumed by \c Axis::paint(), which runs on the render thread with the
/// threaded render loop.
struct AxisTicks {
    QList<qreal> subtickValues; ///< \brief Data-space values of the visible subticks.
    QList<AxisTick> majorTicks; ///< \brief Visible major ticks with their labels.
    QString unitText;           ///< \brief Unit text the formatter chose for the axis label; empty for none.
    TickSetFormat format;       ///< \brief What the formatter decided for the major ticks that single-value readouts follow.
};

/// \brief The visible tick and subtick values for one axis viewport, without labels.
///
/// Built by \c AxisTickPainter::computeTickValues(). Grid lines and tick marks are both placed from it.
struct AxisTickValues {
    QList<qreal> majorValues;   ///< \brief Data-space values of the visible major ticks, in ascending order.
    QList<qreal> subtickValues; ///< \brief Data-space values of the visible subticks, in ascending order.
    qreal step{0.0};            ///< \brief Step of the round values on a linear scale; 0 on a logarithmic scale.
    /// \brief Whether the round values were placed at powers of ten, or, with explicit ticks, whether the scale is
    /// logarithmic.
    bool logScale{false};
    bool hasBoundTicks{false};    ///< \brief Whether the first and last major ticks are bound ticks.
    bool hasExplicitTicks{false}; ///< \brief Whether the major ticks other than bound ticks are explicit ticks.
};

} // namespace QAccelPlot
