//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QRectF>
#include <QSGNode>
#include <QVector>

#include <functional>

namespace QAccelPlot {

class Axis;
class Grid;
class ZeroLine;

/// \brief Internal QSGNode responsible for rendering the plot grid into the scene graph.
///
/// Draws grid lines at the tick values from \c AxisTickPainter::computeTickValues(), the same values
/// the axis places its tick marks at, so both stay aligned under all zoom levels, including log scale. With
/// \c TickPlacement::Bounds the sub-grid has lines where the axis draws no subtick marks.
///
/// Keeps four child geometry nodes, sub-grid, main grid, vertical zero line, and horizontal zero line from bottom to
/// top, for its whole lifetime and updates them in place. A hidden layer keeps its node with no vertices. Adding or
/// removing nodes would make the Qt Quick renderer rebuild all batches and re-upload every series' vertex data.
class GridNode : public QSGNode {
public:
    /// \brief Constructs a GridNode with empty sub-grid, main grid, and zero line children.
    explicit GridNode();

    /// \brief Recomputes and updates all grid geometry from the supplied configuration objects.
    /// \param grid Grid configuration (line widths, visibility flags, colors, zero line styles).
    /// \param xAxis Horizontal axis used to determine column positions.
    /// \param yAxis Vertical axis used to determine row positions.
    /// \param plotRect Plot area rectangle in item-local pixel coordinates.
    void update(const Grid* grid, const Axis* xAxis, const Axis* yAxis, const QRectF& plotRect);

private:
    // Groups the orientation-specific inputs so the shared loop logic in
    // collectAxisGridLines() can handle both vertical and horizontal grid lines.
    struct GridLineCollectionParams {
        const Axis* axis;
        bool gridLinesVisible;
        bool subGridLinesVisible;
        const ZeroLine* zeroLine;
        QVector<QRectF>* zeroLineRects;
        // makeRect(dataValue, halfLineWidth) -> the QRectF to add for that grid line
        std::function<QRectF(qreal dataValue, qreal halfWidth)> makeRect;
    };

    // The rectangles to draw in each layer.
    struct GridLines {
        QVector<QRectF> subGrid;
        QVector<QRectF> mainGrid;
        QVector<QRectF> verticalZeroLine;
        QVector<QRectF> horizontalZeroLine;
    };

    GridLines collectGridLines(const Grid* grid, const Axis* xAxis, const Axis* yAxis) const;
    void collectAxisGridLines(GridLines& lines, const Grid* grid, const GridLineCollectionParams& p) const;

    QRectF plotRect_;
    QSGGeometryNode* subGridNode_;
    QSGGeometryNode* mainGridNode_;
    QSGGeometryNode* verticalZeroLineNode_;
    QSGGeometryNode* horizontalZeroLineNode_;
};

} // namespace QAccelPlot
