//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/AxisAutoScroll.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"

#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

constexpr auto kUnset = std::numeric_limits<qreal>::quiet_NaN();

}

AxisAutoScroll::AxisAutoScroll(QObject* parent)
    : QObject(parent)
    , span_(kUnset)
{
}

qreal AxisAutoScroll::span() const
{
    return span_;
}

void AxisAutoScroll::setSpan(const qreal span)
{
    if (std::isinf(span) || span <= 0.0) {
        qCWarning(lcQAccelPlot).nospace() << "Axis.autoScroll.span must be positive and finite, ignoring " << span;
        return;
    }
    if (nearlyEqualOrBothNaN(span_, span)) {
        return;
    }
    span_ = span;
    emit spanChanged();
}

void AxisAutoScroll::resetSpan()
{
    setSpan(kUnset);
}

bool AxisAutoScroll::paused() const
{
    return paused_;
}

void AxisAutoScroll::setPaused(const bool paused)
{
    if (paused_ == paused) {
        return;
    }
    paused_ = paused;
    emit pausedChanged();
}

} // namespace QAccelPlot
