//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"

#include <QQmlParserStatus>
#include <QRegularExpression>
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
    void rangePadding_isZeroByDefaultAndIgnoresInvalidValues();
    void rangePadding_padsBothEnds_data();
    void rangePadding_padsBothEnds();
    void rangePadding_extremeValuesGiveAFiniteRange_data();
    void rangePadding_extremeValuesGiveAFiniteRange();
    void rangePadding_stopsAtTheLimits_data();
    void rangePadding_stopsAtTheLimits();
    void rangePadding_changeRefitsOnlyWithAutoRescale();
    void rangePadding_changedLimitsRefit_data();
    void rangePadding_changedLimitsRefit();
    void rangePadding_changedLimitsKeepAViewThatDoesNotFollow();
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

void AxisRescaleTest::rangePadding_isZeroByDefaultAndIgnoresInvalidValues()
{
    auto axis = Axis{};
    QCOMPARE(axis.rangePadding(), 0.0);
    axis.setRangePadding(0.25);
    auto changedSpy = QSignalSpy{&axis, &Axis::rangePaddingChanged};

    const auto infinity = std::numeric_limits<double>::infinity();
    for (const auto invalid : {-0.1, std::numeric_limits<double>::quiet_NaN(), infinity, -infinity}) {
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("rangePadding must be finite and not negative")});
        axis.setRangePadding(invalid);
        QCOMPARE(axis.rangePadding(), 0.25);
    }
    QCOMPARE(changedSpy.count(), 0);
}

void AxisRescaleTest::rangePadding_padsBothEnds_data()
{
    QTest::addColumn<bool>("logarithmic");
    QTest::addColumn<double>("padding");
    QTest::addColumn<double>("dataMin");
    QTest::addColumn<double>("dataMax");
    QTest::addColumn<double>("expectedMin");
    QTest::addColumn<double>("expectedMax");
    QTest::newRow("linear") << false << 0.1 << 20.0 << 30.0 << 19.0 << 31.0;
    QTest::newRow("linear, more than the span") << false << 2.0 << -5.0 << 5.0 << -25.0 << 25.0;
    QTest::newRow("linear, flat data") << false << 0.5 << 50.0 << 50.0 << 45.0 << 55.0;
    QTest::newRow("log") << true << 0.5 << 1.0 << 100.0 << 0.1 << 1000.0;
    QTest::newRow("log, flat data") << true << 0.5 << 10.0 << 10.0 << 1.0 << 100.0;
}

void AxisRescaleTest::rangePadding_padsBothEnds()
{
    QFETCH(const bool, logarithmic);
    QFETCH(const double, padding);
    QFETCH(const double, dataMin);
    QFETCH(const double, dataMax);
    QFETCH(const double, expectedMin);
    QFETCH(const double, expectedMax);
    auto axis = Axis{};
    axis.setLogScale(logarithmic);
    axis.setRangePadding(padding);
    axis.setDataRange(dataMin, dataMax);

    axis.setViewportRange(1.0, 2.0);
    axis.rescaleToData();
    QCOMPARE(axis.viewportMin(), expectedMin);
    QCOMPARE(axis.viewportMax(), expectedMax);

    axis.setViewportRange(2.0, 1.0);
    axis.rescaleToData();
    QCOMPARE(axis.viewportMin(), expectedMax);
    QCOMPARE(axis.viewportMax(), expectedMin);
}

void AxisRescaleTest::rangePadding_extremeValuesGiveAFiniteRange_data()
{
    QTest::addColumn<bool>("logarithmic");
    QTest::addColumn<double>("padding");
    QTest::addColumn<double>("dataMin");
    QTest::addColumn<double>("dataMax");
    const auto largest = std::numeric_limits<double>::max();
    const auto smallest = std::numeric_limits<double>::denorm_min();
    QTest::newRow("linear, largest data range") << false << 0.1 << -largest << largest;
    QTest::newRow("linear, largest padding") << false << largest << 20.0 << 30.0;
    QTest::newRow("linear, largest padding of negative data") << false << largest << -30.0 << -20.0;
    QTest::newRow("linear, largest padding of the smallest span") << false << largest << 0.0 << smallest;
    QTest::newRow("log, largest data range") << true << 0.1 << smallest << largest;
    QTest::newRow("log, largest padding") << true << largest << 20.0 << 30.0;
}

void AxisRescaleTest::rangePadding_extremeValuesGiveAFiniteRange()
{
    QFETCH(const bool, logarithmic);
    QFETCH(const double, padding);
    QFETCH(const double, dataMin);
    QFETCH(const double, dataMax);
    auto axis = Axis{};
    axis.setLogScale(logarithmic);
    axis.setRangePadding(padding);
    axis.setDataRange(dataMin, dataMax);

    axis.rescaleToData();

    QVERIFY(std::isfinite(axis.viewportMin()));
    QVERIFY(std::isfinite(axis.viewportMax()));
    QVERIFY(axis.viewportMin() <= dataMin);
    QVERIFY(axis.viewportMax() >= dataMax);
    if (logarithmic) {
        QVERIFY(axis.viewportMin() > 0.0);
    }
}

void AxisRescaleTest::rangePadding_stopsAtTheLimits_data()
{
    QTest::addColumn<double>("lowerBound");
    QTest::addColumn<double>("upperBound");
    QTest::addColumn<double>("expectedMin");
    QTest::addColumn<double>("expectedMax");
    const auto unset = std::numeric_limits<double>::quiet_NaN();
    QTest::newRow("beyond the padding") << 0.0 << 50.0 << 19.0 << 31.0;
    QTest::newRow("inside the lower padding") << 19.5 << unset << 19.5 << 31.0;
    QTest::newRow("inside the upper padding") << unset << 30.5 << 19.0 << 30.5;
    QTest::newRow("at the data") << 20.0 << unset << 20.0 << 31.0;
    QTest::newRow("equal bounds") << 50.0 << 50.0 << 45.0 << 55.0;
}

void AxisRescaleTest::rangePadding_stopsAtTheLimits()
{
    QFETCH(const double, lowerBound);
    QFETCH(const double, upperBound);
    QFETCH(const double, expectedMin);
    QFETCH(const double, expectedMax);
    auto axis = Axis{};
    axis.setRangePadding(0.1);
    axis.limits()->setLowerBound(lowerBound);
    axis.limits()->setUpperBound(upperBound);
    axis.setDataRange(20.0, 30.0);

    axis.rescaleToData();

    QCOMPARE(axis.viewportMin(), expectedMin);
    QCOMPARE(axis.viewportMax(), expectedMax);
}

void AxisRescaleTest::rangePadding_changeRefitsOnlyWithAutoRescale()
{
    auto axis = Axis{};
    axis.setDataRange(20.0, 30.0);
    axis.setViewportRange(22.0, 24.0);

    axis.setRangePadding(0.1);
    QCOMPARE(axis.viewportMin(), 22.0);
    QCOMPARE(axis.viewportMax(), 24.0);

    axis.setAutoRescale(true);
    QCOMPARE(axis.viewportMin(), 19.0);
    QCOMPARE(axis.viewportMax(), 31.0);

    axis.setRangePadding(0.2);
    QCOMPARE(axis.viewportMin(), 18.0);
    QCOMPARE(axis.viewportMax(), 32.0);

    axis.setDataRange(20.0, 40.0);
    QCOMPARE(axis.viewportMin(), 16.0);
    QCOMPARE(axis.viewportMax(), 44.0);
}

void AxisRescaleTest::rangePadding_changedLimitsRefit_data()
{
    QTest::addColumn<double>("padding");
    QTest::addColumn<double>("lowerBound");
    QTest::addColumn<double>("upperBound");
    QTest::addColumn<double>("expectedMin");
    QTest::addColumn<double>("expectedMax");
    const auto unset = std::numeric_limits<double>::quiet_NaN();
    QTest::newRow("lower bound at the data") << 0.1 << 20.0 << unset << 20.0 << 31.0;
    QTest::newRow("upper bound at the data") << 0.1 << unset << 30.0 << 19.0 << 30.0;
    QTest::newRow("both bounds") << 0.1 << 19.5 << 30.5 << 19.5 << 30.5;
    QTest::newRow("both bounds above the first ones") << 0.1 << 200.0 << 250.0 << 200.0 << 211.0;
    QTest::newRow("no padding, shifted") << 0.0 << 25.0 << unset << 25.0 << 35.0;
}

void AxisRescaleTest::rangePadding_changedLimitsRefit()
{
    QFETCH(const double, padding);
    QFETCH(const double, lowerBound);
    QFETCH(const double, upperBound);
    QFETCH(const double, expectedMin);
    QFETCH(const double, expectedMax);
    for (const auto lowerFirst : {true, false}) {
        auto axis = Axis{};
        axis.setAutoRescale(true);
        axis.setRangePadding(padding);
        axis.limits()->setLowerBound(0.0);
        axis.limits()->setUpperBound(100.0);
        axis.setDataRange(20.0, 30.0);
        QCoreApplication::processEvents();

        if (lowerFirst) {
            axis.limits()->setLowerBound(lowerBound);
            axis.limits()->setUpperBound(upperBound);
        } else {
            axis.limits()->setUpperBound(upperBound);
            axis.limits()->setLowerBound(lowerBound);
        }
        QCoreApplication::processEvents();
        QCOMPARE(axis.viewportMin(), expectedMin);
        QCOMPARE(axis.viewportMax(), expectedMax);
    }
}

void AxisRescaleTest::rangePadding_changedLimitsKeepAViewThatDoesNotFollow()
{
    auto axis = Axis{};
    axis.setRangePadding(0.1);
    axis.setDataRange(20.0, 30.0);
    axis.setViewportRange(19.0, 31.0);

    axis.limits()->setLowerBound(20.0);
    QCoreApplication::processEvents();

    QCOMPARE(axis.viewportMin(), 20.0);
    QCOMPARE(axis.viewportMax(), 32.0);
}

} // namespace QAccelPlot

using QAccelPlot::AxisRescaleTest;
QTEST_MAIN(AxisRescaleTest)
#include "tst_axis_rescale.moc"
