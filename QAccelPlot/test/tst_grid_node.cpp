//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/grid/Grid.hpp"
#include "QAccelPlot/grid/GridNode.hpp"

#include <QSGFlatColorMaterial>
#include <QSGGeometryNode>
#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

// Returns the x centers of the vertical grid lines drawn in color.
QList<qreal> verticalLineCenters(const QSGNode& node, const QColor& color)
{
    static constexpr auto kVerticesPerRect = 6;
    auto centers = QList<qreal>{};
    for (auto* child = node.firstChild(); child != nullptr; child = child->nextSibling()) {
        const auto* geometryNode = static_cast<const QSGGeometryNode*>(child);
        if (static_cast<const QSGFlatColorMaterial*>(geometryNode->material())->color() != color) {
            continue;
        }
        const auto* geometry = geometryNode->geometry();
        const auto* vertices = geometry->vertexDataAsPoint2D();
        for (auto i = 0; i + 1 < geometry->vertexCount(); i += kVerticesPerRect) {
            centers.append((vertices[i].x + vertices[i + 1].x) / 2.0);
        }
    }
    std::sort(centers.begin(), centers.end());
    return centers;
}

// Returns the grid lines drawn in color, in drawing order.
QList<QRectF> lineRects(const QSGNode& node, const QColor& color)
{
    static constexpr auto kVerticesPerRect = 6;
    static constexpr auto kOppositeCorner = 2;
    auto rects = QList<QRectF>{};
    for (auto* child = node.firstChild(); child != nullptr; child = child->nextSibling()) {
        const auto* geometryNode = static_cast<const QSGGeometryNode*>(child);
        if (static_cast<const QSGFlatColorMaterial*>(geometryNode->material())->color() != color) {
            continue;
        }
        const auto* geometry = geometryNode->geometry();
        const auto* vertices = geometry->vertexDataAsPoint2D();
        for (auto i = 0; i + kOppositeCorner < geometry->vertexCount(); i += kVerticesPerRect) {
            const auto& topLeft = vertices[i];
            const auto& bottomRight = vertices[i + kOppositeCorner];
            rects.append(QRectF{QPointF{topLeft.x, topLeft.y}, QPointF{bottomRight.x, bottomRight.y}});
        }
    }
    return rects;
}

// Returns the color of each grid layer, from bottom to top.
QList<QColor> layerColors(const QSGNode& node)
{
    auto colors = QList<QColor>{};
    for (auto* child = node.firstChild(); child != nullptr; child = child->nextSibling()) {
        colors.append(static_cast<const QSGFlatColorMaterial*>(static_cast<const QSGGeometryNode*>(child)->material())->color());
    }
    return colors;
}

// Returns the number of grid layers (main, sub-grid, and zero lines) that draw at least one line.
int drawnLayerCount(const QSGNode& node)
{
    auto count = 0;
    for (auto* child = node.firstChild(); child != nullptr; child = child->nextSibling()) {
        if (static_cast<const QSGGeometryNode*>(child)->geometry()->vertexCount() > 0) {
            ++count;
        }
    }
    return count;
}

QList<QSGNode*> childNodes(const QSGNode& node)
{
    auto children = QList<QSGNode*>{};
    for (auto* child = node.firstChild(); child != nullptr; child = child->nextSibling()) {
        children.append(child);
    }
    return children;
}

QList<qreal> pixelPositions(const QAccelPlot::Axis& axis, const QList<qreal>& values, const QRectF& plotRect)
{
    auto pixels = QList<qreal>{};
    for (const auto value : values) {
        pixels.append(plotRect.x() + axis.coordToPixel(value, plotRect.width()));
    }
    std::sort(pixels.begin(), pixels.end());
    return pixels;
}

void comparePositions(const QList<qreal>& actual, const QList<qreal>& expected)
{
    static constexpr auto kPixelTolerance = 1e-3;
    QCOMPARE(actual.size(), expected.size());
    for (auto i = 0; i < actual.size(); ++i) {
        QVERIFY2(std::abs(actual.at(i) - expected.at(i)) < kPixelTolerance,
            qPrintable(QStringLiteral("line %1 at %2, tick at %3").arg(i).arg(actual.at(i)).arg(expected.at(i))));
    }
}

}

class GridNodeTest : public QObject {
    Q_OBJECT
private slots:
    void logTickControls_data();
    void logTickControls();
    void disabledTicksProduceNoGrid_data();
    void disabledTicksProduceNoGrid();
    void hiddenGridClearsGeometry();
    void collapsedRangeProducesNoGrid_data();
    void collapsedRangeProducesNoGrid();
    void gridLinesMatchAxisTicks_data();
    void gridLinesMatchAxisTicks();
    void gridLinesFollowTickPlacement_data();
    void gridLinesFollowTickPlacement();
    void explicitValuesPlaceTheGridLines_data();
    void explicitValuesPlaceTheGridLines();
    void linesBoundToTheViewportKeepTheirPixelPositions();
    void panningUpdatesChildNodesInPlace();
    void zeroLinesAreOffByDefault();
    void zeroLinesUseTheirOwnStyles();
    void zeroLineDirectionsAreIndependent();
    void zeroLineIgnoresGridVisibilityAndTicks();
    void zeroLineFollowsAxisRange_data();
    void zeroLineFollowsAxisRange();
    void zeroLineReplacesGridLines_data();
    void zeroLineReplacesGridLines();
    void zeroLineReplacesOnlyItsOwnDirection();
    void linesCloseToZeroLineAreKept();
    void zeroLinesAreAboveOtherGridLines();
    void horizontalZeroLineIsAboveVerticalZeroLine();
    void togglingZeroLinesKeepsChildNodes();
};

void GridNodeTest::logTickControls_data()
{
    QTest::addColumn<int>("majorCount");
    QTest::addColumn<int>("minorCount");
    QTest::newRow("no-major") << 0 << 10;
    QTest::newRow("negative-major") << -1 << 10;
    QTest::newRow("no-minor") << 5 << 0;
    QTest::newRow("negative-minor") << 5 << -1;
    QTest::newRow("enabled") << 5 << 10;
}

void GridNodeTest::logTickControls()
{
    QFETCH(const int, majorCount);
    QFETCH(const int, minorCount);
    auto axis = QAccelPlot::Axis{};
    axis.setLogScale(true);
    axis.setViewportMin(1.0);
    axis.setViewportMax(100.0);
    axis.ticker()->setTickCount(majorCount);
    axis.ticker()->setSubtickCount(minorCount);
    auto grid = QAccelPlot::Grid{};
    auto node = QAccelPlot::GridNode{};
    node.update(&grid, &axis, nullptr, QRectF{0, 0, 100, 100});
    QCOMPARE(drawnLayerCount(node), majorCount <= 0 ? 0 : minorCount <= 0 ? 1 : 2);
}

void GridNodeTest::disabledTicksProduceNoGrid_data()
{
    QTest::addColumn<int>("tickCount");
    QTest::newRow("zero") << 0;
    QTest::newRow("negative") << -1;
}

void GridNodeTest::disabledTicksProduceNoGrid()
{
    QFETCH(const int, tickCount);
    auto axis = QAccelPlot::Axis{};
    axis.setViewportMax(100.0);
    axis.ticker()->setTickCount(tickCount);
    axis.ticker()->setSubtickCount(4);
    auto grid = QAccelPlot::Grid{};
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, nullptr, QRectF{0, 0, 100, 100});

    QCOMPARE(drawnLayerCount(node), 0);
    axis.ticker()->setTickCount(5);
    node.update(&grid, &axis, nullptr, QRectF{0, 0, 100, 100});
    QVERIFY(drawnLayerCount(node) > 0);
}

void GridNodeTest::hiddenGridClearsGeometry()
{
    auto axis = QAccelPlot::Axis{};
    auto grid = QAccelPlot::Grid{};
    auto node = QAccelPlot::GridNode{};
    node.update(&grid, &axis, nullptr, QRectF{0, 0, 100, 100});
    QVERIFY(drawnLayerCount(node) > 0);

    grid.setGridVisible(false);
    grid.setSubGridVisible(false);
    node.update(&grid, &axis, nullptr, QRectF{0, 0, 100, 100});

    QCOMPARE(drawnLayerCount(node), 0);
}

void GridNodeTest::collapsedRangeProducesNoGrid_data()
{
    QTest::addColumn<double>("coordinate");
    QTest::newRow("zero") << 0.0;
    QTest::newRow("large") << 1e30;
}

void GridNodeTest::collapsedRangeProducesNoGrid()
{
    QFETCH(const double, coordinate);
    auto axis = QAccelPlot::Axis{};
    axis.setViewportMin(coordinate);
    axis.setViewportMax(coordinate);
    auto grid = QAccelPlot::Grid{};
    auto node = QAccelPlot::GridNode{};
    node.update(&grid, &axis, nullptr, QRectF{0, 0, 100, 100});
    QCOMPARE(drawnLayerCount(node), 0);
}

void GridNodeTest::gridLinesMatchAxisTicks_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");
    QTest::addColumn<int>("tickCount");
    QTest::addColumn<int>("subtickCount");
    QTest::newRow("linear-ticks-on-both-edges") << false << 0.0 << 1.0 << 5 << 1;
    QTest::newRow("linear-edge-tick-rounds-past-viewport") << false << 0.0 << 0.6 << 5 << 4;
    QTest::newRow("linear-offset") << false << 0.13 << 0.87 << 5 << 3;
    QTest::newRow("linear-reversed") << false << 1.0 << -1.0 << 4 << 1;
    QTest::newRow("linear-no-subticks") << false << -3.0 << 7.0 << 5 << 0;
    QTest::newRow("log-decades") << true << 1.0 << 100.0 << 5 << 10;
    QTest::newRow("log-partial-decades") << true << 2.0 << 500.0 << 5 << 10;
    QTest::newRow("log-no-subticks") << true << 1.0 << 1000.0 << 5 << 0;
    QTest::newRow("log-collapsed") << true << 10.0 << 10.0 << 5 << 10;
}

void GridNodeTest::gridLinesMatchAxisTicks()
{
    QFETCH(const bool, logScale);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    QFETCH(const int, tickCount);
    QFETCH(const int, subtickCount);
    auto axis = QAccelPlot::Axis{};
    axis.setLogScale(logScale);
    axis.setViewportMin(viewportMin);
    axis.setViewportMax(viewportMax);
    axis.ticker()->setTickCount(tickCount);
    axis.ticker()->setSubtickCount(subtickCount);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    const auto plotRect = QRectF{10, 20, 1000, 100};
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, nullptr, plotRect);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(axis.viewportMin(), axis.viewportMax(), axis.logScale(), axis.ticker());
    auto majorValues = QList<qreal>{};
    for (const auto& tick : ticks.majorTicks) {
        majorValues.append(tick.value);
    }
    comparePositions(verticalLineCenters(node, Qt::red), pixelPositions(axis, majorValues, plotRect));
    comparePositions(verticalLineCenters(node, Qt::blue), pixelPositions(axis, ticks.subtickValues, plotRect));
}

void GridNodeTest::gridLinesFollowTickPlacement_data()
{
    using QAccelPlot::TickPlacement;
    QTest::addColumn<TickPlacement>("placement");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");
    QTest::addColumn<int>("subtickCount");
    QTest::addColumn<QList<qreal>>("majorLines");
    QTest::addColumn<QList<qreal>>("subLines");
    const auto oddValues = QList<qreal>{1.0, 3.0, 5.0};
    const auto wholeValues = QList<qreal>{0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    QTest::newRow("linear-round") << TickPlacement::RoundValues << false << -0.5 << 6.5 << 1 << QList<qreal>{0.0, 2.0, 4.0, 6.0} << oddValues;
    QTest::newRow("linear-bounds") << TickPlacement::Bounds << false << -0.5 << 6.5 << 1 << QList<qreal>{-0.5, 6.5} << wholeValues;
    QTest::newRow("linear-round-and-bounds") << TickPlacement::RoundValuesAndBounds << false << -0.5 << 6.5 << 1 << QList<qreal>{-0.5, 0.0, 2.0, 4.0, 6.0, 6.5}
                                             << oddValues;
    QTest::newRow("linear-bounds-reversed") << TickPlacement::Bounds << false << 6.5 << -0.5 << 1 << QList<qreal>{-0.5, 6.5} << wholeValues;
    QTest::newRow("linear-bounds-no-subticks") << TickPlacement::Bounds << false << -0.5 << 6.5 << 0 << QList<qreal>{-0.5, 6.5} << QList<qreal>{};
    QTest::newRow("bounds-at-round-values") << TickPlacement::Bounds << false << 0.0 << 6.0 << 1 << QList<qreal>{0.0, 6.0}
                                            << QList<qreal>{1.0, 2.0, 3.0, 4.0, 5.0};
    QTest::newRow("round-and-bounds-at-round-values") << TickPlacement::RoundValuesAndBounds << false << 0.0 << 6.0 << 1 << QList<qreal>{0.0, 2.0, 4.0, 6.0}
                                                      << oddValues;
    const auto logSubticks = QList<qreal>{2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 20.0};
    QTest::newRow("log-round") << TickPlacement::RoundValues << true << 1.5 << 25.0 << 1 << QList<qreal>{10.0} << logSubticks;
    QTest::newRow("log-bounds") << TickPlacement::Bounds << true << 1.5 << 25.0 << 1 << QList<qreal>{1.5, 25.0} << logSubticks + QList<qreal>{10.0};
    QTest::newRow("log-round-and-bounds") << TickPlacement::RoundValuesAndBounds << true << 1.5 << 25.0 << 1 << QList<qreal>{1.5, 10.0, 25.0} << logSubticks;
    QTest::newRow("log-bounds-no-subticks") << TickPlacement::Bounds << true << 1.5 << 25.0 << 0 << QList<qreal>{1.5, 25.0} << QList<qreal>{};
}

void GridNodeTest::gridLinesFollowTickPlacement()
{
    QFETCH(const QAccelPlot::TickPlacement, placement);
    QFETCH(const bool, logScale);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    QFETCH(const int, subtickCount);
    QFETCH(const QList<qreal>, majorLines);
    QFETCH(const QList<qreal>, subLines);
    auto axis = QAccelPlot::Axis{};
    axis.setLogScale(logScale);
    axis.setViewportMin(viewportMin);
    axis.setViewportMax(viewportMax);
    axis.ticker()->setTickCount(4);
    axis.ticker()->setSubtickCount(subtickCount);
    axis.ticker()->setTickPlacement(placement);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    const auto plotRect = QRectF{10, 20, 1000, 100};
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, nullptr, plotRect);

    comparePositions(verticalLineCenters(node, Qt::red), pixelPositions(axis, majorLines, plotRect));
    comparePositions(verticalLineCenters(node, Qt::blue), pixelPositions(axis, subLines, plotRect));
}

void GridNodeTest::explicitValuesPlaceTheGridLines_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<bool>("subticksSet");
    QTest::addColumn<QList<qreal>>("majorLines");
    QTest::addColumn<QList<qreal>>("subLines");
    // Calculated ticks: 0, 20, ..., 100 on the linear scale, and 10 and 100 on the logarithmic one.
    QTest::newRow("linear") << false << false << QList<qreal>{25.0, 60.0} << QList<qreal>{10.0, 20.0, 30.0, 40.0, 50.0, 70.0, 80.0, 90.0, 100.0};
    QTest::newRow("linear-subticks") << false << true << QList<qreal>{25.0, 60.0} << QList<qreal>{33.0, 77.0};
    QTest::newRow("log") << true << false << QList<qreal>{25.0, 60.0}
                         << QList<qreal>{6.0, 7.0, 8.0, 9.0, 10.0, 20.0, 30.0, 40.0, 50.0, 70.0, 80.0, 90.0, 100.0};
    QTest::newRow("log-subticks") << true << true << QList<qreal>{25.0, 60.0} << QList<qreal>{33.0, 77.0};
}

void GridNodeTest::explicitValuesPlaceTheGridLines()
{
    QFETCH(const bool, logScale);
    QFETCH(const bool, subticksSet);
    QFETCH(const QList<qreal>, majorLines);
    QFETCH(const QList<qreal>, subLines);
    auto axis = QAccelPlot::Axis{};
    axis.setLogScale(logScale);
    axis.setViewportRange(5.5, 105.0);
    axis.ticker()->setTickCount(5);
    axis.ticker()->setSubtickCount(1);
    axis.ticker()->setTickValues({60.0, 25.0, -3.0, 200.0});
    if (subticksSet) {
        axis.ticker()->setSubtickValues({77.0, 33.0, -3.0, 200.0});
    }
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    const auto plotRect = QRectF{10, 20, 1000, 100};
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, nullptr, plotRect);

    comparePositions(verticalLineCenters(node, Qt::red), pixelPositions(axis, majorLines, plotRect));
    comparePositions(verticalLineCenters(node, Qt::blue), pixelPositions(axis, subLines, plotRect));
}

void GridNodeTest::linesBoundToTheViewportKeepTheirPixelPositions()
{
    auto axis = QAccelPlot::Axis{};
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    auto node = QAccelPlot::GridNode{};

    for (const auto& [min, max] : {QPair<qreal, qreal>{-0.137, 0.663}, QPair<qreal, qreal>{1200.5, 7301.25}, QPair<qreal, qreal>{3.0, -4.0}}) {
        axis.setViewportRange(min, max);
        axis.ticker()->setTickValues({min, max});
        auto subtickValues = QList<qreal>{};
        for (const auto fifth : {1, 2, 3, 4}) {
            subtickValues.append(min + (max - min) * fifth / 5.0);
        }
        axis.ticker()->setSubtickValues(subtickValues);

        node.update(&grid, &axis, nullptr, QRectF{10, 20, 1000, 100});

        comparePositions(verticalLineCenters(node, Qt::red), {10.0, 1010.0});
        comparePositions(verticalLineCenters(node, Qt::blue), {210.0, 410.0, 610.0, 810.0});
    }
}

// Adding or removing scene graph nodes makes Qt Quick rebuild every batch and re-upload all
// series vertex data, so panning must reuse the grid's child nodes.
void GridNodeTest::panningUpdatesChildNodesInPlace()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportMax(100.0);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    const auto plotRect = QRectF{0, 0, 1000, 100};
    auto node = QAccelPlot::GridNode{};
    node.update(&grid, &axis, nullptr, plotRect);
    const auto children = childNodes(node);
    const auto linesBefore = verticalLineCenters(node, Qt::red);

    axis.setViewportMin(3.0);
    axis.setViewportMax(103.0);
    node.update(&grid, &axis, nullptr, plotRect);
    QCOMPARE(childNodes(node), children);
    QVERIFY(verticalLineCenters(node, Qt::red) != linesBefore);

    grid.setGridVisible(false);
    grid.setSubGridVisible(false);
    node.update(&grid, &axis, nullptr, plotRect);
    QCOMPARE(childNodes(node), children);
}

void GridNodeTest::zeroLinesAreOffByDefault()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.horizontalZeroLine()->setColor(Qt::green);
    grid.verticalZeroLine()->setColor(Qt::green);
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, &axis, QRectF{0, 0, 100, 100});

    QVERIFY(lineRects(node, Qt::green).isEmpty());
}

void GridNodeTest::zeroLinesUseTheirOwnStyles()
{
    auto xAxis = QAccelPlot::Axis{};
    xAxis.setViewportRange(-1.0, 3.0);
    auto yAxis = QAccelPlot::Axis{};
    yAxis.setOrientation(Qt::Vertical);
    yAxis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.horizontalZeroLine()->setVisible(true);
    grid.horizontalZeroLine()->setColor(Qt::yellow);
    grid.horizontalZeroLine()->setWidth(6.0);
    grid.verticalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setColor(Qt::green);
    grid.verticalZeroLine()->setWidth(4.0);
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &xAxis, &yAxis, QRectF{10, 20, 400, 200});

    // X = 0 is a quarter of the way across, Y = 0 halfway down.
    QCOMPARE(lineRects(node, Qt::green), (QList<QRectF>{QRectF{108, 20, 4, 200}}));
    QCOMPARE(lineRects(node, Qt::yellow), (QList<QRectF>{QRectF{10, 117, 400, 6}}));

    grid.verticalZeroLine()->setWidth(0.0);
    node.update(&grid, &xAxis, &yAxis, QRectF{10, 20, 400, 200});
    QVERIFY(lineRects(node, Qt::green).isEmpty());
    QCOMPARE(lineRects(node, Qt::yellow), (QList<QRectF>{QRectF{10, 117, 400, 6}}));
}

void GridNodeTest::zeroLineDirectionsAreIndependent()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.horizontalZeroLine()->setColor(Qt::green);
    grid.verticalZeroLine()->setColor(Qt::green);
    const auto plotRect = QRectF{0, 0, 200, 200};
    auto node = QAccelPlot::GridNode{};

    grid.horizontalZeroLine()->setVisible(true);
    node.update(&grid, &axis, &axis, plotRect);
    QCOMPARE(lineRects(node, Qt::green), (QList<QRectF>{QRectF{0, 99, 200, 2}}));

    grid.horizontalZeroLine()->setVisible(false);
    grid.verticalZeroLine()->setVisible(true);
    node.update(&grid, &axis, &axis, plotRect);
    QCOMPARE(lineRects(node, Qt::green), (QList<QRectF>{QRectF{99, 0, 2, 200}}));
}

void GridNodeTest::zeroLineIgnoresGridVisibilityAndTicks()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.verticalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setColor(Qt::green);
    const auto plotRect = QRectF{0, 0, 200, 200};
    const auto expected = QList<QRectF>{QRectF{99, 0, 2, 200}};
    auto node = QAccelPlot::GridNode{};

    grid.setGridVerticalLinesVisible(false);
    grid.setSubGridVerticalLinesVisible(false);
    node.update(&grid, &axis, nullptr, plotRect);
    QCOMPARE(lineRects(node, Qt::green), expected);
    QCOMPARE(drawnLayerCount(node), 1);

    grid.setGridVerticalLinesVisible(true);
    grid.setSubGridVerticalLinesVisible(true);
    grid.setGridVisible(false);
    grid.setSubGridVisible(false);
    node.update(&grid, &axis, nullptr, plotRect);
    QCOMPARE(lineRects(node, Qt::green), expected);
    QCOMPARE(drawnLayerCount(node), 1);

    grid.setGridVisible(true);
    grid.setSubGridVisible(true);
    axis.ticker()->setTickCount(0);
    node.update(&grid, &axis, nullptr, plotRect);
    QCOMPARE(lineRects(node, Qt::green), expected);
}

void GridNodeTest::zeroLineFollowsAxisRange_data()
{
    static constexpr auto kInfinity = std::numeric_limits<double>::infinity();
    static constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");
    QTest::addColumn<QList<qreal>>("centers");
    QTest::newRow("no-tick-at-zero") << false << -0.37 << 0.63 << QList<qreal>{370.0};
    QTest::newRow("at-lower-bound") << false << 0.0 << 1.0 << QList<qreal>{0.0};
    QTest::newRow("at-upper-bound") << false << -1.0 << 0.0 << QList<qreal>{1000.0};
    QTest::newRow("lower-bound-rounded-past-zero") << false << 1e-17 << 1.0 << QList<qreal>{0.0};
    QTest::newRow("upper-bound-rounded-past-zero") << false << -1.0 << -1e-17 << QList<qreal>{1000.0};
    QTest::newRow("reversed") << false << 3.0 << -1.0 << QList<qreal>{750.0};
    QTest::newRow("reversed-at-bound") << false << 0.0 << -1.0 << QList<qreal>{0.0};
    QTest::newRow("above-zero") << false << 0.1 << 1.0 << QList<qreal>{};
    QTest::newRow("below-zero") << false << -1.0 << -0.1 << QList<qreal>{};
    QTest::newRow("log") << true << 1.0 << 100.0 << QList<qreal>{};
    QTest::newRow("log-across-zero") << true << -1.0 << 1.0 << QList<qreal>{};
    QTest::newRow("collapsed-at-zero") << false << 0.0 << 0.0 << QList<qreal>{};
    QTest::newRow("infinite") << false << -kInfinity << kInfinity << QList<qreal>{};
    QTest::newRow("nan") << false << -1.0 << kNaN << QList<qreal>{};
}

void GridNodeTest::zeroLineFollowsAxisRange()
{
    QFETCH(const bool, logScale);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    QFETCH(const QList<qreal>, centers);
    auto axis = QAccelPlot::Axis{};
    axis.setLogScale(logScale);
    axis.setViewportRange(viewportMin, viewportMax);
    auto grid = QAccelPlot::Grid{};
    grid.verticalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setColor(Qt::green);
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, nullptr, QRectF{0, 0, 1000, 100});

    comparePositions(verticalLineCenters(node, Qt::green), centers);
}

void GridNodeTest::zeroLineReplacesGridLines_data()
{
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");
    QTest::addColumn<int>("tickCount");
    QTest::addColumn<double>("zeroLineWidth");
    QTest::addColumn<QList<qreal>>("majorCenters");
    QTest::addColumn<QList<qreal>>("subCenters");
    QTest::newRow("tick-at-zero") << -1.0 << 1.0 << 4 << 2.0 << QList<qreal>{0.0, 250.0, 750.0, 1000.0} << QList<qreal>{125.0, 375.0, 625.0, 875.0};
    QTest::newRow("reversed") << 1.0 << -1.0 << 4 << 2.0 << QList<qreal>{0.0, 250.0, 750.0, 1000.0} << QList<qreal>{125.0, 375.0, 625.0, 875.0};
    QTest::newRow("at-bound") << 0.0 << 2.0 << 4 << 2.0 << QList<qreal>{250.0, 500.0, 750.0, 1000.0} << QList<qreal>{125.0, 375.0, 625.0, 875.0};
    // The tick at 0 is computed as -0.1 - 0.02 + 6 * 0.02, about -1.4e-17.
    QTest::newRow("tick-with-rounding-error") << -0.1 << 0.06 << 8 << 2.0 << QList<qreal>{0.0, 125.0, 250.0, 375.0, 500.0, 750.0, 875.0, 1000.0}
                                              << QList<qreal>{62.5, 187.5, 312.5, 437.5, 562.5, 687.5, 812.5, 937.5};
    QTest::newRow("zero-width") << -1.0 << 1.0 << 4 << 0.0 << QList<qreal>{0.0, 250.0, 750.0, 1000.0} << QList<qreal>{125.0, 375.0, 625.0, 875.0};
}

void GridNodeTest::zeroLineReplacesGridLines()
{
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    QFETCH(const int, tickCount);
    QFETCH(const double, zeroLineWidth);
    QFETCH(const QList<qreal>, majorCenters);
    QFETCH(const QList<qreal>, subCenters);
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(viewportMin, viewportMax);
    axis.ticker()->setTickCount(tickCount);
    axis.ticker()->setSubtickCount(1);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    grid.verticalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setWidth(zeroLineWidth);
    const auto plotRect = QRectF{0, 0, 1000, 100};
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, nullptr, plotRect);
    comparePositions(verticalLineCenters(node, Qt::red), majorCenters);
    comparePositions(verticalLineCenters(node, Qt::blue), subCenters);

    // Without a zero line, the line at 0 is an ordinary grid line.
    grid.verticalZeroLine()->setVisible(false);
    node.update(&grid, &axis, nullptr, plotRect);
    QCOMPARE(verticalLineCenters(node, Qt::red).size(), majorCenters.size() + 1);
}

void GridNodeTest::zeroLineReplacesOnlyItsOwnDirection()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    axis.ticker()->setTickCount(2);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.horizontalZeroLine()->setVisible(true);
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, &axis, QRectF{0, 0, 200, 200});

    // Vertical lines at -1, 0, and 1, then horizontal lines at -1 and 1.
    QCOMPARE(lineRects(node, Qt::red),
        (QList<QRectF>{QRectF{-1, 0, 2, 200}, QRectF{99, 0, 2, 200}, QRectF{199, 0, 2, 200}, QRectF{0, -1, 200, 2}, QRectF{0, 199, 200, 2}}));
}

void GridNodeTest::linesCloseToZeroLineAreKept()
{
    // The densest grid the ticker allows.
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    axis.ticker()->setTickCount(QAccelPlot::AxisTickPainter::kMaximumTickCount);
    axis.ticker()->setSubtickCount(QAccelPlot::AxisTickPainter::kMaximumSubtickCount);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    const auto plotRect = QRectF{0, 0, 1000, 100};
    auto node = QAccelPlot::GridNode{};
    node.update(&grid, &axis, nullptr, plotRect);
    const auto majorCount = verticalLineCenters(node, Qt::red).size();
    const auto subCenters = verticalLineCenters(node, Qt::blue);

    grid.verticalZeroLine()->setVisible(true);
    node.update(&grid, &axis, nullptr, plotRect);

    QCOMPARE(verticalLineCenters(node, Qt::red).size(), majorCount - 1);
    QCOMPARE(verticalLineCenters(node, Qt::blue), subCenters);
}

void GridNodeTest::zeroLinesAreAboveOtherGridLines()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.setGridColor(Qt::red);
    grid.setSubGridColor(Qt::blue);
    grid.horizontalZeroLine()->setVisible(true);
    grid.horizontalZeroLine()->setColor(Qt::green);
    grid.verticalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setColor(Qt::green);
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, &axis, QRectF{0, 0, 100, 100});

    QCOMPARE(layerColors(node), (QList<QColor>{Qt::blue, Qt::red, Qt::green, Qt::green}));
}

void GridNodeTest::horizontalZeroLineIsAboveVerticalZeroLine()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.horizontalZeroLine()->setVisible(true);
    grid.horizontalZeroLine()->setColor(Qt::yellow);
    grid.verticalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setColor(Qt::green);
    auto node = QAccelPlot::GridNode{};

    node.update(&grid, &axis, &axis, QRectF{0, 0, 100, 100});

    QCOMPARE(layerColors(node).mid(2), (QList<QColor>{Qt::green, Qt::yellow}));
}

void GridNodeTest::togglingZeroLinesKeepsChildNodes()
{
    auto axis = QAccelPlot::Axis{};
    axis.setViewportRange(-1.0, 1.0);
    auto grid = QAccelPlot::Grid{};
    grid.horizontalZeroLine()->setColor(Qt::green);
    grid.verticalZeroLine()->setColor(Qt::green);
    const auto plotRect = QRectF{0, 0, 100, 100};
    auto node = QAccelPlot::GridNode{};
    node.update(&grid, &axis, &axis, plotRect);
    const auto children = childNodes(node);

    grid.horizontalZeroLine()->setVisible(true);
    grid.verticalZeroLine()->setVisible(true);
    node.update(&grid, &axis, &axis, plotRect);
    QCOMPARE(childNodes(node), children);
    QCOMPARE(lineRects(node, Qt::green).size(), 2);

    grid.horizontalZeroLine()->setVisible(false);
    grid.verticalZeroLine()->setVisible(false);
    node.update(&grid, &axis, &axis, plotRect);
    QCOMPARE(childNodes(node), children);
    QVERIFY(lineRects(node, Qt::green).isEmpty());
}

QTEST_MAIN(GridNodeTest)
#include "tst_grid_node.moc"
