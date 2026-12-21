//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QRectF>
#include <Qt>

class QPainter;

namespace QAccelPlot {
class AxisLabel;
}

namespace QAccelPlot::Internal {

/// \brief Paints the text of \a label in \a color, placed by its alignment, rotation, padding, and offset.
///
/// The label is aligned along \a dataRect, and its padding is measured from \a baseline toward \a outward. Paints
/// nothing when the label has no text.
void paintAxisLabel(QPainter* painter, const AxisLabel& label, const QRectF& dataRect, qreal baseline, Qt::Edge outward, const QColor& color);

} // namespace QAccelPlot::Internal
