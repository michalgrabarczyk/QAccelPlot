//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/data/Histogram.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/series/LineCurve.hpp"
#include "QAccelPlot/series/RectangleSeries.hpp"

#include <QtTest/QtTest>

#include <limits>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kInf = std::numeric_limits<double>::infinity();
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr auto kLength = 400.0;

// Two axes of 400 px each, and series that fill them.
struct Scene {
    Scene()
    {
        x.setSide(Axis::Bottom);
        y.setSide(Axis::Left);
    }

    void show(PlotSeries& series)
    {
        series.setXAxis(&x);
        series.setYAxis(&y);
        series.setPlotRect({0.0, 0.0, kLength, kLength});
    }

    void fit()
    {
        x.rescaleToData();
        y.rescaleToData();
    }

    Axis x;
    Axis y;
};

class TestablePlot final : public PlotView {
public:
    using PlotView::mouseDoubleClickEvent;
};

}

#define COMPARE_VIEWPORT(axis, expectedMin, expectedMax)                                                                                                       \
    do {                                                                                                                                                       \
        QCOMPARE((axis).viewportMin(), expectedMin);                                                                                                           \
        QCOMPARE((axis).viewportMax(), expectedMax);                                                                                                           \
    } while (false)

class DataFitRoomTest : public QObject {
    Q_OBJECT

private slots:
    void fitLeavesRoomForBars_data();
    void fitLeavesRoomForBars();
    void reversedAxisKeepsTheRoomOnTheSameSideOfTheData();
    void smallestBarCanBeHovered();
    void smallestHistogramBinCanBeHovered();
    void boundsGivenWithTheBarsLeaveRoom();
    void replacedBarMovesTheRoom();
    void anotherSeriesReachingLowerNeedsNoRoom();
    void anotherSeriesAboveTheBarsKeepsTheRoom();
    void applicationDataRangeIsFittedAsGiven();
    void roomStopsAtTheLimits_data();
    void roomStopsAtTheLimits();
    void autoRescaleFollowsTheScaleAndTheBaseline();
    void plotRescalesLeaveRoom();
    void largerOfPaddingAndRoomCounts_data();
    void largerOfPaddingAndRoomCounts();
    void plotRescalesPad();
    void fitLeavesRoomForRectangles_data();
    void fitLeavesRoomForRectangles();
    void rectanglesReachingTheLeftAndRightEdgesGetRoom();
    void smallestRectangleCanBeHovered();
    void replacedRectanglesUpdateTheRoom();
};

void DataFitRoomTest::fitLeavesRoomForBars_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<double>("baseline");
    QTest::addColumn<QVariantList>("values");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");

    QTest::newRow("log") << true << 0.0 << QVariantList{1.0, 10.0, 1000.0} << 0.1 << 1000.0;
    QTest::newRow("log, between decades") << true << 0.0 << QVariantList{20.0, 5000.0} << 2.0 << 5000.0;
    QTest::newRow("log, zero is no bar") << true << 0.0 << QVariantList{0.0, 3.0, 50.0} << 0.3 << 50.0;
    QTest::newRow("log, baseline below the bars") << true << 0.5 << QVariantList{1.0, 100.0} << 0.5 << 100.0;
    QTest::newRow("log, one bar") << true << 0.0 << QVariantList{7.0} << 0.7 << 70.0;
    QTest::newRow("log, equal bars") << true << 0.0 << QVariantList{7.0, 7.0} << 0.7 << 70.0;
    QTest::newRow("log, bars from the top") << true << kInf << QVariantList{1.0, 100.0} << 1.0 << 1000.0;
    QTest::newRow("log, smallest number") << true << 0.0 << QVariantList{std::numeric_limits<double>::denorm_min(), 1.0}
                                          << std::numeric_limits<double>::denorm_min() << 1.0;
    QTest::newRow("linear") << false << 0.0 << QVariantList{1.0, 100.0} << 0.0 << 100.0;
    QTest::newRow("linear, bars from the bottom") << false << -kInf << QVariantList{1000.0, 1004.0, 1010.0} << 999.0 << 1010.0;
    QTest::newRow("linear, bars from the top") << false << kInf << QVariantList{1000.0, 1010.0} << 1000.0 << 1011.0;
    QTest::newRow("linear, one bar") << false << -kInf << QVariantList{5.0} << 4.5 << 5.5;
}

void DataFitRoomTest::fitLeavesRoomForBars()
{
    QFETCH(const bool, logScale);
    QFETCH(const double, baseline);
    QFETCH(const QVariantList, values);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);

    for (const auto orientation : {Qt::Vertical, Qt::Horizontal}) {
        auto scene = Scene{};
        auto bars = BarSeries{};
        scene.show(bars);
        bars.setOrientation(orientation);
        auto& valueAxis = orientation == Qt::Vertical ? scene.y : scene.x;
        valueAxis.setLogScale(logScale);
        bars.setBaselineValue(baseline);
        bars.setData(values);
        const auto dataMin = valueAxis.dataMin();
        const auto dataMax = valueAxis.dataMax();

        scene.fit();

        COMPARE_VIEWPORT(valueAxis, viewportMin, viewportMax);
        // The room is no data.
        QCOMPARE(valueAxis.dataMin(), dataMin);
        QCOMPARE(valueAxis.dataMax(), dataMax);
        QVERIFY(values.contains(dataMax));
    }
}

void DataFitRoomTest::reversedAxisKeepsTheRoomOnTheSameSideOfTheData()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    scene.y.setViewportMin(100.0);
    scene.y.setViewportMax(1.0);
    bars.setData(QVariantList{1.0, 10.0, 1000.0});

    scene.fit();

    COMPARE_VIEWPORT(scene.y, 1000.0, 0.1);
}

void DataFitRoomTest::smallestBarCanBeHovered()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    bars.setData(QVariantList{1.0, 10.0, 100.0, 1000.0});

    scene.fit();

    // The four decades share the height, and the smallest bar fills the lowest one.
    const auto x = scene.x.coordToPixel(0.0, kLength);
    QCOMPARE(bars.barIndexAt({x, kLength - 1.0}), 0);
    QCOMPARE(bars.barIndexAt({x, 0.75 * kLength + 1.0}), 0);
    QCOMPARE(bars.barIndexAt({x, 0.75 * kLength - 1.0}), -1);
}

void DataFitRoomTest::smallestHistogramBinCanBeHovered()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    const auto histogram = Histogram::fromCounts({0.0, 1.0, 2.0, 3.0, 4.0}, {1000.0, 30.0, 0.0, 1.0});
    bars.setRangedData(histogram.barData(), histogram.binCount());

    scene.fit();

    COMPARE_VIEWPORT(scene.y, 0.1, 1000.0);
    QCOMPARE(bars.barIndexAt({scene.x.coordToPixel(3.5, kLength), kLength - 1.0}), 3);
    // The empty bin stays empty.
    QCOMPARE(bars.barIndexAt({scene.x.coordToPixel(2.5, kLength), kLength - 1.0}), -1);
}

void DataFitRoomTest::boundsGivenWithTheBarsLeaveRoom()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    bars.setData(std::vector<double>{0.0, 1.0, 1.0, 1000.0}, 2, PlotSeries::DataBounds{-0.4, 1.4, 1.0, 1000.0});

    scene.fit();

    COMPARE_VIEWPORT(scene.y, 0.1, 1000.0);
}

void DataFitRoomTest::replacedBarMovesTheRoom()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    scene.y.setAutoRescale(true);
    bars.setData(QVariantList{10.0, 100.0});
    COMPARE_VIEWPORT(scene.y, 1.0, 100.0);

    bars.replaceData(1, 1.0, 5.0);
    COMPARE_VIEWPORT(scene.y, 0.5, 10.0);
}

void DataFitRoomTest::anotherSeriesReachingLowerNeedsNoRoom()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    auto curve = LineCurve{};
    scene.show(bars);
    scene.show(curve);
    scene.y.setLogScale(true);
    bars.setData(QVariantList{1.0, 100.0});
    curve.setData(std::vector<double>{0.0, 0.5, 1.0, 50.0}, 2);

    scene.fit();

    COMPARE_VIEWPORT(scene.y, 0.5, 100.0);
}

void DataFitRoomTest::anotherSeriesAboveTheBarsKeepsTheRoom()
{
    auto scene = Scene{};
    auto curve = LineCurve{};
    auto bars = BarSeries{};
    scene.show(curve);
    scene.show(bars);
    bars.setData(QVariantList{5.0, 5.0});
    curve.setData(std::vector<double>{0.0, 20.0, 1.0, 105.0}, 2);

    bars.setBaselineValue(-kInf);
    scene.fit();
    COMPARE_VIEWPORT(scene.y, -5.0, 105.0);

    bars.setBaselineValue(0.0);
    scene.y.setLogScale(true);
    scene.fit();
    COMPARE_VIEWPORT(scene.y, 0.5, 105.0);
}

void DataFitRoomTest::applicationDataRangeIsFittedAsGiven()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    bars.setData(QVariantList{1.0, 100.0});

    scene.y.setDataRange(1.0, 500.0);
    scene.y.rescaleToData();
    COMPARE_VIEWPORT(scene.y, 1.0, 500.0);

    // The next data update reports the series' range again.
    bars.setData(QVariantList{1.0, 100.0});
    scene.y.rescaleToData();
    COMPARE_VIEWPORT(scene.y, 0.1, 100.0);

    scene.y.setDataMin(2.0);
    scene.y.rescaleToData();
    COMPARE_VIEWPORT(scene.y, 2.0, 100.0);

    // Also when the given bound is the one the bars report.
    scene.y.setAutoRescale(true);
    bars.setData(QVariantList{1.0, 100.0});
    COMPARE_VIEWPORT(scene.y, 0.1, 100.0);
    scene.y.setDataMin(1.0);
    COMPARE_VIEWPORT(scene.y, 1.0, 100.0);
}

void DataFitRoomTest::roomStopsAtTheLimits_data()
{
    QTest::addColumn<double>("baseline");
    QTest::addColumn<double>("lowerBound");
    QTest::addColumn<double>("upperBound");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");

    // Limits shift a range that exceeds one bound, so room past it would move the other end away from the data.
    QTest::newRow("below the room") << 0.0 << 0.01 << kNaN << 0.1 << 1000.0;
    QTest::newRow("inside the room") << 0.0 << 0.5 << kNaN << 0.5 << 1000.0;
    QTest::newRow("at the smallest bar") << 0.0 << 1.0 << kNaN << 1.0 << 1000.0;
    QTest::newRow("both bounds at the data") << 0.0 << 1.0 << 1000.0 << 1.0 << 1000.0;
    QTest::newRow("not effective on a log scale") << 0.0 << 0.0 << kNaN << 0.1 << 1000.0;
    QTest::newRow("bars from the top") << kInf << kNaN << 2000.0 << 1.0 << 2000.0;
}

void DataFitRoomTest::roomStopsAtTheLimits()
{
    QFETCH(const double, baseline);
    QFETCH(const double, lowerBound);
    QFETCH(const double, upperBound);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(true);
    scene.y.limits()->setLowerBound(lowerBound);
    scene.y.limits()->setUpperBound(upperBound);
    bars.setBaselineValue(baseline);
    bars.setData(QVariantList{1.0, 1000.0});

    scene.fit();

    COMPARE_VIEWPORT(scene.y, viewportMin, viewportMax);
}

void DataFitRoomTest::autoRescaleFollowsTheScaleAndTheBaseline()
{
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setAutoRescale(true);
    bars.setData(QVariantList{1.0, 1000.0});
    COMPARE_VIEWPORT(scene.y, 0.0, 1000.0);

    scene.y.setLogScale(true);
    COMPARE_VIEWPORT(scene.y, 0.1, 1000.0);

    bars.setBaselineValue(0.5);
    COMPARE_VIEWPORT(scene.y, 0.5, 1000.0);

    bars.setBaselineValue(-1.0);
    COMPARE_VIEWPORT(scene.y, 0.1, 1000.0);
}

void DataFitRoomTest::plotRescalesLeaveRoom()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* axis = new Axis{&plot};
    plot.setYAxis(axis);
    axis->setLogScale(true);
    auto bars = BarSeries{};
    bars.setYAxis(axis);
    bars.setData(QVariantList{1.0, 1000.0});

    plot.rescaleAllAxes();
    COMPARE_VIEWPORT(*axis, 0.1, 1000.0);

    axis->setViewportRange(5.0, 50.0);
    const auto position = plot.plotRect().center();
    auto doubleClick = QMouseEvent{QEvent::MouseButtonDblClick, position, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mouseDoubleClickEvent(&doubleClick);
    COMPARE_VIEWPORT(*axis, 0.1, 1000.0);
}

void DataFitRoomTest::largerOfPaddingAndRoomCounts_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<double>("baseline");
    QTest::addColumn<double>("padding");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");

    // The room is a tenth of the span, or a decade on a log scale, below the smallest bar.
    QTest::newRow("linear, larger room") << false << -kInf << 0.05 << -8.9 << 104.95;
    QTest::newRow("linear, larger padding") << false << -kInf << 0.2 << -18.8 << 119.8;
    QTest::newRow("log, larger room") << true << 0.0 << 0.25 << 0.1 << 316.22776601683796;
    QTest::newRow("log, larger padding") << true << 0.0 << 1.0 << 0.01 << 10000.0;
}

void DataFitRoomTest::largerOfPaddingAndRoomCounts()
{
    QFETCH(const bool, logScale);
    QFETCH(const double, baseline);
    QFETCH(const double, padding);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    auto scene = Scene{};
    auto bars = BarSeries{};
    scene.show(bars);
    scene.y.setLogScale(logScale);
    scene.y.setRangePadding(padding);
    bars.setBaselineValue(baseline);
    bars.setData(QVariantList{1.0, 100.0});

    scene.fit();

    COMPARE_VIEWPORT(scene.y, viewportMin, viewportMax);
}

void DataFitRoomTest::plotRescalesPad()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* axis = new Axis{&plot};
    plot.setYAxis(axis);
    axis->setRangePadding(0.1);
    axis->setDataRange(20.0, 30.0);

    plot.rescaleAllAxes();
    COMPARE_VIEWPORT(*axis, 19.0, 31.0);

    axis->setViewportRange(5.0, 50.0);
    const auto position = plot.plotRect().center();
    auto doubleClick = QMouseEvent{QEvent::MouseButtonDblClick, position, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mouseDoubleClickEvent(&doubleClick);
    COMPARE_VIEWPORT(*axis, 19.0, 31.0);
}

void DataFitRoomTest::fitLeavesRoomForRectangles_data()
{
    QTest::addColumn<bool>("logScale");
    // The y1 and y2 edges of each rectangle.
    QTest::addColumn<std::vector<double>>("edges");
    QTest::addColumn<double>("viewportMin");
    QTest::addColumn<double>("viewportMax");

    QTest::newRow("log, stacked from 0") << true << std::vector{0.0, 1.0, 1.0, 10.0, 0.0, 100.0} << 0.1 << 100.0;
    QTest::newRow("log, edges swapped") << true << std::vector{1.0, 0.0, 100.0, 0.0} << 0.1 << 100.0;
    QTest::newRow("log, from -Infinity") << true << std::vector{-kInf, 1.0, 10.0, 100.0} << 0.1 << 100.0;
    QTest::newRow("log, to Infinity") << true << std::vector{1.0, 10.0, 100.0, kInf} << 1.0 << 1000.0;
    QTest::newRow("log, only a larger one from 0") << true << std::vector{0.0, 10.0, 1.0, 100.0} << 1.0 << 100.0;
    QTest::newRow("log, all edges positive") << true << std::vector{1.0, 10.0, 10.0, 100.0} << 1.0 << 100.0;
    QTest::newRow("linear, from 0") << false << std::vector{0.0, 1.0, 0.0, 100.0} << 0.0 << 100.0;
    QTest::newRow("linear, from -Infinity") << false << std::vector{-kInf, 20.0, 30.0, 120.0} << 10.0 << 120.0;
    QTest::newRow("linear, to Infinity") << false << std::vector{20.0, 30.0, 120.0, kInf} << 20.0 << 130.0;
    QTest::newRow("linear, at both edges") << false << std::vector{-kInf, 20.0, 120.0, kInf} << 10.0 << 130.0;
    QTest::newRow("linear, full height") << false << std::vector{-kInf, kInf, 20.0, 120.0} << 20.0 << 120.0;
}

void DataFitRoomTest::fitLeavesRoomForRectangles()
{
    QFETCH(const bool, logScale);
    QFETCH(const std::vector<double>, edges);
    QFETCH(const double, viewportMin);
    QFETCH(const double, viewportMax);
    auto rectangles = std::vector<double>{};
    for (auto i = std::size_t{0}; i < edges.size(); i += 2) {
        rectangles.insert(rectangles.end(), {static_cast<double>(i), edges[i], static_cast<double>(i) + 1.0, edges[i + 1]});
    }
    // A rectangle with a NaN edge is not drawn, so it needs no room.
    rectangles.insert(rectangles.end(), {kNaN, -kInf, 0.0, viewportMin});
    auto scene = Scene{};
    auto series = RectangleSeries{};
    scene.show(series);
    scene.y.setLogScale(logScale);
    series.setData(std::move(rectangles), static_cast<int>(edges.size() / 2) + 1);

    scene.fit();

    COMPARE_VIEWPORT(scene.y, viewportMin, viewportMax);
}

void DataFitRoomTest::rectanglesReachingTheLeftAndRightEdgesGetRoom()
{
    auto scene = Scene{};
    auto series = RectangleSeries{};
    scene.show(series);
    series.setData(std::vector<double>{-kInf, 0.0, 10.0, 1.0, 20.0, 0.0, 30.0, 1.0, 110.0, 0.0, kInf, 1.0}, 3);

    scene.fit();

    COMPARE_VIEWPORT(scene.x, 0.0, 120.0);
    COMPARE_VIEWPORT(scene.y, 0.0, 1.0);
}

void DataFitRoomTest::smallestRectangleCanBeHovered()
{
    auto scene = Scene{};
    auto series = RectangleSeries{};
    scene.show(series);
    scene.y.setLogScale(true);
    series.setData(std::vector<double>{0.0, 0.0, 1.0, 1.0, 1.0, 0.0, 2.0, 1000.0}, 2);

    scene.fit();

    QCOMPARE(series.rectangleIndexAt({0.25 * kLength, 0.75 * kLength + 1.0}), 0);
    QCOMPARE(series.rectangleIndexAt({0.25 * kLength, 0.75 * kLength - 1.0}), -1);
}

void DataFitRoomTest::replacedRectanglesUpdateTheRoom()
{
    auto scene = Scene{};
    auto series = RectangleSeries{};
    scene.show(series);
    scene.y.setAutoRescale(true);
    series.setData(std::vector<double>{0.0, -kInf, 1.0, 20.0, 1.0, 30.0, 2.0, 120.0}, 2);
    COMPARE_VIEWPORT(scene.y, 10.0, 120.0);

    // Given bounds replace the scan that finds the rectangles needing room.
    series.setData(std::vector<double>{0.0, 20.0, 1.0, 30.0, 1.0, 30.0, 2.0, 120.0}, 2, PlotSeries::DataBounds{0.0, 2.0, 20.0, 120.0});
    COMPARE_VIEWPORT(scene.y, 20.0, 120.0);

    series.setData(std::vector<double>{0.0, 20.0, 1.0, 30.0, 1.0, 120.0, 2.0, kInf}, 2);
    COMPARE_VIEWPORT(scene.y, 20.0, 130.0);
}

} // namespace QAccelPlot

using QAccelPlot::DataFitRoomTest;
QTEST_MAIN(DataFitRoomTest)
#include "tst_data_fit_room.moc"
