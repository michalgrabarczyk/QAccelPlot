//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisAutoScroll.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/series/LineCurve.hpp"
#include "QAccelPlot/series/PointCloud.hpp"

#include <QMouseEvent>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>
#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kWheelStep = 120;

class TestablePlot final : public PlotView {
public:
    using PlotView::keyPressEvent;
    using PlotView::mouseDoubleClickEvent;
    using PlotView::mouseMoveEvent;
    using PlotView::mousePressEvent;
    using PlotView::mouseReleaseEvent;
    using PlotView::wheelEvent;
};

class TestableAxis final : public Axis {
public:
    using Axis::Axis;
    using Axis::mouseDoubleClickEvent;
    using Axis::mouseMoveEvent;
    using Axis::mousePressEvent;
    using Axis::mouseReleaseEvent;
};

template <typename Target> void press(Target& target, const QPointF& pos)
{
    auto event = QMouseEvent{QEvent::MouseButtonPress, pos, pos, pos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    target.mousePressEvent(&event);
}

template <typename Target> void moveTo(Target& target, const QPointF& pos)
{
    auto event = QMouseEvent{QEvent::MouseMove, pos, pos, pos, Qt::NoButton, Qt::LeftButton, Qt::NoModifier};
    target.mouseMoveEvent(&event);
}

template <typename Target> void release(Target& target, const QPointF& pos)
{
    auto event = QMouseEvent{QEvent::MouseButtonRelease, pos, pos, pos, Qt::LeftButton, Qt::NoButton, Qt::NoModifier};
    target.mouseReleaseEvent(&event);
}

template <typename Target> void drag(Target& target, const QPointF& from, const QPointF& to)
{
    press(target, from);
    moveTo(target, to);
    release(target, to);
}

template <typename Target> void doubleClick(Target& target, const QPointF& pos)
{
    auto event = QMouseEvent{QEvent::MouseButtonDblClick, pos, pos, pos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    target.mouseDoubleClickEvent(&event);
}

void wheel(TestablePlot& plot, const QPointF& pos, const int deltaY)
{
    auto event = QWheelEvent{pos, pos, QPoint{}, QPoint{0, deltaY}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
    plot.wheelEvent(&event);
}

// Counts the warnings about autoScroll logged while it is in scope. QTest::ignoreMessage() only fails when an expected
// warning is missing; failing on an extra one needs QTest::failOnWarning(), which is new in Qt 6.3.
class AutoScrollWarnings {
public:
    AutoScrollWarnings()
        : previous_{qInstallMessageHandler(&AutoScrollWarnings::handle)}
    {
        counter() = 0;
    }

    ~AutoScrollWarnings()
    {
        qInstallMessageHandler(previous_);
    }
    Q_DISABLE_COPY_MOVE(AutoScrollWarnings)

    [[nodiscard]] int count() const
    {
        return counter();
    }

private:
    static int& counter()
    {
        static auto count = 0;
        return count;
    }

    static void handle(const QtMsgType type, [[maybe_unused]] const QMessageLogContext& context, const QString& message)
    {
        if (type == QtWarningMsg && message.contains(QStringLiteral("Axis.autoScroll"))) {
            ++counter();
        }
    }

    QtMessageHandler previous_;
};

// A plot with a plot area of 400 x 200 pixels whose x and y axes take up 40 pixels each, so that the mouse can reach
// them, with a curve on both axes.
struct Rig {
    Rig()
    {
        plot.setPadding(0.0);
        xAxis->setLayoutSize(40.0);
        yAxis->setLayoutSize(40.0);
        plot.setXAxis(xAxis);
        plot.setYAxis(yAxis);
        plot.setSize({440.0, 240.0});
        curve->setXAxis(xAxis);
        curve->setYAxis(yAxis);
        settle();
    }

    // Returns control to the event loop, where queued limits and scrolling are applied.
    static void settle()
    {
        QCoreApplication::processEvents();
    }

    // Replaces the data with a line from (first, 0) to (newest, 1).
    void showData(const double first, const double newest) const
    {
        curve->setData(std::vector<double>{first, 0.0, newest, 1.0}, 2);
    }

    // Returns the position at the fractions x and y of the plot area, from its top left corner.
    [[nodiscard]] QPointF inPlot(const qreal x, const qreal y) const
    {
        const auto area = plot.plotRect();
        return {area.left() + x * area.width(), area.top() + y * area.height()};
    }

    // Returns the center of the x axis in plot coordinates.
    [[nodiscard]] QPointF overXAxis() const
    {
        return {xAxis->x() + xAxis->width() / 2.0, xAxis->y() + xAxis->height() / 2.0};
    }

    TestablePlot plot;
    TestableAxis* xAxis{new TestableAxis{&plot}};
    TestableAxis* yAxis{new TestableAxis{&plot}};
    LineCurve* curve{new LineCurve{&plot}};
};

}

#define COMPARE_VIEWPORT(axis, min, max)                                                                                                                       \
    QCOMPARE((axis)->viewportMin(), min);                                                                                                                      \
    QCOMPARE((axis)->viewportMax(), max)

class AxisAutoScrollTest : public QObject {
    Q_OBJECT

private slots:
    void unsetSpanKeepsViewport();
    void settingSpanShowsNewestData();
    void followsEveryDataUpdate();
    void followsNewestValueOfAllSeries();
    void followsApplicationDataRange();
    void axisWithoutDataKeepsViewport();
    void reversedViewportStaysReversed();
    void rescaleToDataKeepsReversedViewport();
    void replacesViewportSetFromCodeOnNextUpdate();
    void limitsStillApply();
    void minSpanWidensAwayFromNewestValue();
    void aspectLockWidensAwayFromNewestValue();
    void resizingBackWithAnAspectLockRestoresTheSpan();
    void pausingWithAnAspectLockKeepsTheViewThroughResizes();
    void wheelWithAnAspectLockScalesTheRequestedSpan();
    void rangePaddingLeavesAGapAfterTheNewestValue();
    void changedRangePaddingAppliesAtOnceUnlessPaused();
    void wheelScalesTheSpanAndTheGap_data();
    void wheelScalesTheSpanAndTheGap();
    void wideningKeepsTheNewestValueWithAGapInPlace();
    void limitsDropTheGapWithoutMovingTheOlderEnd();
    void limitsShiftARangeSetFromCodeWithAnyPadding_data();
    void limitsShiftARangeSetFromCodeWithAnyPadding();
    void zoomingWorksWhereALimitDropsTheGap_data();
    void zoomingWorksWhereALimitDropsTheGap();
    void rejectsUnusableSpan();
    void panningThePlotAreaPauses();
    void panningTheAxisPauses();
    void clickAndPerpendicularDragDoNotPause();
    void axisWithoutPanKeepsScrolling();
    void resumingFromCodeKeepsTheVisibleSpan();
    void wheelChangesTheSpanAndKeepsScrolling_data();
    void wheelChangesTheSpanAndKeepsScrolling();
    void wheelZoomsAPausedAxisAroundTheCursor();
    void zoomingInsideLimitsKeepsTheSpanTheyClip();
    void settingSpanReplacesAZoomedSpan();
    void rectangleZoomPauses();
    void scrollingWaitsForTheRectangleSelection();
    void doubleClickResumesWithTheConfiguredSpan_data();
    void doubleClickResumesWithTheConfiguredSpan();
    void movingBeforeTheReleaseOfADoubleClickKeepsScrolling_data();
    void movingBeforeTheReleaseOfADoubleClickKeepsScrolling();
    void doubleClickNeedsRescaleInteraction();
    void unsetSpanIsNeverPausedByGestures();
    void winsOverAutoRescaleWithOneWarning();
    void autoRescaleTakesOverWhenSpanIsUnset();
    void otherAxisStillRescales();
    void logScaleHasNoEffectWithOneWarning();
    void scrollsAgainOnceTheScaleIsLinear();
    void isSetAndPausedFromQml();
    void qmlDeclarationOrderDoesNotWarnOrLoseTheDirection();
};

void AxisAutoScrollTest::unsetSpanKeepsViewport()
{
    const auto rig = Rig{};
    QVERIFY(std::isnan(rig.xAxis->autoScroll()->span()));
    QVERIFY(!rig.xAxis->autoScroll()->paused());

    rig.showData(0.0, 100.0);
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 1.0);

    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->autoScroll()->resetSpan();
    rig.showData(0.0, 200.0);
    COMPARE_VIEWPORT(rig.xAxis, 80.0, 100.0);
}

void AxisAutoScrollTest::settingSpanShowsNewestData()
{
    const auto rig = Rig{};
    rig.showData(0.0, 100.0);

    rig.xAxis->autoScroll()->setSpan(20.0);

    COMPARE_VIEWPORT(rig.xAxis, 80.0, 100.0);
}

void AxisAutoScrollTest::followsEveryDataUpdate()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    const auto rangeSpy = QSignalSpy{rig.xAxis, &Axis::rangeChanged};

    // Less than a full span of data.
    rig.showData(0.0, 5.0);
    COMPARE_VIEWPORT(rig.xAxis, -15.0, 5.0);
    rig.curve->appendData(6.0, 0.0);
    COMPARE_VIEWPORT(rig.xAxis, -14.0, 6.0);
    rig.showData(0.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    // An update may also move the newest value back.
    rig.showData(0.0, 40.0);
    COMPARE_VIEWPORT(rig.xAxis, 20.0, 40.0);
    QCOMPARE(rangeSpy.count(), 4);
}

void AxisAutoScrollTest::followsNewestValueOfAllSeries()
{
    auto rig = Rig{};
    auto* points = new PointCloud{&rig.plot};
    points->setXAxis(rig.xAxis);
    points->setYAxis(rig.yAxis);
    rig.xAxis->autoScroll()->setSpan(20.0);

    rig.showData(0.0, 50.0);
    points->setData(std::vector<double>{70.0, 0.0}, 1);

    COMPARE_VIEWPORT(rig.xAxis, 50.0, 70.0);
}

void AxisAutoScrollTest::followsApplicationDataRange()
{
    auto axis = Axis{};
    axis.autoScroll()->setSpan(20.0);

    axis.setDataRange(0.0, 50.0);
    COMPARE_VIEWPORT(&axis, 30.0, 50.0);
    axis.setDataMax(60.0);
    COMPARE_VIEWPORT(&axis, 40.0, 60.0);
}

void AxisAutoScrollTest::axisWithoutDataKeepsViewport()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 1.0);

    rig.showData(0.0, 50.0);
    rig.curve->clearData();
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
}

void AxisAutoScrollTest::reversedViewportStaysReversed()
{
    const auto rig = Rig{};
    rig.xAxis->setViewportRange(1.0, 0.0);
    rig.xAxis->autoScroll()->setSpan(20.0);

    rig.showData(0.0, 50.0);

    COMPARE_VIEWPORT(rig.xAxis, 50.0, 30.0);
}

void AxisAutoScrollTest::rescaleToDataKeepsReversedViewport()
{
    const auto rig = Rig{};
    rig.xAxis->setViewportRange(1.0, 0.0);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);

    rig.xAxis->rescaleToData();
    COMPARE_VIEWPORT(rig.xAxis, 50.0, 0.0);

    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 60.0, 40.0);
}

void AxisAutoScrollTest::replacesViewportSetFromCodeOnNextUpdate()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);

    rig.xAxis->setViewportRange(0.0, 5.0);
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 5.0);
    rig.showData(0.0, 60.0);

    COMPARE_VIEWPORT(rig.xAxis, 40.0, 60.0);
}

void AxisAutoScrollTest::limitsStillApply()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setLowerBound(0.0);
    rig.xAxis->limits()->setUpperBound(100.0);

    rig.showData(0.0, 5.0);
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 20.0);
    rig.showData(0.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    rig.showData(0.0, 150.0);
    COMPARE_VIEWPORT(rig.xAxis, 80.0, 100.0);
}

void AxisAutoScrollTest::minSpanWidensAwayFromNewestValue()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setMinSpan(30.0);
    rig.showData(0.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 20.0, 50.0);
    // The queued check of the limits keeps the newest value at the end too.
    rig.xAxis->limits()->setMinSpan(40.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.xAxis, 10.0, 50.0);

    auto detached = Axis{};
    detached.autoScroll()->setSpan(20.0);
    detached.limits()->setMinSpan(30.0);
    detached.setDataRange(0.0, 50.0);
    COMPARE_VIEWPORT(&detached, 20.0, 50.0);
}

void AxisAutoScrollTest::aspectLockWidensAwayFromNewestValue()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    // The plot area is twice as wide as high, so 40 units on y need 80 on x.
    rig.yAxis->setViewportRange(0.0, 40.0);
    Rig::settle();

    COMPARE_VIEWPORT(rig.xAxis, -30.0, 50.0);
}

void AxisAutoScrollTest::resizingBackWithAnAspectLockRestoresTheSpan()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setViewportRange(0.0, 20.0);
    const auto size = rig.plot.size();
    const auto area = rig.plot.plotRect();

    for (const auto newest : {50.0, 51.0, 52.0}) {
        // A plot area half as wide as high.
        rig.plot.setSize({size.width() - area.width() + area.height() / 2.0, size.height()});
        rig.showData(0.0, newest);
        rig.plot.setSize(size);
        Rig::settle();
    }

    // The plot area is twice as wide as high, so the 20 units on y need 40 on x.
    COMPARE_VIEWPORT(rig.xAxis, 12.0, 52.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 20.0);
}

void AxisAutoScrollTest::pausingWithAnAspectLockKeepsTheViewThroughResizes()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setViewportRange(0.0, 40.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.xAxis, -30.0, 50.0);
    const auto size = rig.plot.size();

    rig.xAxis->autoScroll()->setPaused(true);
    rig.plot.setSize(size * 2.0);
    rig.plot.setSize(size);

    COMPARE_VIEWPORT(rig.xAxis, -30.0, 50.0);
}

void AxisAutoScrollTest::wheelWithAnAspectLockScalesTheRequestedSpan()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setViewportRange(0.0, 40.0);
    Rig::settle();

    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, -22.0, 50.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, -12.0, 60.0);
    rig.yAxis->setViewportRange(0.0, 1.0);
    Rig::settle();

    // Once y needs less, x shows the configured span scaled by the zoom.
    COMPARE_VIEWPORT(rig.xAxis, 42.0, 60.0);
}

void AxisAutoScrollTest::rangePaddingLeavesAGapAfterTheNewestValue()
{
    const auto rig = Rig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 62.0);
    rig.curve->appendData(70.0, 0.0);
    COMPARE_VIEWPORT(rig.xAxis, 50.0, 72.0);

    rig.xAxis->setViewportRange(1.0, 0.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 62.0, 40.0);

    rig.xAxis->setRangePadding(std::numeric_limits<double>::max());
    QVERIFY(std::isfinite(rig.xAxis->viewportMin()));
    QCOMPARE(rig.xAxis->viewportMax(), 40.0);
}

void AxisAutoScrollTest::changedRangePaddingAppliesAtOnceUnlessPaused()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 60.0);

    rig.xAxis->setRangePadding(0.1);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 62.0);
    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.75, 0.5));
    QVERIFY(rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 29.0, 51.0);
    rig.xAxis->setRangePadding(0.2);
    COMPARE_VIEWPORT(rig.xAxis, 29.0, 51.0);

    rig.xAxis->autoScroll()->setPaused(false);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 64.0);
    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.75, 0.5));
    doubleClick(rig.plot, rig.inPlot(0.5, 0.5));
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 64.0);
}

void AxisAutoScrollTest::wheelScalesTheSpanAndTheGap_data()
{
    QTest::addColumn<bool>("reversed");
    QTest::newRow("forward") << false;
    QTest::newRow("reversed") << true;
}

void AxisAutoScrollTest::wheelScalesTheSpanAndTheGap()
{
    QFETCH(const bool, reversed);
    auto rig = Rig{};
    if (reversed) {
        rig.xAxis->setViewportRange(1.0, 0.0);
    }
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 60.0);
    const auto compare
        = [&rig, reversed](const qreal oldest, const qreal end) { COMPARE_VIEWPORT(rig.xAxis, reversed ? end : oldest, reversed ? oldest : end); };

    wheel(rig.plot, rig.inPlot(0.25, 0.5), kWheelStep);
    compare(42.0, 61.8);
    rig.showData(0.0, 100.0);
    compare(82.0, 101.8);
    wheel(rig.plot, rig.overXAxis(), kWheelStep);
    compare(83.8, 101.62);

    wheel(rig.plot, rig.inPlot(0.25, 0.5), -2 * kWheelStep);
    compare(80.0, 102.0);
    for (auto i = 0; i < 20; ++i) {
        wheel(rig.plot, rig.inPlot(0.25, 0.5), kWheelStep);
        wheel(rig.plot, rig.inPlot(0.25, 0.5), -kWheelStep);
    }
    compare(80.0, 102.0);
    rig.showData(0.0, 60.0);
    compare(40.0, 62.0);
}

void AxisAutoScrollTest::wideningKeepsTheNewestValueWithAGapInPlace()
{
    const auto rig = Rig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setMinSpan(33.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 63.0);
    // The queued check of the limits keeps it in place too.
    rig.xAxis->limits()->setMinSpan(44.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.xAxis, 20.0, 64.0);

    rig.xAxis->setViewportRange(1.0, 0.0);
    rig.showData(0.0, 70.0);
    COMPARE_VIEWPORT(rig.xAxis, 74.0, 30.0);
    rig.xAxis->limits()->setMinSpan(55.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.xAxis, 75.0, 20.0);
}

void AxisAutoScrollTest::limitsDropTheGapWithoutMovingTheOlderEnd()
{
    const auto rig = Rig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setUpperBound(61.0);

    rig.showData(0.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 52.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 61.0);
    rig.showData(0.0, 61.0);
    COMPARE_VIEWPORT(rig.xAxis, 41.0, 61.0);
    rig.showData(0.0, 150.0);
    COMPARE_VIEWPORT(rig.xAxis, 41.0, 61.0);

    // A bound set while the gap is visible drops it too.
    rig.xAxis->limits()->resetUpperBound();
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 62.0);
    rig.xAxis->limits()->setUpperBound(61.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 61.0);

    // On a reversed axis, the gap is still at the larger end.
    rig.xAxis->setViewportRange(1.0, 0.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 61.0, 40.0);
}

void AxisAutoScrollTest::limitsShiftARangeSetFromCodeWithAnyPadding_data()
{
    QTest::addColumn<double>("padding");
    QTest::newRow("no padding") << 0.0;
    QTest::newRow("padding") << 0.1;
}

void AxisAutoScrollTest::limitsShiftARangeSetFromCodeWithAnyPadding()
{
    QFETCH(const double, padding);
    const auto rig = Rig{};
    rig.xAxis->setRangePadding(padding);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setUpperBound(61.0);
    rig.showData(0.0, 60.0);

    rig.xAxis->setViewportRange(0.0, 100.0);
    Rig::settle();

    COMPARE_VIEWPORT(rig.xAxis, -39.0, 61.0);
}

void AxisAutoScrollTest::zoomingWorksWhereALimitDropsTheGap_data()
{
    QTest::addColumn<double>("upperBound");
    QTest::addColumn<double>("zoomedMax");
    QTest::newRow("whole gap") << 60.0 << 60.0;
    QTest::newRow("part of the gap") << 61.0 << 61.0;
    QTest::newRow("only before the zoom") << 61.9 << 61.8;
}

void AxisAutoScrollTest::zoomingWorksWhereALimitDropsTheGap()
{
    QFETCH(const double, upperBound);
    QFETCH(const double, zoomedMax);
    auto rig = Rig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setUpperBound(upperBound);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, upperBound);

    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, 42.0, zoomedMax);
    wheel(rig.plot, rig.inPlot(0.5, 0.5), -kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, upperBound);

    rig.xAxis->limits()->resetUpperBound();
    rig.showData(0.0, 70.0);
    COMPARE_VIEWPORT(rig.xAxis, 50.0, 72.0);
}

void AxisAutoScrollTest::rejectsUnusableSpan()
{
    auto axis = Axis{};
    axis.autoScroll()->setSpan(20.0);
    const auto spanSpy = QSignalSpy{axis.autoScroll(), &AxisAutoScroll::spanChanged};

    QTest::ignoreMessage(QtWarningMsg, "Axis.autoScroll.span must be positive and finite, ignoring 0");
    axis.autoScroll()->setSpan(0.0);
    QTest::ignoreMessage(QtWarningMsg, "Axis.autoScroll.span must be positive and finite, ignoring -1");
    axis.autoScroll()->setSpan(-1.0);
    QTest::ignoreMessage(QtWarningMsg, "Axis.autoScroll.span must be positive and finite, ignoring inf");
    axis.autoScroll()->setSpan(qInf());

    QCOMPARE(axis.autoScroll()->span(), 20.0);
    QCOMPARE(spanSpy.count(), 0);
}

void AxisAutoScrollTest::panningThePlotAreaPauses()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    const auto pausedSpy = QSignalSpy{rig.xAxis->autoScroll(), &AxisAutoScroll::pausedChanged};

    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.5, 0.5));

    QVERIFY(rig.xAxis->autoScroll()->paused());
    QCOMPARE(pausedSpy.count(), 1);
    COMPARE_VIEWPORT(rig.xAxis, 25.0, 45.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 25.0, 45.0);
    QCOMPARE(rig.xAxis->dataMax(), 60.0);
}

void AxisAutoScrollTest::panningTheAxisPauses()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);

    drag(*rig.xAxis, {100.0, 10.0}, {200.0, 10.0});

    QVERIFY(rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 25.0, 45.0);
}

void AxisAutoScrollTest::clickAndPerpendicularDragDoNotPause()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);

    drag(rig.plot, rig.inPlot(0.5, 0.5), rig.inPlot(0.5, 0.5));
    drag(rig.plot, rig.inPlot(0.5, 0.5), rig.inPlot(0.5, 0.75));

    QVERIFY(!rig.xAxis->autoScroll()->paused());
    QCOMPARE(rig.yAxis->viewportMin(), 0.25);
}

void AxisAutoScrollTest::axisWithoutPanKeepsScrolling()
{
    auto rig = Rig{};
    rig.xAxis->setInteractions(Interaction::Zoom);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);

    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.5, 0.5));
    drag(*rig.xAxis, {100.0, 10.0}, {200.0, 10.0});

    QVERIFY(!rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
}

void AxisAutoScrollTest::resumingFromCodeKeepsTheVisibleSpan()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);

    rig.xAxis->autoScroll()->setPaused(true);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 32.0, 50.0);
    rig.xAxis->autoScroll()->setPaused(false);

    COMPARE_VIEWPORT(rig.xAxis, 42.0, 60.0);
}

void AxisAutoScrollTest::wheelChangesTheSpanAndKeepsScrolling_data()
{
    QTest::addColumn<bool>("overAxis");
    QTest::newRow("plot area") << false;
    QTest::newRow("axis") << true;
}

void AxisAutoScrollTest::wheelChangesTheSpanAndKeepsScrolling()
{
    QFETCH(const bool, overAxis);
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    const auto pos = overAxis ? rig.overXAxis() : rig.inPlot(0.5, 0.5);

    wheel(rig.plot, pos, kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, 32.0, 50.0);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 42.0, 60.0);
    wheel(rig.plot, pos, -2 * kWheelStep);
    rig.showData(0.0, 100.0);

    QCOMPARE(rig.xAxis->viewportMin(), 100.0 - 20.0 / 0.9);
    QCOMPARE(rig.xAxis->viewportMax(), 100.0);
    QVERIFY(!rig.xAxis->autoScroll()->paused());
    QCOMPARE(rig.xAxis->autoScroll()->span(), 20.0);
}

void AxisAutoScrollTest::wheelZoomsAPausedAxisAroundTheCursor()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.xAxis->autoScroll()->setPaused(true);

    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);

    COMPARE_VIEWPORT(rig.xAxis, 31.0, 49.0);
    QVERIFY(rig.xAxis->autoScroll()->paused());
}

void AxisAutoScrollTest::zoomingInsideLimitsKeepsTheSpanTheyClip()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setLowerBound(0.0);
    rig.xAxis->limits()->setUpperBound(10.0);
    rig.showData(0.0, 10.0);
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 10.0);

    // Zooming out or scrolling the wheel sideways changes nothing, so it must not take over the clipped span.
    wheel(rig.plot, rig.inPlot(0.5, 0.5), -kWheelStep);
    wheel(rig.plot, rig.inPlot(0.5, 0.5), 0);
    rig.xAxis->limits()->resetUpperBound();
    rig.showData(0.0, 50.0);

    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
}

void AxisAutoScrollTest::settingSpanReplacesAZoomedSpan()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);

    rig.xAxis->autoScroll()->setSpan(40.0);

    COMPARE_VIEWPORT(rig.xAxis, 10.0, 50.0);
}

void AxisAutoScrollTest::rectangleZoomPauses()
{
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.yAxis->autoScroll()->setSpan(2.0);
    rig.yAxis->setInteractions(Interaction::Pan);
    rig.showData(0.0, 50.0);

    QVERIFY(rig.plot.zoomToRect(QRectF{rig.inPlot(0.25, 0.25), rig.inPlot(0.75, 0.75)}));

    QVERIFY(rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 35.0, 45.0);
    // An axis that the rectangle doesn't zoom keeps scrolling.
    QVERIFY(!rig.yAxis->autoScroll()->paused());
}

void AxisAutoScrollTest::scrollingWaitsForTheRectangleSelection()
{
    auto rig = Rig{};
    rig.plot.rectangleZoom()->setEnabled(true);
    rig.plot.rectangleZoom()->setModifiers(Qt::NoModifier);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);

    press(rig.plot, rig.inPlot(0.25, 0.25));
    moveTo(rig.plot, rig.inPlot(0.5, 0.5));
    rig.showData(0.0, 60.0);
    QVERIFY(rig.plot.rectangleZoom()->active());
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    auto escape = QKeyEvent{QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier};
    rig.plot.keyPressEvent(&escape);
    release(rig.plot, rig.inPlot(0.5, 0.5));
    Rig::settle();
    QVERIFY(!rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 60.0);

    press(rig.plot, rig.inPlot(0.25, 0.25));
    moveTo(rig.plot, rig.inPlot(0.5, 0.5));
    rig.showData(0.0, 70.0);
    release(rig.plot, rig.inPlot(0.75, 0.75));
    Rig::settle();
    QVERIFY(rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 45.0, 55.0);
}

void AxisAutoScrollTest::doubleClickResumesWithTheConfiguredSpan_data()
{
    QTest::addColumn<bool>("onAxis");
    QTest::newRow("plot area") << false;
    QTest::newRow("axis") << true;
}

void AxisAutoScrollTest::doubleClickResumesWithTheConfiguredSpan()
{
    QFETCH(const bool, onAxis);
    auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);
    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.5, 0.75));
    const auto resume = [&rig, onAxis]() {
        if (onAxis) {
            doubleClick(*rig.xAxis, {100.0, 10.0});
        } else {
            doubleClick(rig.plot, rig.inPlot(0.5, 0.5));
        }
    };
    const auto rangeSpy = QSignalSpy{rig.xAxis, &Axis::rangeChanged};

    resume();

    QVERIFY(!rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    QCOMPARE(rangeSpy.count(), 1);
    if (!onAxis) {
        // The other axes fit the data as without autoScroll.
        COMPARE_VIEWPORT(rig.yAxis, 0.0, 1.0);
    }

    // It also restores the span of an axis that is zoomed but not paused.
    wheel(rig.plot, rig.inPlot(0.5, 0.5), kWheelStep);
    resume();
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 60.0);
}

void AxisAutoScrollTest::movingBeforeTheReleaseOfADoubleClickKeepsScrolling_data()
{
    QTest::addColumn<bool>("onAxis");
    QTest::newRow("plot area") << false;
    QTest::newRow("axis") << true;
}

// Sends the events Qt delivers to the window: the second press comes before the double-click.
void AxisAutoScrollTest::movingBeforeTheReleaseOfADoubleClickKeepsScrolling()
{
    QFETCH(const bool, onAxis);
    auto window = QQuickWindow{};
    auto rig = Rig{};
    window.resize(440, 240);
    rig.plot.setParentItem(window.contentItem());
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.xAxis->autoScroll()->setPaused(true);
    const auto start = onAxis ? rig.overXAxis() : rig.inPlot(0.5, 0.5);
    const auto send = [&window](const QEvent::Type type, const QPointF& pos) {
        const auto button = type == QEvent::MouseMove ? Qt::NoButton : Qt::LeftButton;
        const auto buttons = type == QEvent::MouseButtonRelease ? Qt::NoButton : Qt::LeftButton;
        auto event = QMouseEvent{type, pos, pos, button, buttons, Qt::NoModifier};
        QCoreApplication::sendEvent(&window, &event);
    };

    send(QEvent::MouseButtonPress, start);
    send(QEvent::MouseButtonRelease, start);
    send(QEvent::MouseButtonPress, start);
    send(QEvent::MouseButtonDblClick, start);
    QVERIFY(!rig.xAxis->autoScroll()->paused());
    send(QEvent::MouseMove, start + QPointF{1.0, 0.0});
    send(QEvent::MouseButtonRelease, start + QPointF{1.0, 0.0});
    QVERIFY(!rig.xAxis->autoScroll()->paused());
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);

    // The next press starts a pan again.
    send(QEvent::MouseButtonPress, start);
    send(QEvent::MouseMove, start + QPointF{20.0, 0.0});
    send(QEvent::MouseButtonRelease, start + QPointF{20.0, 0.0});
    QVERIFY(rig.xAxis->autoScroll()->paused());
    QVERIFY(rig.xAxis->viewportMax() < 50.0);
}

void AxisAutoScrollTest::doubleClickNeedsRescaleInteraction()
{
    auto rig = Rig{};
    rig.xAxis->setInteractions(Interaction::Pan);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.xAxis->autoScroll()->setPaused(true);

    doubleClick(rig.plot, rig.inPlot(0.5, 0.5));
    doubleClick(*rig.xAxis, {100.0, 10.0});

    QVERIFY(rig.xAxis->autoScroll()->paused());
}

void AxisAutoScrollTest::unsetSpanIsNeverPausedByGestures()
{
    auto rig = Rig{};
    rig.showData(0.0, 50.0);

    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.5, 0.5));
    drag(*rig.xAxis, {100.0, 10.0}, {200.0, 10.0});
    rig.plot.zoomToRect(QRectF{rig.inPlot(0.25, 0.25), rig.inPlot(0.75, 0.75)});
    QVERIFY(!rig.xAxis->autoScroll()->paused());

    doubleClick(rig.plot, rig.inPlot(0.5, 0.5));
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 50.0);
}

void AxisAutoScrollTest::winsOverAutoRescaleWithOneWarning()
{
    const auto warnings = AutoScrollWarnings{};
    const auto rig = Rig{};
    rig.xAxis->setAutoRescale(true);
    rig.xAxis->autoScroll()->setSpan(20.0);
    QCOMPARE(warnings.count(), 1);

    rig.showData(0.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    rig.xAxis->autoScroll()->setPaused(true);
    rig.showData(0.0, 60.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    rig.xAxis->autoScroll()->setSpan(30.0);

    QCOMPARE(warnings.count(), 1);
}

void AxisAutoScrollTest::autoRescaleTakesOverWhenSpanIsUnset()
{
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(0.0, 50.0);
    rig.xAxis->setAutoRescale(true);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);

    rig.xAxis->autoScroll()->resetSpan();

    COMPARE_VIEWPORT(rig.xAxis, 0.0, 50.0);
}

void AxisAutoScrollTest::otherAxisStillRescales()
{
    const auto warnings = AutoScrollWarnings{};
    const auto rig = Rig{};
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.yAxis->setAutoRescale(true);

    rig.curve->setData(std::vector<double>{0.0, -3.0, 50.0, 7.0}, 2);

    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);
    COMPARE_VIEWPORT(rig.yAxis, -3.0, 7.0);
    QCOMPARE(warnings.count(), 0);
}

void AxisAutoScrollTest::logScaleHasNoEffectWithOneWarning()
{
    const auto warnings = AutoScrollWarnings{};
    auto rig = Rig{};
    rig.xAxis->setLogScale(true);
    rig.xAxis->setViewportRange(1.0, 10.0);
    rig.xAxis->autoScroll()->setSpan(20.0);
    QCOMPARE(warnings.count(), 1);

    rig.showData(1.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 1.0, 10.0);
    drag(rig.plot, rig.inPlot(0.25, 0.5), rig.inPlot(0.5, 0.5));
    QVERIFY(!rig.xAxis->autoScroll()->paused());
    doubleClick(rig.plot, rig.inPlot(0.5, 0.5));
    COMPARE_VIEWPORT(rig.xAxis, 1.0, 50.0);
    rig.xAxis->setAutoRescale(true);
    rig.showData(1.0, 100.0);
    COMPARE_VIEWPORT(rig.xAxis, 1.0, 100.0);

    QCOMPARE(warnings.count(), 1);
}

void AxisAutoScrollTest::scrollsAgainOnceTheScaleIsLinear()
{
    const auto rig = Rig{};
    rig.xAxis->setLogScale(true);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.showData(1.0, 50.0);

    rig.xAxis->setLogScale(false);

    COMPARE_VIEWPORT(rig.xAxis, 30.0, 50.0);

    auto axis = Axis{};
    axis.setDataRange(1.0, 50.0);
    axis.setLogScale(true);
    axis.autoScroll()->setSpan(20.0);
    axis.setLogScale(false);
    COMPARE_VIEWPORT(&axis, 30.0, 50.0);
}

void AxisAutoScrollTest::isSetAndPausedFromQml()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.Axis {
            property bool live: !autoScroll.paused
            function resume() { autoScroll.paused = false }
            function turnOff() { autoScroll.span = undefined }
            autoScroll.span: 20
            autoScroll.paused: true
            dataMin: 0
            dataMax: 50
        }
    )",
        {});
    const auto object = std::unique_ptr<QObject>{component.create()};
    const auto* axis = qobject_cast<Axis*>(object.get());
    QVERIFY2(axis, qPrintable(component.errorString()));
    QCOMPARE(object->property("live").toBool(), false);
    COMPARE_VIEWPORT(axis, 0.0, 1.0);

    QVERIFY(QMetaObject::invokeMethod(object.get(), "resume"));
    QCOMPARE(object->property("live").toBool(), true);
    COMPARE_VIEWPORT(axis, 30.0, 50.0);

    QVERIFY(QMetaObject::invokeMethod(object.get(), "turnOff"));
    QVERIFY(std::isnan(axis->autoScroll()->span()));
}

void AxisAutoScrollTest::qmlDeclarationOrderDoesNotWarnOrLoseTheDirection()
{
    const auto warnings = AutoScrollWarnings{};
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.Axis {
            property bool fit: false
            autoScroll.span: 20
            dataMin: 0
            dataMax: 50
            viewportMin: 1
            viewportMax: 0
            autoRescale: fit
        }
    )",
        {});
    const auto object = std::unique_ptr<QObject>{component.create()};
    const auto* axis = qobject_cast<Axis*>(object.get());
    QVERIFY2(axis, qPrintable(component.errorString()));

    COMPARE_VIEWPORT(axis, 50.0, 30.0);
    QCOMPARE(warnings.count(), 0);
}

} // namespace QAccelPlot

using QAccelPlot::AxisAutoScrollTest;
QTEST_MAIN(AxisAutoScrollTest)
#include "tst_axis_auto_scroll.moc"
