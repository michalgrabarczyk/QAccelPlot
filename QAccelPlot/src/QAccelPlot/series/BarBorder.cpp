//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/BarBorder.hpp"

namespace QAccelPlot {

BarBorder::BarBorder(const QColor& color, const qreal width, QObject* parent)
    : Border(color, width, parent)
{
}

BarSeries::Edges BarBorder::edges() const
{
    return edges_;
}

void BarBorder::setEdges(const BarSeries::Edges edges)
{
    if (edges_ == edges) {
        return;
    }
    edges_ = edges;
    emit edgesChanged();
}

} // namespace QAccelPlot
