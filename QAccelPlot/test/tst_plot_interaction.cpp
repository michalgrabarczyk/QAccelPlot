//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/inspection/PlotInspector.hpp"

#include <QHoverEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPointer>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>
#include <memory>

namespace {

class TestablePlot final : public QAccelPlot::PlotView {
public:
    using QAccelPlot::PlotView::hoverEnterEvent;
    using QAccelPlot::PlotView::hoverLeaveEvent;
    using QAccelPlot::PlotView::hoverMoveEvent;
    using QAccelPlot::PlotView::keyPressEvent;
    using QAccelPlot::PlotView::mouseDoubleClickEvent;
    using QAccelPlot::PlotView::mouseMoveEvent;
    using QAccelPlot::PlotView::mousePressEvent;
    using QAccelPlot::PlotView::mouseReleaseEvent;
    using QAccelPlot::PlotView::mouseUngrabEvent;
    using QAccelPlot::PlotView::wheelEvent;
};

class TestableAxis final : public QAccelPlot::Axis {
public:
    using Axis::Axis;
    using Axis::keyPressEvent;
    using Axis::mouseDoubleClickEvent;
    using Axis::mouseMoveEvent;
    using Axis::mousePressEvent;
    using Axis::mouseReleaseEvent;
};

constexpr auto kWheelStep = 120;
constexpr auto kWheelIntervalMs = quint64{20};
constexpr auto kTolerance = 1e-9;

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

void drag(TestablePlot& plot, const QPointF& from, const QPointF& to)
{
    auto press = mouseEvent(QEvent::MouseButtonPress, from, Qt::LeftButton, Qt::LeftButton);
    plot.mousePressEvent(&press);
    auto move = mouseEvent(QEvent::MouseMove, to, Qt::NoButton, Qt::LeftButton);
    plot.mouseMoveEvent(&move);
    auto release = mouseEvent(QEvent::MouseButtonRelease, to, Qt::LeftButton, Qt::NoButton);
    plot.mouseReleaseEvent(&release);
}

void drag(TestableAxis& axis, const QPointF& from, const QPointF& to)
{
    auto press = mouseEvent(QEvent::MouseButtonPress, from, Qt::LeftButton, Qt::LeftButton);
    axis.mousePressEvent(&press);
    auto move = mouseEvent(QEvent::MouseMove, to, Qt::NoButton, Qt::LeftButton);
    axis.mouseMoveEvent(&move);
    auto release = mouseEvent(QEvent::MouseButtonRelease, to, Qt::LeftButton, Qt::NoButton);
    axis.mouseReleaseEvent(&release);
}

void setViewport(QAccelPlot::Axis* axis, const qreal min, const qreal max)
{
    axis->setViewportMin(min);
    axis->setViewportMax(max);
}

bool fuzzyEqual(const qreal actual, const qreal expected)
{
    return std::abs(actual - expected) <= kTolerance * std::max(1.0, std::abs(expected));
}

QPointF cursorPixel(const QAccelPlot::PlotInspector& inspector)
{
    return {inspector.cursorPixelX(), inspector.cursorPixelY()};
}

// Records the viewport (min, max) that each rangeChanged() emission exposes.
class RangeRecorder {
public:
    explicit RangeRecorder(QAccelPlot::Axis* axis)
        : axis_{axis}
    {
        QObject::connect(axis, &QAccelPlot::Axis::rangeChanged, &context_, [this] { ranges_.append({axis_->viewportMin(), axis_->viewportMax()}); });
    }

    QList<QPointF> ranges() const
    {
        return ranges_;
    }

    QList<QPointF> finalRangeOnly() const
    {
        return {{axis_->viewportMin(), axis_->viewportMax()}};
    }

private:
    QAccelPlot::Axis* axis_;
    QObject context_;
    QList<QPointF> ranges_;
};

} // namespace

#define QCOMPARE_NEAR(actual, expected)                                                                                                                        \
    QVERIFY2(fuzzyEqual((actual), (expected)), qPrintable(QStringLiteral("actual %1, expected %2").arg(actual, 0, 'g', 17).arg(expected, 0, 'g', 17)))

class TestPlotInteraction : public QObject {
    Q_OBJECT

private slots:
    void wheelMagnitudeIsIndependentOfEventCount_data();
    void wheelMagnitudeIsIndependentOfEventCount();
    void wheelInPlotArea_zoomsAroundCursor();
    void wheelOut_undoesWheelIn();
    void wheelOverAxis_zoomsOnlyThatAxis();
    void wheelOutsidePlotAndAxes_isIgnored();
    void wheelOnLogAxis_zoomsInLogSpace();
    void wheelOutOnLogAxis_keepsAUsableViewport();
    void zoomScaleFactor_extremesStillZoom_data();
    void zoomScaleFactor_extremesStillZoom();
    void zoomScaleFactor_nanIsIgnored();
    void dragInPlotArea_pansAllAxes();
    void dragOnLogAxis_pansInLogSpace();
    void wheel_updatesEachViewportOnce();
    void dragPastSpan_updatesEachViewportOnce();
    void axisDragPastSpan_updatesViewportOnce();
    void zoomToRect_updatesEachViewportOnce();
    void acceptedPressDoesNotStartDrag();
    void doubleClick_rescalesAxesToData();
    void doubleClick_keepsViewportOfAxisWithoutData();
    void doubleClick_keepsReversedAxisReversed();
    void acceptedDoubleClickDoesNotRescale();
    void rescaleAllAxes_fitsEveryAxisToData();
    void rescaleAllAxes_keepsReversedAxisReversed();

    void axisZoomScaleFactor_clamps();
    void axisDrag_pansViewport();
    void axisDrag_verticalIsInverted();
    void axisDrag_zeroSizeAxisIsIgnored();
    void axisRightButton_doesNotStartDrag();
    void axisKeyL_togglesLogScale();
    void axisDoubleClick_emitsSignal();
    void axisDoubleClick_rescalesToData();
    void axisDoubleClick_keepsViewportWithoutData();
    void axisDoubleClick_outsidePlotKeepsViewport();
    void acceptedAxisDoubleClickDoesNotRescale();
    void axisDoubleClick_eachEventStartsUnaccepted();
    void axisInteractions_defaultToAll();
    void axisInteractions_acceptFlagExpressionsFromQml();
    void axisDragWithoutPan_keepsViewport();
    void axisDrag_clearingPanStopsAtNextMove();
    void wheelOverAxisWithoutZoom_isIgnoredAndKeepsEveryViewport_data();
    void wheelOverAxisWithoutZoom_isIgnoredAndKeepsEveryViewport();
    void wheelOverFixedPlot_scrollsTheFlickableAroundIt_data();
    void wheelOverFixedPlot_scrollsTheFlickableAroundIt();
    void wheelOverAxisWithoutPan_stillZoomsAroundCursor();
    void axisDoubleClickWithoutRescale_emitsSignalAndKeepsEveryViewport();
    void plotDrag_pansOnlyAxesWithPan();
    void plotDragWithoutPan_changesNothingAndStillEmitsSignals();
    void plotDrag_clearingPanStopsThatAxisAtNextMove();
    void plotWheel_zoomsOnlyAxesWithZoom();
    void plotDoubleClick_rescalesOnlyAxesWithRescale();
    void acceptedPlotDoubleClick_rescalesNoAxisWithRescale();
    void rangeSettersFromCode_ignoreInteractions();
    void keyPress_isForwardedToAxisUnderPointer();
    void keyPress_followsWindowHoverOverAxes();
    void wheelAndKeys_targetTheSameAxisWhereTwoOverlap();

    void pointer_followsHoverUntilItLeaves();
    void pointer_staysAtTouchAfterRelease();
    void escapeAndGrabLoss_areReported();

    void plotMouseEvent_eachEventStartsUnaccepted();
    void plotMouseEvent_outlivesTheSignal();
};

void TestPlotInteraction::wheelMagnitudeIsIndependentOfEventCount_data()
{
    QTest::addColumn<int>("delta");
    QTest::addColumn<bool>("logarithmic");
    QTest::addColumn<bool>("overAxis");
    for (const auto delta : {120, -120, 480, -480}) {
        for (const auto logarithmic : {false, true}) {
            for (const auto overAxis : {false, true}) {
                QTest::newRow(qPrintable(QStringLiteral("%1-log%2-axis%3").arg(delta).arg(logarithmic).arg(overAxis))) << delta << logarithmic << overAxis;
            }
        }
    }
}

void TestPlotInteraction::wheelMagnitudeIsIndependentOfEventCount()
{
    QFETCH(const int, delta);
    QFETCH(const bool, logarithmic);
    QFETCH(const bool, overAxis);
    auto plot = TestablePlot{};
    plot.setSize({400, 300});
    auto axis = QAccelPlot::Axis{};
    plot.setXAxis(&axis);
    axis.setLogScale(logarithmic);
    setViewport(&axis, 1.0, 1000.0);
    const auto cursor = overAxis ? axis.position() + QPointF{axis.width() / 2, axis.height() / 2} : plot.plotRect().center();
    wheel(plot, cursor, delta);
    const auto minimum = axis.viewportMin();
    const auto maximum = axis.viewportMax();
    setViewport(&axis, 1.0, 1000.0);
    for (auto event = 0; event < 4; ++event) {
        wheel(plot, cursor, delta / 4);
    }
    QCOMPARE_NEAR(axis.viewportMin(), minimum);
    QCOMPARE_NEAR(axis.viewportMax(), maximum);
}

void TestPlotInteraction::wheelInPlotArea_zoomsAroundCursor()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);

    const auto rect = plot.plotRect();
    const auto cursor = QPointF{rect.x() + rect.width() * 0.25, rect.y() + rect.height() * 0.75};
    const auto xUnderCursor = plot.pixelToDataX(cursor.x());
    const auto yUnderCursor = plot.pixelToDataY(cursor.y());

    wheel(plot, cursor, kWheelStep);

    QCOMPARE_NEAR(xAxis->viewportMax() - xAxis->viewportMin(), 90.0);
    QCOMPARE_NEAR(yAxis->viewportMax() - yAxis->viewportMin(), 9.0);
    QCOMPARE_NEAR(plot.pixelToDataX(cursor.x()), xUnderCursor);
    QCOMPARE_NEAR(plot.pixelToDataY(cursor.y()), yUnderCursor);
}

void TestPlotInteraction::wheelOut_undoesWheelIn()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, -20.0, 80.0);

    const auto rect = plot.plotRect();
    const auto cursor = QPointF{rect.x() + rect.width() * 0.6, rect.center().y()};
    wheel(plot, cursor, kWheelStep);
    wheel(plot, cursor, -kWheelStep);

    QCOMPARE_NEAR(xAxis->viewportMin(), -20.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 80.0);
}

void TestPlotInteraction::wheelOverAxis_zoomsOnlyThatAxis()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);

    const auto overYAxis = QPointF{yAxis->x() + yAxis->width() / 4.0, yAxis->y() + yAxis->height() / 2.0};
    QVERIFY(!plot.plotRect().contains(overYAxis));
    QVERIFY(wheel(plot, overYAxis, kWheelStep));

    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
    QCOMPARE_NEAR(yAxis->viewportMax() - yAxis->viewportMin(), 9.0);
}

void TestPlotInteraction::wheelOutsidePlotAndAxes_isIgnored()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    plot.setPadding(20.0);
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);

    auto event = QWheelEvent{QPointF{2.0, 2.0}, QPointF{2.0, 2.0}, QPoint{}, QPoint{0, kWheelStep}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
    plot.wheelEvent(&event);

    QVERIFY(!event.isAccepted());
    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
}

void TestPlotInteraction::wheelOnLogAxis_zoomsInLogSpace()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 1.0, 1e4);
    xAxis->setLogScale(true);

    const auto rect = plot.plotRect();
    const auto cursor = QPointF{rect.x() + rect.width() * 0.5, rect.center().y()};
    wheel(plot, cursor, kWheelStep);

    const auto logMin = std::log10(xAxis->viewportMin());
    const auto logMax = std::log10(xAxis->viewportMax());
    QCOMPARE_NEAR(logMax - logMin, 4.0 * 0.9);
    QCOMPARE_NEAR((logMin + logMax) / 2.0, 2.0);
}

void TestPlotInteraction::wheelOutOnLogAxis_keepsAUsableViewport()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 1.0, 1e3);
    xAxis->setLogScale(true);

    // Each step widens the viewport by a ninth, so 100 steps ask for far more decades than a double has.
    const auto rect = plot.plotRect();
    const auto cursor = QPointF{rect.x() + rect.width() * 0.5, rect.center().y()};
    for (auto step = 0; step < 100; ++step) {
        wheel(plot, cursor, -kWheelStep);
    }
    QVERIFY(std::isfinite(xAxis->viewportMax()));
    QVERIFY(xAxis->viewportMin() > 0.0);
    QVERIFY(xAxis->viewportMin() < xAxis->viewportMax());

    const auto widest = xAxis->viewportMax();
    wheel(plot, cursor, kWheelStep);
    QVERIFY(xAxis->viewportMax() < widest);
}

void TestPlotInteraction::zoomScaleFactor_extremesStillZoom_data()
{
    QTest::addColumn<double>("factor");
    QTest::addColumn<double>("expectedRange");

    // Factors of 0 and 1 are clamped to 0.01 and 0.99, so zooming neither collapses nor stalls.
    QTest::newRow("zero") << 0.0 << 1.0;
    QTest::newRow("one") << 1.0 << 99.0;
}

void TestPlotInteraction::zoomScaleFactor_extremesStillZoom()
{
    QFETCH(const double, factor);
    QFETCH(const double, expectedRange);

    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    xAxis->setZoomScaleFactor(factor);

    wheel(plot, plot.plotRect().center(), kWheelStep);

    QCOMPARE_NEAR(xAxis->viewportMax() - xAxis->viewportMin(), expectedRange);
}

void TestPlotInteraction::zoomScaleFactor_nanIsIgnored()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    auto spy = QSignalSpy{xAxis, &QAccelPlot::Axis::zoomScaleFactorChanged};

    xAxis->setZoomScaleFactor(std::numeric_limits<double>::quiet_NaN());

    QCOMPARE(xAxis->zoomScaleFactor(), 0.9);
    QCOMPARE(spy.count(), 0);
    // The default factor of 0.9 still multiplies the range on a zoom-in step.
    wheel(plot, plot.plotRect().center(), kWheelStep);
    QCOMPARE_NEAR(xAxis->viewportMax() - xAxis->viewportMin(), 90.0);
}

void TestPlotInteraction::dragInPlotArea_pansAllAxes()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);

    const auto rect = plot.plotRect();
    const auto start = rect.center();
    // Dragging by a tenth of the plot moves the content with the cursor: right shows lower x, down shows higher y.
    drag(plot, start, start + QPointF{rect.width() / 10.0, rect.height() / 10.0});

    QCOMPARE_NEAR(xAxis->viewportMin(), -10.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 90.0);
    QCOMPARE_NEAR(yAxis->viewportMin(), 1.0);
    QCOMPARE_NEAR(yAxis->viewportMax(), 11.0);
}

void TestPlotInteraction::dragOnLogAxis_pansInLogSpace()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 1.0, 1e4);
    xAxis->setLogScale(true);

    const auto rect = plot.plotRect();
    drag(plot, rect.center(), rect.center() - QPointF{rect.width() / 4.0, 0.0});

    QCOMPARE_NEAR(xAxis->viewportMin(), 10.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 1e5);
}

void TestPlotInteraction::wheel_updatesEachViewportOnce()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    const auto xRanges = RangeRecorder{xAxis};
    const auto yRanges = RangeRecorder{yAxis};

    wheel(plot, plot.plotRect().center(), kWheelStep);

    QCOMPARE(xRanges.ranges(), xRanges.finalRangeOnly());
    QCOMPARE(yRanges.ranges(), yRanges.finalRangeOnly());
}

void TestPlotInteraction::dragPastSpan_updatesEachViewportOnce()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 10.0);
    setViewport(yAxis, 0.0, 10.0);
    const auto xRanges = RangeRecorder{xAxis};
    const auto yRanges = RangeRecorder{yAxis};

    // Panning by more than the span would expose an inverted range between two separate bound updates.
    const auto rect = plot.plotRect();
    drag(plot, rect.center(), rect.center() + QPointF{-2.0 * rect.width(), 2.0 * rect.height()});

    QCOMPARE_NEAR(xAxis->viewportMin(), 20.0);
    QCOMPARE_NEAR(yAxis->viewportMin(), 20.0);
    QCOMPARE(xRanges.ranges(), xRanges.finalRangeOnly());
    QCOMPARE(yRanges.ranges(), yRanges.finalRangeOnly());
}

void TestPlotInteraction::axisDragPastSpan_updatesViewportOnce()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    setViewport(&axis, 0.0, 10.0);
    const auto ranges = RangeRecorder{&axis};

    const auto dataLength = axis.width() - 2.0 * axis.labelOverflow();
    drag(axis, {200.0, 10.0}, {200.0 - 2.0 * dataLength, 10.0});

    QCOMPARE_NEAR(axis.viewportMin(), 20.0);
    QCOMPARE(ranges.ranges(), ranges.finalRangeOnly());
}

void TestPlotInteraction::zoomToRect_updatesEachViewportOnce()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    const auto xRanges = RangeRecorder{xAxis};
    const auto yRanges = RangeRecorder{yAxis};

    const auto rect = plot.plotRect();
    const auto quarter = QPointF{rect.width() / 4.0, rect.height() / 4.0};
    QVERIFY(plot.zoomToRect(QRectF{rect.topLeft() + quarter, rect.bottomRight() - quarter}));

    QCOMPARE_NEAR(xAxis->viewportMin(), 25.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 75.0);

    QCOMPARE(xRanges.ranges(), xRanges.finalRangeOnly());
    QCOMPARE(yRanges.ranges(), yRanges.finalRangeOnly());
}

void TestPlotInteraction::acceptedPressDoesNotStartDrag()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    connect(&plot, &QAccelPlot::PlotView::mousePressed, [](QAccelPlot::PlotMouseEvent* event) { event->accept(); });

    const auto start = plot.plotRect().center();
    drag(plot, start, start + QPointF{50.0, 0.0});

    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
}

void TestPlotInteraction::doubleClick_rescalesAxesToData()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* extraAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Right};
    plot.setXAxis(xAxis);
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(extraAxis, 0.0, 100.0);
    xAxis->setDataRange(5.0, 25.0);
    extraAxis->setDataRange(-3.0, 3.0);

    const auto pos = plot.plotRect().center();
    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
    QCOMPARE(extraAxis->viewportMin(), -3.0);
    QCOMPARE(extraAxis->viewportMax(), 3.0);
}

void TestPlotInteraction::doubleClick_keepsViewportOfAxisWithoutData()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* y2Axis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setY2Axis(y2Axis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(y2Axis, 32.0, 212.0);
    xAxis->setDataRange(5.0, 25.0);

    const auto pos = plot.plotRect().center();
    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
    QCOMPARE(y2Axis->viewportMin(), 32.0);
    QCOMPARE(y2Axis->viewportMax(), 212.0);
}

void TestPlotInteraction::doubleClick_keepsReversedAxisReversed()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new TestableAxis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 100.0, 0.0);
    xAxis->setDataRange(5.0, 25.0);
    yAxis->setDataRange(10.0, 90.0);

    const auto pos = plot.plotRect().center();
    auto plotDoubleClick = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&plotDoubleClick);
    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
    QCOMPARE(yAxis->viewportMin(), 90.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);

    setViewport(yAxis, 100.0, 0.0);
    auto axisDoubleClick = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    yAxis->mouseDoubleClickEvent(&axisDoubleClick);
    QCOMPARE(yAxis->viewportMin(), 90.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
}

void TestPlotInteraction::acceptedDoubleClickDoesNotRescale()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    xAxis->setDataRange(5.0, 25.0);
    connect(&plot, &QAccelPlot::PlotView::mouseDoubleClicked, [](QAccelPlot::PlotMouseEvent* event) { event->accept(); });

    const auto pos = plot.plotRect().center();
    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
}

void TestPlotInteraction::rescaleAllAxes_fitsEveryAxisToData()
{
    auto plot = QAccelPlot::PlotView{};
    plot.setSize({300.0, 200.0});
    auto* yAxis = new QAccelPlot::Axis{&plot};
    auto* extraAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Right};
    plot.setYAxis(yAxis);
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    setViewport(yAxis, 0.0, 100.0);
    setViewport(extraAxis, 0.0, 100.0);
    yAxis->setDataRange(5.0, 25.0);
    extraAxis->setDataRange(-3.0, 3.0);

    plot.rescaleAllAxes();

    QCOMPARE(yAxis->viewportMin(), 5.0);
    QCOMPARE(yAxis->viewportMax(), 25.0);
    QCOMPARE(extraAxis->viewportMin(), -3.0);
    QCOMPARE(extraAxis->viewportMax(), 3.0);
}

void TestPlotInteraction::rescaleAllAxes_keepsReversedAxisReversed()
{
    auto plot = QAccelPlot::PlotView{};
    plot.setSize({300.0, 200.0});
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setYAxis(yAxis);
    setViewport(yAxis, 100.0, 0.0);
    yAxis->setDataRange(10.0, 90.0);

    plot.rescaleAllAxes();

    QCOMPARE(yAxis->viewportMin(), 90.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
}

void TestPlotInteraction::axisZoomScaleFactor_clamps()
{
    auto axis = QAccelPlot::Axis{};
    auto spy = QSignalSpy{&axis, &QAccelPlot::Axis::zoomScaleFactorChanged};

    QCOMPARE(axis.zoomScaleFactor(), 0.9);
    axis.setZoomScaleFactor(1.5);
    QCOMPARE(axis.zoomScaleFactor(), 1.0);
    axis.setZoomScaleFactor(-0.5);
    QCOMPARE(axis.zoomScaleFactor(), 0.0);
    axis.setZoomScaleFactor(-2.0);
    QCOMPARE(spy.count(), 2);
}

void TestPlotInteraction::axisDrag_pansViewport()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    setViewport(&axis, 0.0, 100.0);

    // The horizontal data length excludes the label overflow margin on both ends.
    const auto dataLength = axis.width() - 2.0 * axis.labelOverflow();
    drag(axis, {100.0, 10.0}, {100.0 + dataLength / 5.0, 30.0});

    QCOMPARE_NEAR(axis.viewportMin(), -20.0);
    QCOMPARE_NEAR(axis.viewportMax(), 80.0);
}

void TestPlotInteraction::axisDrag_verticalIsInverted()
{
    auto axis = TestableAxis{nullptr, QAccelPlot::Axis::Left};
    axis.setSize({50.0, 220.0});
    setViewport(&axis, 0.0, 10.0);

    const auto dataLength = axis.height() - 2.0 * axis.labelOverflow();
    drag(axis, {25.0, 100.0}, {5.0, 100.0 + dataLength / 2.0});

    QCOMPARE_NEAR(axis.viewportMin(), 5.0);
    QCOMPARE_NEAR(axis.viewportMax(), 15.0);
}

void TestPlotInteraction::axisDrag_zeroSizeAxisIsIgnored()
{
    auto axis = TestableAxis{};
    // A horizontal axis whose width equals its two label overflow margins has no data length.
    axis.setSize({2.0 * axis.labelOverflow(), 50.0});
    setViewport(&axis, 0.0, 100.0);

    drag(axis, {10.0, 10.0}, {40.0, 10.0});

    QCOMPARE(axis.viewportMin(), 0.0);
    QCOMPARE(axis.viewportMax(), 100.0);
}

void TestPlotInteraction::axisRightButton_doesNotStartDrag()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    setViewport(&axis, 0.0, 100.0);

    auto press = mouseEvent(QEvent::MouseButtonPress, {100.0, 10.0}, Qt::RightButton, Qt::RightButton);
    axis.mousePressEvent(&press);
    auto move = mouseEvent(QEvent::MouseMove, {150.0, 10.0}, Qt::NoButton, Qt::RightButton);
    axis.mouseMoveEvent(&move);

    QCOMPARE(axis.viewportMin(), 0.0);
    QCOMPARE(axis.viewportMax(), 100.0);
}

void TestPlotInteraction::axisKeyL_togglesLogScale()
{
    auto axis = TestableAxis{};
    auto spy = QSignalSpy{&axis, &QAccelPlot::Axis::logScaleChanged};

    auto keyL = QKeyEvent{QEvent::KeyPress, Qt::Key_L, Qt::NoModifier, QStringLiteral("l")};
    keyL.ignore();
    axis.keyPressEvent(&keyL);
    QVERIFY(keyL.isAccepted());
    QVERIFY(axis.logScale());

    axis.keyPressEvent(&keyL);
    QVERIFY(!axis.logScale());

    auto keyK = QKeyEvent{QEvent::KeyPress, Qt::Key_K, Qt::NoModifier, QStringLiteral("k")};
    axis.keyPressEvent(&keyK);
    QVERIFY(!axis.logScale());
    QCOMPARE(spy.count(), 2);
}

void TestPlotInteraction::axisDoubleClick_emitsSignal()
{
    auto axis = TestableAxis{};
    auto spy = QSignalSpy{&axis, &QAccelPlot::Axis::doubleClicked};

    auto left = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    axis.mouseDoubleClickEvent(&left);
    auto right = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::RightButton, Qt::RightButton);
    axis.mouseDoubleClickEvent(&right);

    QCOMPARE(spy.count(), 1);
}

void TestPlotInteraction::axisDoubleClick_rescalesToData()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new TestableAxis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    xAxis->setDataRange(5.0, 25.0);

    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    doubleClick.ignore();
    xAxis->mouseDoubleClickEvent(&doubleClick);

    QVERIFY(doubleClick.isAccepted());
    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
}

void TestPlotInteraction::axisDoubleClick_keepsViewportWithoutData()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* y2Axis = new TestableAxis{&plot};
    plot.setY2Axis(y2Axis);
    setViewport(y2Axis, 32.0, 212.0);

    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    y2Axis->mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(y2Axis->viewportMin(), 32.0);
    QCOMPARE(y2Axis->viewportMax(), 212.0);
}

void TestPlotInteraction::axisDoubleClick_outsidePlotKeepsViewport()
{
    auto standalone = TestableAxis{};
    auto plot = TestablePlot{};
    auto* unregistered = new TestableAxis{&plot};
    for (auto* axis : {&standalone, unregistered}) {
        setViewport(axis, 0.0, 100.0);
        axis->setDataRange(5.0, 25.0);

        auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
        doubleClick.ignore();
        axis->mouseDoubleClickEvent(&doubleClick);

        QVERIFY(doubleClick.isAccepted());
        QCOMPARE(axis->viewportMin(), 0.0);
        QCOMPARE(axis->viewportMax(), 100.0);
    }
}

void TestPlotInteraction::acceptedAxisDoubleClickDoesNotRescale()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new TestableAxis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    xAxis->setDataRange(5.0, 25.0);
    auto position = QPointF{};
    auto button = Qt::NoButton;
    connect(xAxis, &QAccelPlot::Axis::doubleClicked, [&](QAccelPlot::PlotMouseEvent* event) {
        position = {event->x(), event->y()};
        button = event->button();
        event->accept();
    });

    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, {12.0, 7.0}, Qt::LeftButton, Qt::LeftButton);
    doubleClick.ignore();
    xAxis->mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(position, QPointF(12.0, 7.0));
    QCOMPARE(button, Qt::LeftButton);
    // The mouse event is consumed either way, so the plot does not rescale all axes.
    QVERIFY(doubleClick.isAccepted());
    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
}

void TestPlotInteraction::axisDoubleClick_eachEventStartsUnaccepted()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new TestableAxis{&plot};
    plot.setXAxis(xAxis);
    setViewport(xAxis, 0.0, 100.0);
    xAxis->setDataRange(5.0, 25.0);
    auto acceptNext = true;
    auto acceptedOnEntry = QList<bool>{};
    connect(xAxis, &QAccelPlot::Axis::doubleClicked, [&](QAccelPlot::PlotMouseEvent* event) {
        acceptedOnEntry.append(event->isAccepted());
        if (acceptNext) {
            event->accept();
        }
    });

    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, {10.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    xAxis->mouseDoubleClickEvent(&doubleClick);
    QCOMPARE(xAxis->viewportMin(), 0.0);

    acceptNext = false;
    xAxis->mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(acceptedOnEntry, (QList<bool>{false, false}));
    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
}

void TestPlotInteraction::axisInteractions_defaultToAll()
{
    const auto axis = QAccelPlot::Axis{};

    QCOMPARE(axis.interactions(), QAccelPlot::Interactions{QAccelPlot::Interaction::All});
    QVERIFY(axis.interactions().testFlag(QAccelPlot::Interaction::Pan));
    QVERIFY(axis.interactions().testFlag(QAccelPlot::Interaction::Zoom));
    QVERIFY(axis.interactions().testFlag(QAccelPlot::Interaction::Rescale));
}

void TestPlotInteraction::axisInteractions_acceptFlagExpressionsFromQml()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        Item {
            property QAccelPlot.Axis panAndZoom: QAccelPlot.Axis {
                interactions: QAccelPlot.Interaction.Pan | QAccelPlot.Interaction.Zoom
            }
            property QAccelPlot.Axis allButRescale: QAccelPlot.Axis {
                interactions: QAccelPlot.Interaction.All & ~QAccelPlot.Interaction.Rescale
            }
            property QAccelPlot.Axis none: QAccelPlot.Axis {
                interactions: QAccelPlot.Interaction.None
            }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));

    const auto interactionsOf = [&root](const char* name) { return root->property(name).value<QAccelPlot::Axis*>()->interactions(); };
    const auto panAndZoom = QAccelPlot::Interactions{QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Zoom};
    QCOMPARE(interactionsOf("panAndZoom"), panAndZoom);
    QCOMPARE(interactionsOf("allButRescale"), panAndZoom);
    QCOMPARE(interactionsOf("none"), QAccelPlot::Interactions{QAccelPlot::Interaction::None});
}

void TestPlotInteraction::axisDragWithoutPan_keepsViewport()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    setViewport(&axis, 0.0, 100.0);
    axis.setInteractions(QAccelPlot::Interaction::All & ~QAccelPlot::Interactions{QAccelPlot::Interaction::Pan});

    auto press = mouseEvent(QEvent::MouseButtonPress, {100.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    press.ignore();
    axis.mousePressEvent(&press);
    auto move = mouseEvent(QEvent::MouseMove, {150.0, 10.0}, Qt::NoButton, Qt::LeftButton);
    axis.mouseMoveEvent(&move);
    auto release = mouseEvent(QEvent::MouseButtonRelease, {150.0, 10.0}, Qt::LeftButton, Qt::NoButton);
    axis.mouseReleaseEvent(&release);

    // The press is consumed, so the drag does not reach the plot area behind the axis.
    QVERIFY(press.isAccepted());
    QCOMPARE(axis.viewportMin(), 0.0);
    QCOMPARE(axis.viewportMax(), 100.0);
}

void TestPlotInteraction::axisDrag_clearingPanStopsAtNextMove()
{
    auto axis = TestableAxis{};
    axis.setSize({250.0, 50.0});
    setViewport(&axis, 0.0, 100.0);

    auto press = mouseEvent(QEvent::MouseButtonPress, {100.0, 10.0}, Qt::LeftButton, Qt::LeftButton);
    axis.mousePressEvent(&press);
    auto firstMove = mouseEvent(QEvent::MouseMove, {125.0, 10.0}, Qt::NoButton, Qt::LeftButton);
    axis.mouseMoveEvent(&firstMove);
    const auto pannedMin = axis.viewportMin();
    const auto pannedMax = axis.viewportMax();
    QVERIFY(pannedMin < 0.0);

    axis.setInteractions(QAccelPlot::Interaction::Zoom | QAccelPlot::Interaction::Rescale);
    auto secondMove = mouseEvent(QEvent::MouseMove, {150.0, 10.0}, Qt::NoButton, Qt::LeftButton);
    axis.mouseMoveEvent(&secondMove);
    auto release = mouseEvent(QEvent::MouseButtonRelease, {150.0, 10.0}, Qt::LeftButton, Qt::NoButton);
    axis.mouseReleaseEvent(&release);

    // The drag is still consumed but keeps the first step only.
    QVERIFY(secondMove.isAccepted());
    QCOMPARE(axis.viewportMin(), pannedMin);
    QCOMPARE(axis.viewportMax(), pannedMax);
}

void TestPlotInteraction::wheelOverAxisWithoutZoom_isIgnoredAndKeepsEveryViewport_data()
{
    QTest::addColumn<QAccelPlot::Interactions>("interactions");

    QTest::newRow("none") << QAccelPlot::Interactions{QAccelPlot::Interaction::None};
    QTest::newRow("pan") << QAccelPlot::Interactions{QAccelPlot::Interaction::Pan};
    QTest::newRow("rescale") << QAccelPlot::Interactions{QAccelPlot::Interaction::Rescale};
    QTest::newRow("pan and rescale") << (QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Rescale);
}

void TestPlotInteraction::wheelOverAxisWithoutZoom_isIgnoredAndKeepsEveryViewport()
{
    QFETCH(const QAccelPlot::Interactions, interactions);

    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    yAxis->setInteractions(interactions);

    // An axis reaches into the plot area by its inward ticks, where the wheel doesn't zoom the other axes either.
    const auto overYAxis = QPointF{yAxis->x() + yAxis->width() / 4.0, yAxis->y() + yAxis->height() / 2.0};
    const auto overInwardTicks = QPointF{yAxis->x() + yAxis->width() - 1.0, yAxis->y() + yAxis->height() / 2.0};
    QVERIFY(!plot.plotRect().contains(overYAxis));
    QVERIFY(plot.plotRect().contains(overInwardTicks));

    QVERIFY(!wheel(plot, overYAxis, kWheelStep));
    QVERIFY(!wheel(plot, overInwardTicks, kWheelStep));

    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
}

void TestPlotInteraction::wheelOverFixedPlot_scrollsTheFlickableAroundIt_data()
{
    QTest::addColumn<QString>("target");

    QTest::newRow("plot area") << QStringLiteral("plotArea");
    QTest::newRow("x axis") << QStringLiteral("xAxis");
    QTest::newRow("y axis") << QStringLiteral("yAxis");
}

void TestPlotInteraction::wheelOverFixedPlot_scrollsTheFlickableAroundIt()
{
    QFETCH(const QString, target);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        Flickable {
            width: 300
            height: 200
            contentHeight: 1000
            QAccelPlot.PlotView {
                objectName: "plot"
                width: 300
                height: 200
                xAxis: QAccelPlot.Axis { interactions: QAccelPlot.Interaction.None }
                yAxis: QAccelPlot.Axis { interactions: QAccelPlot.Interaction.None }
            }
        }
    )",
        QUrl{});
    auto window = QQuickWindow{};
    window.resize(300, 200);
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* flickable = qobject_cast<QQuickItem*>(root.get());
    QVERIFY(flickable);
    flickable->setParentItem(window.contentItem());
    const auto* plot = root->findChild<QAccelPlot::PlotView*>(QStringLiteral("plot"));
    QVERIFY(plot);

    const auto centerOf = [](const QAccelPlot::Axis* axis) { return axis->position() + QPointF{axis->width() / 2.0, axis->height() / 2.0}; };
    const auto pos
        = target == QStringLiteral("plotArea") ? plot->plotRect().center() : centerOf(target == QStringLiteral("xAxis") ? plot->xAxis() : plot->yAxis());
    // A Flickable drops the first wheel event, which has no elapsed time to derive a speed from.
    for (auto step = 1; step <= 3; ++step) {
        auto event = QWheelEvent{pos, pos, QPoint{}, QPoint{0, -kWheelStep}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
        event.setTimestamp(static_cast<quint64>(step) * kWheelIntervalMs);
        QCoreApplication::sendEvent(&window, &event);
    }

    QTRY_VERIFY(flickable->property("contentY").toReal() > 0.0);
}

void TestPlotInteraction::wheelOverAxisWithoutPan_stillZoomsAroundCursor()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    yAxis->setInteractions(QAccelPlot::Interaction::Zoom);

    // A quarter of the way down the axis is 7.5. Zooming in by 0.9 keeps 7.5 a quarter of the way down a span of 9.
    const auto overYAxis = QPointF{yAxis->x() + yAxis->width() / 4.0, yAxis->y() + yAxis->height() / 4.0};
    wheel(plot, overYAxis, kWheelStep);

    QCOMPARE_NEAR(yAxis->viewportMin(), 0.75);
    QCOMPARE_NEAR(yAxis->viewportMax(), 9.75);
    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
}

void TestPlotInteraction::axisDoubleClickWithoutRescale_emitsSignalAndKeepsEveryViewport()
{
    // The window stays hidden: synthetic events are still delivered, and the real mouse cannot interfere.
    auto window = QQuickWindow{};
    window.resize(400, 300);
    auto plot = TestablePlot{};
    plot.setParentItem(window.contentItem());
    plot.setSize({400.0, 300.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    xAxis->setDataRange(5.0, 25.0);
    yAxis->setDataRange(-3.0, 3.0);
    yAxis->setInteractions(QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Zoom);
    auto spy = QSignalSpy{yAxis, &QAccelPlot::Axis::doubleClicked};

    QTest::mouseDClick(&window, Qt::LeftButton, Qt::NoModifier, QRectF{yAxis->position(), yAxis->size()}.center().toPoint());

    QCOMPARE(spy.count(), 1);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);

    // The same gesture on the x axis, which allows Rescale, fits only that axis.
    QTest::mouseDClick(&window, Qt::LeftButton, Qt::NoModifier, QRectF{xAxis->position(), xAxis->size()}.center().toPoint());

    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
}

void TestPlotInteraction::plotDrag_pansOnlyAxesWithPan()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    auto* extraAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Right};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    setViewport(extraAxis, 0.0, 10.0);
    yAxis->setInteractions(QAccelPlot::Interaction::Zoom | QAccelPlot::Interaction::Rescale);

    const auto rect = plot.plotRect();
    const auto start = rect.center();
    drag(plot, start, start + QPointF{rect.width() / 10.0, rect.height() / 10.0});

    QCOMPARE_NEAR(xAxis->viewportMin(), -10.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 90.0);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(extraAxis->viewportMin(), 1.0);
    QCOMPARE_NEAR(extraAxis->viewportMax(), 11.0);
}

void TestPlotInteraction::plotDragWithoutPan_changesNothingAndStillEmitsSignals()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    xAxis->setInteractions(QAccelPlot::Interaction::None);
    yAxis->setInteractions(QAccelPlot::Interaction::Zoom | QAccelPlot::Interaction::Rescale);
    auto pressed = QSignalSpy{&plot, &QAccelPlot::PlotView::mousePressed};
    auto moved = QSignalSpy{&plot, &QAccelPlot::PlotView::mouseMoved};
    auto released = QSignalSpy{&plot, &QAccelPlot::PlotView::mouseReleased};

    const auto start = plot.plotRect().center();
    drag(plot, start, start + QPointF{30.0, 20.0});

    QCOMPARE(pressed.count(), 1);
    QCOMPARE(moved.count(), 1);
    QCOMPARE(released.count(), 1);
    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
}

void TestPlotInteraction::plotDrag_clearingPanStopsThatAxisAtNextMove()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);

    const auto rect = plot.plotRect();
    const auto step = QPointF{rect.width() / 10.0, rect.height() / 10.0};
    const auto start = rect.center();
    auto press = mouseEvent(QEvent::MouseButtonPress, start, Qt::LeftButton, Qt::LeftButton);
    plot.mousePressEvent(&press);
    auto firstMove = mouseEvent(QEvent::MouseMove, start + step, Qt::NoButton, Qt::LeftButton);
    plot.mouseMoveEvent(&firstMove);
    xAxis->setInteractions(QAccelPlot::Interaction::Zoom | QAccelPlot::Interaction::Rescale);
    auto secondMove = mouseEvent(QEvent::MouseMove, start + 2.0 * step, Qt::NoButton, Qt::LeftButton);
    plot.mouseMoveEvent(&secondMove);
    auto release = mouseEvent(QEvent::MouseButtonRelease, start + 2.0 * step, Qt::LeftButton, Qt::NoButton);
    plot.mouseReleaseEvent(&release);

    // The x axis keeps the first step only; the y axis follows both steps.
    QCOMPARE_NEAR(xAxis->viewportMin(), -10.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 90.0);
    QCOMPARE_NEAR(yAxis->viewportMin(), 2.0);
    QCOMPARE_NEAR(yAxis->viewportMax(), 12.0);
}

void TestPlotInteraction::plotWheel_zoomsOnlyAxesWithZoom()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    auto* extraAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Right};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    setViewport(extraAxis, 0.0, 10.0);
    xAxis->setInteractions(QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Rescale);

    // Zooming in by 0.9 around the plot center keeps the center value centered.
    QVERIFY(wheel(plot, plot.plotRect().center(), kWheelStep));

    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
    QCOMPARE_NEAR(yAxis->viewportMin(), 0.5);
    QCOMPARE_NEAR(yAxis->viewportMax(), 9.5);
    QCOMPARE_NEAR(extraAxis->viewportMin(), 0.5);
    QCOMPARE_NEAR(extraAxis->viewportMax(), 9.5);
}

void TestPlotInteraction::plotDoubleClick_rescalesOnlyAxesWithRescale()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    auto* extraAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Right};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    setViewport(extraAxis, 0.0, 10.0);
    xAxis->setDataRange(5.0, 25.0);
    yAxis->setDataRange(-3.0, 3.0);
    extraAxis->setDataRange(2.0, 4.0);
    yAxis->setInteractions(QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Zoom);
    auto spy = QSignalSpy{&plot, &QAccelPlot::PlotView::mouseDoubleClicked};

    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, plot.plotRect().center(), Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
    QCOMPARE(extraAxis->viewportMin(), 2.0);
    QCOMPARE(extraAxis->viewportMax(), 4.0);
}

void TestPlotInteraction::acceptedPlotDoubleClick_rescalesNoAxisWithRescale()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    xAxis->setDataRange(5.0, 25.0);
    yAxis->setDataRange(-3.0, 3.0);
    yAxis->setInteractions(QAccelPlot::Interaction::Rescale);
    connect(&plot, &QAccelPlot::PlotView::mouseDoubleClicked, [](QAccelPlot::PlotMouseEvent* event) { event->accept(); });

    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, plot.plotRect().center(), Qt::LeftButton, Qt::LeftButton);
    plot.mouseDoubleClickEvent(&doubleClick);

    QCOMPARE(xAxis->viewportMin(), 0.0);
    QCOMPARE(xAxis->viewportMax(), 100.0);
    QCOMPARE(yAxis->viewportMin(), 0.0);
    QCOMPARE(yAxis->viewportMax(), 10.0);
}

void TestPlotInteraction::rangeSettersFromCode_ignoreInteractions()
{
    auto plot = QAccelPlot::PlotView{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    xAxis->setInteractions(QAccelPlot::Interaction::None);
    yAxis->setInteractions(QAccelPlot::Interaction::None);
    xAxis->setDataRange(5.0, 25.0);
    yAxis->setDataRange(-3.0, 3.0);

    setViewport(xAxis, 1.0, 2.0);
    QCOMPARE(xAxis->viewportMin(), 1.0);
    QCOMPARE(xAxis->viewportMax(), 2.0);
    xAxis->setViewportRange(3.0, 4.0);
    QCOMPARE(xAxis->viewportMin(), 3.0);
    QCOMPARE(xAxis->viewportMax(), 4.0);
    xAxis->rescaleToData();
    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);

    setViewport(xAxis, 0.0, 100.0);
    setViewport(yAxis, 0.0, 10.0);
    plot.rescaleAllAxes();
    QCOMPARE(xAxis->viewportMin(), 5.0);
    QCOMPARE(xAxis->viewportMax(), 25.0);
    QCOMPARE(yAxis->viewportMin(), -3.0);
    QCOMPARE(yAxis->viewportMax(), 3.0);

    setViewport(yAxis, 0.0, 10.0);
    yAxis->setAutoRescale(true);
    QCOMPARE(yAxis->viewportMin(), -3.0);
    QCOMPARE(yAxis->viewportMax(), 3.0);
}

void TestPlotInteraction::keyPress_isForwardedToAxisUnderPointer()
{
    auto plot = TestablePlot{};
    plot.setSize({400.0, 300.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    const auto yAxisCenter = QRectF{yAxis->position(), yAxis->size()}.center();
    const auto pressL = [&plot]() {
        auto event = QKeyEvent{QEvent::KeyPress, Qt::Key_L, Qt::NoModifier, QStringLiteral("l")};
        plot.keyPressEvent(&event);
        return event.isAccepted();
    };
    const auto hover = [](const QEvent::Type type, const QPointF& pos) { return QAccelPlotTest::hoverEvent(type, pos, pos); };

    // Without a known pointer position no axis is targeted.
    QVERIFY(!pressL());

    auto enter = hover(QEvent::HoverEnter, plot.plotRect().center());
    plot.hoverEnterEvent(&enter);
    QVERIFY(!pressL());

    auto move = hover(QEvent::HoverMove, yAxisCenter);
    plot.hoverMoveEvent(&move);
    QVERIFY(pressL());
    QVERIFY(yAxis->logScale());
    QVERIFY(!xAxis->logScale());

    auto leave = hover(QEvent::HoverLeave, yAxisCenter);
    plot.hoverLeaveEvent(&leave);
    QVERIFY(!pressL());
    QVERIFY(yAxis->logScale());

    auto press = mouseEvent(QEvent::MouseButtonPress, yAxisCenter, Qt::RightButton, Qt::RightButton);
    plot.mousePressEvent(&press);
    QVERIFY(pressL());
    QVERIFY(!yAxis->logScale());
}

void TestPlotInteraction::keyPress_followsWindowHoverOverAxes()
{
    // The window stays hidden: synthetic events are still delivered, and the real mouse cannot interfere.
    auto window = QQuickWindow{};
    window.resize(400, 300);
    auto plot = TestablePlot{};
    plot.setParentItem(window.contentItem());
    plot.setSize({400.0, 300.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    QVERIFY(yAxis->acceptHoverEvents());

    // The axis accepts hover itself, yet the plot must still track the pointer over it.
    QTest::mouseMove(&window, plot.plotRect().center().toPoint());
    QTest::mouseMove(&window, QRectF{yAxis->position(), yAxis->size()}.center().toPoint());
    QVERIFY(yAxis->hovered());
    auto event = QKeyEvent{QEvent::KeyPress, Qt::Key_L, Qt::NoModifier, QStringLiteral("l")};
    plot.keyPressEvent(&event);

    QVERIFY(event.isAccepted());
    QVERIFY(yAxis->logScale());
    QVERIFY(!xAxis->logScale());
}

void TestPlotInteraction::wheelAndKeys_targetTheSameAxisWhereTwoOverlap()
{
    auto plot = TestablePlot{};
    plot.setSize({400.0, 300.0});
    auto* yAxis = new QAccelPlot::Axis{&plot};
    auto* x2Axis = new QAccelPlot::Axis{&plot};
    plot.setYAxis(yAxis);
    plot.setX2Axis(x2Axis);
    setViewport(yAxis, 1.0, 100.0);
    setViewport(x2Axis, 1.0, 100.0);
    // The room for edge tick labels makes the two axis items overlap at the corner of the plot area.
    const auto corner = plot.plotRect().topLeft() - QPointF{5.0, 5.0};
    QVERIFY(QRectF(yAxis->position(), yAxis->size()).contains(corner));
    QVERIFY(QRectF(x2Axis->position(), x2Axis->size()).contains(corner));

    QVERIFY(wheel(plot, corner, kWheelStep));
    QVERIFY(x2Axis->viewportMax() < 100.0);
    QCOMPARE(yAxis->viewportMax(), 100.0);

    auto move = QAccelPlotTest::hoverEvent(QEvent::HoverMove, corner, corner);
    plot.hoverMoveEvent(&move);
    auto press = QKeyEvent{QEvent::KeyPress, Qt::Key_L, Qt::NoModifier, QStringLiteral("l")};
    plot.keyPressEvent(&press);
    QVERIFY(press.isAccepted());
    QVERIFY(x2Axis->logScale());
    QVERIFY(!yAxis->logScale());
}

void TestPlotInteraction::pointer_followsHoverUntilItLeaves()
{
    auto plot = TestablePlot{};
    plot.setSize({400.0, 300.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    auto inspector = QAccelPlot::PlotInspector{};
    inspector.setPlot(&plot);
    const auto hover = [](const QEvent::Type type, const QPointF& pos) { return QAccelPlotTest::hoverEvent(type, pos, pos); };
    inspector.refresh();
    QVERIFY(!inspector.active());

    const auto inside = plot.plotRect().center();
    auto move = hover(QEvent::HoverMove, inside);
    plot.hoverMoveEvent(&move);
    inspector.refresh();
    QVERIFY(inspector.active());
    QCOMPARE(cursorPixel(inspector), inside);

    // Over an axis the pointer is outside the plot area.
    const auto overAxis = QRectF{yAxis->position(), yAxis->size()}.center();
    auto axisMove = hover(QEvent::HoverMove, overAxis);
    plot.hoverMoveEvent(&axisMove);
    inspector.refresh();
    QVERIFY(!inspector.active());

    plot.hoverMoveEvent(&move);
    auto leave = hover(QEvent::HoverLeave, inside);
    plot.hoverLeaveEvent(&leave);
    inspector.refresh();
    QVERIFY(!inspector.active());
}

void TestPlotInteraction::pointer_staysAtTouchAfterRelease()
{
    // The window stays hidden: synthetic events are still delivered, and the real mouse cannot interfere.
    auto window = QQuickWindow{};
    window.resize(400, 300);
    auto plot = TestablePlot{};
    plot.setParentItem(window.contentItem());
    plot.setSize({400.0, 300.0});
    plot.setXAxis(new QAccelPlot::Axis{&plot});
    plot.setYAxis(new QAccelPlot::Axis{&plot});
    auto inspector = QAccelPlot::PlotInspector{};
    inspector.setPlot(&plot);
    const auto device = std::unique_ptr<QPointingDevice>{QTest::createTouchDevice()};
    const auto touched = plot.plotRect().center().toPoint();

    // Qt Quick follows a touch release with a mouse move to the mouse cursor's own position.
    QTest::mouseMove(&window, QPoint{-20, -20});
    QTest::touchEvent(&window, device.get()).press(0, touched, &window);
    QTest::touchEvent(&window, device.get()).release(0, touched, &window);
    inspector.refresh();
    QVERIFY(inspector.active());
    QCOMPARE(cursorPixel(inspector).toPoint(), touched);

    // The mouse takes the pointer back as soon as it moves over the plot.
    QTest::mouseMove(&window, touched + QPoint{40, 0});
    inspector.refresh();
    QCOMPARE(cursorPixel(inspector).toPoint(), touched + QPoint(40, 0));
    QTest::mouseMove(&window, QPoint{-20, -20});
    inspector.refresh();
    QVERIFY(!inspector.active());
}

void TestPlotInteraction::escapeAndGrabLoss_areReported()
{
    auto plot = TestablePlot{};
    plot.setSize({400.0, 300.0});
    auto escapes = QSignalSpy{&plot, &QAccelPlot::PlotView::escapePressed};
    auto grabLosses = QSignalSpy{&plot, &QAccelPlot::PlotView::pointerGrabLost};

    auto other = QKeyEvent{QEvent::KeyPress, Qt::Key_A, Qt::NoModifier, QStringLiteral("a")};
    plot.keyPressEvent(&other);
    QCOMPARE(escapes.count(), 0);
    auto escape = QKeyEvent{QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier};
    plot.keyPressEvent(&escape);
    QCOMPARE(escapes.count(), 1);

    plot.mouseUngrabEvent();
    QCOMPARE(grabLosses.count(), 1);
}

void TestPlotInteraction::plotMouseEvent_eachEventStartsUnaccepted()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto acceptedOnEntry = QList<bool>{};
    auto button = Qt::NoButton;
    auto buttons = Qt::MouseButtons{};
    auto position = QPointF{};
    auto modifiers = Qt::KeyboardModifiers{};
    connect(&plot, &QAccelPlot::PlotView::mousePressed, [&](QAccelPlot::PlotMouseEvent* event) {
        acceptedOnEntry.append(event->isAccepted());
        button = event->button();
        buttons = event->buttons();
        position = {event->x(), event->y()};
        modifiers = event->modifiers();
        event->accept();
    });

    const auto pos = QPointF{12.5, 30.0};
    auto press = QMouseEvent{QEvent::MouseButtonPress, pos, pos, pos, Qt::RightButton, Qt::RightButton, Qt::ShiftModifier};
    plot.mousePressEvent(&press);
    plot.mousePressEvent(&press);

    QCOMPARE(acceptedOnEntry, (QList<bool>{false, false}));
    QCOMPARE(button, Qt::RightButton);
    QCOMPARE(buttons, Qt::MouseButtons{Qt::RightButton});
    QCOMPARE(position, pos);
    QCOMPARE(modifiers, Qt::KeyboardModifiers{Qt::ShiftModifier});
}

void TestPlotInteraction::plotMouseEvent_outlivesTheSignal()
{
    auto plot = TestablePlot{};
    plot.setSize({300.0, 200.0});
    auto* xAxis = new TestableAxis{&plot};
    plot.setXAxis(xAxis);
    auto pressEvent = QPointer<QAccelPlot::PlotMouseEvent>{};
    auto doubleClickEvent = QPointer<QAccelPlot::PlotMouseEvent>{};
    connect(&plot, &QAccelPlot::PlotView::mousePressed, [&](QAccelPlot::PlotMouseEvent* event) { pressEvent = event; });
    connect(xAxis, &QAccelPlot::Axis::doubleClicked, [&](QAccelPlot::PlotMouseEvent* event) { doubleClickEvent = event; });

    const auto pos = QPointF{12.5, 30.0};
    auto press = QMouseEvent{QEvent::MouseButtonPress, pos, pos, pos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mousePressEvent(&press);
    auto doubleClick = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    xAxis->mouseDoubleClickEvent(&doubleClick);

    // Queued connections receive the pointer after the handler returns, so the event must still exist.
    QVERIFY(pressEvent);
    QCOMPARE(pressEvent->x(), pos.x());
    QVERIFY(doubleClickEvent);
    QCOMPARE(doubleClickEvent->y(), pos.y());
}

QTEST_MAIN(TestPlotInteraction)
#include "tst_plot_interaction.moc"
