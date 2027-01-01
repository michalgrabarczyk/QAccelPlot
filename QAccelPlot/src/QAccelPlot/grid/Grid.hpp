//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/grid/ZeroLine.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief Appearance of the plot grid, grouped as the \c PlotView \c grid property.
///
/// Major grid lines are drawn at the major ticks of \c PlotView::xAxis and \c PlotView::yAxis; sub-grid lines are drawn
/// at their subticks, and with \c TickPlacement.Bounds also at the round values. Set \c AxisTicker::tickValues and
/// \c AxisTicker::subtickValues to choose the positions.
///
/// \sa PlotView
class Grid : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Width in pixels of the major grid lines. Default: 2.
    Q_PROPERTY(qreal gridLineWidth READ gridLineWidth WRITE setGridLineWidth NOTIFY gridLineWidthChanged)
    /// \brief Width in pixels of the sub-grid lines. Default: 1.
    Q_PROPERTY(qreal subGridLineWidth READ subGridLineWidth WRITE setSubGridLineWidth NOTIFY subGridLineWidthChanged)
    /// \brief Color of the major grid lines. Default: \c Colors.dark.grid.
    Q_PROPERTY(QColor gridColor READ gridColor WRITE setGridColor NOTIFY gridColorChanged)
    /// \brief Color of the sub-grid lines. Default: \c Colors.dark.subGrid.
    Q_PROPERTY(QColor subGridColor READ subGridColor WRITE setSubGridColor NOTIFY subGridColorChanged)
    /// \brief Whether major grid lines are visible. Default: \c true.
    Q_PROPERTY(bool gridVisible READ gridVisible WRITE setGridVisible NOTIFY gridVisibleChanged)
    /// \brief Whether sub-grid lines are visible. Default: \c true.
    Q_PROPERTY(bool subGridVisible READ subGridVisible WRITE setSubGridVisible NOTIFY subGridVisibleChanged)
    /// \brief Whether horizontal major grid lines are drawn while \c gridVisible is \c true. Default: \c true.
    Q_PROPERTY(bool gridHorizontalLinesVisible READ gridHorizontalLinesVisible WRITE setGridHorizontalLinesVisible NOTIFY gridHorizontalLinesVisibleChanged)
    /// \brief Whether vertical major grid lines are drawn while \c gridVisible is \c true. Default: \c true.
    Q_PROPERTY(bool gridVerticalLinesVisible READ gridVerticalLinesVisible WRITE setGridVerticalLinesVisible NOTIFY gridVerticalLinesVisibleChanged)
    /// \brief Whether horizontal sub-grid lines are drawn while \c subGridVisible is \c true. Default: \c true.
    Q_PROPERTY(bool subGridHorizontalLinesVisible READ subGridHorizontalLinesVisible WRITE setSubGridHorizontalLinesVisible NOTIFY
            subGridHorizontalLinesVisibleChanged)
    /// \brief Whether vertical sub-grid lines are drawn while \c subGridVisible is \c true. Default: \c true.
    Q_PROPERTY(bool subGridVerticalLinesVisible READ subGridVerticalLinesVisible WRITE setSubGridVerticalLinesVisible NOTIFY subGridVerticalLinesVisibleChanged)
    /// \brief Read-only constant: style of the line at Y = 0. Off by default.
    Q_PROPERTY(ZeroLine* horizontalZeroLine READ horizontalZeroLine CONSTANT)
    /// \brief Read-only constant: style of the line at X = 0. Off by default.
    Q_PROPERTY(ZeroLine* verticalZeroLine READ verticalZeroLine CONSTANT)

public:
    /// \brief Constructs a Grid with the given \a parent.
    explicit Grid(QObject* parent = nullptr);

    /// \brief Returns the major grid line width.
    qreal gridLineWidth() const;
    /// \brief Sets the major grid line width to \a w.
    void setGridLineWidth(qreal w);

    /// \brief Returns the sub-grid line width.
    qreal subGridLineWidth() const;
    /// \brief Sets the sub-grid line width to \a w.
    void setSubGridLineWidth(qreal w);

    /// \brief Returns the major grid line color.
    QColor gridColor() const;
    /// \brief Sets the major grid line color to \a c.
    void setGridColor(const QColor& c);

    /// \brief Returns the sub-grid line color.
    QColor subGridColor() const;
    /// \brief Sets the sub-grid line color to \a c.
    void setSubGridColor(const QColor& c);

    /// \brief Returns \c true if major grid lines are visible.
    bool gridVisible() const;
    /// \brief Sets major grid line visibility to \a on.
    void setGridVisible(bool on);

    /// \brief Returns \c true if sub-grid lines are visible.
    bool subGridVisible() const;
    /// \brief Sets sub-grid line visibility to \a on.
    void setSubGridVisible(bool on);

    /// \brief Returns \c true if horizontal major grid lines are visible.
    bool gridHorizontalLinesVisible() const;
    /// \brief Sets horizontal major grid line visibility to \a on.
    void setGridHorizontalLinesVisible(bool on);

    /// \brief Returns \c true if vertical major grid lines are visible.
    bool gridVerticalLinesVisible() const;
    /// \brief Sets vertical major grid line visibility to \a on.
    void setGridVerticalLinesVisible(bool on);

    /// \brief Returns \c true if horizontal sub-grid lines are visible.
    bool subGridHorizontalLinesVisible() const;
    /// \brief Sets horizontal sub-grid line visibility to \a on.
    void setSubGridHorizontalLinesVisible(bool on);

    /// \brief Returns \c true if vertical sub-grid lines are visible.
    bool subGridVerticalLinesVisible() const;
    /// \brief Sets vertical sub-grid line visibility to \a on.
    void setSubGridVerticalLinesVisible(bool on);

    /// \brief Returns the style of the line at Y = 0. Owned by the grid.
    ZeroLine* horizontalZeroLine() const;

    /// \brief Returns the style of the line at X = 0. Owned by the grid.
    ZeroLine* verticalZeroLine() const;

signals:
    /// \brief Emitted when the gridLineWidth property changes.
    void gridLineWidthChanged();
    /// \brief Emitted when the subGridLineWidth property changes.
    void subGridLineWidthChanged();
    /// \brief Emitted when the gridColor property changes.
    void gridColorChanged();
    /// \brief Emitted when the subGridColor property changes.
    void subGridColorChanged();
    /// \brief Emitted when the gridVisible property changes.
    void gridVisibleChanged();
    /// \brief Emitted when the subGridVisible property changes.
    void subGridVisibleChanged();
    /// \brief Emitted when the gridHorizontalLinesVisible property changes.
    void gridHorizontalLinesVisibleChanged();
    /// \brief Emitted when the gridVerticalLinesVisible property changes.
    void gridVerticalLinesVisibleChanged();
    /// \brief Emitted when the subGridHorizontalLinesVisible property changes.
    void subGridHorizontalLinesVisibleChanged();
    /// \brief Emitted when the subGridVerticalLinesVisible property changes.
    void subGridVerticalLinesVisibleChanged();

private:
    qreal gridLineWidth_{2.0};
    qreal subGridLineWidth_{1.0};
    QColor gridColor_{ColorPalette::dark().grid};
    QColor subGridColor_{ColorPalette::dark().subGrid};
    bool gridVisible_{true};
    bool subGridVisible_{true};
    bool gridHorizontalLinesVisible_{true};
    bool gridVerticalLinesVisible_{true};
    bool subGridHorizontalLinesVisible_{true};
    bool subGridVerticalLinesVisible_{true};
    ZeroLine* horizontalZeroLine_{nullptr};
    ZeroLine* verticalZeroLine_{nullptr};
};

} // namespace QAccelPlot
