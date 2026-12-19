//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/internal/EffectiveLimits.hpp"

#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

constexpr auto kUnset = std::numeric_limits<qreal>::quiet_NaN();

}

AxisLimits::AxisLimits(QObject* parent)
    : QObject(parent)
    , lowerBound_(kUnset)
    , upperBound_(kUnset)
    , minSpan_(kUnset)
{
}

qreal AxisLimits::lowerBound() const
{
    return lowerBound_;
}

void AxisLimits::setLowerBound(const qreal bound)
{
    const auto wasInverted = isInverted();
    if (setBound(lowerBound_, bound, "lowerBound")) {
        warnIfInverted(wasInverted);
        emit lowerBoundChanged();
    }
}

void AxisLimits::resetLowerBound()
{
    setLowerBound(kUnset);
}

qreal AxisLimits::upperBound() const
{
    return upperBound_;
}

void AxisLimits::setUpperBound(const qreal bound)
{
    const auto wasInverted = isInverted();
    if (setBound(upperBound_, bound, "upperBound")) {
        warnIfInverted(wasInverted);
        emit upperBoundChanged();
    }
}

void AxisLimits::resetUpperBound()
{
    setUpperBound(kUnset);
}

qreal AxisLimits::minSpan() const
{
    return minSpan_;
}

void AxisLimits::setMinSpan(const qreal span)
{
    if (std::isinf(span) || span < 0.0) {
        qCWarning(lcQAccelPlot).nospace() << "Axis.limits.minSpan must be zero or positive and finite, ignoring " << span;
        return;
    }
    if (nearlyEqualOrBothNaN(minSpan_, span)) {
        return;
    }
    minSpan_ = span;
    emit minSpanChanged();
}

void AxisLimits::resetMinSpan()
{
    setMinSpan(kUnset);
}

bool AxisLimits::isInverted() const
{
    return Internal::areInvertedBounds(lowerBound_, upperBound_);
}

bool AxisLimits::isRestrictive() const
{
    return !std::isnan(lowerBound_) || !std::isnan(upperBound_) || minSpan_ > 0.0;
}

bool AxisLimits::setBound(qreal& bound, const qreal value, const char* name)
{
    if (std::isinf(value)) {
        qCWarning(lcQAccelPlot).nospace() << "Axis.limits." << name << " must be finite, ignoring " << value;
        return false;
    }
    if (nearlyEqualOrBothNaN(bound, value)) {
        return false;
    }
    bound = value;
    return true;
}

void AxisLimits::warnIfInverted(const bool wasInverted) const
{
    if (!wasInverted && isInverted()) {
        qCWarning(lcQAccelPlot) << "Axis.limits ignored: lowerBound" << lowerBound_ << "is above upperBound" << upperBound_;
    }
}

} // namespace QAccelPlot
