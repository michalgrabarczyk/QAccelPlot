//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/ColormappedSeries.hpp"

#include "QAccelPlot/MathUtils.hpp"

#include <cmath>
#include <limits>
#include <utility>

namespace QAccelPlot {

namespace {

constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();

} // namespace

Colormap* ColormappedSeries::colormap() const
{
    return colormap_.data();
}

void ColormappedSeries::setColormap(Colormap* colormap)
{
    if (colormap_ == colormap) {
        return;
    }
    colormap_ = colormap;
    reconnectColormapSignals();
    refreshColorStops();
    updateValueRange();
    emit colormapChanged();
    update();
}

qreal ColormappedSeries::dataValueMin() const
{
    return dataValueMin_;
}

qreal ColormappedSeries::dataValueMax() const
{
    return dataValueMax_;
}

ColormappedSeries::ColorValueRange::ColorValueRange(const bool logScale)
    : lowest_{logScale ? static_cast<double>(std::numeric_limits<float>::min()) : std::numeric_limits<double>::lowest()}
{
}

void ColormappedSeries::ColorValueRange::include(const double value)
{
    if (!std::isfinite(value) || value < lowest_) {
        return;
    }
    values_.include(value);
}

void ColormappedSeries::ColorValueRange::include(const float* values, const std::size_t count, const std::size_t stride)
{
    for (auto index = std::size_t{0}; index < count; ++index) {
        include(static_cast<double>(values[index * stride]));
    }
}

void ColormappedSeries::ColorValueRange::include(const double* values, const std::size_t count, const std::size_t stride)
{
    for (auto index = std::size_t{0}; index < count; ++index) {
        include(values[index * stride]);
    }
}

void ColormappedSeries::ColorValueRange::include(const Internal::NumberView& values, const std::size_t count)
{
    const auto stride = static_cast<std::size_t>(values.stride);
    if (values.doubles) {
        include(values.doubles, count, stride);
    } else if (values.floats) {
        include(values.floats, count, stride);
    }
}

std::optional<Range> ColormappedSeries::ColorValueRange::range() const
{
    return values_.range();
}

ColormappedSeries::ColormappedSeries(DataPointStore::Layout layout, DataPointWording wording, QQuickItem* parent)
    : PlotSeries(std::move(layout), std::move(wording), parent)
{
}

void ColormappedSeries::collectColorValues([[maybe_unused]] ColorValueRange& range) const
{
}

void ColormappedSeries::updateValueRange()
{
    const auto fixedMin = colormap_ ? colormap_->min() : kNaN;
    const auto fixedMax = colormap_ ? colormap_->max() : kNaN;
    auto colorValues = ColorValueRange{colormap_ && colormap_->logScale()};
    if (std::isnan(fixedMin) || std::isnan(fixedMax)) {
        collectColorValues(colorValues);
    }
    const auto range = colorValues.range();
    const auto resolvedMin = std::isnan(fixedMin) ? (range ? range->min : 0.0) : fixedMin;
    const auto resolvedMax = std::isnan(fixedMax) ? (range ? range->max : 1.0) : fixedMax;
    if (nearlyEqual(resolvedMin, dataValueMin_) && nearlyEqual(resolvedMax, dataValueMax_)) {
        return;
    }
    dataValueMin_ = resolvedMin;
    dataValueMax_ = resolvedMax;
    emit valueRangeChanged();
    update();
}

const std::vector<GradientStopData>& ColormappedSeries::colorStops() const
{
    return colorStops_;
}

void ColormappedSeries::onColormapUpdated()
{
    refreshColorStops();
    updateValueRange();
    update();
}

void ColormappedSeries::reconnectColormapSignals()
{
    for (const auto& connection : colormapConnections_) {
        disconnect(connection);
    }
    colormapConnections_.clear();
    if (!colormap_) {
        return;
    }

    colormapConnections_.append(connect(colormap_.data(), &Colormap::colormapChanged, this, &ColormappedSeries::onColormapUpdated));
    colormapConnections_.append(connect(colormap_.data(), &QObject::destroyed, this, [this]() {
        colorStops_.clear();
        updateValueRange();
        emit colormapChanged();
        update();
    }));
}

void ColormappedSeries::refreshColorStops()
{
    colorStops_ = colormap_ ? colormap_->resolvedStops() : std::vector<GradientStopData>{};
}

} // namespace QAccelPlot
