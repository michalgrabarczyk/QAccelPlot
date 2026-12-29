//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/inspection/SeriesInspection.hpp"
#include "QAccelPlot/materials/internal/DataTextureLayout.hpp"
#include "QAccelPlot/series/PointCloud.hpp"
#include "QAccelPlot/transitions/GrowTransition.hpp"

#include <QHoverEvent>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kNaN = std::numeric_limits<float>::quiet_NaN();
constexpr auto kInf = std::numeric_limits<float>::infinity();

// Values a float can't tell apart: single precision resolves 0.0625 around 1e6.
constexpr auto kSameFloatLow = 1.0e6 + 1.0e-3;
constexpr auto kSameFloatHigh = 1.0e6 + 2.0e-3;

// True when valueAt(), the value range, and inspection return the double values exactly.
bool readsBackDoubleValues(const PointCloud& cloud)
{
    return cloud.valueAt(0) == kSameFloatLow && cloud.valueAt(1) == kSameFloatHigh && cloud.dataValueMin() == kSameFloatLow
        && cloud.dataValueMax() == kSameFloatHigh && cloud.inspection()->dataPointAt(0).value == kSameFloatLow
        && cloud.inspection()->dataPointAt(1).value == kSameFloatHigh;
}

struct AxisPair {
    Axis x;
    Axis y;

    AxisPair(const qreal min, const qreal max)
    {
        x.setSide(Axis::Bottom);
        y.setSide(Axis::Left);
        for (auto* axis : {&x, &y}) {
            axis->setViewportMin(min);
            axis->setViewportMax(max);
        }
    }
};

class HoverableCloud final : public PointCloud {
public:
    using PointCloud::hoverEnterEvent;
    using PointCloud::hoverLeaveEvent;
    using PointCloud::hoverMoveEvent;
};

} // namespace

class PointCloudDataTest : public QObject {
    Q_OBJECT

private slots:
    void destructionKeepsDataAliveDuringRunningChanged();
    void defaults();
    void hoverEnvironmentControlsAcceptance();
    void invalidValuesAreRejected();
    void countChangedTracksCountOnly();
    void dataRangesSkipNonFinitePoints();
    void dataRangesFollowLogarithmicAxes();
    void dataBoundsReplaceTheRangeScan();
    void valueRangeResolvesDataAndFixedSources();
    void logColormapRangeSkipsUnmappableValues();
    void setValuesExpandsAndClearsInPlace();
    void setValuesKeepsDoublePrecision();
    void setValuesOnFloatPointsKeepsDoublePrecision();
    void doubleValuesReadBackExactly();
    void accessorsReturnNaNOutOfRange();
    void clearDataResetsState();
    void postDataIsAppliedFromWorkerThread();
    void postedDoubleDataIsApplied();
    void doubleVectorDataKeepsValues();
    void bracedPointsAreStored();
    void overloadsAcceptPositionsWithoutValues();
    void hoverEventsTrackPointUnderCursor();
    void pointIndexAtFindsNearestPointWithinRadius();
    void pointIndexAtUsesLogarithmicMapping();
    void pointIndexAtKeepsItsAnswersOnceIndexed();
    void pointIndexAtFollowsChangesAtTheSamePosition();
    void hoverRadiusCountsFromTheDrawnPoint();
    void propertySettersClampAndNotify();
    void doubleDataKeepsPrecisionForLargeCoordinates();
    void doubleDataSurvivesLogScaleChange();
    void dataTextureCapacityFollowsTextureHeight();
};

void PointCloudDataTest::destructionKeepsDataAliveDuringRunningChanged()
{
    auto transition = GrowTransition{};
    auto* cloud = new PointCloud;
    cloud->setEnterTransition(&transition);
    constexpr auto count = 1'000'000;
    cloud->setData(std::vector<double>(count * 2, 42.0), count);
    QVERIFY(transition.running());
    auto guard = QPointer<PointCloud>{cloud};
    auto notified = false;
    connect(&transition, &DataTransition::runningChanged, this, [&] {
        notified = true;
        QVERIFY(guard);
        QCOMPARE(guard->pointAt(count - 1), QPointF(42.0, 42.0));
    });
    delete cloud;
    QVERIFY(notified);
    QVERIFY(!transition.running());
    QVERIFY(!guard);
}

void PointCloudDataTest::defaults()
{
    const auto cloud = PointCloud{};
    QCOMPARE(cloud.count(), 0);
    QCOMPARE(cloud.hoveredIndex(), -1);
    QVERIFY(cloud.marker());
    QCOMPARE(cloud.marker()->parent(), &cloud);
    QCOMPARE(cloud.marker()->shape(), MarkerShape::Circle);
    QCOMPARE(cloud.marker()->size(), 3.0);
    QVERIFY(cloud.marker()->filled());
    QCOMPARE(cloud.marker()->strokeWidth(), 1.0);
    QVERIFY(cloud.antialiasing());
    QCOMPARE(cloud.antialiasingFeather(), 1.0);
    QVERIFY(cloud.colormap() == nullptr);
    QCOMPARE(cloud.legendSymbol(), PlotSeries::LegendSymbol::Marker);
    QCOMPARE(cloud.dataValueMin(), 0.0);
    QCOMPARE(cloud.dataValueMax(), 1.0);
}

void PointCloudDataTest::hoverEnvironmentControlsAcceptance()
{
    constexpr auto variableName = "QACCELPLOT_HOVER_ENABLED";
    const auto wasSet = qEnvironmentVariableIsSet(variableName);
    const auto previousValue = qgetenv(variableName);

    qunsetenv(variableName);
    const auto defaultCloud = PointCloud{};
    qputenv(variableName, "0");
    const auto hoverDisabledCloud = PointCloud{};

    if (wasSet) {
        qputenv(variableName, previousValue);
    } else {
        qunsetenv(variableName);
    }

    QVERIFY(defaultCloud.acceptHoverEvents());
    QVERIFY(!hoverDisabledCloud.acceptHoverEvents());
}

void PointCloudDataTest::invalidValuesAreRejected()
{
    auto cloud = PointCloud{};
    cloud.setDataF(std::vector<float>{1.0f, 2.0f}, 1);
    auto countSpy = QSignalSpy{&cloud, &PointCloud::countChanged};

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("PointCloud received 1 values for 2 points.*"));
    cloud.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, std::vector<float>{1.0f}, 2);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("PointCloud received 1 values for 2 points.*"));
    cloud.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, std::vector<double>{1.0}, 2);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("PointCloud received 3 values for 1 points.*"));
    cloud.setValues({1.0, 2.0, 3.0});

    QCOMPARE(cloud.count(), 1);
    QVERIFY(std::isnan(cloud.valueAt(0)));
    QCOMPARE(countSpy.count(), 0);
    QCOMPARE(cloud.pointAt(0), QPointF(1.0, 2.0));
}

void PointCloudDataTest::countChangedTracksCountOnly()
{
    auto cloud = PointCloud{};
    auto countSpy = QSignalSpy{&cloud, &PointCloud::countChanged};

    cloud.setDataF(std::vector<float>{0.0f, 0.0f, 1.0f, 1.0f}, 2);
    QCOMPARE(countSpy.count(), 1);

    // Same count: streaming updates and value changes must not re-emit.
    cloud.setDataF(std::vector<float>{2.0f, 2.0f, 3.0f, 3.0f}, 2);
    QCOMPARE(countSpy.count(), 1);

    cloud.setDataF(std::vector<float>{2.0f, 2.0f, 3.0f, 3.0f}, std::vector<float>{0.5f, 0.7f}, 2);
    QCOMPARE(countSpy.count(), 1);
    QCOMPARE(cloud.valueAt(1), qreal{0.7f});

    const float raw[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
    cloud.setDataF(raw, 3);
    QCOMPARE(countSpy.count(), 2);
    QCOMPARE(cloud.count(), 3);
    QVERIFY(std::isnan(cloud.valueAt(0)));
    QCOMPARE(cloud.pointAt(2), QPointF(5.0, 6.0));
}

void PointCloudDataTest::dataRangesSkipNonFinitePoints()
{
    auto axes = AxisPair{0.0, 10.0};
    auto cloud = PointCloud{};
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);

    cloud.setDataF(std::vector<float>{kNaN, 100.0f, -2.0f, 4.0f, 5.0f, kInf, 3.0f, -1.0f}, 4);

    const auto xRange = cloud.xDataRange();
    const auto yRange = cloud.yDataRange();
    QVERIFY(xRange && yRange);
    QCOMPARE(xRange->min, -2.0);
    QCOMPARE(xRange->max, 3.0);
    QCOMPARE(yRange->min, -1.0);
    QCOMPARE(yRange->max, 4.0);
    // Invalid points keep their indices.
    QVERIFY(std::isnan(cloud.pointAt(0).x()));
    QCOMPARE(cloud.count(), 4);
}

void PointCloudDataTest::dataRangesFollowLogarithmicAxes()
{
    auto axes = AxisPair{1.0, 1000.0};
    auto cloud = PointCloud{};
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setDataF(std::vector<float>{-5.0f, 10.0f, 0.0f, 20.0f, 2.0f, 30.0f, 400.0f, 0.5f}, 4);

    axes.x.setLogScale(true);
    QCOMPARE(cloud.xDataRange()->min, 2.0);
    QCOMPARE(cloud.xDataRange()->max, 400.0);
    QCOMPARE(cloud.yDataRange()->min, 0.5);
    QCOMPARE(cloud.yDataRange()->max, 30.0);

    axes.x.setLogScale(false);
    QCOMPARE(cloud.xDataRange()->min, -5.0);
    QCOMPARE(cloud.yDataRange()->min, 0.5);
    QCOMPARE(cloud.yDataRange()->max, 30.0);
}

void PointCloudDataTest::dataBoundsReplaceTheRangeScan()
{
    auto axes = AxisPair{0.0, 10.0};
    auto cloud = PointCloud{};
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);

    cloud.setDataF(std::vector<float>{1.0f, 1.0f, 9.0f, 9.0f}, 2, PlotSeries::DataBounds{-100.0, 100.0, -50.0, 50.0});
    QCOMPARE(cloud.count(), 2);
    QCOMPARE(axes.x.dataMin(), -100.0);
    QCOMPARE(axes.x.dataMax(), 100.0);
    QCOMPARE(axes.y.dataMin(), -50.0);
    QCOMPARE(axes.y.dataMax(), 50.0);

    // The bounds described linear data; after a scale change the points are scanned.
    axes.y.setLogScale(true);
    QCOMPARE(axes.x.dataMin(), 1.0);
    QCOMPARE(axes.x.dataMax(), 9.0);
}

void PointCloudDataTest::valueRangeResolvesDataAndFixedSources()
{
    auto cloud = PointCloud{};
    auto rangeSpy = QSignalSpy{&cloud, &PointCloud::valueRangeChanged};

    cloud.setDataF(std::vector<float>{0.0f, 0.0f, 1.0f, 1.0f, 2.0f, 2.0f}, std::vector<float>{-4.0f, kNaN, 12.0f}, 3);
    QCOMPARE(cloud.dataValueMin(), -4.0);
    QCOMPARE(cloud.dataValueMax(), 12.0);
    QCOMPARE(rangeSpy.count(), 1);

    // An unset bound stays resolved from the data; setting one pins just that end.
    auto colormap = Colormap{};
    cloud.setColormap(&colormap);
    QCOMPARE(cloud.dataValueMin(), -4.0);
    QCOMPARE(cloud.dataValueMax(), 12.0);

    colormap.setMin(-10.0);
    QCOMPARE(cloud.dataValueMin(), -10.0);
    QCOMPARE(cloud.dataValueMax(), 12.0);

    colormap.setMax(20.0);
    QCOMPARE(cloud.dataValueMax(), 20.0);

    // Clearing the values falls back to the default [0, 1] for a bound that is not pinned.
    colormap.setMin(std::numeric_limits<qreal>::quiet_NaN());
    cloud.setValues({});
    QCOMPARE(cloud.dataValueMin(), 0.0);
    QCOMPARE(cloud.dataValueMax(), 20.0);
    QVERIFY(std::isnan(cloud.valueAt(0)));
}

void PointCloudDataTest::logColormapRangeSkipsUnmappableValues()
{
    constexpr auto subnormal = std::numeric_limits<float>::denorm_min();
    auto cloud = PointCloud{};
    cloud.setDataF(std::vector<float>(10, 1.0f), std::vector<float>{-4.0f, 0.0f, subnormal, 2.0f, 50.0f}, 5);
    auto colormap = Colormap{};
    colormap.setLogScale(true);
    cloud.setColormap(&colormap);
    QCOMPARE(cloud.dataValueMin(), 2.0);
    QCOMPARE(cloud.dataValueMax(), 50.0);

    colormap.setLogScale(false);
    QCOMPARE(cloud.dataValueMin(), -4.0);
    QCOMPARE(cloud.dataValueMax(), 50.0);
}

void PointCloudDataTest::setValuesExpandsAndClearsInPlace()
{
    auto cloud = PointCloud{};
    cloud.setData({QPointF(1.0, 2.0), QPointF(3.0, 4.0), QPointF(5.0, 6.0)});
    auto countSpy = QSignalSpy{&cloud, &PointCloud::countChanged};

    cloud.setValues({0.25, 0.5, 0.75});
    QCOMPARE(countSpy.count(), 0);
    QCOMPARE(cloud.pointAt(0), QPointF(1.0, 2.0));
    QCOMPARE(cloud.pointAt(2), QPointF(5.0, 6.0));
    QCOMPARE(cloud.valueAt(1), 0.5);

    cloud.setValues({1.0, 2.0, 3.0});
    QCOMPARE(countSpy.count(), 0);
    QCOMPARE(cloud.valueAt(2), 3.0);
    QCOMPARE(cloud.pointAt(1), QPointF(3.0, 4.0));

    cloud.setValues({});
    QVERIFY(std::isnan(cloud.valueAt(0)));
    QCOMPARE(countSpy.count(), 0);
    QCOMPARE(cloud.pointAt(0), QPointF(1.0, 2.0));
    QCOMPARE(cloud.pointAt(2), QPointF(5.0, 6.0));
}

void PointCloudDataTest::setValuesKeepsDoublePrecision()
{
    auto cloud = PointCloud{};
    cloud.setData({QPointF(1.0, 2.0), QPointF(3.0, 4.0)});

    cloud.setValues({kSameFloatLow, kSameFloatHigh});

    QVERIFY(readsBackDoubleValues(cloud));
}

void PointCloudDataTest::setValuesOnFloatPointsKeepsDoublePrecision()
{
    auto cloud = PointCloud{};
    cloud.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, std::vector<float>{0.5f, 1.5f}, 2);

    cloud.setValues({kSameFloatLow, kSameFloatHigh});

    QVERIFY(readsBackDoubleValues(cloud));
    QCOMPARE(cloud.pointAt(1), QPointF(3.0, 4.0));
}

void PointCloudDataTest::doubleValuesReadBackExactly()
{
    auto cloud = PointCloud{};
    cloud.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, std::vector<double>{kSameFloatLow, kSameFloatHigh}, 2);
    QVERIFY(readsBackDoubleValues(cloud));

    auto posted = PointCloud{};
    auto worker = std::thread{[&posted]() { posted.postData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, std::vector<double>{kSameFloatLow, kSameFloatHigh}, 2); }};
    worker.join();
    QTRY_COMPARE(posted.count(), 2);
    QVERIFY(readsBackDoubleValues(posted));
}

void PointCloudDataTest::accessorsReturnNaNOutOfRange()
{
    auto cloud = PointCloud{};
    cloud.setDataF(std::vector<float>{1.0f, 1.0f}, std::vector<float>{7.0f}, 1);

    QVERIFY(std::isnan(cloud.pointAt(-1).x()));
    QVERIFY(std::isnan(cloud.pointAt(1).y()));
    QVERIFY(std::isnan(cloud.valueAt(1)));
    QCOMPARE(cloud.valueAt(0), 7.0);
}

void PointCloudDataTest::clearDataResetsState()
{
    auto axes = AxisPair{0.0, 10.0};
    auto cloud = PointCloud{};
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setDataF(std::vector<float>{1.0f, 1.0f}, std::vector<float>{7.0f}, 1);
    auto countSpy = QSignalSpy{&cloud, &PointCloud::countChanged};

    cloud.clearData();
    QCOMPARE(cloud.count(), 0);
    QCOMPARE(countSpy.count(), 1);
    QCOMPARE(cloud.pointIndexAt(QPointF(10.0, 10.0)), -1);
}

void PointCloudDataTest::postDataIsAppliedFromWorkerThread()
{
    auto cloud = PointCloud{};
    auto worker = std::thread{[&cloud]() {
        cloud.postDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, std::vector<float>{0.1f, 0.2f}, 2);
        cloud.postDataF(std::vector<float>{5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f}, 3);
    }};
    worker.join();

    // Queued: nothing is applied until the event loop runs.
    QCOMPARE(cloud.count(), 0);
    QTRY_COMPARE(cloud.count(), 3);
    QVERIFY(std::isnan(cloud.valueAt(0)));
    QCOMPARE(cloud.pointAt(2), QPointF(9.0, 10.0));
}

void PointCloudDataTest::postedDoubleDataIsApplied()
{
    auto cloud = PointCloud{};
    auto worker = std::thread{[&cloud]() {
        cloud.postData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, std::vector<double>{0.1, 0.2}, 2);
        cloud.postData(std::vector<double>{5.0, 6.0, 7.0, 8.0, 9.0, 10.0}, 3);
    }};
    worker.join();

    QCOMPARE(cloud.count(), 0);
    QTRY_COMPARE(cloud.count(), 3);
    QVERIFY(std::isnan(cloud.valueAt(0)));
    QCOMPARE(cloud.pointAt(2), QPointF(9.0, 10.0));
}

void PointCloudDataTest::doubleVectorDataKeepsValues()
{
    auto axes = AxisPair{0.0, 100.0};
    auto cloud = PointCloud{};
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);

    cloud.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, std::vector<double>{0.5, 1.5}, 2);

    QCOMPARE(cloud.count(), 2);
    QCOMPARE(cloud.valueAt(1), 1.5);
    QCOMPARE(axes.x.dataMax(), 3.0);
}

void PointCloudDataTest::bracedPointsAreStored()
{
    auto cloud = PointCloud{};
    cloud.setData({{1.0, 2.0}});
    QCOMPARE(cloud.count(), 1);
    QCOMPARE(cloud.xDataRange()->min, 1.0);
    QCOMPARE(cloud.yDataRange()->min, 2.0);

    cloud.setData({{1.0, 2.0}, {3.0, 4.0}});
    QCOMPARE(cloud.count(), 2);
    QCOMPARE(cloud.xDataRange()->max, 3.0);

    cloud.setData({});
    QCOMPARE(cloud.count(), 0);
}

void PointCloudDataTest::overloadsAcceptPositionsWithoutValues()
{
    constexpr auto epoch = double{1'789'032'600'000.0};
    auto xAxis = Axis{};
    auto cloud = PointCloud{};
    cloud.setXAxis(&xAxis);
    const auto doubles = std::vector<double>{epoch, 1.0, epoch + 0.5, 2.0};
    cloud.setData(doubles.data(), 2);
    QCOMPARE(xAxis.dataMax(), epoch + 0.5);

    cloud.setData(std::vector<double>{epoch + 1.0, 3.0}, 1);
    QCOMPARE(cloud.pointAt(0).x(), epoch + 1.0);
    cloud.setData(doubles.data(), 2);
    QCOMPARE(cloud.pointAt(1).x(), epoch + 0.5);

    cloud.setDataF(std::vector<float>{3.0f, 4.0f}, 1);
    const auto raw = std::vector<float>{5.0f, 6.0f};
    cloud.setDataF(raw.data(), 1);
    QCOMPARE(cloud.pointAt(0), QPointF(5.0, 6.0));
    QVERIFY(std::isnan(cloud.valueAt(0)));
    QCOMPARE(xAxis.dataMax(), 5.0);

    cloud.setDataF(static_cast<const float*>(nullptr), 0);
    QCOMPARE(cloud.count(), 0);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("PointCloud received a null data pointer.*"));
    cloud.setData(static_cast<const double*>(nullptr), 1);
    QCOMPARE(cloud.count(), 0);
}

void PointCloudDataTest::hoverEventsTrackPointUnderCursor()
{
    auto axes = AxisPair{0.0, 100.0};
    auto cloud = HoverableCloud{};
    cloud.setSize({200.0, 100.0});
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setHoverRadius(5.0);
    // Pixel positions: (20, 90), (100, 50).
    cloud.setDataF(std::vector<float>{10.0f, 10.0f, 50.0f, 50.0f}, 2);
    auto hoveredSpy = QSignalSpy{&cloud, &PointCloud::hoveredIndexChanged};
    auto hoveredChangedSpy = QSignalSpy{&cloud, &PointCloud::hoveredChanged};
    const auto hover = [](const QEvent::Type type, const QPointF& position) { return QAccelPlotTest::hoverEvent(type, position, position); };

    auto enter = hover(QEvent::HoverEnter, {21.0, 90.0});
    cloud.hoverEnterEvent(&enter);
    QCOMPARE(cloud.hoveredIndex(), 0);
    QVERIFY(cloud.hovered());
    auto move = hover(QEvent::HoverMove, {100.0, 51.0});
    cloud.hoverMoveEvent(&move);
    QCOMPARE(cloud.hoveredIndex(), 1);
    auto stay = hover(QEvent::HoverMove, {101.0, 50.0});
    cloud.hoverMoveEvent(&stay);
    auto leave = hover(QEvent::HoverLeave, {101.0, 50.0});
    cloud.hoverLeaveEvent(&leave);

    QCOMPARE(cloud.hoveredIndex(), -1);
    QVERIFY(!cloud.hovered());
    QCOMPARE(hoveredSpy.count(), 3);
    QCOMPARE(hoveredChangedSpy.count(), 2);
}

void PointCloudDataTest::pointIndexAtFindsNearestPointWithinRadius()
{
    auto axes = AxisPair{0.0, 100.0};
    auto cloud = PointCloud{};
    cloud.setSize({200.0, 100.0});
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setHoverRadius(5.0);
    // Pixel positions: (20, 90), (40, 90), (100, 50).
    cloud.setDataF(std::vector<float>{10.0f, 10.0f, 20.0f, 10.0f, 50.0f, 50.0f}, 3);

    QCOMPARE(cloud.pointIndexAt(QPointF(21.0, 91.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(37.0, 90.0)), 1);
    QCOMPARE(cloud.pointIndexAt(QPointF(100.0, 50.0)), 2);
    QCOMPARE(cloud.pointIndexAt(QPointF(30.0, 90.0)), -1);
    QVERIFY(cloud.contains(QPointF(100.0, 52.0)));
    QVERIFY(!cloud.contains(QPointF(150.0, 20.0)));

    // Zooming in makes the same data-space gap wider in pixels.
    axes.x.setViewportMax(25.0);
    QCOMPARE(cloud.pointIndexAt(QPointF(80.0, 90.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(95.0, 90.0)), -1);

    // New data invalidates the index.
    cloud.setDataF(std::vector<float>{15.0f, 10.0f}, 1);
    QCOMPARE(cloud.pointIndexAt(QPointF(120.0, 90.0)), 0);
}

void PointCloudDataTest::pointIndexAtUsesLogarithmicMapping()
{
    auto axes = AxisPair{1.0, 10000.0};
    axes.x.setLogScale(true);
    axes.y.setLogScale(true);
    auto cloud = PointCloud{};
    cloud.setSize({400.0, 400.0});
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setHoverRadius(4.0);
    // (100, 100) sits in the middle of a 4-decade log axis; the second point is not drawable.
    cloud.setDataF(std::vector<float>{100.0f, 100.0f, -1.0f, 100.0f}, 2);

    QCOMPARE(cloud.pointIndexAt(QPointF(200.0, 200.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(203.0, 198.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(210.0, 200.0)), -1);

    axes.x.setLogScale(false);
    axes.x.setViewportMin(0.0);
    axes.x.setViewportMax(200.0);
    // On a linear X axis the point at x = -1 becomes valid (pixel x = -2) and pickable.
    QCOMPARE(cloud.pointIndexAt(QPointF(0.0, 200.0)), 1);
    QCOMPARE(cloud.pointIndexAt(QPointF(200.0, 200.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(100.0, 200.0)), -1);
}

void PointCloudDataTest::pointIndexAtKeepsItsAnswersOnceIndexed()
{
    auto axes = AxisPair{0.0, 100.0};
    auto cloud = PointCloud{};
    cloud.setSize({200.0, 100.0});
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setHoverRadius(5.0);
    // Pixel positions: (20, 90), (40, 90), (100, 50), and (100, 50) again.
    cloud.setDataF(std::vector<float>{10.0f, 10.0f, 20.0f, 10.0f, 50.0f, 50.0f, 50.0f, 50.0f}, 4);

    // Queries scan the points until that has cost as much as building the spatial index, which
    // for four points takes at most 60 scans.
    for (auto query = 0; query < 40; ++query) {
        QCOMPARE(cloud.pointIndexAt(QPointF(21.0, 91.0)), 0);
        QCOMPARE(cloud.pointIndexAt(QPointF(37.0, 90.0)), 1);
        QCOMPARE(cloud.pointIndexAt(QPointF(100.0, 50.0)), 3);
        QCOMPARE(cloud.pointIndexAt(QPointF(30.0, 90.0)), -1);
    }

    // New data must not be answered from the index of the old data.
    cloud.setDataF(std::vector<float>{15.0f, 10.0f}, 1);
    for (auto query = 0; query < 40; ++query) {
        QCOMPARE(cloud.pointIndexAt(QPointF(30.0, 90.0)), 0);
        QCOMPARE(cloud.pointIndexAt(QPointF(100.0, 50.0)), -1);
    }
}

// The last answer is reused for an equal query, so anything that can change it must be noticed.
void PointCloudDataTest::pointIndexAtFollowsChangesAtTheSamePosition()
{
    auto axes = AxisPair{0.0, 100.0};
    auto cloud = PointCloud{};
    cloud.setSize({200.0, 100.0});
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    cloud.setHoverRadius(5.0);
    // Pixel position (20, 90), three pixels left of the queried position.
    cloud.setDataF(std::vector<float>{10.0f, 10.0f}, 1);
    const auto position = QPointF(23.0, 90.0);
    QCOMPARE(cloud.pointIndexAt(position), 0);

    // The pick distance counts from the marker's edge, so the marker size moves it too.
    cloud.marker()->setSize(0.5);
    cloud.setHoverRadius(2.0);
    QCOMPARE(cloud.pointIndexAt(position), -1);
    cloud.setHoverRadius(5.0);
    QCOMPARE(cloud.pointIndexAt(position), 0);
    cloud.setHoverRadius(2.0);
    QCOMPARE(cloud.pointIndexAt(position), -1);
    cloud.marker()->setSize(3.0);
    QCOMPARE(cloud.pointIndexAt(position), 0);
    cloud.setHoverRadius(5.0);

    // Zooming in moves the point to pixel x = 40.
    axes.x.setViewportMax(50.0);
    QCOMPARE(cloud.pointIndexAt(position), -1);
    axes.x.setViewportMax(100.0);
    QCOMPARE(cloud.pointIndexAt(position), 0);

    // A wider item also moves it to pixel x = 40.
    cloud.setSize({400.0, 100.0});
    QCOMPARE(cloud.pointIndexAt(position), -1);
    cloud.setSize({200.0, 100.0});
    QCOMPARE(cloud.pointIndexAt(position), 0);

    // A logarithmic axis cannot show a viewport that starts at zero.
    axes.x.setLogScale(true);
    QCOMPARE(cloud.pointIndexAt(position), -1);
    axes.x.setLogScale(false);
    QCOMPARE(cloud.pointIndexAt(position), 0);

    cloud.setDataF(std::vector<float>{50.0f, 50.0f}, 1);
    QCOMPARE(cloud.pointIndexAt(position), -1);
    cloud.setDataF(std::vector<float>{50.0f, 50.0f, 11.5f, 10.0f}, 2);
    QCOMPARE(cloud.pointIndexAt(position), 1);
    cloud.clearData();
    QCOMPARE(cloud.pointIndexAt(position), -1);
}

void PointCloudDataTest::hoverRadiusCountsFromTheDrawnPoint()
{
    auto axes = AxisPair{0.0, 100.0};
    auto cloud = PointCloud{};
    cloud.setSize({200.0, 100.0});
    cloud.setXAxis(&axes.x);
    cloud.setYAxis(&axes.y);
    // Pixel position (20, 90).
    cloud.setDataF(std::vector<float>{10.0f, 10.0f}, 1);

    // The default reaches 6 pixels beyond the default marker size of 3.
    QCOMPARE(cloud.hoverRadius(), 6.0);
    QCOMPARE(cloud.pointIndexAt(QPointF(28.0, 90.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(30.0, 90.0)), -1);

    // 0 picks the drawn marker only, and keeps hover on.
    cloud.setHoverRadius(0.0);
    QCOMPARE(cloud.pointIndexAt(QPointF(22.0, 90.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(24.0, 90.0)), -1);

    // A pixel marker counts as half a pixel wide.
    cloud.marker()->setShape(MarkerShape::Pixel);
    QCOMPARE(cloud.pointIndexAt(QPointF(20.0, 90.0)), 0);
    QCOMPARE(cloud.pointIndexAt(QPointF(21.0, 90.0)), -1);
}

void PointCloudDataTest::propertySettersClampAndNotify()
{
    auto cloud = PointCloud{};
    auto* marker = cloud.marker();
    auto sizeSpy = QSignalSpy{marker, &SeriesMarker::sizeChanged};
    auto featherSpy = QSignalSpy{&cloud, &PointCloud::antialiasingFeatherChanged};
    auto shapeSpy = QSignalSpy{marker, &SeriesMarker::shapeChanged};

    marker->setSize(-3.0);
    QCOMPARE(marker->size(), 0.0);
    marker->setSize(0.0);
    QCOMPARE(sizeSpy.count(), 1);

    cloud.setAntialiasingFeather(50.0);
    QCOMPARE(cloud.antialiasingFeather(), 10.0);
    QCOMPARE(featherSpy.count(), 1);

    marker->setShape(MarkerShape::Cross);
    marker->setShape(MarkerShape::Cross);
    QCOMPARE(shapeSpy.count(), 1);

    cloud.setHoverRadius(-1.0);
    QCOMPARE(cloud.hoverRadius(), 0.0);
    cloud.setHoverRadius(5.0);
    for (const auto radius : {kNaN, kInf}) {
        cloud.setHoverRadius(radius);
        QCOMPARE(cloud.hoverRadius(), 5.0);
    }

    auto filledSpy = QSignalSpy{marker, &SeriesMarker::filledChanged};
    marker->setFilled(false);
    marker->setFilled(false);
    QVERIFY(!marker->filled());
    QCOMPARE(filledSpy.count(), 1);

    auto strokeSpy = QSignalSpy{marker, &SeriesMarker::strokeWidthChanged};
    marker->setStrokeWidth(-2.0);
    QCOMPARE(marker->strokeWidth(), 0.0);
    marker->setStrokeWidth(2.5);
    QCOMPARE(marker->strokeWidth(), 2.5);
    QCOMPARE(strokeSpy.count(), 2);
}

void PointCloudDataTest::doubleDataKeepsPrecisionForLargeCoordinates()
{
    // Epoch-second timestamps one millisecond apart: a float mantissa cannot separate these,
    // so a single-precision path would collapse them onto one coordinate.
    constexpr auto baseTime = 1758000000.0;
    constexpr auto stepSeconds = 0.001;
    constexpr auto pointCount = 4;

    auto xy = std::vector<double>{};
    for (auto index = 0; index < pointCount; ++index) {
        xy.push_back(baseTime + index * stepSeconds);
        xy.push_back(static_cast<double>(index));
    }

    auto cloud = PointCloud{};
    cloud.setData(std::move(xy), pointCount);
    QCOMPARE(cloud.count(), pointCount);

    // pointAt() reports the value that was supplied, not a rounded one.
    for (auto index = 0; index < pointCount; ++index) {
        QCOMPARE(cloud.pointAt(index).x(), baseTime + index * stepSeconds);
    }
    // Distinct inputs stay distinct.
    QVERIFY(cloud.pointAt(0).x() != cloud.pointAt(1).x());

    // Confirm the float path really does lose them, so this test would fail without the change.
    QCOMPARE(static_cast<float>(baseTime), static_cast<float>(baseTime + stepSeconds));
}

void PointCloudDataTest::doubleDataSurvivesLogScaleChange()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    yAxis.setOrientation(Qt::Vertical);

    auto cloud = PointCloud{};
    cloud.setXAxis(&xAxis);
    cloud.setYAxis(&yAxis);
    cloud.setData(std::vector<double>{10.0, 100.0, 20.0, 200.0}, std::vector<double>{1.0, 2.0}, 2);

    QCOMPARE(cloud.count(), 2);
    QCOMPARE(cloud.valueAt(1), 2.0);

    // A log axis must not be origin-shifted; the values must survive the rebuild.
    yAxis.setLogScale(true);
    QCOMPARE(cloud.pointAt(1), QPointF(20.0, 200.0));
    QCOMPARE(cloud.valueAt(1), 2.0);
}

void PointCloudDataTest::dataTextureCapacityFollowsTextureHeight()
{
    constexpr auto kWithValues = 3;
    constexpr auto kWithoutValues = 2;
    QCOMPARE(Internal::dataTextureItemCapacity(8192, kWithValues), qint64{22'369'621});
    QCOMPARE(Internal::dataTextureItemCapacity(8192, kWithoutValues), qint64{33'554'432});
    QCOMPARE(Internal::dataTextureItemCapacity(16384, kWithValues), qint64{44'739'242});
    constexpr auto kWidth = Internal::kMaxDataTextureWidth;
    QCOMPARE(Internal::dataTextureHeight(1, kWidth), 1);
    QCOMPARE(Internal::dataTextureHeight(kWidth, kWidth), 1);
    QCOMPARE(Internal::dataTextureHeight(kWidth + 1, kWidth), 2);
    QCOMPARE(Internal::dataTextureHeight(10'000'000 * kWithValues, kWidth), 3663);
}

} // namespace QAccelPlot

using QAccelPlot::PointCloudDataTest;
QTEST_MAIN(PointCloudDataTest)
#include "tst_point_cloud_data.moc"
