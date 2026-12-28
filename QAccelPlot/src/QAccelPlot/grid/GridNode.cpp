//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/grid/GridNode.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/grid/Grid.hpp"

#include <QSGFlatColorMaterial>
#include <QSGGeometry>
#include <QSGGeometryNode>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace QAccelPlot {

namespace {

QSGGeometryNode* createRectanglesNode()
{
    auto* geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 0);
    geometry->setDrawingMode(QSGGeometry::DrawTriangles);
    auto* node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(new QSGFlatColorMaterial);
    node->setFlag(QSGNode::OwnsMaterial);
    return node;
}

std::vector<QSGGeometry::Point2D> rectangleVertices(const QVector<QRectF>& rects)
{
    auto vertices = std::vector<QSGGeometry::Point2D>{};
    vertices.reserve(static_cast<std::size_t>(rects.size()) * 6);
    for (const auto& r : rects) {
        const auto x1 = static_cast<float>(r.x());
        const auto y1 = static_cast<float>(r.y());
        const auto x2 = static_cast<float>(r.x() + r.width());
        const auto y2 = static_cast<float>(r.y() + r.height());
        vertices.insert(vertices.end(), {{x1, y1}, {x2, y1}, {x2, y2}, {x1, y1}, {x2, y2}, {x1, y2}});
    }
    return vertices;
}

// Marks \a node dirty only for what changed, so an unchanged grid leaves the renderer's batches intact.
void updateRectanglesNode(QSGGeometryNode* node, const QVector<QRectF>& rects, const QColor& color)
{
    const auto vertices = rectangleVertices(rects);
    const auto vertexCount = static_cast<int>(vertices.size());
    const auto byteSize = vertices.size() * sizeof(QSGGeometry::Point2D);
    auto* geometry = node->geometry();
    const auto countChanged = geometry->vertexCount() != vertexCount;
    if (countChanged || (byteSize > 0 && std::memcmp(geometry->vertexData(), vertices.data(), byteSize) != 0)) {
        if (countChanged) {
            geometry->allocate(vertexCount);
        }
        if (byteSize > 0) {
            std::memcpy(geometry->vertexData(), vertices.data(), byteSize);
        }
        node->markDirty(QSGNode::DirtyGeometry);
    }
    auto* material = static_cast<QSGFlatColorMaterial*>(node->material());
    if (material->color() != color) {
        material->setColor(color);
        node->markDirty(QSGNode::DirtyMaterial);
    }
}

/// \brief Returns how far from 0 rounding can leave a tick or a viewport bound of \a axis that is meant to be at 0.
qreal zeroTolerance(const Axis& axis)
{
    constexpr static auto kRelativeTolerance = qreal{1e-9};
    return std::abs(axis.viewportMax() - axis.viewportMin()) * kRelativeTolerance;
}

/// \brief Returns whether \a axis has a line at 0 to style: a linear scale and 0 inside its viewport range, bounds included.
bool canDrawZeroLine(const Axis& axis)
{
    const auto tolerance = zeroTolerance(axis);
    return !axis.logScale() && axis.mapping().valid && std::min(axis.viewportMin(), axis.viewportMax()) <= tolerance
        && std::max(axis.viewportMin(), axis.viewportMax()) >= -tolerance;
}

} // namespace

GridNode::GridNode()
    : subGridNode_(createRectanglesNode())
    , mainGridNode_(createRectanglesNode())
    , verticalZeroLineNode_(createRectanglesNode())
    , horizontalZeroLineNode_(createRectanglesNode())
{
    appendChildNode(subGridNode_);
    appendChildNode(mainGridNode_);
    appendChildNode(verticalZeroLineNode_);
    appendChildNode(horizontalZeroLineNode_);
}

void GridNode::update(const Grid* grid, const Axis* xAxis, const Axis* yAxis, const QRectF& plotRect)
{
    plotRect_ = plotRect;

    const auto lines = collectGridLines(grid, xAxis, yAxis);
    updateRectanglesNode(subGridNode_, lines.subGrid, grid->subGridColor());
    updateRectanglesNode(mainGridNode_, lines.mainGrid, grid->gridColor());
    updateRectanglesNode(verticalZeroLineNode_, lines.verticalZeroLine, grid->verticalZeroLine()->color());
    updateRectanglesNode(horizontalZeroLineNode_, lines.horizontalZeroLine, grid->horizontalZeroLine()->color());
}

GridNode::GridLines GridNode::collectGridLines(const Grid* grid, const Axis* xAxis, const Axis* yAxis) const
{
    auto lines = GridLines{};
    if (plotRect_.isEmpty()) {
        return lines;
    }

    // X axis: produces vertical grid lines
    collectAxisGridLines(lines, grid,
        GridLineCollectionParams{xAxis, grid->gridVisible() && grid->gridVerticalLinesVisible(), grid->subGridVisible() && grid->subGridVerticalLinesVisible(),
            grid->verticalZeroLine(), &lines.verticalZeroLine, [&](const auto val, const auto halfW) {
                const auto x = plotRect_.x() + xAxis->coordToPixel(val, plotRect_.width());
                return QRectF(x - halfW, plotRect_.y(), halfW * 2.0, plotRect_.height());
            }});

    // Y axis: produces horizontal grid lines
    collectAxisGridLines(lines, grid,
        GridLineCollectionParams{yAxis, grid->gridVisible() && grid->gridHorizontalLinesVisible(),
            grid->subGridVisible() && grid->subGridHorizontalLinesVisible(), grid->horizontalZeroLine(), &lines.horizontalZeroLine,
            [&](const auto val, const auto halfW) {
                const auto y = plotRect_.y() + yAxis->coordToPixel(val, plotRect_.height());
                return QRectF(plotRect_.x(), y - halfW, plotRect_.width(), halfW * 2.0);
            }});
    return lines;
}

void GridNode::collectAxisGridLines(GridLines& lines, const Grid* grid, const GridLineCollectionParams& p) const
{
    if (!p.axis) {
        return;
    }
    const auto replacesLineAtZero = p.zeroLine->visible() && canDrawZeroLine(*p.axis);
    if (replacesLineAtZero && p.zeroLine->width() > 0.0) {
        p.zeroLineRects->append(p.makeRect(0.0, p.zeroLine->width() / 2.0));
    }
    if (!p.gridLinesVisible && !p.subGridLinesVisible) {
        return;
    }
    // Values only: computeTicks() formats labels, which may call into QML/JS and must not run on the render thread.
    const auto ticks = AxisTickPainter::computeTickValues(p.axis->viewportMin(), p.axis->viewportMax(), p.axis->logScale(), p.axis->ticker());
    const auto tolerance = zeroTolerance(*p.axis);
    const auto appendLines = [&](QVector<QRectF>& rects, const auto& values, const qreal lineWidth) {
        for (const auto value : values) {
            if (!replacesLineAtZero || std::abs(value) > tolerance) {
                rects.append(p.makeRect(value, lineWidth / 2.0));
            }
        }
    };
    if (p.gridLinesVisible) {
        appendLines(lines.mainGrid, ticks.majorValues, grid->gridLineWidth());
    }
    if (p.subGridLinesVisible) {
        appendLines(lines.subGrid, ticks.subtickValues, grid->subGridLineWidth());
    }
}

} // namespace QAccelPlot
