//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QList>
#include <QMarginsF>
#include <QRectF>
#include <QSizeF>
#include <QtGlobal>

namespace QAccelPlot {
class Axis;
}

namespace QAccelPlot::Internal {

/// \brief Width and height of a plot area that the padding and the axes leave no room for.
inline constexpr auto kEmptyPlotAreaLength = qreal{1};

/// \brief The axes of a plot by their place around the plot area; a null primary axis takes no space.
struct AxisPlaces {
    Axis* left{nullptr};   ///< \brief Primary axis left of the plot area.
    Axis* top{nullptr};    ///< \brief Primary axis above the plot area.
    Axis* right{nullptr};  ///< \brief Primary axis right of the plot area.
    Axis* bottom{nullptr}; ///< \brief Primary axis below the plot area.
    QList<Axis*> extra;    ///< \brief Axes stacked beyond the primary axis on their own side.
};

/// \brief Where an axis item goes.
struct AxisPlacement {
    Axis* axis;  ///< \brief The axis to place.
    QRectF rect; ///< \brief Item geometry in plot coordinates; a hidden axis keeps its position and gets an invalid size.
};

/// \brief Geometry of a plot area and the axes around it.
struct AxisLayout {
    QRectF plotRect;                 ///< \brief The plot area, at least \c kEmptyPlotAreaLength wide and high.
    QList<AxisPlacement> placements; ///< \brief One placement for each axis.
};

/// \brief Lays \a axes out around the plot area of an item of \a size, inside \a padding. Changes no axis.
///
/// An axis item covers its \c layoutSize outside the plot area, its inward ticks, which reach into the plot area or
/// toward it, and room for the edge tick labels past both ends. That room makes the items of perpendicular axes
/// overlap at the corners of the plot area.
///
/// The first extra axis on the left, top, or right is the outermost one; the first at the bottom is the innermost one.
[[nodiscard]] AxisLayout axisLayout(const AxisPlaces& axes, const QSizeF& size, const QMarginsF& padding);

} // namespace QAccelPlot::Internal
