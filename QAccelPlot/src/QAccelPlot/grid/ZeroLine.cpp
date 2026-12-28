//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/grid/ZeroLine.hpp"

#include "QAccelPlot/MathUtils.hpp"

#include <algorithm>

namespace QAccelPlot {

ZeroLine::ZeroLine(QObject* parent)
    : QObject(parent)
{
}

bool ZeroLine::visible() const
{
    return visible_;
}

void ZeroLine::setVisible(const bool on)
{
    if (visible_ == on) {
        return;
    }
    visible_ = on;
    emit visibleChanged();
}

QColor ZeroLine::color() const
{
    return color_;
}

void ZeroLine::setColor(const QColor& color)
{
    if (color_ == color) {
        return;
    }
    color_ = color;
    emit colorChanged();
}

qreal ZeroLine::width() const
{
    return width_;
}

void ZeroLine::setWidth(const qreal width)
{
    const auto clampedWidth = std::max(qreal{0.0}, width);
    if (nearlyEqual(width_, clampedWidth)) {
        return;
    }
    width_ = clampedWidth;
    emit widthChanged();
}

bool ZeroLine::horizontalVisible() const
{
    return horizontalVisible_;
}

void ZeroLine::setHorizontalVisible(const bool on)
{
    if (horizontalVisible_ == on) {
        return;
    }
    horizontalVisible_ = on;
    emit horizontalVisibleChanged();
}

bool ZeroLine::verticalVisible() const
{
    return verticalVisible_;
}

void ZeroLine::setVerticalVisible(const bool on)
{
    if (verticalVisible_ == on) {
        return;
    }
    verticalVisible_ = on;
    emit verticalVisibleChanged();
}

} // namespace QAccelPlot
