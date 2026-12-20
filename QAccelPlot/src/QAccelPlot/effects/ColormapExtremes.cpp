//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/effects/ColormapExtremes.hpp"

namespace QAccelPlot {

ColormapExtremes::ColormapExtremes(QObject* parent)
    : QObject(parent)
{
}

QColor ColormapExtremes::over() const
{
    return over_;
}

void ColormapExtremes::setOver(const QColor& color)
{
    if (assign(over_, color)) {
        emit overChanged();
    }
}

void ColormapExtremes::resetOver()
{
    setOver(QColor{});
}

QColor ColormapExtremes::under() const
{
    return under_;
}

void ColormapExtremes::setUnder(const QColor& color)
{
    if (assign(under_, color)) {
        emit underChanged();
    }
}

void ColormapExtremes::resetUnder()
{
    setUnder(QColor{});
}

QColor ColormapExtremes::invalid() const
{
    return invalid_;
}

void ColormapExtremes::setInvalid(const QColor& color)
{
    if (assign(invalid_, color)) {
        emit invalidChanged();
    }
}

void ColormapExtremes::resetInvalid()
{
    setInvalid(QColor{});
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

} // namespace QAccelPlot
