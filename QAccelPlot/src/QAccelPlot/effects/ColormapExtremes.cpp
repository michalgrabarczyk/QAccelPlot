//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/effects/ColormapExtremes.hpp"

#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();

} // namespace

ColormapExtremes::ColormapExtremes(QObject* parent)
    : QObject(parent)
    , overThreshold_(kNaN)
    , underThreshold_(kNaN)
{
}

QColor ColormapExtremes::overColor() const
{
    return overColor_;
}

void ColormapExtremes::setOverColor(const QColor& color)
{
    if (assign(overColor_, color)) {
        emit overColorChanged();
    }
}

void ColormapExtremes::resetOverColor()
{
    setOverColor(QColor{});
}

qreal ColormapExtremes::overThreshold() const
{
    return overThreshold_;
}

void ColormapExtremes::setOverThreshold(const qreal value)
{
    if (assign(overThreshold_, value)) {
        emit overThresholdChanged();
    }
}

void ColormapExtremes::resetOverThreshold()
{
    setOverThreshold(kNaN);
}

QColor ColormapExtremes::underColor() const
{
    return underColor_;
}

void ColormapExtremes::setUnderColor(const QColor& color)
{
    if (assign(underColor_, color)) {
        emit underColorChanged();
    }
}

void ColormapExtremes::resetUnderColor()
{
    setUnderColor(QColor{});
}

qreal ColormapExtremes::underThreshold() const
{
    return underThreshold_;
}

void ColormapExtremes::setUnderThreshold(const qreal value)
{
    if (assign(underThreshold_, value)) {
        emit underThresholdChanged();
    }
}

void ColormapExtremes::resetUnderThreshold()
{
    setUnderThreshold(kNaN);
}

QColor ColormapExtremes::invalidColor() const
{
    return invalidColor_;
}

void ColormapExtremes::setInvalidColor(const QColor& color)
{
    if (assign(invalidColor_, color)) {
        emit invalidColorChanged();
    }
}

void ColormapExtremes::resetInvalidColor()
{
    setInvalidColor(QColor{});
}

bool ColormapExtremes::assign(QColor& stored, const QColor& color)
{
    const auto unset = !color.isValid();
    if (unset ? !stored.isValid() : stored == color) {
        return false;
    }
    stored = unset ? QColor{} : color;
    return true;
}

bool ColormapExtremes::assign(qreal& stored, const qreal value)
{
    const auto unset = std::isnan(value);
    if (unset ? std::isnan(stored) : stored == value) {
        return false;
    }
    stored = value;
    return true;
}

} // namespace QAccelPlot
