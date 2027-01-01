//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/Axis.hpp"

#include <QPointer>
#include <QQuickItem>
#include <QRectF>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

namespace QAccelPlot {

/// \brief A QQuickItem that tracks a data-coordinate rectangle in pixel space.
///
/// Declare DataAnchor as a child of PlotView or of an item over it, set \c xAxis, \c yAxis, and \c plotRect,
/// and nest any QML items (Rectangle, Text, HoverHandler, TapHandler …) inside it. They follow pan and zoom.
///
/// \par Usage patterns
/// - **Point annotation**: set \c dataX1 == \c dataX2 and \c dataY1 == \c dataY2.
///   The item has zero size but contains() still responds within hoverRadius.
/// - **Vertical line**: set \c dataX1 == \c dataX2 and different Y values.
///   The item has zero width but a non-zero height.
/// - **Rectangle / range band**: supply four distinct data coordinates.
///
/// On a log axis, a coordinate at or below zero lies at the plot edge of the smallest values.
///
/// \sa Axis
class DataAnchor : public QQuickItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(DataAnchor)

    /// \brief The horizontal axis used to map data X coordinates to pixel positions.
    Q_PROPERTY(Axis* xAxis READ xAxis WRITE setXAxis NOTIFY xAxisChanged)

    /// \brief The vertical axis used to map data Y coordinates to pixel positions.
    Q_PROPERTY(Axis* yAxis READ yAxis WRITE setYAxis NOTIFY yAxisChanged)

    /// \brief Plot area in the parent item's pixel coordinates; in a child of the plot, bind it to \c PlotView::plotRect.
    Q_PROPERTY(QRectF plotRect READ plotRect WRITE setPlotRect NOTIFY plotRectChanged)

    /// \brief X data coordinate of one vertical edge of the anchor, in either order with \c dataX2.
    Q_PROPERTY(qreal dataX1 READ dataX1 WRITE setDataX1 NOTIFY dataX1Changed)

    /// \brief Y data coordinate of one horizontal edge of the anchor, in either order with \c dataY2.
    Q_PROPERTY(qreal dataY1 READ dataY1 WRITE setDataY1 NOTIFY dataY1Changed)

    /// \brief X data coordinate of the other vertical edge of the anchor.
    Q_PROPERTY(qreal dataX2 READ dataX2 WRITE setDataX2 NOTIFY dataX2Changed)

    /// \brief Y data coordinate of the other horizontal edge of the anchor.
    Q_PROPERTY(qreal dataY2 READ dataY2 WRITE setDataY2 NOTIFY dataY2Changed)

    /// \brief Pick distance in pixels beyond the anchor's edges, by which contains() expands the hit area. Default: 6.
    ///
    /// Lets HoverHandler and TapHandler respond on point and line anchors, which have no area of their own.
    Q_PROPERTY(qreal hoverRadius READ hoverRadius WRITE setHoverRadius NOTIFY hoverRadiusChanged)

public:
    /// \brief Constructs a DataAnchor with the given \a parent.
    explicit DataAnchor(QQuickItem* parent = nullptr);

    /// \brief Returns the horizontal axis.
    Axis* xAxis() const;
    /// \brief Sets the horizontal axis to \a axis.
    void setXAxis(Axis* axis);

    /// \brief Returns the vertical axis.
    Axis* yAxis() const;
    /// \brief Sets the vertical axis to \a axis.
    void setYAxis(Axis* axis);

    /// \brief Returns the plot area in the parent item's pixel coordinates.
    QRectF plotRect() const;
    /// \brief Sets the plot area to \a rect, in the parent item's pixel coordinates.
    void setPlotRect(const QRectF& rect);

    /// \brief Returns the X data coordinate of the first edge.
    qreal dataX1() const;
    /// \brief Sets the X data coordinate of the first edge to \a value.
    void setDataX1(qreal value);

    /// \brief Returns the Y data coordinate of the first edge.
    qreal dataY1() const;
    /// \brief Sets the Y data coordinate of the first edge to \a value.
    void setDataY1(qreal value);

    /// \brief Returns the X data coordinate of the second edge.
    qreal dataX2() const;
    /// \brief Sets the X data coordinate of the second edge to \a value.
    void setDataX2(qreal value);

    /// \brief Returns the Y data coordinate of the second edge.
    qreal dataY2() const;
    /// \brief Sets the Y data coordinate of the second edge to \a value.
    void setDataY2(qreal value);

    /// \brief Returns the hover pick distance in pixels.
    qreal hoverRadius() const;
    /// \brief Sets the hover pick distance to \a radius pixels.
    void setHoverRadius(qreal radius);

    /// \brief Returns \c true if \a point falls within the item's bounding rect
    ///        expanded by hoverRadius on all sides.
    /// \param point Point in item-local coordinates.
    bool contains(const QPointF& point) const override;

signals:
    /// \brief Emitted when the xAxis property changes.
    void xAxisChanged();
    /// \brief Emitted when the yAxis property changes.
    void yAxisChanged();
    /// \brief Emitted when the plotRect property changes.
    void plotRectChanged();
    /// \brief Emitted when the dataX1 property changes.
    void dataX1Changed();
    /// \brief Emitted when the dataY1 property changes.
    void dataY1Changed();
    /// \brief Emitted when the dataX2 property changes.
    void dataX2Changed();
    /// \brief Emitted when the dataY2 property changes.
    void dataY2Changed();
    /// \brief Emitted when the hoverRadius property changes.
    void hoverRadiusChanged();

private:
    void updateGeometry();

    QPointer<Axis> xAxis_;
    QPointer<Axis> yAxis_;
    QRectF plotRect_;
    qreal dataX1_{0.0};
    qreal dataY1_{0.0};
    qreal dataX2_{0.0};
    qreal dataY2_{0.0};
    qreal hoverRadius_;
};

} // namespace QAccelPlot
