//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"

#include <QQmlParserStatus>
#include <QSignalSpy>
#include <QtTest/QtTest>
#include <cmath>
#include <limits>

namespace QAccelPlot {

class AxisRescaleTest : public QObject {
    Q_OBJECT

private slots:
    void extremeFlatDataKeepsFiniteRange_data();
    void extremeFlatDataKeepsFiniteRange();
    void flatLinearData_synthesizesRangeAroundValue();
    void flatLinearZeroData_usesFixedFallbackRange();
    void flatLinearTinyValue_keepsRangeProportionalToMagnitude();
    void flatLogScaleData_synthesizesPositiveRange();
    void flatNonPositiveLogScaleData_synthesizesPositiveRange();
    void nonFlatNonPositiveLogScaleData_synthesizesPositiveRange();
    void rescaleToData_emitsRangeChangedOnce();
    void rescaleToData_keepsReversedDirection_data();
    void rescaleToData_keepsReversedDirection();
    void autoRescale_isOffByDefault();
    void autoRescale_enablingFitsCurrentDataRange();
    void autoRescale_followsDataRangeChanges();
    void autoRescale_replacesManualViewportOnNextDataRangeChange();
    void autoRescale_emitsRangeChangedOncePerDataRangeUpdate();
    void autoRescale_flatDataSynthesizesRange();
    void autoRescale_logScaleKeepsViewportPositive();
    void autoRescale_fitsDeclaredRangeOnComponentCompletion();
    void autoRescale_keepsReversedDirection();
    void autoRescale_keepsDeclaredReversedDirection();
    void autoRescale_partlyDeclaredViewportDoesNotReverseTheAxis();
};

void AxisRescaleTest::extremeFlatDataKeepsFiniteRange_data()
{
    QTest::addColumn<double>("value");
    QTest::addColumn<bool>("logarithmic");
    const auto largest = std::numeric_limits<double>::max();
    const auto smallest = std::numeric_limits<double>::denorm_min();
    QTest::newRow("linear-positive") << largest << false;
    QTest::newRow("linear-negative") << -largest << false;
    QTest::newRow("linear-subnormal") << smallest << false;
    QTest::newRow("log-large") << largest << true;
    QTest::newRow("log-subnormal") << smallest << true;
}

void AxisRescaleTest::extremeFlatDataKeepsFiniteRange()
{
    QFETCH(const double, value);
    QFETCH(const bool, logarithmic);
    auto axis = Axis{};
    axis.setLogScale(logarithmic);
    axis.setDataRange(value, value);
    axis.rescaleToData();
    QVERIFY(std::isfinite(axis.viewportMin()));
    QVERIFY(std::isfinite(axis.viewportMax()));
    QVERIFY(axis.viewportMin() < axis.viewportMax());
    QVERIFY(axis.viewportMin() <= value);
    QVERIFY(axis.viewportMax() >= value);
    if (logarithmic) {
        QVERIFY(axis.viewportMin() > 0.0);
    }
}

void AxisRescaleTest::flatLinearData_synthesizesRangeAroundValue()
{
    auto axis = Axis{};
    axis.setDataMin(5.0);
    axis.setDataMax(5.0);

    axis.rescaleToData();

    QVERIFY(axis.viewportMin() < 5.0);
    QVERIFY(axis.viewportMax() > 5.0);
}

void AxisRescaleTest::flatLinearZeroData_usesFixedFallbackRange()
{
    auto axis = Axis{};
    axis.setDataMin(0.0);
    axis.setDataMax(0.0);

    axis.rescaleToData();

    QCOMPARE(axis.viewportMin(), -1.0);
    QCOMPARE(axis.viewportMax(), 1.0);
}

void AxisRescaleTest::flatLinearTinyValue_keepsRangeProportionalToMagnitude()
{
    auto axis = Axis{};
    axis.setDataMin(1e-12);
    axis.setDataMax(1e-12);

    axis.rescaleToData();

    // A fixed +/-1 fallback would swallow a value this small, rendering it
    // visually indistinguishable from zero. The synthesized range must instead
    // stay proportional to the value's own magnitude.
    QVERIFY(axis.viewportMin() < 1e-12);
    QVERIFY(axis.viewportMax() > 1e-12);
    QVERIFY(axis.viewportMax() - axis.viewportMin() < 1e-10);
}

void AxisRescaleTest::flatLogScaleData_synthesizesPositiveRange()
{
    auto axis = Axis{};
    axis.setLogScale(true);
    axis.setDataMin(10.0);
    axis.setDataMax(10.0);

    axis.rescaleToData();

    QVERIFY(axis.viewportMin() > 0.0);
    QVERIFY(axis.viewportMax() > axis.viewportMin());
}

void AxisRescaleTest::flatNonPositiveLogScaleData_synthesizesPositiveRange()
{
    auto axis = Axis{};
    axis.setLogScale(true);
    axis.setDataMin(-5.0);
    axis.setDataMax(-5.0);

    axis.rescaleToData();

    QVERIFY(axis.viewportMin() > 0.0);
    QVERIFY(axis.viewportMax() > axis.viewportMin());
}

void AxisRescaleTest::nonFlatNonPositiveLogScaleData_synthesizesPositiveRange()
{
    auto axis = Axis{};
    axis.setLogScale(true);
    axis.setDataMin(-10.0);
    axis.setDataMax(-1.0);

    axis.rescaleToData();

    QVERIFY(axis.viewportMin() > 0.0);
    QVERIFY(axis.viewportMax() > axis.viewportMin());
    QCOMPARE(axis.coordToPixel(axis.viewportMax(), 100.0), 100.0);
}

void AxisRescaleTest::rescaleToData_emitsRangeChangedOnce()
{
    auto axis = Axis{};
    axis.setDataMin(-3.0);
    axis.setDataMax(7.0);
    auto rangeSpy = QSignalSpy{&axis, &Axis::rangeChanged};

    axis.rescaleToData();

    QCOMPARE(rangeSpy.count(), 1);
    QCOMPARE(axis.viewportMin(), -3.0);
    QCOMPARE(axis.viewportMax(), 7.0);
}

void AxisRescaleTest::rescaleToData_keepsReversedDirection_data()
{
    QTest::addColumn<bool>("logarithmic");
    QTest::addColumn<double>("dataMin");
    QTest::addColumn<double>("dataMax");
    QTest::addColumn<double>("expectedMin");
    QTest::addColumn<double>("expectedMax");
    QTest::newRow("linear") << false << 10.0 << 90.0 << 90.0 << 10.0;
    QTest::newRow("linear, flat data") << false << 50.0 << 50.0 << 55.0 << 45.0;
    QTest::newRow("log") << true << 10.0 << 90.0 << 90.0 << 10.0;
}

void AxisRescaleTest::rescaleToData_keepsReversedDirection()
{
    QFETCH(const bool, logarithmic);
    QFETCH(const double, dataMin);
    QFETCH(const double, dataMax);
    QFETCH(const double, expectedMin);
    QFETCH(const double, expectedMax);
    auto axis = Axis{};
    axis.setLogScale(logarithmic);
    axis.setViewportRange(1000.0, 1.0);
    axis.setDataRange(dataMin, dataMax);

    axis.rescaleToData();

    QCOMPARE(axis.viewportMin(), expectedMin);
    QCOMPARE(axis.viewportMax(), expectedMax);
}

void AxisRescaleTest::autoRescale_isOffByDefault()
{
    auto axis = Axis{};
    QVERIFY(!axis.autoRescale());

    axis.setDataRange(-3.0, 7.0);

    QCOMPARE(axis.viewportMin(), 0.0);
    QCOMPARE(axis.viewportMax(), 1.0);
}

void AxisRescaleTest::autoRescale_enablingFitsCurrentDataRange()
{
    auto axis = Axis{};
    axis.setDataRange(-3.0, 7.0);
    auto changedSpy = QSignalSpy{&axis, &Axis::autoRescaleChanged};

    axis.setAutoRescale(true);

    QCOMPARE(changedSpy.count(), 1);
    QCOMPARE(axis.viewportMin(), -3.0);
    QCOMPARE(axis.viewportMax(), 7.0);

    axis.setAutoRescale(true);
    QCOMPARE(changedSpy.count(), 1);
}

void AxisRescaleTest::autoRescale_followsDataRangeChanges()
{
    auto axis = Axis{};
    axis.setAutoRescale(true);

    axis.setDataRange(2.0, 4.0);
    QCOMPARE(axis.viewportMin(), 2.0);
    QCOMPARE(axis.viewportMax(), 4.0);

    axis.setDataMax(9.0);
    QCOMPARE(axis.viewportMin(), 2.0);
    QCOMPARE(axis.viewportMax(), 9.0);

    axis.setDataMin(-1.0);
    QCOMPARE(axis.viewportMin(), -1.0);
    QCOMPARE(axis.viewportMax(), 9.0);

    axis.setAutoRescale(false);
    axis.setDataRange(0.0, 100.0);
    QCOMPARE(axis.viewportMin(), -1.0);
    QCOMPARE(axis.viewportMax(), 9.0);
}

void AxisRescaleTest::autoRescale_replacesManualViewportOnNextDataRangeChange()
{
    auto axis = Axis{};
    axis.setAutoRescale(true);
    axis.setDataRange(2.0, 4.0);

    axis.setViewportMin(2.5);
    axis.setViewportMax(3.5);
    QCOMPARE(axis.viewportMin(), 2.5);
    QCOMPARE(axis.viewportMax(), 3.5);

    axis.setDataRange(2.0, 5.0);
    QCOMPARE(axis.viewportMin(), 2.0);
    QCOMPARE(axis.viewportMax(), 5.0);
}

void AxisRescaleTest::autoRescale_emitsRangeChangedOncePerDataRangeUpdate()
{
    auto axis = Axis{};
    axis.setAutoRescale(true);
    auto rangeSpy = QSignalSpy{&axis, &Axis::rangeChanged};

    axis.setDataRange(-3.0, 7.0);
    QCOMPARE(rangeSpy.count(), 1);

    axis.setDataRange(-3.0, 7.0);
    QCOMPARE(rangeSpy.count(), 1);
}

void AxisRescaleTest::autoRescale_flatDataSynthesizesRange()
{
    auto axis = Axis{};
    axis.setAutoRescale(true);

    axis.setDataRange(5.0, 5.0);

    QVERIFY(axis.viewportMin() < 5.0);
    QVERIFY(axis.viewportMax() > 5.0);
}

void AxisRescaleTest::autoRescale_logScaleKeepsViewportPositive()
{
    auto axis = Axis{};
    axis.setLogScale(true);
    axis.setAutoRescale(true);

    axis.setDataRange(-10.0, 100.0);

    QVERIFY(axis.viewportMin() > 0.0);
    QCOMPARE(axis.viewportMax(), 100.0);
}

void AxisRescaleTest::autoRescale_fitsDeclaredRangeOnComponentCompletion()
{
    // Mirrors a QML declaration that assigns the viewport after autoRescale and the data range.
    auto axis = Axis{};
    auto& parserStatus = static_cast<QQmlParserStatus&>(axis);
    parserStatus.classBegin();
    axis.setAutoRescale(true);
    axis.setDataMin(-2.5);
    axis.setDataMax(2.5);
    axis.setViewportMin(0.0);
    axis.setViewportMax(1.0);

    parserStatus.componentComplete();

    QCOMPARE(axis.viewportMin(), -2.5);
    QCOMPARE(axis.viewportMax(), 2.5);
}

void AxisRescaleTest::autoRescale_keepsReversedDirection()
{
    auto axis = Axis{};
    axis.setViewportRange(1.0, 0.0);
    axis.setAutoRescale(true);

    axis.setDataRange(10.0, 90.0);
    QCOMPARE(axis.viewportMin(), 90.0);
    QCOMPARE(axis.viewportMax(), 10.0);

    axis.setDataRange(20.0, 70.0);
    QCOMPARE(axis.viewportMin(), 70.0);
    QCOMPARE(axis.viewportMax(), 20.0);
}

void AxisRescaleTest::autoRescale_keepsDeclaredReversedDirection()
{
    // Mirrors a QML declaration that assigns the viewport after autoRescale and the data range.
    auto axis = Axis{};
    auto& parserStatus = static_cast<QQmlParserStatus&>(axis);
    parserStatus.classBegin();
    axis.setAutoRescale(true);
    axis.setDataMin(10.0);
    axis.setDataMax(90.0);
    axis.setViewportMin(1.0);
    axis.setViewportMax(0.0);

    parserStatus.componentComplete();

    QCOMPARE(axis.viewportMin(), 90.0);
    QCOMPARE(axis.viewportMax(), 10.0);
}

void AxisRescaleTest::autoRescale_partlyDeclaredViewportDoesNotReverseTheAxis()
{
    // Mirrors a QML declaration of the viewport 5 to 10 that assigns autoRescale while the viewport is still 5 to 1.
    auto axis = Axis{};
    auto& parserStatus = static_cast<QQmlParserStatus&>(axis);
    parserStatus.classBegin();
    axis.setDataMin(0.0);
    axis.setDataMax(100.0);
    axis.setViewportMin(5.0);
    axis.setAutoRescale(true);
    axis.setViewportMax(10.0);

    parserStatus.componentComplete();

    QCOMPARE(axis.viewportMin(), 0.0);
    QCOMPARE(axis.viewportMax(), 100.0);
}

} // namespace QAccelPlot

using QAccelPlot::AxisRescaleTest;
QTEST_MAIN(AxisRescaleTest)
#include "tst_axis_rescale.moc"
