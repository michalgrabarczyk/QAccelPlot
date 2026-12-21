//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Border.hpp"
#include "QAccelPlot/series/BarSeries.hpp"

#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief The \c border grouped property of \c BarSeries: outline color, width, and which bar edges it strokes.
///
/// \c edges names the edges relative to each bar, so one setting fits both orientations and bars
/// on either side of \c BarSeries::baselineValue: \c BarSeries.ValueEdge is the top of a vertical
/// bar above the baseline and the bottom of one below it, and for a horizontal bar the ends lie
/// along the X axis.
///
/// \code
/// QAccelPlot.BarSeries {
///     border.width: 2
///     border.edges: QAccelPlot.BarSeries.ValueEdge
/// }
/// \endcode
///
/// The outline lies inside the bar. Where a bar is too small for the outline at both ends or both
/// sides, the outline narrows so at least 1 px of fill stays visible. Ends and sides are fitted
/// separately: a bar stroked at only one end keeps the full stroke width at that end up to the
/// bar's length, whether or not \c BarSeries.Sides is set.
class BarBorder : public Border {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Bar edges the outline strokes. Default: \c BarSeries.AllEdges.
    ///
    /// \c BarSeries.ValueEdge is the end of each bar at its value, \c BarSeries.BaseEdge the end at
    /// \c baselineValue, and \c BarSeries.Sides the two edges along the bar. Combine flags with
    /// \c |, as in <tt>BarSeries.ValueEdge | BarSeries.Sides</tt>.
    Q_PROPERTY(BarSeries::Edges edges READ edges WRITE setEdges NOTIFY edgesChanged)

public:
    /// \brief Constructs a border with the given default \a color and \a width that strokes all edges, owned by \a parent.
    explicit BarBorder(const QColor& color, qreal width, QObject* parent = nullptr);

    /// \brief Returns the bar edges the outline strokes.
    BarSeries::Edges edges() const;
    /// \brief Sets the bar edges the outline strokes to \a edges.
    void setEdges(BarSeries::Edges edges);

signals:
    /// \brief Emitted when the edges property changes.
    void edgesChanged();

private:
    BarSeries::Edges edges_{BarSeries::Edge::AllEdges};
};

} // namespace QAccelPlot
