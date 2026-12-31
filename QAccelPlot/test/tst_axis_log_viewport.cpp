//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisAutoScroll.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/series/LineCurve.hpp"

#include <QKeyEvent>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QtTest/QtTest>

#include <limits>
#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

using Values = std::vector<double>;

class TestableAxis final : public Axis {
public:
    using Axis::Axis;
    using Axis::keyPressEvent;
};

// A plot whose y axis shows a curve and bars, both without data.
struct Rig {
    Rig()
        : yAxis{new TestableAxis{&plot}}
    {
        plot.setSize({300.0, 200.0});
        plot.setYAxis(yAxis);
        curve.setYAxis(yAxis);
        bars.setYAxis(yAxis);
    }

    void showCurve(const Values& values)
    {
        auto points = Values{};
        for (const auto value : values) {
            points.insert(points.end(), {static_cast<double>(points.size()), value});
        }
        curve.setData(std::move(points), static_cast<int>(values.size()));
    }

    // Runs the check of the viewport ranges that waits for the event loop.
    static void settle()
    {
        QCoreApplication::processEvents();
    }

    PlotView plot;
    TestableAxis* yAxis;
    LineCurve curve;
    BarSeries bars;
};

// Creates a plot whose y axis is declared with properties, in their order.
std::unique_ptr<QObject> createPlot(QQmlEngine& engine, const QByteArray& properties)
{
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.PlotView {
            width: 300
            height: 200
            yAxis: QAccelPlot.Axis { )"
            + properties + R"( }
        }
    )",
        {});
    auto object = std::unique_ptr<QObject>{component.create()};
    if (!object) {
        qWarning() << component.errorString();
    }
    return object;
}

}

#define COMPARE_VIEWPORT(axis, expectedMin, expectedMax)                                                                                                       \
    do {                                                                                                                                                       \
        QCOMPARE((axis)->viewportMin(), expectedMin);                                                                                                          \
        QCOMPARE((axis)->viewportMax(), expectedMax);                                                                                                          \
    } while (false)

class AxisLogViewportTest : public QObject {
    Q_OBJECT

private slots:
    void toggle_replacesOnlyTheNonPositiveBound_data();
    void toggle_replacesOnlyTheNonPositiveBound();
    void toggle_keepsRoomForTheSmallestBar();
    void toggle_keepsRangePadding_data();
    void toggle_keepsRangePadding();
    void toggle_withoutData_waitsForDataSetInTheSameTurn();
    void toggle_keepsAnInfiniteViewport();
    void toggleBackToLinear_keepsTheRange();
    void toggle_keepsTheRangeInsideTheLimits_data();
    void toggle_keepsTheRangeInsideTheLimits();
    void toggle_withAutoRescaleFitsTheData();
    void toggle_withAutoScrollShowsAPositiveRange();
    void declaration_doesNotDependOnThePropertyOrder_data();
    void declaration_doesNotDependOnThePropertyOrder();
    void declaration_keepsRoomForTheSmallestBar();
    void write_nonPositiveBoundIsReplacedOnceControlReturns();
    void write_withoutAPlotIsReplacedToo();
    void write_whileLinearIsKept();
};

void AxisLogViewportTest::toggle_replacesOnlyTheNonPositiveBound_data()
{
    QTest::addColumn<Values>("values");
    QTest::addColumn<double>("min");
    QTest::addColumn<double>("max");
    QTest::addColumn<double>("logMin");
    QTest::addColumn<double>("logMax");

    QTest::newRow("starts at 0") << Values{5.0, 50.0, 1000.0} << 0.0 << 1000.0 << 5.0 << 1000.0;
    QTest::newRow("reversed") << Values{5.0, 50.0, 1000.0} << 100.0 << 0.0 << 100.0 << 5.0;
    QTest::newRow("starts below 0") << Values{-5.0, 0.0, 0.5, 900.0} << -100.0 << 1000.0 << 0.5 << 1000.0;
    QTest::newRow("equal values") << Values{5.0, 5.0} << 0.0 << 1000.0 << 0.5 << 1000.0;
    QTest::newRow("both bounds") << Values{5.0, 1000.0} << -10.0 << 0.0 << 5.0 << 1000.0;
    QTest::newRow("both bounds, reversed") << Values{5.0, 1000.0} << 0.0 << -10.0 << 1000.0 << 5.0;
    QTest::newRow("data above the view") << Values{100.0, 1000.0} << 0.0 << 10.0 << 0.01 << 10.0;
    QTest::newRow("data at the kept bound") << Values{10.0, 1000.0} << 0.0 << 10.0 << 0.01 << 10.0;
    QTest::newRow("no positive data") << Values{-5.0, -1.0} << -10.0 << 0.0 << 0.001 << 1.0;
    QTest::newRow("no data") << Values{} << 0.0 << 1000.0 << 1.0 << 1000.0;
    QTest::newRow("no data, reversed") << Values{} << 100.0 << 0.0 << 100.0 << 0.1;
    QTest::newRow("no data, default range") << Values{} << 0.0 << 1.0 << 0.001 << 1.0;
    QTest::newRow("positive range") << Values{5.0, 1000.0} << 20.0 << 1.0 << 20.0 << 1.0;
}

void AxisLogViewportTest::toggle_replacesOnlyTheNonPositiveBound()
{
    QFETCH(const Values, values);
    QFETCH(const double, min);
    QFETCH(const double, max);
    QFETCH(const double, logMin);
    QFETCH(const double, logMax);
    auto rig = Rig{};
    rig.showCurve(values);
    rig.yAxis->setViewportRange(min, max);
    Rig::settle();

    auto keyL = QKeyEvent{QEvent::KeyPress, Qt::Key_L, Qt::NoModifier};
    rig.yAxis->keyPressEvent(&keyL);

    QVERIFY(rig.yAxis->logScale());
    if (rig.yAxis->hasDataRange()) {
        COMPARE_VIEWPORT(rig.yAxis, logMin, logMax);
    }
    Rig::settle();
    COMPARE_VIEWPORT(rig.yAxis, logMin, logMax);
}

void AxisLogViewportTest::toggle_keepsRoomForTheSmallestBar()
{
    auto rig = Rig{};
    rig.bars.setData(QVariantList{1.0, 10.0, 1000.0});
    rig.yAxis->setViewportRange(0.0, 1000.0);

    rig.yAxis->setLogScale(true);
    COMPARE_VIEWPORT(rig.yAxis, 0.1, 1000.0);

    rig.yAxis->setLogScale(false);
    rig.yAxis->setViewportRange(100.0, 0.0);
    rig.yAxis->setLogScale(true);
    COMPARE_VIEWPORT(rig.yAxis, 100.0, 0.1);
}

void AxisLogViewportTest::toggle_keepsRangePadding_data()
{
    QTest::addColumn<double>("min");
    QTest::addColumn<double>("max");
    QTest::addColumn<double>("logMin");
    QTest::addColumn<double>("logMax");

    QTest::newRow("starts at 0") << 0.0 << 500.0 << 1.0 << 500.0;
    QTest::newRow("both bounds") << -10.0 << 0.0 << 1.0 << 10000.0;
    // The view would otherwise show nothing but a part of the padding.
    QTest::newRow("data above the view") << 0.0 << 5.0 << 0.005 << 5.0;
}

void AxisLogViewportTest::toggle_keepsRangePadding()
{
    QFETCH(const double, min);
    QFETCH(const double, max);
    QFETCH(const double, logMin);
    QFETCH(const double, logMax);
    auto rig = Rig{};
    rig.showCurve({10.0, 1000.0});
    rig.yAxis->setRangePadding(0.5);
    rig.yAxis->setViewportRange(min, max);

    rig.yAxis->setLogScale(true);

    COMPARE_VIEWPORT(rig.yAxis, logMin, logMax);
}

void AxisLogViewportTest::toggle_withoutData_waitsForDataSetInTheSameTurn()
{
    auto rig = Rig{};
    rig.yAxis->setViewportRange(0.0, 1000.0);
    rig.yAxis->setLogScale(true);
    rig.showCurve({0.02, 1000.0});

    Rig::settle();

    COMPARE_VIEWPORT(rig.yAxis, 0.02, 1000.0);
}

void AxisLogViewportTest::toggle_keepsAnInfiniteViewport()
{
    constexpr auto kInf = std::numeric_limits<double>::infinity();
    auto rig = Rig{};
    rig.yAxis->setViewportRange(0.0, kInf);
    rig.yAxis->setLogScale(true);
    Rig::settle();
    COMPARE_VIEWPORT(rig.yAxis, 0.0, kInf);
}

void AxisLogViewportTest::toggleBackToLinear_keepsTheRange()
{
    auto rig = Rig{};
    rig.showCurve({0.5, 900.0});
    rig.yAxis->setViewportRange(-100.0, 1000.0);
    rig.yAxis->toggleLogScale();

    rig.yAxis->toggleLogScale();
    Rig::settle();

    COMPARE_VIEWPORT(rig.yAxis, 0.5, 1000.0);
}

void AxisLogViewportTest::toggle_keepsTheRangeInsideTheLimits_data()
{
    QTest::addColumn<Values>("values");
    QTest::addColumn<double>("lowerBound");
    QTest::addColumn<double>("upperBound");
    QTest::addColumn<double>("logMin");
    QTest::addColumn<double>("logMax");

    const auto values = Values{5.0, 1000.0};
    QTest::newRow("not effective on a log scale") << values << 0.0 << 2000.0 << 5.0 << 1000.0;
    // The limit replaces the bound, and the other bound stays.
    QTest::newRow("above the smallest value") << values << 10.0 << 5000.0 << 10.0 << 1000.0;
    QTest::newRow("above three decades, no data") << Values{} << 10.0 << 5000.0 << 10.0 << 1000.0;
    // As any range past an upper limit, the range shifts down with its span in log space.
    QTest::newRow("below the kept bound") << values << 0.0 << 500.0 << 2.5 << 500.0;
}

void AxisLogViewportTest::toggle_keepsTheRangeInsideTheLimits()
{
    QFETCH(const Values, values);
    QFETCH(const double, lowerBound);
    QFETCH(const double, upperBound);
    QFETCH(const double, logMin);
    QFETCH(const double, logMax);
    auto rig = Rig{};
    rig.showCurve(values);
    rig.yAxis->limits()->setLowerBound(lowerBound);
    rig.yAxis->limits()->setUpperBound(upperBound);
    rig.yAxis->setViewportRange(0.0, 1000.0);

    rig.yAxis->setLogScale(true);
    Rig::settle();

    COMPARE_VIEWPORT(rig.yAxis, logMin, logMax);
}

void AxisLogViewportTest::toggle_withAutoRescaleFitsTheData()
{
    auto rig = Rig{};
    rig.yAxis->setViewportRange(1.0, 0.0);
    rig.yAxis->setAutoRescale(true);
    rig.showCurve({-5.0, 2.0, 900.0});
    COMPARE_VIEWPORT(rig.yAxis, 900.0, -5.0);

    rig.yAxis->setLogScale(true);

    COMPARE_VIEWPORT(rig.yAxis, 900.0, 2.0);
}

void AxisLogViewportTest::toggle_withAutoScrollShowsAPositiveRange()
{
    auto rig = Rig{};
    rig.showCurve({5.0, 1000.0});
    rig.yAxis->autoScroll()->setSpan(1500.0);
    COMPARE_VIEWPORT(rig.yAxis, -500.0, 1000.0);

    rig.yAxis->setLogScale(true);
    COMPARE_VIEWPORT(rig.yAxis, 5.0, 1000.0);

    rig.yAxis->setLogScale(false);
    COMPARE_VIEWPORT(rig.yAxis, -500.0, 1000.0);
}

void AxisLogViewportTest::declaration_doesNotDependOnThePropertyOrder_data()
{
    QTest::addColumn<QByteArray>("properties");
    QTest::addColumn<Values>("values");
    QTest::addColumn<double>("min");
    QTest::addColumn<double>("max");

    const auto values = Values{5.0, 1000.0};
    QTest::newRow("scale first") << QByteArray{"logScale: true; viewportMin: 0; viewportMax: 1000"} << values << 5.0 << 1000.0;
    QTest::newRow("scale last") << QByteArray{"viewportMin: 0; viewportMax: 1000; logScale: true"} << values << 5.0 << 1000.0;
    QTest::newRow("scale between") << QByteArray{"viewportMax: 1000; logScale: true; viewportMin: 0"} << values << 5.0 << 1000.0;
    QTest::newRow("scale bound") << QByteArray{"property bool on: true; logScale: on; viewportMin: 0; viewportMax: 1000"} << values << 5.0 << 1000.0;
    QTest::newRow("reversed, scale first") << QByteArray{"logScale: true; viewportMin: 1000; viewportMax: 0"} << values << 1000.0 << 5.0;
    QTest::newRow("reversed, scale last") << QByteArray{"viewportMin: 1000; viewportMax: 0; logScale: true"} << values << 1000.0 << 5.0;
    QTest::newRow("reversed, autoRescale") << QByteArray{"autoRescale: true; logScale: true; viewportMin: 1; viewportMax: 0"} << values << 1000.0 << 5.0;
    QTest::newRow("no data, scale first") << QByteArray{"logScale: true; viewportMin: 0; viewportMax: 1000"} << Values{} << 1.0 << 1000.0;
    QTest::newRow("no data, scale last") << QByteArray{"viewportMin: 0; viewportMax: 1000; logScale: true"} << Values{} << 1.0 << 1000.0;
    QTest::newRow("no data, default range") << QByteArray{"logScale: true"} << Values{} << 0.001 << 1.0;
    QTest::newRow("application data range") << QByteArray{"dataMin: 2; logScale: true; dataMax: 50; viewportMin: 0; viewportMax: 100"} << Values{} << 2.0
                                            << 100.0;
}

void AxisLogViewportTest::declaration_doesNotDependOnThePropertyOrder()
{
    QFETCH(const QByteArray, properties);
    QFETCH(const Values, values);
    QFETCH(const double, min);
    QFETCH(const double, max);
    auto engine = QQmlEngine{};
    const auto object = createPlot(engine, properties);
    const auto* plot = qobject_cast<PlotView*>(object.get());
    QVERIFY(plot);
    auto curve = LineCurve{};
    curve.setYAxis(plot->yAxis());
    if (!values.empty()) {
        curve.setData(Values{0.0, values.front(), 1.0, values.back()}, 2);
    }

    Rig::settle();

    COMPARE_VIEWPORT(plot->yAxis(), min, max);
}

void AxisLogViewportTest::declaration_keepsRoomForTheSmallestBar()
{
    auto engine = QQmlEngine{};
    for (const auto* properties : {"logScale: true; viewportMin: 0; viewportMax: 1000", "viewportMin: 0; viewportMax: 1000; logScale: true"}) {
        const auto object = createPlot(engine, properties);
        const auto* plot = qobject_cast<PlotView*>(object.get());
        QVERIFY(plot);
        auto bars = BarSeries{};
        bars.setYAxis(plot->yAxis());
        bars.setData(QVariantList{1.0, 10.0, 1000.0});

        Rig::settle();

        COMPARE_VIEWPORT(plot->yAxis(), 0.1, 1000.0);
    }
}

void AxisLogViewportTest::write_nonPositiveBoundIsReplacedOnceControlReturns()
{
    auto rig = Rig{};
    rig.showCurve({5.0, 1000.0});
    rig.yAxis->setViewportRange(10.0, 1000.0);
    rig.yAxis->setLogScale(true);
    Rig::settle();

    // The second bound may follow, so the first one stays as written until then.
    rig.yAxis->setViewportMin(0.0);
    QCOMPARE(rig.yAxis->viewportMin(), 0.0);
    rig.yAxis->setViewportMax(200.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.yAxis, 5.0, 200.0);

    rig.yAxis->setViewportRange(100.0, -1.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.yAxis, 100.0, 5.0);
}

void AxisLogViewportTest::write_withoutAPlotIsReplacedToo()
{
    auto axis = Axis{};
    axis.setLogScale(true);
    axis.setViewportRange(0.0, 100.0);
    Rig::settle();
    COMPARE_VIEWPORT(&axis, 0.1, 100.0);
}

void AxisLogViewportTest::write_whileLinearIsKept()
{
    auto rig = Rig{};
    rig.showCurve({5.0, 1000.0});
    rig.yAxis->setViewportRange(-10.0, 0.0);
    Rig::settle();
    COMPARE_VIEWPORT(rig.yAxis, -10.0, 0.0);
}

} // namespace QAccelPlot

using QAccelPlot::AxisLogViewportTest;
QTEST_MAIN(AxisLogViewportTest)
#include "tst_axis_log_viewport.moc"
