//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/SeriesMarker.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/series/internal/SeriesSupport.hpp"

namespace QAccelPlot {

SeriesMarker::SeriesMarker(const MarkerShape shape, const qreal size, const NoneShape noneShape, QObject* parent)
    : QObject(parent)
    , shape_(shape)
    , size_(size)
    , noneShape_(noneShape)
{
}

MarkerShape SeriesMarker::shape() const
{
    return shape_;
}

void SeriesMarker::setShape(const MarkerShape shape)
{
    if (shape == MarkerShape::None && noneShape_ == NoneShape::Rejected) {
        const auto* owner = parent() ? parent()->metaObject()->className() : "Series";
        qCWarning(lcQAccelPlot).nospace() << owner << " marker.shape does not accept None; keeping " << static_cast<int>(shape_);
        return;
    }
    if (shape_ == shape) {
        return;
    }
    shape_ = shape;
    emit shapeChanged();
}

qreal SeriesMarker::size() const
{
    return size_;
}

void SeriesMarker::setSize(const qreal size)
{
    if (!Internal::assignNonNegative(size_, size)) {
        return;
    }
    emit sizeChanged();
}

bool SeriesMarker::filled() const
{
    return filled_;
}

void SeriesMarker::setFilled(const bool filled)
{
    if (filled_ == filled) {
        return;
    }
    filled_ = filled;
    emit filledChanged();
}

qreal SeriesMarker::strokeWidth() const
{
    return strokeWidth_;
}

void SeriesMarker::setStrokeWidth(const qreal width)
{
    if (!Internal::assignNonNegative(strokeWidth_, width)) {
        return;
    }
    emit strokeWidthChanged();
}

} // namespace QAccelPlot
