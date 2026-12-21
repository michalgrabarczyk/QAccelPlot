//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/internal/AxisLabelPainter.hpp"

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLabel.hpp"
#include "QAccelPlot/axis/internal/AxisLabelLayout.hpp"

#include <QFontMetricsF>
#include <QPainter>

namespace QAccelPlot::Internal {

namespace {

/// \brief Returns the position along the axis for \a alignment: 0 at the minimum-value end, 1 at the maximum-value end.
qreal alignmentFraction(const Axis::LabelAlignment alignment)
{
    switch (alignment) {
    case Axis::Start:
        return 0.0;
    case Axis::End:
        return 1.0;
    case Axis::Center:
        break;
    }
    return 0.5;
}

} // namespace

void paintAxisLabel(QPainter* painter, const AxisLabel& label, const QRectF& dataRect, const qreal baseline, const Qt::Edge outward, const QColor& color)
{
    const auto text = label.paintedText();
    if (text.isEmpty()) {
        return;
    }
    const auto font = label.font();
    const auto textSize = QFontMetricsF(font, painter->device()).size(0, text);
    auto params = AxisLabelLayoutParams{};
    params.dataRect = dataRect;
    params.baseline = baseline;
    params.outward = outward;
    params.alongFraction = alignmentFraction(label.alignment());
    params.textSize = textSize;
    params.rotation = label.rotation();
    params.padding = label.padding();
    params.offset = label.offset();

    painter->save();
    painter->setFont(font);
    painter->setPen(color);
    painter->translate(axisLabelCenter(params));
    painter->rotate(params.rotation);
    painter->drawText(QRectF{QPointF{-textSize.width() / 2.0, -textSize.height() / 2.0}, textSize}, Qt::AlignCenter, text);
    painter->restore();
}

} // namespace QAccelPlot::Internal
