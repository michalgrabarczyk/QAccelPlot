//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/AxisLayout.hpp"
#include "QAccelPlot/axis/Axis.hpp"

#include <algorithm>

namespace QAccelPlot::Internal {

namespace {

// Returns the size of an axis item across the axis.
qreal thickness(const Axis& axis)
{
    return axis.layoutSize() + axis.inwardTickOverlap();
}

// Returns the side an extra axis is stacked on. Its orientation can be set apart from its side and wins.
Axis::Side stackingSide(const Axis& axis)
{
    if (axis.orientation() == Qt::Horizontal) {
        return axis.side() == Axis::Top ? Axis::Top : Axis::Bottom;
    }
    return axis.side() == Axis::Left ? Axis::Left : Axis::Right;
}

// Returns the space the visible axes take on each side of the plot area.
QMarginsF reservedSpace(const AxisPlaces& axes)
{
    const auto primarySize = [](const Axis* axis) { return axis && axis->isVisible() ? axis->layoutSize() : qreal{0}; };
    auto space = QMarginsF{primarySize(axes.left), primarySize(axes.top), primarySize(axes.right), primarySize(axes.bottom)};
    for (const auto* axis : axes.extra) {
        if (!axis->isVisible()) {
            continue;
        }
        switch (stackingSide(*axis)) {
        case Axis::Left:
            space.setLeft(space.left() + thickness(*axis));
            break;
        case Axis::Top:
            space.setTop(space.top() + thickness(*axis));
            break;
        case Axis::Right:
            space.setRight(space.right() + thickness(*axis));
            break;
        case Axis::Bottom:
            space.setBottom(space.bottom() + thickness(*axis));
            break;
        }
    }
    return space;
}

// Places an axis along the plot area; start is the left edge of a vertical axis item or the top edge of a horizontal one.
AxisPlacement placeAlong(const QRectF& plotRect, const Qt::Orientation orientation, Axis* axis, const qreal start)
{
    if (!axis->isVisible()) {
        return {axis, QRectF{axis->position(), QSizeF{}}};
    }
    const auto labelRoom = axis->labelOverflow();
    if (orientation == Qt::Horizontal) {
        return {axis, QRectF{plotRect.x() - labelRoom, start, plotRect.width() + 2.0 * labelRoom, thickness(*axis)}};
    }
    return {axis, QRectF{start, plotRect.y() - labelRoom, thickness(*axis), plotRect.height() + 2.0 * labelRoom}};
}

void placePrimaryAxes(AxisLayout& layout, const AxisPlaces& axes)
{
    const auto& plotRect = layout.plotRect;
    if (axes.left) {
        layout.placements.append(placeAlong(plotRect, Qt::Vertical, axes.left, plotRect.left() - axes.left->layoutSize()));
    }
    if (axes.right) {
        layout.placements.append(placeAlong(plotRect, Qt::Vertical, axes.right, plotRect.right() - axes.right->inwardTickOverlap()));
    }
    if (axes.bottom) {
        layout.placements.append(placeAlong(plotRect, Qt::Horizontal, axes.bottom, plotRect.bottom() - axes.bottom->inwardTickOverlap()));
    }
    if (axes.top) {
        layout.placements.append(placeAlong(plotRect, Qt::Horizontal, axes.top, plotRect.top() - axes.top->layoutSize()));
    }
}

void placeExtraAxes(AxisLayout& layout, const AxisPlaces& axes, const QSizeF& size, const QMarginsF& padding)
{
    // Left, top, and right stacks start at the padding and end where the primary axis begins; the bottom one starts
    // where the primary axis ends.
    auto left = padding.left();
    auto top = padding.top();
    auto right = size.width() - padding.right();
    auto bottom = layout.plotRect.bottom() + (axes.bottom && axes.bottom->isVisible() ? axes.bottom->layoutSize() : 0.0);
    for (auto* axis : axes.extra) {
        const auto taken = axis->isVisible() ? thickness(*axis) : 0.0;
        auto start = qreal{0};
        switch (stackingSide(*axis)) {
        case Axis::Left:
            start = left;
            left += taken;
            break;
        case Axis::Top:
            start = top;
            top += taken;
            break;
        case Axis::Right:
            right -= taken;
            start = right;
            break;
        case Axis::Bottom:
            start = bottom;
            bottom += taken;
            break;
        }
        layout.placements.append(placeAlong(layout.plotRect, axis->orientation(), axis, start));
    }
}

} // namespace

AxisLayout axisLayout(const AxisPlaces& axes, const QSizeF& size, const QMarginsF& padding)
{
    const auto margins = padding + reservedSpace(axes);
    auto layout = AxisLayout{};
    layout.plotRect = QRectF{margins.left(), margins.top(), std::max(kEmptyPlotAreaLength, size.width() - margins.left() - margins.right()),
        std::max(kEmptyPlotAreaLength, size.height() - margins.top() - margins.bottom())};
    placePrimaryAxes(layout, axes);
    placeExtraAxes(layout, axes, size, padding);
    return layout;
}

} // namespace QAccelPlot::Internal
