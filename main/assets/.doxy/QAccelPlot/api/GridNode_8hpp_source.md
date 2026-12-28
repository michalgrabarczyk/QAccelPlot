

# File GridNode.hpp

[**File List**](files.md) **>** [**grid**](dir_112dd686688a4740e45fb78d5fc35b31.md) **>** [**GridNode.hpp**](GridNode_8hpp.md)

[Go to the documentation of this file](GridNode_8hpp.md)


```C++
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

class GridNode : public QSGNode {
public:
    explicit GridNode();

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
```


