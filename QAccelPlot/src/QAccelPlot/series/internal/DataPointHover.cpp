//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/DataPointHover.hpp"

#include "QAccelPlot/series/PlotSeries.hpp"

#include <utility>

namespace QAccelPlot::Internal {

DataPointHover::DataPointHover(PlotSeries& series, std::function<void()> indexChanged, const QColor& color)
    : series_(series)
    , indexChanged_(std::move(indexChanged))
    , color_(color)
{
}

int DataPointHover::index() const
{
    return index_;
}

void DataPointHover::setIndex(const int index)
{
    if (index_ == index) {
        return;
    }
    index_ = index;
    series_.setHovered(index >= 0);
    indexChanged_();
    if (color_.isValid()) {
        series_.update();
    }
}

void DataPointHover::keepWithin(const int count)
{
    if (index_ >= count) {
        setIndex(-1);
    }
}

QColor DataPointHover::color() const
{
    return color_;
}

bool DataPointHover::setColor(const QColor& color)
{
    if (color_ == color) {
        return false;
    }
    color_ = color;
    series_.update();
    return true;
}

QColor DataPointHover::shaderColor() const
{
    return color_.isValid() ? color_ : QColor{Qt::transparent};
}

float DataPointHover::shaderIndex() const
{
    return color_.isValid() ? static_cast<float>(index_) : -1.0f;
}

} // namespace QAccelPlot::Internal
