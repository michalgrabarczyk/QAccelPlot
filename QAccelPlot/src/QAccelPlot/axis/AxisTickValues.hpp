//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QList>

namespace QAccelPlot {

/// \brief The visible tick and subtick values for one axis viewport, without labels.
///
/// Built by \c AxisTickPainter::computeTickValues(). Grid lines and tick marks are both placed from it.
struct AxisTickValues {
    QList<qreal> majorValues;   ///< \brief Data-space values of the visible major ticks, in ascending order.
    QList<qreal> subtickValues; ///< \brief Data-space values of the visible subticks, in ascending order.
    qreal step{0.0};            ///< \brief Step of the round values; 0 with \c logScale.
    /// \brief Whether the major ticks are labeled as on a logarithmic scale; round values are then at powers of ten.
    ///
    /// False on a logarithmic scale whose viewport holds no power of ten: round values are then placed as on a linear
    /// scale, and explicit ticks and bound ticks are labeled as on one.
    bool logScale{false};
    bool hasBoundTicks{false};    ///< \brief Whether the first and last major ticks are bound ticks.
    bool hasExplicitTicks{false}; ///< \brief Whether the major ticks other than bound ticks are explicit ticks.
};

} // namespace QAccelPlot
