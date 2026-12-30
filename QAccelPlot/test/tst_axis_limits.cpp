//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"

#include <QMetaProperty>
#include <QMouseEvent>
#include <QSignalSpy>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>

namespace {

constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();
constexpr auto kInf = std::numeric_limits<qreal>::infinity();
constexpr auto kTolerance = 1e-9;

bool fuzzyEqual(const qreal actual, const qreal expected)
{
    return std::abs(actual - expected) <= kTolerance * std::max(1.0, std::abs(expected));
}

constexpr auto kWheelStep = 120;

class TestablePlot final : public QAccelPlot::PlotView {
public:
    using QAccelPlot::PlotView::mouseDoubleClickEvent;
    using QAccelPlot::PlotView::mouseMoveEvent;
    using QAccelPlot::PlotView::mousePressEvent;
    using QAccelPlot::PlotView::mouseReleaseEvent;
    using QAccelPlot::PlotView::wheelEvent;
};

class TestableAxis final : public QAccelPlot::Axis {
public:
    using Axis::Axis;
    using Axis::mouseMoveEvent;
    using Axis::mousePressEvent;
    using Axis::mouseReleaseEvent;
};

QMouseEvent mouseEvent(const QEvent::Type type, const QPointF& pos, const Qt::MouseButton button, const Qt::MouseButtons buttons)
{
    return QMouseEvent{type, pos, pos, pos, button, buttons, Qt::NoModifier};
}

// Sends a wheel event and returns whether the plot accepted it.
bool wheel(TestablePlot& plot, const QPointF& pos, const int deltaY)
{
    auto event = QWheelEvent{pos, pos, QPoint{}, QPoint{0, deltaY}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
    plot.wheelEvent(&event);
    return event.isAccepted();
}

// Drags with the left button from \a from through each point of \a moves.
template <typename Target> void drag(Target& target, const QPointF& from, const QList<QPointF>& moves)
{
    auto press = mouseEvent(QEvent::MouseButtonPress, from, Qt::LeftButton, Qt::LeftButton);
    target.mousePressEvent(&press);
    for (const auto& to : moves) {
        auto move = mouseEvent(QEvent::MouseMove, to, Qt::NoButton, Qt::LeftButton);
        target.mouseMoveEvent(&move);
    }
    const auto end = moves.isEmpty() ? from : moves.constLast();
    auto release = mouseEvent(QEvent::MouseButtonRelease, end, Qt::LeftButton, Qt::NoButton);
    target.mouseReleaseEvent(&release);
}

void doubleClick(TestablePlot& plot, const QPointF& pos)
{
    auto event = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&event);
}

// Returns the center of axis in plot coordinates.
QPointF overAxis(const QAccelPlot::Axis* axis)
{
    return {axis->x() + axis->width() / 2.0, axis->y() + axis->height() / 2.0};
}

qreal span(const QAccelPlot::Axis* axis)
{
    return std::abs(axis->viewportMax() - axis->viewportMin());
}

void setLimits(QAccelPlot::Axis* axis, const qreal lower, const qreal upper)
{
    axis->limits()->setLowerBound(lower);
    axis->limits()->setUpperBound(upper);
}

// Counts the rangeChanged() emissions of an axis.
struct RangeCount {
    explicit RangeCount(QAccelPlot::Axis* axis)
        : spy{axis, &QAccelPlot::Axis::rangeChanged}
    {
    }

    [[nodiscard]] qsizetype count() const
    {
        return spy.count();
    }

    QSignalSpy spy;
};

// Counts the warnings about inverted limits logged while it is in scope. QTest::ignoreMessage() only fails when an
// expected warning is missing; failing on an extra one needs QTest::failOnWarning(), which is new in Qt 6.3.
class InvertedLimitsWarnings {
public:
    InvertedLimitsWarnings()
        : previous_{qInstallMessageHandler(&InvertedLimitsWarnings::handle)}
    {
        counter() = 0;
    }

    ~InvertedLimitsWarnings()
    {
        qInstallMessageHandler(previous_);
    }
    Q_DISABLE_COPY_MOVE(InvertedLimitsWarnings)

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
        if (type == QtWarningMsg && message.contains(QStringLiteral("Axis.limits ignored"))) {
            ++counter();
        }
    }

    QtMessageHandler previous_;
};

// A plot with a plot area of 400 x 200 pixels whose x and y axes take up 40 pixels each, so that the mouse can
// reach them, and both viewport ranges at [0, 10].
struct Rig {
    Rig()
    {
        plot.setPadding(0.0);
        xAxis->setLayoutSize(40.0);
        yAxis->setLayoutSize(40.0);
        plot.setXAxis(xAxis);
        plot.setYAxis(yAxis);
        plot.setSize({440.0, 240.0});
        xAxis->setViewportRange(0.0, 10.0);
        yAxis->setViewportRange(0.0, 10.0);
        settle();
    }

    // Returns control to the event loop, where ranges set from code are kept inside the limits.
    static void settle()
    {
        QCoreApplication::processEvents();
    }

    // Returns the item-local pixel x of the value x on the x axis.
    [[nodiscard]] qreal pixelX(const qreal x) const
    {
        return plot.plotRect().left() + xAxis->coordToPixel(x, plot.plotRect().width());
    }

    TestablePlot plot;
    TestableAxis* xAxis{new TestableAxis{&plot}};
    TestableAxis* yAxis{new TestableAxis{&plot}};
};

// Returns the x value under the item-local position pos in the plot area of rig.
qreal valueAtX(const Rig& rig, const QPointF& pos)
{
    return rig.xAxis->pixelToCoord(pos.x() - rig.plot.plotRect().left(), rig.plot.plotRect().width());
}

// Returns the y value under the item-local position pos in the plot area of rig.
qreal valueAtY(const Rig& rig, const QPointF& pos)
{
    return rig.yAxis->pixelToCoord(pos.y() - rig.plot.plotRect().top(), rig.plot.plotRect().height());
}

// Locks the y axis of rig to its x axis at ratio 1 and sets both viewport ranges.
void lockRig(Rig& rig, const QAccelPlot::Range& x, const QAccelPlot::Range& y)
{
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setViewportRange(x.min, x.max);
    rig.yAxis->setViewportRange(y.min, y.max);
    Rig::settle();
}

} // namespace

#define QCOMPARE_NEAR(actual, expected)                                                                                                                        \
    QVERIFY2(fuzzyEqual((actual), (expected)), qPrintable(QStringLiteral("actual %1, expected %2").arg(actual, 0, 'g', 17).arg(expected, 0, 'g', 17)))

#define QCOMPARE_RANGE(axis, min, max)                                                                                                                         \
    do {                                                                                                                                                       \
        QCOMPARE_NEAR((axis)->viewportMin(), (min));                                                                                                           \
        QCOMPARE_NEAR((axis)->viewportMax(), (max));                                                                                                           \
    } while (false)

class TestAxisLimits : public QObject {
    Q_OBJECT

private slots:
    void bounds_areUnsetByDefault();
    void bounds_setResetAndNotify();
    void bounds_rejectInfinity();
    void rangeFromCode_crossingABound_keepsSpanAndShiftsInside_data();
    void rangeFromCode_crossingABound_keepsSpanAndShiftsInside();
    void rangeFromCode_isKeptInsideOnceControlReturnsToTheEventLoop();
    void boundsAndRange_sameResultInEitherOrder();
    void plotDrag_stopsAtEachBoundKeepingSpan();
    void axisDrag_stopsAtEachBoundKeepingSpan();
    void wheelOut_stopsWhenTheViewportRangeSpansTheLimits();
    void wheelOutNearABound_zoomsAtFullSpeedAndShifts();
    void wheelOverAxis_stopsAtTheLimits();
    void wheelOut_isIgnoredOnceNothingZooms();
    void wheelOut_aStepCutShortIsAccepted();
    void rectangleZoomAcrossABound_keepsSizeAndShiftsInside();
    void rectangleZoomLargerThanTheLimits_showsTheLimits();
    void doubleClick_rescalesInsideTheLimits();
    void rescale_staysInsideTheLimits();
    void rescale_keepsReversedDirectionInsideTheLimits();
    void autoRescale_staysInsideTheLimits();
    void gestures_updateEachViewportOnce();
    void interactionsOff_stillKeepInside();
    void secondaryAxis_hasItsOwnLimits();
    void boundChange_keepsTheViewportRangeInsideAgain();
    void clearingABound_freesThatEnd();
    void equalBounds_pinTheRangeARescaleShows_data();
    void equalBounds_pinTheRangeARescaleShows();
    void invertedBounds_areIgnoredWithOneWarning();
    void reversedRange_keepsItsDirection();
    void logScale_ignoresNonPositiveBounds();
    void logScale_keepsTheSpanInLogSpace();
    void axisWithoutPlot_keepsItselfInside();
    void lockedGroupWheelOut_stopsWhenTheFirstAxisSpansItsLimits();
    void lockedGroupWheelOut_isIgnoredAtTheLimits_data();
    void lockedGroupWheelOut_isIgnoredAtTheLimits();
    void lockedGroupWheelOut_nearZero_isIgnoredAtTheLimits_data();
    void lockedGroupWheelOut_nearZero_isIgnoredAtTheLimits();
    void logScaleWheel_movingOnlyASmallBound_isAccepted();
    void lockedGroupResize_fitsInsideTheLimits();
    void lockedGroupRescale_fitsInsideTheLimits();
    void lockedGroupRectangleZoom_fitsInsideTheLimits();
    void lockedGroupResizedBack_restoresTheView();
    void lockedGroupZoomedAtItsLimits_isKeptByResizes();
    void lockedGroupPannedAgainstItsLimits_isKeptByResizes();
    void lockedGroupZoomedOutAtItsLimits_keepsTheRequest();
    void lockedGroupWithRelaxedLimits_showsTheRequest();
    void minSpan_isUnsetByDefault();
    void minSpan_setResetAndNotify();
    void minSpan_rejectsNegativeAndInfinity();
    void minSpan_rangeFromCode_widensAroundItsCenter();
    void minSpan_wheelIn_stopsAtMinSpanKeepingTheCursorValue();
    void minSpan_crossingWheelStep_landsOnMinSpan();
    void minSpan_wheelInAtMinSpan_changesNothing_data();
    void minSpan_wheelInAtMinSpan_changesNothing();
    void minSpan_wheelOverAxis_stopsAtMinSpanKeepingTheCursorValue();
    void minSpan_rectangleZoom_widensAroundTheRectangleCenter();
    void minSpan_rescaleOfFlatData_widensAroundTheData();
    void minSpan_rangeAndLimits_sameResultInEitherOrder();
    void minSpan_change_widensTheViewportRangeAgain();
    void minSpan_largerThanTheLimits_showsTheLimits();
    void minSpan_reversedRange_keepsItsDirection();
    void minSpan_logScale_widensAroundTheCenterInLogSpace();
    void minSpan_logScalePanTowardSmallerValues_widens();
    void minSpan_appliesWithInteractionsOff();
    void minSpan_gestures_updateEachViewportOnce();
    void minSpan_secondaryAxis_isIndependent();
    void minSpan_axisWithoutPlot_widensItself();
    void minSpan_lockedGroupWheelIn_stopsAtTheFirstAxisMinSpan();
    void minSpan_lockedGroup_boundsWinOverAnotherAxisMinSpan();
    void minSpan_aspectAxisToggled_holdsTheRatioAtMinSpan();
};

void TestAxisLimits::bounds_areUnsetByDefault()
{
    auto axis = QAccelPlot::Axis{};
    QVERIFY(axis.limits());
    QVERIFY(std::isnan(axis.limits()->lowerBound()));
    QVERIFY(std::isnan(axis.limits()->upperBound()));
}

void TestAxisLimits::bounds_setResetAndNotify()
{
    auto axis = QAccelPlot::Axis{};
    auto* limits = axis.limits();
    auto lowerSpy = QSignalSpy{limits, &QAccelPlot::AxisLimits::lowerBoundChanged};
    auto upperSpy = QSignalSpy{limits, &QAccelPlot::AxisLimits::upperBoundChanged};

    limits->setLowerBound(-2.0);
    limits->setUpperBound(5.0);
    limits->setUpperBound(5.0);
    QCOMPARE(limits->lowerBound(), -2.0);
    QCOMPARE(limits->upperBound(), 5.0);
    QCOMPARE(lowerSpy.count(), 1);
    QCOMPARE(upperSpy.count(), 1);

    // Assigning undefined in QML resets the property; NaN does the same from C++.
    const auto* meta = limits->metaObject();
    const auto lowerProperty = meta->property(meta->indexOfProperty("lowerBound"));
    QVERIFY(lowerProperty.isResettable());
    QVERIFY(lowerProperty.reset(limits));
    limits->setUpperBound(kNaN);
    QVERIFY(std::isnan(limits->lowerBound()));
    QVERIFY(std::isnan(limits->upperBound()));
    QCOMPARE(lowerSpy.count(), 2);
    QCOMPARE(upperSpy.count(), 2);

    limits->resetUpperBound();
    QCOMPARE(upperSpy.count(), 2);
}

void TestAxisLimits::bounds_rejectInfinity()
{
    auto axis = QAccelPlot::Axis{};
    auto* limits = axis.limits();
    limits->setLowerBound(1.0);
    auto spy = QSignalSpy{limits, &QAccelPlot::AxisLimits::lowerBoundChanged};

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("lowerBound must be finite")});
    limits->setLowerBound(-kInf);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("upperBound must be finite")});
    limits->setUpperBound(kInf);

    QCOMPARE(limits->lowerBound(), 1.0);
    QVERIFY(std::isnan(limits->upperBound()));
    QCOMPARE(spy.count(), 0);
}

void TestAxisLimits::rangeFromCode_crossingABound_keepsSpanAndShiftsInside_data()
{
    QTest::addColumn<qreal>("lower");
    QTest::addColumn<qreal>("upper");
    QTest::addColumn<qreal>("min");
    QTest::addColumn<qreal>("max");
    QTest::addColumn<qreal>("expectedMin");
    QTest::addColumn<qreal>("expectedMax");

    QTest::newRow("below lower") << 0.0 << 100.0 << -5.0 << 5.0 << 0.0 << 10.0;
    QTest::newRow("above upper") << 0.0 << 100.0 << 95.0 << 105.0 << 90.0 << 100.0;
    QTest::newRow("inside") << 0.0 << 100.0 << 20.0 << 30.0 << 20.0 << 30.0;
    QTest::newRow("larger than limits") << 0.0 << 100.0 << -50.0 << 300.0 << 0.0 << 100.0;
    QTest::newRow("lower only") << 0.0 << kNaN << -5.0 << 5.0 << 0.0 << 10.0;
    QTest::newRow("lower only, far above") << 0.0 << kNaN << 1000.0 << 2000.0 << 1000.0 << 2000.0;
    QTest::newRow("upper only") << kNaN << 100.0 << 95.0 << 105.0 << 90.0 << 100.0;
    QTest::newRow("upper only, far below") << kNaN << 100.0 << -2000.0 << -1000.0 << -2000.0 << -1000.0;
}

void TestAxisLimits::rangeFromCode_crossingABound_keepsSpanAndShiftsInside()
{
    QFETCH(const qreal, lower);
    QFETCH(const qreal, upper);
    QFETCH(const qreal, min);
    QFETCH(const qreal, max);
    QFETCH(const qreal, expectedMin);
    QFETCH(const qreal, expectedMax);

    auto rig = Rig{};
    rig.xAxis->limits()->setLowerBound(lower);
    rig.xAxis->limits()->setUpperBound(upper);
    rig.xAxis->setViewportRange(min, max);
    Rig::settle();

    QCOMPARE_RANGE(rig.xAxis, expectedMin, expectedMax);
}

void TestAxisLimits::rangeFromCode_isKeptInsideOnceControlReturnsToTheEventLoop()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setLowerBound(0.0);
    rig.xAxis->limits()->setUpperBound(100.0);
    auto spy = QSignalSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};

    rig.xAxis->setViewportMin(-20.0);
    rig.xAxis->setViewportMax(-10.0);
    QCOMPARE_RANGE(rig.xAxis, -20.0, -10.0);

    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.0);
    QCOMPARE(spy.count(), 3);
}

void TestAxisLimits::boundsAndRange_sameResultInEitherOrder()
{
    // As QML may assign them, starting from a viewport range of [0, 10] outside the new limits.
    auto boundsFirst = Rig{};
    boundsFirst.xAxis->limits()->setLowerBound(100.0);
    boundsFirst.xAxis->limits()->setUpperBound(200.0);
    boundsFirst.xAxis->setViewportMin(120.0);
    boundsFirst.xAxis->setViewportMax(150.0);
    Rig::settle();

    auto rangeFirst = Rig{};
    rangeFirst.xAxis->setViewportMax(150.0);
    rangeFirst.xAxis->setViewportMin(120.0);
    rangeFirst.xAxis->limits()->setUpperBound(200.0);
    rangeFirst.xAxis->limits()->setLowerBound(100.0);
    Rig::settle();

    QCOMPARE_RANGE(boundsFirst.xAxis, 120.0, 150.0);
    QCOMPARE_RANGE(rangeFirst.xAxis, 120.0, 150.0);
}

void TestAxisLimits::plotDrag_stopsAtEachBoundKeepingSpan()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, -20.0, 30.0);
    setLimits(rig.yAxis, -5.0, 12.0);
    const auto rect = rig.plot.plotRect();

    // Dragging right and down brings lower x and higher y values into view.
    drag(rig.plot, rect.center(), {rect.center() + QPointF{3.0 * rect.width(), 3.0 * rect.height()}});
    QCOMPARE_RANGE(rig.xAxis, -20.0, -10.0);
    QCOMPARE_RANGE(rig.yAxis, 2.0, 12.0);

    drag(rig.plot, rect.center(), {rect.center() - QPointF{9.0 * rect.width(), 9.0 * rect.height()}});
    QCOMPARE_RANGE(rig.xAxis, 20.0, 30.0);
    QCOMPARE_RANGE(rig.yAxis, -5.0, 5.0);
}

void TestAxisLimits::axisDrag_stopsAtEachBoundKeepingSpan()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, -20.0, 30.0);
    const auto start = QPointF{rig.xAxis->width() / 2.0, rig.xAxis->height() / 2.0};

    drag(*rig.xAxis, start, {start + QPointF{5.0 * rig.xAxis->width(), 0.0}});
    QCOMPARE_RANGE(rig.xAxis, -20.0, -10.0);

    drag(*rig.xAxis, start, {start - QPointF{9.0 * rig.xAxis->width(), 0.0}});
    QCOMPARE_RANGE(rig.xAxis, 20.0, 30.0);
}

void TestAxisLimits::wheelOut_stopsWhenTheViewportRangeSpansTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, -20.0, 30.0);
    setLimits(rig.yAxis, 0.0, 40.0);
    const auto rect = rig.plot.plotRect();

    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, rect.topLeft() + QPointF{rect.width() * 0.3, rect.height() * 0.6}, -kWheelStep);
    }

    QCOMPARE_RANGE(rig.xAxis, -20.0, 30.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 40.0);
}

void TestAxisLimits::wheelOutNearABound_zoomsAtFullSpeedAndShifts()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 100.0);
    const auto expectedSpan = 10.0 / rig.xAxis->zoomScaleFactor();

    wheel(rig.plot, rig.plot.plotRect().center(), -kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), expectedSpan);
    QCOMPARE_RANGE(rig.xAxis, 0.0, expectedSpan);
}

void TestAxisLimits::wheelOverAxis_stopsAtTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, -20.0, 30.0);

    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, overAxis(rig.xAxis), -kWheelStep);
    }

    QCOMPARE_RANGE(rig.xAxis, -20.0, 30.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
}

void TestAxisLimits::wheelOut_isIgnoredOnceNothingZooms()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 10.0);
    const auto inPlotArea = rig.plot.plotRect().center();

    QVERIFY(!wheel(rig.plot, overAxis(rig.xAxis), -kWheelStep));
    // The y axis still zooms, so the plot area takes the wheel until y spans its limits too.
    QVERIFY(wheel(rig.plot, inPlotArea, -kWheelStep));
    setLimits(rig.yAxis, rig.yAxis->viewportMin(), rig.yAxis->viewportMax());
    QVERIFY(!wheel(rig.plot, inPlotArea, -kWheelStep));
    QVERIFY(!wheel(rig.plot, overAxis(rig.yAxis), -kWheelStep));

    QVERIFY(wheel(rig.plot, inPlotArea, kWheelStep));
}

void TestAxisLimits::wheelOut_aStepCutShortIsAccepted()
{
    auto rig = Rig{};
    // One step zooms [0, 10] out to a span of about 11.1.
    setLimits(rig.xAxis, 0.0, 10.5);
    setLimits(rig.yAxis, 0.0, 10.0);

    QVERIFY(wheel(rig.plot, overAxis(rig.xAxis), -kWheelStep));
    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.5);
    QVERIFY(!wheel(rig.plot, overAxis(rig.xAxis), -kWheelStep));
}

void TestAxisLimits::rectangleZoomAcrossABound_keepsSizeAndShiftsInside()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 2.0, 100.0);
    const auto rect = rig.plot.plotRect();

    QVERIFY(rig.plot.zoomToRect(QRectF{QPointF{rig.pixelX(1.0), rect.top()}, QPointF{rig.pixelX(4.0), rect.bottom()}}));

    QCOMPARE_RANGE(rig.xAxis, 2.0, 5.0);
}

void TestAxisLimits::rectangleZoomLargerThanTheLimits_showsTheLimits()
{
    auto rig = Rig{};
    // The bounds take effect once control returns to the event loop, so the zoom starts from [0, 10].
    setLimits(rig.xAxis, 2.0, 8.0);
    const auto rect = rig.plot.plotRect();

    QVERIFY(rig.plot.zoomToRect(QRectF{QPointF{rig.pixelX(1.0), rect.top()}, QPointF{rig.pixelX(9.0), rect.bottom()}}));

    QCOMPARE_RANGE(rig.xAxis, 2.0, 8.0);
}

void TestAxisLimits::doubleClick_rescalesInsideTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 20.0);
    rig.xAxis->setDataRange(-5.0, 50.0);
    rig.yAxis->setDataRange(-5.0, 50.0);

    doubleClick(rig.plot, rig.plot.plotRect().center());

    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
    QCOMPARE_RANGE(rig.yAxis, -5.0, 50.0);
}

void TestAxisLimits::rescale_staysInsideTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 20.0);
    setLimits(rig.yAxis, kNaN, 3.0);
    rig.xAxis->setDataRange(-5.0, 50.0);
    rig.yAxis->setDataRange(-5.0, 5.0);

    rig.xAxis->rescaleToData();
    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);

    rig.xAxis->setViewportRange(1.0, 2.0);
    Rig::settle();
    rig.plot.rescaleAllAxes();
    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
    QCOMPARE_RANGE(rig.yAxis, -7.0, 3.0);
}

void TestAxisLimits::rescale_keepsReversedDirectionInsideTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.yAxis, 20.0, 60.0);
    rig.yAxis->setViewportRange(50.0, 30.0);
    rig.yAxis->setDataRange(10.0, 90.0);

    rig.yAxis->rescaleToData();
    QCOMPARE_RANGE(rig.yAxis, 60.0, 20.0);

    // Equal bounds pin the viewport range.
    setLimits(rig.yAxis, 20.0, 20.0);
    rig.yAxis->rescaleToData();
    QCOMPARE_RANGE(rig.yAxis, 22.0, 18.0);
}

void TestAxisLimits::autoRescale_staysInsideTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 20.0);
    rig.xAxis->setAutoRescale(true);

    rig.xAxis->setDataRange(-5.0, 50.0);
    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);

    rig.xAxis->setDataRange(5.0, 10.0);
    QCOMPARE_RANGE(rig.xAxis, 5.0, 10.0);
}

void TestAxisLimits::gestures_updateEachViewportOnce()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, -20.0, 30.0);
    setLimits(rig.yAxis, -5.0, 12.0);
    const auto rect = rig.plot.plotRect();
    const auto xCount = RangeCount{rig.xAxis};
    const auto yCount = RangeCount{rig.yAxis};

    // Two moves that each cross a bound.
    drag(rig.plot, rect.center(),
        {rect.center() + QPointF{3.0 * rect.width(), 3.0 * rect.height()}, rect.center() - QPointF{9.0 * rect.width(), 9.0 * rect.height()}});
    QCOMPARE(xCount.count(), 2);
    QCOMPARE(yCount.count(), 2);

    wheel(rig.plot, rect.center(), -10 * kWheelStep);
    QCOMPARE(xCount.count(), 3);
    QCOMPARE(yCount.count(), 3);

    QVERIFY(rig.plot.zoomToRect(QRectF{rect.topLeft(), rect.size() / 4.0}));
    QCOMPARE(xCount.count(), 4);
    QCOMPARE(yCount.count(), 4);

    const auto start = QPointF{rig.xAxis->width() / 2.0, rig.xAxis->height() / 2.0};
    drag(*rig.xAxis, start, {start + QPointF{5.0 * rig.xAxis->width(), 0.0}});
    QCOMPARE(xCount.count(), 5);

    Rig::settle();
    QCOMPARE(xCount.count(), 5);
    QCOMPARE(yCount.count(), 4);
}

void TestAxisLimits::interactionsOff_stillKeepInside()
{
    auto rig = Rig{};
    rig.xAxis->setInteractions(QAccelPlot::InteractionNS::Interactions{});
    setLimits(rig.xAxis, 0.0, 20.0);
    setLimits(rig.yAxis, 0.0, 20.0);
    const auto rect = rig.plot.plotRect();

    drag(rig.plot, rect.center(), {rect.center() + QPointF{3.0 * rect.width(), -3.0 * rect.height()}});
    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);

    rig.xAxis->setViewportRange(-5.0, 5.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.0);

    rig.xAxis->setDataRange(-5.0, 50.0);
    rig.plot.rescaleAllAxes();
    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
}

void TestAxisLimits::secondaryAxis_hasItsOwnLimits()
{
    auto rig = Rig{};
    auto* y2Axis = new QAccelPlot::Axis{&rig.plot};
    y2Axis->setLayoutSize(0.0);
    rig.plot.setY2Axis(y2Axis);
    y2Axis->setViewportRange(0.0, 10.0);
    setLimits(y2Axis, -1.0, 12.0);
    Rig::settle();
    const auto rect = rig.plot.plotRect();

    drag(rig.plot, rect.center(), {rect.center() + QPointF{0.0, rect.height()}});

    QCOMPARE_RANGE(rig.yAxis, 10.0, 20.0);
    QCOMPARE_RANGE(y2Axis, 2.0, 12.0);
}

void TestAxisLimits::boundChange_keepsTheViewportRangeInsideAgain()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 100.0);
    Rig::settle();
    const auto count = RangeCount{rig.xAxis};

    // As a bound bound to streaming data moves past the viewport range.
    rig.xAxis->limits()->setLowerBound(30.0);
    rig.xAxis->limits()->setLowerBound(40.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 40.0, 50.0);
    QCOMPARE(count.count(), 1);

    rig.xAxis->limits()->setUpperBound(45.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 40.0, 45.0);
}

void TestAxisLimits::clearingABound_freesThatEnd()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 0.0, 100.0);
    rig.xAxis->limits()->resetLowerBound();
    rig.xAxis->setViewportRange(-50.0, -40.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, -50.0, -40.0);

    rig.xAxis->limits()->setUpperBound(kNaN);
    rig.xAxis->setViewportRange(500.0, 600.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 500.0, 600.0);
}

void TestAxisLimits::equalBounds_pinTheRangeARescaleShows_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<qreal>("value");

    QTest::newRow("linear") << false << 5.0;
    QTest::newRow("linear zero") << false << 0.0;
    QTest::newRow("log") << true << 100.0;
}

void TestAxisLimits::equalBounds_pinTheRangeARescaleShows()
{
    QFETCH(const bool, logScale);
    QFETCH(const qreal, value);

    // The range a rescale shows for flat data at value.
    auto reference = QAccelPlot::Axis{};
    reference.setLogScale(logScale);
    reference.setDataRange(value, value);
    reference.rescaleToData();

    auto rig = Rig{};
    rig.xAxis->setLogScale(logScale);
    setLimits(rig.xAxis, value, value);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, reference.viewportMin(), reference.viewportMax());

    const auto rect = rig.plot.plotRect();
    drag(rig.plot, rect.center(), {rect.center() + QPointF{rect.width(), 0.0}});
    wheel(rig.plot, rect.center(), -kWheelStep);
    QCOMPARE_RANGE(rig.xAxis, reference.viewportMin(), reference.viewportMax());
}

void TestAxisLimits::invertedBounds_areIgnoredWithOneWarning()
{
    auto rig = Rig{};
    const auto warnings = InvertedLimitsWarnings{};
    rig.xAxis->limits()->setLowerBound(50.0);
    rig.xAxis->limits()->setUpperBound(20.0);
    QCOMPARE(warnings.count(), 1);
    // Still inverted: no second warning.
    rig.xAxis->limits()->setUpperBound(30.0);
    rig.xAxis->setViewportRange(-5.0, 5.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, -5.0, 5.0);
    QCOMPARE(warnings.count(), 1);

    rig.xAxis->limits()->setUpperBound(80.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 50.0, 60.0);

    // Each change into the inverted state warns once.
    rig.xAxis->limits()->setLowerBound(90.0);
    QCOMPARE(warnings.count(), 2);
}

void TestAxisLimits::reversedRange_keepsItsDirection()
{
    auto rig = Rig{};
    setLimits(rig.yAxis, 0.0, 100.0);

    rig.yAxis->setViewportRange(5.0, -5.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.yAxis, 10.0, 0.0);

    rig.yAxis->setViewportRange(150.0, -50.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.yAxis, 100.0, 0.0);

    // Dragging down on a reversed axis brings lower values into view.
    rig.yAxis->setViewportRange(20.0, 10.0);
    Rig::settle();
    const auto rect = rig.plot.plotRect();
    drag(rig.plot, rect.center(), {rect.center() + QPointF{0.0, 5.0 * rect.height()}});
    QCOMPARE_RANGE(rig.yAxis, 10.0, 0.0);
}

void TestAxisLimits::logScale_ignoresNonPositiveBounds()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, -10.0, 1000.0);
    rig.xAxis->setViewportRange(1.0, 10.0);
    rig.xAxis->setLogScale(true);
    rig.xAxis->setViewportRange(1e-3, 1e-1);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 1e-3, 1e-1);

    rig.xAxis->setViewportRange(1e3, 1e5);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 10.0, 1000.0);

    // Back on a linear scale, the lower bound takes effect again.
    rig.xAxis->setViewportRange(-30.0, -20.0);
    rig.xAxis->setLogScale(false);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, -10.0, 0.0);
}

void TestAxisLimits::logScale_keepsTheSpanInLogSpace()
{
    auto rig = Rig{};
    rig.xAxis->setViewportRange(1.0, 10.0);
    rig.xAxis->setLogScale(true);
    setLimits(rig.xAxis, 1.0, 1e6);

    rig.xAxis->setViewportRange(0.01, 1.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 1.0, 100.0);

    for (auto step = 0; step < 100; ++step) {
        wheel(rig.plot, rig.plot.plotRect().center(), -kWheelStep);
    }
    QCOMPARE_RANGE(rig.xAxis, 1.0, 1e6);
}

void TestAxisLimits::axisWithoutPlot_keepsItselfInside()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    axis.setViewportRange(0.0, 10.0);
    setLimits(&axis, -20.0, 30.0);

    axis.setViewportRange(-50.0, -45.0);
    QCOMPARE_RANGE(&axis, -50.0, -45.0);
    Rig::settle();
    QCOMPARE_RANGE(&axis, -20.0, -15.0);

    const auto count = RangeCount{&axis};
    const auto start = QPointF{axis.width() / 2.0, axis.height() / 2.0};
    drag(axis, start, {start - QPointF{9.0 * axis.width(), 0.0}});
    QCOMPARE_RANGE(&axis, 25.0, 30.0);
    QCOMPARE(count.count(), 1);

    axis.setDataRange(-100.0, 100.0);
    axis.rescaleToData();
    QCOMPARE_RANGE(&axis, -20.0, 30.0);
    QCOMPARE(count.count(), 2);

    axis.limits()->setUpperBound(0.0);
    Rig::settle();
    QCOMPARE_RANGE(&axis, -20.0, 0.0);
}

void TestAxisLimits::lockedGroupWheelOut_stopsWhenTheFirstAxisSpansItsLimits()
{
    // The 400 x 200 px plot area shows twice as many x units as y units at ratio 1, so y spans its limits first.
    auto rig = Rig{};
    lockRig(rig, {0.0, 20.0}, {0.0, 10.0});
    setLimits(rig.xAxis, 0.0, 100.0);
    setLimits(rig.yAxis, 0.0, 20.0);
    Rig::settle();

    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, rig.plot.plotRect().center(), -kWheelStep);
    }

    QCOMPARE_RANGE(rig.yAxis, 0.0, 20.0);
    QCOMPARE_NEAR(span(rig.xAxis), 40.0);
    QVERIFY(rig.xAxis->viewportMin() >= 0.0 && rig.xAxis->viewportMax() <= 100.0);
}

void TestAxisLimits::lockedGroupWheelOut_isIgnoredAtTheLimits_data()
{
    QTest::addColumn<QPointF>("cursor");

    // Positions in the plot area, as fractions of its size.
    QTest::newRow("center") << QPointF{0.5, 0.5};
    QTest::newRow("off center") << QPointF{0.31, 0.67};
    QTest::newRow("near a corner") << QPointF{0.93, 0.07};
}

void TestAxisLimits::lockedGroupWheelOut_isIgnoredAtTheLimits()
{
    QFETCH(const QPointF, cursor);

    // Bounds far from zero, where refitting x to y at its limits rounds.
    auto rig = Rig{};
    lockRig(rig, {12346.678, 12366.678}, {-987.4321, -977.4321});
    setLimits(rig.xAxis, 12300.123, 12400.789);
    setLimits(rig.yAxis, -990.1234, -970.9876);
    Rig::settle();
    const auto rect = rig.plot.plotRect();
    const auto pos = rect.topLeft() + QPointF{rect.width() * cursor.x(), rect.height() * cursor.y()};
    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, pos, -kWheelStep);
    }

    for (auto step = 0; step < 20; ++step) {
        QVERIFY(!wheel(rig.plot, pos, -kWheelStep));
        QVERIFY(!wheel(rig.plot, overAxis(rig.xAxis), -kWheelStep));
        QVERIFY(!wheel(rig.plot, overAxis(rig.yAxis), -kWheelStep));
    }
}

void TestAxisLimits::lockedGroupWheelOut_nearZero_isIgnoredAtTheLimits_data()
{
    QTest::addColumn<QSizeF>("size");
    QTest::addColumn<double>("xCenter");
    QTest::addColumn<double>("yCenter");
    QTest::addColumn<QPointF>("cursor");

    // Views whose x range moves by rounding on every step, because one of its bounds is small next to the span.
    QTest::newRow("339 x 319") << QSizeF{339.0, 319.0} << 3.6431470686971643 << 0.19376201666310622 << QPointF{0.72164067506942964, 0.85396893215735348};
    QTest::newRow("442 x 281") << QSizeF{442.0, 281.0} << 0.31266212958159123 << -0.053621021149327097 << QPointF{0.99801629688406013, 0.69759208960234387};
    QTest::newRow("313 x 188") << QSizeF{313.0, 188.0} << -4.5507675405133217 << 0.78185369426557205 << QPointF{0.82271797845393235, 0.12753685110019228};
}

void TestAxisLimits::lockedGroupWheelOut_nearZero_isIgnoredAtTheLimits()
{
    QFETCH(const QSizeF, size);
    QFETCH(const double, xCenter);
    QFETCH(const double, yCenter);
    QFETCH(const QPointF, cursor);

    auto rig = Rig{};
    rig.plot.setSize(size);
    lockRig(rig, {xCenter - 2.0, xCenter + 2.0}, {yCenter - 1.0, yCenter + 1.0});
    setLimits(rig.xAxis, -100.0, 100.0);
    setLimits(rig.yAxis, -5.0, 5.0);
    Rig::settle();
    const auto rect = rig.plot.plotRect();
    const auto pos = rect.topLeft() + QPointF{rect.width() * cursor.x(), rect.height() * cursor.y()};
    for (auto step = 0; step < 60; ++step) {
        wheel(rig.plot, pos, -kWheelStep);
    }
    QCOMPARE_RANGE(rig.yAxis, -5.0, 5.0);

    for (auto step = 0; step < 20; ++step) {
        QVERIFY(!wheel(rig.plot, pos, -kWheelStep));
    }
}

void TestAxisLimits::logScaleWheel_movingOnlyASmallBound_isAccepted()
{
    auto rig = Rig{};
    rig.xAxis->setLogScale(true);
    rig.xAxis->setViewportRange(1e-12, 1.0);
    // With the cursor at the upper bound, only the lower one moves, by far less than the linear span.
    const auto atUpperBound = QPointF{rig.plot.plotRect().right(), overAxis(rig.xAxis).y()};

    QVERIFY(wheel(rig.plot, atUpperBound, kWheelStep));

    QVERIFY(rig.xAxis->viewportMin() > 2e-12);
}

void TestAxisLimits::lockedGroupResize_fitsInsideTheLimits()
{
    auto rig = Rig{};
    lockRig(rig, {0.0, 40.0}, {0.0, 20.0});
    setLimits(rig.xAxis, 0.0, 40.0);
    setLimits(rig.yAxis, 0.0, 20.0);
    Rig::settle();

    // A square plot area would widen y to 40 units; y stops at its limits, so x shrinks around its center to match.
    rig.plot.setSize({440.0, 440.0});

    QCOMPARE_RANGE(rig.xAxis, 10.0, 30.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 20.0);
}

void TestAxisLimits::lockedGroupRescale_fitsInsideTheLimits()
{
    auto rig = Rig{};
    lockRig(rig, {5.0, 15.0}, {0.0, 5.0});
    setLimits(rig.xAxis, 0.0, 20.0);
    setLimits(rig.yAxis, 0.0, 20.0);
    Rig::settle();
    rig.xAxis->setDataRange(-5.0, 50.0);
    rig.yAxis->setDataRange(-5.0, 50.0);
    const auto xCount = RangeCount{rig.xAxis};
    const auto yCount = RangeCount{rig.yAxis};

    // x spans its limits first; both ranges shrink around the data's center, then shift inside the limits.
    rig.plot.rescaleAllAxes();

    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
    QCOMPARE_RANGE(rig.yAxis, 10.0, 20.0);
    QCOMPARE(xCount.count(), 1);
    QCOMPARE(yCount.count(), 1);
}

void TestAxisLimits::lockedGroupRectangleZoom_fitsInsideTheLimits()
{
    // Square limits on a 400 x 200 px plot area: fully zoomed out, x spans its limits and y shows half of them.
    auto rig = Rig{};
    lockRig(rig, {0.0, 10.0}, {0.0, 5.0});
    setLimits(rig.xAxis, 0.0, 10.0);
    setLimits(rig.yAxis, 0.0, 10.0);
    Rig::settle();
    const auto rect = rig.plot.plotRect();

    // The tall rectangle widens x around its center to [-2, 8], which shifts inside the limits.
    QVERIFY(rig.plot.zoomToRect(QRectF{QPointF{rig.pixelX(2.0), rect.top()}, QPointF{rig.pixelX(4.0), rect.bottom()}}));

    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 5.0);
}

void TestAxisLimits::lockedGroupResizedBack_restoresTheView()
{
    auto rig = Rig{};
    lockRig(rig, {0.0, 10.0}, {0.0, 10.0});
    setLimits(rig.xAxis, 0.0, 12.0);
    Rig::settle();
    // x would need 20 units at 400 x 200 px, so both ranges shrink to what its limits allow.
    QCOMPARE_RANGE(rig.xAxis, 0.0, 12.0);
    QCOMPARE_RANGE(rig.yAxis, 2.0, 8.0);

    rig.plot.setSize({240.0, 240.0});
    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
    rig.plot.setSize({440.0, 240.0});

    QCOMPARE_RANGE(rig.xAxis, 0.0, 12.0);
    QCOMPARE_RANGE(rig.yAxis, 2.0, 8.0);
}

void TestAxisLimits::lockedGroupZoomedAtItsLimits_isKeptByResizes()
{
    auto rig = Rig{};
    lockRig(rig, {0.0, 10.0}, {0.0, 10.0});
    setLimits(rig.xAxis, 0.0, 12.0);
    Rig::settle();

    // From 12 x 6 units, which show less of y than the 10 units requested.
    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);
    QCOMPARE_RANGE(rig.xAxis, 0.6, 11.4);
    QCOMPARE_RANGE(rig.yAxis, 2.3, 7.7);
    rig.plot.setSize({240.0, 240.0});
    rig.plot.setSize({440.0, 240.0});

    QCOMPARE_RANGE(rig.xAxis, 0.6, 11.4);
    QCOMPARE_RANGE(rig.yAxis, 2.3, 7.7);
}

void TestAxisLimits::lockedGroupPannedAgainstItsLimits_isKeptByResizes()
{
    auto rig = Rig{};
    lockRig(rig, {4.0, 10.0}, {0.0, 10.0});
    setLimits(rig.xAxis, 0.0, 30.0);
    Rig::settle();
    // 20 units around 7 would start at -3.
    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
    const auto from = rig.plot.plotRect().center();

    // 100 px are 5 units, of which x can't move any; then x moves up by 2 units.
    drag(rig.plot, from, {from + QPointF{100.0, 0.0}});
    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
    drag(rig.plot, from, {from - QPointF{40.0, 0.0}});
    QCOMPARE_RANGE(rig.xAxis, 2.0, 22.0);
    rig.plot.setSize({240.0, 240.0});
    rig.plot.setSize({440.0, 240.0});

    QCOMPARE_RANGE(rig.xAxis, 2.0, 22.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
}

void TestAxisLimits::lockedGroupZoomedOutAtItsLimits_keepsTheRequest()
{
    auto rig = Rig{};
    lockRig(rig, {0.0, 10.0}, {0.0, 10.0});
    setLimits(rig.xAxis, 0.0, 12.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.yAxis, 2.0, 8.0);
    const auto area = rig.plot.plotRect();

    // x already spans its limits, so the view stays.
    for (auto i = 1; i < 20; ++i) {
        wheel(rig.plot, area.topLeft() + QPointF{area.width() * i / 23.0, area.height() * i / 21.0}, -kWheelStep);
    }
    QCOMPARE_RANGE(rig.yAxis, 2.0, 8.0);
    // A plot area of 240 x 200 pixels, where the 10 units that y requests need all of x's limits.
    rig.plot.setSize({280.0, 240.0});

    QCOMPARE_RANGE(rig.xAxis, 0.0, 12.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
}

void TestAxisLimits::lockedGroupWithRelaxedLimits_showsTheRequest()
{
    auto rig = Rig{};
    lockRig(rig, {0.0, 10.0}, {0.0, 10.0});
    setLimits(rig.xAxis, 0.0, 12.0);
    Rig::settle();

    rig.xAxis->limits()->setUpperBound(30.0);
    Rig::settle();

    QCOMPARE_RANGE(rig.xAxis, 0.0, 20.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
}

void TestAxisLimits::minSpan_isUnsetByDefault()
{
    auto axis = QAccelPlot::Axis{};
    QVERIFY(std::isnan(axis.limits()->minSpan()));
}

void TestAxisLimits::minSpan_setResetAndNotify()
{
    auto axis = QAccelPlot::Axis{};
    auto* limits = axis.limits();
    auto spy = QSignalSpy{limits, &QAccelPlot::AxisLimits::minSpanChanged};

    limits->setMinSpan(2.5);
    limits->setMinSpan(2.5);
    QCOMPARE(limits->minSpan(), 2.5);
    QCOMPARE(spy.count(), 1);

    limits->setMinSpan(0.0);
    QCOMPARE(limits->minSpan(), 0.0);
    QCOMPARE(spy.count(), 2);

    const auto* meta = limits->metaObject();
    const auto property = meta->property(meta->indexOfProperty("minSpan"));
    QVERIFY(property.isResettable());
    QVERIFY(property.reset(limits));
    QVERIFY(std::isnan(limits->minSpan()));
    QCOMPARE(spy.count(), 3);

    limits->setMinSpan(1.0);
    limits->setMinSpan(kNaN);
    QVERIFY(std::isnan(limits->minSpan()));
    limits->resetMinSpan();
    QCOMPARE(spy.count(), 5);
}

void TestAxisLimits::minSpan_rejectsNegativeAndInfinity()
{
    auto axis = QAccelPlot::Axis{};
    auto* limits = axis.limits();
    limits->setMinSpan(3.0);
    auto spy = QSignalSpy{limits, &QAccelPlot::AxisLimits::minSpanChanged};

    for (const auto value : {-1.0, kInf, -kInf}) {
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("minSpan must be zero or positive and finite")});
        limits->setMinSpan(value);
    }

    QCOMPARE(limits->minSpan(), 3.0);
    QCOMPARE(spy.count(), 0);
}

void TestAxisLimits::minSpan_rangeFromCode_widensAroundItsCenter()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(4.0);

    rig.xAxis->setViewportRange(5.0, 6.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 3.5, 7.5);

    // Wide enough already: unchanged.
    rig.xAxis->setViewportRange(1.0, 6.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 1.0, 6.0);

    rig.xAxis->limits()->setMinSpan(0.0);
    rig.xAxis->setViewportRange(5.0, 5.5);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 5.0, 5.5);
}

void TestAxisLimits::minSpan_wheelIn_stopsAtMinSpanKeepingTheCursorValue()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(0.7);
    rig.yAxis->limits()->setMinSpan(1.3);
    const auto rect = rig.plot.plotRect();
    const auto cursor = rect.topLeft() + QPointF{rect.width() * 0.3, rect.height() * 0.6};
    const auto xValue = valueAtX(rig, cursor);
    const auto yValue = valueAtY(rig, cursor);

    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, cursor, kWheelStep);
    }

    QCOMPARE_NEAR(span(rig.xAxis), 0.7);
    QCOMPARE_NEAR(span(rig.yAxis), 1.3);
    QCOMPARE_NEAR(valueAtX(rig, cursor), xValue);
    QCOMPARE_NEAR(valueAtY(rig, cursor), yValue);
}

void TestAxisLimits::minSpan_crossingWheelStep_landsOnMinSpan()
{
    auto rig = Rig{};
    // One step zooms [0, 10] in to a span of 9.
    rig.xAxis->limits()->setMinSpan(9.5);
    const auto rect = rig.plot.plotRect();
    const auto cursor = rect.topLeft() + QPointF{rect.width() * 0.2, rect.height() * 0.5};
    const auto xValue = valueAtX(rig, cursor);

    QVERIFY(wheel(rig.plot, cursor, kWheelStep));

    QCOMPARE_NEAR(span(rig.xAxis), 9.5);
    QCOMPARE_NEAR(valueAtX(rig, cursor), xValue);
    QCOMPARE_NEAR(span(rig.yAxis), 9.0);
}

void TestAxisLimits::minSpan_wheelInAtMinSpan_changesNothing_data()
{
    QTest::addColumn<bool>("logScale");

    QTest::newRow("linear") << false;
    QTest::newRow("log") << true;
}

void TestAxisLimits::minSpan_wheelInAtMinSpan_changesNothing()
{
    QFETCH(const bool, logScale);

    // Far from zero, where rounding in the widening would otherwise move the range a little on each step.
    auto rig = Rig{};
    rig.xAxis->setViewportRange(12346.678, 12356.678);
    rig.xAxis->setLogScale(logScale);
    rig.yAxis->setViewportRange(-98765.4321, -98755.4321);
    rig.xAxis->limits()->setMinSpan(0.1518641394);
    rig.yAxis->limits()->setMinSpan(0.0456);
    Rig::settle();
    const auto rect = rig.plot.plotRect();
    const auto cursor = rect.topLeft() + QPointF{rect.width() * 0.1, rect.height() * 0.71};
    for (auto step = 0; step < 150; ++step) {
        wheel(rig.plot, cursor, kWheelStep);
    }
    const auto x = QAccelPlot::Range{rig.xAxis->viewportMin(), rig.xAxis->viewportMax()};
    const auto y = QAccelPlot::Range{rig.yAxis->viewportMin(), rig.yAxis->viewportMax()};
    const auto xCount = RangeCount{rig.xAxis};
    const auto yCount = RangeCount{rig.yAxis};

    for (auto step = 0; step < 20; ++step) {
        QVERIFY(!wheel(rig.plot, cursor, kWheelStep));
        QVERIFY(!wheel(rig.plot, overAxis(rig.xAxis), kWheelStep));
    }
    Rig::settle();

    QCOMPARE(rig.xAxis->viewportMin(), x.min);
    QCOMPARE(rig.xAxis->viewportMax(), x.max);
    QCOMPARE(rig.yAxis->viewportMin(), y.min);
    QCOMPARE(rig.yAxis->viewportMax(), y.max);
    QCOMPARE(xCount.count(), 0);
    QCOMPARE(yCount.count(), 0);
}

void TestAxisLimits::minSpan_wheelOverAxis_stopsAtMinSpanKeepingTheCursorValue()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(0.7);
    const auto cursor = overAxis(rig.xAxis) + QPointF{rig.xAxis->width() * 0.3, 0.0};
    const auto valueOverAxis = [&rig, &cursor]() { return rig.xAxis->pixelToCoord(cursor.x() - rig.xAxis->x(), rig.xAxis->width()); };
    const auto xValue = valueOverAxis();

    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, cursor, kWheelStep);
    }

    QCOMPARE_NEAR(span(rig.xAxis), 0.7);
    QCOMPARE_NEAR(valueOverAxis(), xValue);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
}

void TestAxisLimits::minSpan_rectangleZoom_widensAroundTheRectangleCenter()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(3.0);
    const auto rect = rig.plot.plotRect();

    QVERIFY(rig.plot.zoomToRect(QRectF{QPointF{rig.pixelX(4.0), rect.top()}, QPointF{rig.pixelX(5.0), rect.bottom()}}));

    QCOMPARE_RANGE(rig.xAxis, 3.0, 6.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 10.0);
}

void TestAxisLimits::minSpan_rescaleOfFlatData_widensAroundTheData()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(4.0);
    rig.xAxis->setDataRange(5.0, 5.0);
    rig.yAxis->setDataRange(0.0, 10.0);

    rig.xAxis->rescaleToData();
    QCOMPARE_RANGE(rig.xAxis, 3.0, 7.0);

    rig.xAxis->setViewportRange(0.0, 10.0);
    Rig::settle();
    rig.plot.rescaleAllAxes();
    QCOMPARE_RANGE(rig.xAxis, 3.0, 7.0);

    rig.xAxis->setViewportRange(0.0, 10.0);
    Rig::settle();
    doubleClick(rig.plot, rig.plot.plotRect().center());
    QCOMPARE_RANGE(rig.xAxis, 3.0, 7.0);

    rig.xAxis->setAutoRescale(true);
    rig.xAxis->setDataRange(20.0, 21.0);
    QCOMPARE_RANGE(rig.xAxis, 18.5, 22.5);
}

void TestAxisLimits::minSpan_rangeAndLimits_sameResultInEitherOrder()
{
    // A viewport range narrower than minSpan near the lower bound: widened to [-7, 13], then shifted inside.
    auto limitsFirst = Rig{};
    setLimits(limitsFirst.xAxis, 0.0, 100.0);
    limitsFirst.xAxis->limits()->setMinSpan(20.0);
    limitsFirst.xAxis->setViewportMin(2.0);
    limitsFirst.xAxis->setViewportMax(4.0);
    Rig::settle();

    auto rangeFirst = Rig{};
    rangeFirst.xAxis->setViewportMin(2.0);
    rangeFirst.xAxis->setViewportMax(4.0);
    rangeFirst.xAxis->limits()->setMinSpan(20.0);
    setLimits(rangeFirst.xAxis, 0.0, 100.0);
    Rig::settle();

    QCOMPARE_RANGE(limitsFirst.xAxis, 0.0, 20.0);
    QCOMPARE_RANGE(rangeFirst.xAxis, 0.0, 20.0);
}

void TestAxisLimits::minSpan_change_widensTheViewportRangeAgain()
{
    auto rig = Rig{};
    rig.xAxis->setViewportRange(4.0, 6.0);
    Rig::settle();
    const auto count = RangeCount{rig.xAxis};

    // As a minSpan bound to streaming data grows past the viewport range's span.
    rig.xAxis->limits()->setMinSpan(1.0);
    rig.xAxis->limits()->setMinSpan(4.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 3.0, 7.0);
    QCOMPARE(count.count(), 1);

    // Unsetting it frees zooming in again.
    rig.xAxis->limits()->resetMinSpan();
    rig.xAxis->setViewportRange(5.0, 5.5);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 5.0, 5.5);
}

void TestAxisLimits::minSpan_largerThanTheLimits_showsTheLimits()
{
    auto rig = Rig{};
    setLimits(rig.xAxis, 2.0, 5.0);
    rig.xAxis->limits()->setMinSpan(20.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 2.0, 5.0);

    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);
    QCOMPARE_RANGE(rig.xAxis, 2.0, 5.0);

    // Equal bounds keep the pinned range.
    auto reference = QAccelPlot::Axis{};
    reference.setDataRange(3.0, 3.0);
    reference.rescaleToData();
    setLimits(rig.xAxis, 3.0, 3.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, reference.viewportMin(), reference.viewportMax());

    // On a log scale too, even where the widened range would fit the limits in log10 space.
    setLimits(rig.xAxis, 1.0, 10.0);
    rig.xAxis->setLogScale(true);
    rig.xAxis->setViewportRange(100.0, 101.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 1.0, 10.0);
}

void TestAxisLimits::minSpan_reversedRange_keepsItsDirection()
{
    auto rig = Rig{};
    rig.yAxis->limits()->setMinSpan(4.0);

    rig.yAxis->setViewportRange(6.0, 5.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.yAxis, 7.5, 3.5);

    setLimits(rig.yAxis, 0.0, 100.0);
    rig.yAxis->setViewportRange(1.0, 0.5);
    Rig::settle();
    QCOMPARE_RANGE(rig.yAxis, 4.0, 0.0);
}

void TestAxisLimits::minSpan_logScale_widensAroundTheCenterInLogSpace()
{
    auto rig = Rig{};
    rig.xAxis->setViewportRange(1.0, 10.0);
    rig.xAxis->setLogScale(true);
    rig.xAxis->limits()->setMinSpan(100.0);

    // Max minus min is 100 and the geometric center stays at sqrt(10 * 20).
    rig.xAxis->setViewportRange(10.0, 20.0);
    Rig::settle();
    const auto expectedMin = (-100.0 + std::sqrt(100.0 * 100.0 + 4.0 * 200.0)) / 2.0;
    QCOMPARE_RANGE(rig.xAxis, expectedMin, expectedMin + 100.0);
}

void TestAxisLimits::minSpan_logScalePanTowardSmallerValues_widens()
{
    auto rig = Rig{};
    rig.xAxis->setViewportRange(1.0, 10.0);
    rig.xAxis->setLogScale(true);
    rig.xAxis->limits()->setMinSpan(10.0);
    rig.xAxis->setViewportRange(10.0, 20.0);
    Rig::settle();
    const auto rect = rig.plot.plotRect();

    // Half a plot width brings smaller values into view; the same range in log10 space spans less than 10.
    drag(rig.plot, rect.center(), {rect.center() + QPointF{rect.width() / 2.0, 0.0}});

    QVERIFY(rig.xAxis->viewportMin() < 10.0);
    QVERIFY(rig.xAxis->viewportMin() > 0.0);
    QCOMPARE_NEAR(span(rig.xAxis), 10.0);

    // Near the upper bound, a range shifted down in log10 space still spans minSpan.
    setLimits(rig.xAxis, 1.0, 100.0);
    rig.xAxis->setViewportRange(95.0, 105.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 90.0, 100.0);
}

void TestAxisLimits::minSpan_appliesWithInteractionsOff()
{
    auto rig = Rig{};
    rig.xAxis->setInteractions(QAccelPlot::InteractionNS::Interactions{});
    rig.xAxis->limits()->setMinSpan(4.0);

    rig.xAxis->setViewportRange(5.0, 6.0);
    Rig::settle();
    QCOMPARE_RANGE(rig.xAxis, 3.5, 7.5);
}

void TestAxisLimits::minSpan_gestures_updateEachViewportOnce()
{
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(9.5);
    rig.yAxis->limits()->setMinSpan(9.5);
    const auto rect = rig.plot.plotRect();
    const auto xCount = RangeCount{rig.xAxis};
    const auto yCount = RangeCount{rig.yAxis};

    wheel(rig.plot, rect.center() + QPointF{30.0, 20.0}, kWheelStep);
    QCOMPARE(xCount.count(), 1);
    QCOMPARE(yCount.count(), 1);

    QVERIFY(rig.plot.zoomToRect(QRectF{rect.topLeft(), rect.size() / 4.0}));
    QCOMPARE(xCount.count(), 2);
    QCOMPARE(yCount.count(), 2);

    Rig::settle();
    QCOMPARE(xCount.count(), 2);
    QCOMPARE(yCount.count(), 2);
}

void TestAxisLimits::minSpan_secondaryAxis_isIndependent()
{
    auto rig = Rig{};
    auto* y2Axis = new QAccelPlot::Axis{&rig.plot};
    y2Axis->setLayoutSize(0.0);
    rig.plot.setY2Axis(y2Axis);
    y2Axis->limits()->setMinSpan(6.0);

    rig.yAxis->setViewportRange(5.0, 6.0);
    y2Axis->setViewportRange(5.0, 6.0);
    Rig::settle();

    QCOMPARE_RANGE(rig.yAxis, 5.0, 6.0);
    QCOMPARE_RANGE(y2Axis, 2.5, 8.5);
}

void TestAxisLimits::minSpan_axisWithoutPlot_widensItself()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    axis.setViewportRange(0.0, 10.0);
    axis.limits()->setMinSpan(4.0);
    Rig::settle();
    const auto count = RangeCount{&axis};

    axis.setViewportRange(5.0, 6.0);
    QCOMPARE_RANGE(&axis, 5.0, 6.0);
    Rig::settle();
    QCOMPARE_RANGE(&axis, 3.5, 7.5);
    QCOMPARE(count.count(), 2);

    axis.limits()->setMinSpan(6.0);
    Rig::settle();
    QCOMPARE_RANGE(&axis, 2.5, 8.5);
}

void TestAxisLimits::minSpan_lockedGroupWheelIn_stopsAtTheFirstAxisMinSpan()
{
    // The 400 x 200 px plot area shows twice as many x units as y units at ratio 1, so y reaches its minSpan first.
    auto rig = Rig{};
    lockRig(rig, {0.0, 20.0}, {0.0, 10.0});
    rig.xAxis->limits()->setMinSpan(2.0);
    rig.yAxis->limits()->setMinSpan(3.0);
    Rig::settle();
    const auto rect = rig.plot.plotRect();
    const auto cursor = rect.topLeft() + QPointF{rect.width() * 0.3, rect.height() * 0.6};
    const auto xValue = valueAtX(rig, cursor);
    const auto yValue = valueAtY(rig, cursor);

    for (auto step = 0; step < 40; ++step) {
        wheel(rig.plot, cursor, kWheelStep);
    }

    QCOMPARE_NEAR(span(rig.yAxis), 3.0);
    QCOMPARE_NEAR(span(rig.xAxis), 6.0);
    QCOMPARE_NEAR(valueAtX(rig, cursor), xValue);
    QCOMPARE_NEAR(valueAtY(rig, cursor), yValue);

    const auto count = RangeCount{rig.xAxis};
    QVERIFY(!wheel(rig.plot, cursor, kWheelStep));
    QCOMPARE(count.count(), 0);
}

void TestAxisLimits::minSpan_lockedGroup_boundsWinOverAnotherAxisMinSpan()
{
    auto rig = Rig{};
    lockRig(rig, {0.0, 10.0}, {0.0, 5.0});
    setLimits(rig.xAxis, 0.0, 10.0);
    // y at 8 units would need x at 16, beyond its limits: the group fits them and y stays narrower than minSpan.
    rig.yAxis->limits()->setMinSpan(8.0);
    Rig::settle();

    QCOMPARE_RANGE(rig.xAxis, 0.0, 10.0);
    QCOMPARE_RANGE(rig.yAxis, 0.0, 5.0);
}

void TestAxisLimits::minSpan_aspectAxisToggled_holdsTheRatioAtMinSpan()
{
    // The 400 x 200 px plot area shows twice as many x units as y units at ratio 1.
    auto rig = Rig{};
    rig.xAxis->limits()->setMinSpan(2.0);
    rig.yAxis->limits()->setMinSpan(3.0);
    rig.xAxis->setViewportRange(0.0, 1.0);
    rig.yAxis->setViewportRange(0.0, 1.0);
    Rig::settle();
    QCOMPARE_NEAR(span(rig.xAxis), 2.0);
    QCOMPARE_NEAR(span(rig.yAxis), 3.0);

    for (auto pass = 0; pass < 2; ++pass) {
        rig.yAxis->setAspectAxis(rig.xAxis);
        Rig::settle();
        QCOMPARE_NEAR(span(rig.yAxis), 3.0);
        QCOMPARE_NEAR(span(rig.xAxis), 6.0);

        rig.xAxis->setViewportRange(0.0, 1.0);
        rig.yAxis->setViewportRange(0.0, 0.5);
        Rig::settle();
        QCOMPARE_NEAR(span(rig.yAxis), 3.0);
        QCOMPARE_NEAR(span(rig.xAxis), 6.0);

        rig.yAxis->setAspectAxis(nullptr);
        rig.xAxis->setViewportRange(0.0, 1.0);
        rig.yAxis->setViewportRange(0.0, 1.0);
        Rig::settle();
        QCOMPARE_NEAR(span(rig.xAxis), 2.0);
        QCOMPARE_NEAR(span(rig.yAxis), 3.0);
    }
}

QTEST_MAIN(TestAxisLimits)
#include "tst_axis_limits.moc"
