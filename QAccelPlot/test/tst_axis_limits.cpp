//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"

#include <QMetaProperty>
#include <QSignalSpy>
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

    // Returns control to the event loop, where the clamp of ranges set from code runs.
    static void settle()
    {
        QCoreApplication::processEvents();
    }

    QAccelPlot::PlotView plot;
    QAccelPlot::Axis* xAxis{new QAccelPlot::Axis{&plot}};
    QAccelPlot::Axis* yAxis{new QAccelPlot::Axis{&plot}};
};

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
    void rangeFromCode_isClampedOnceControlReturnsToTheEventLoop();
    void boundsAndRange_sameResultInEitherOrder();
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

void TestAxisLimits::rangeFromCode_isClampedOnceControlReturnsToTheEventLoop()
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

QTEST_MAIN(TestAxisLimits)
#include "tst_axis_limits.moc"
