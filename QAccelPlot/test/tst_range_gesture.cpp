//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/internal/RangeGesture.hpp"

#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>

namespace QAccelPlot {

using Internal::pannedRange;
using Internal::wheelZoomFactor;
using Internal::zoomedRange;

namespace {

constexpr auto kTolerance = 1e-12;

bool fuzzyEqual(const qreal actual, const qreal expected)
{
    return std::abs(actual - expected) <= kTolerance * std::max(1.0, std::abs(expected));
}

} // namespace

#define QCOMPARE_NEAR(actual, expected)                                                                                                                        \
    QVERIFY2(fuzzyEqual((actual), (expected)), qPrintable(QStringLiteral("actual %1, expected %2").arg(actual, 0, 'g', 17).arg(expected, 0, 'g', 17)))

class RangeGestureTest : public QObject {
    Q_OBJECT

private slots:
    void panShiftsByFractionOfSpan();
    void panInLogSpaceKeepsRatio();
    void panOfReversedRangeFollowsItsDirection();
    void panOfNonPositiveLogRangeIsLinear();
    void zeroPanReturnsRangeUnchanged();
    void zoomKeepsAnchorInPlace();
    void zoomInLogSpaceKeepsAnchorInPlace();
    void zoomOutUndoesZoomIn();
    void zoomPastTheRangeOfADoubleReturnsRangeUnchanged_data();
    void zoomPastTheRangeOfADoubleReturnsRangeUnchanged();
    void panPastTheRangeOfADoubleReturnsRangeUnchanged_data();
    void panPastTheRangeOfADoubleReturnsRangeUnchanged();
    void zoomOfRangeWiderThanTheLargestDouble_data();
    void zoomOfRangeWiderThanTheLargestDouble();
    void panOfRangeWiderThanTheLargestDouble();
    void repeatedLogZoomOutStaysUsable();
    void deepZoomInStaysZoomable_data();
    void deepZoomInStaysZoomable();
    void panThatRoundsBoundsTogetherReturnsRangeUnchanged();
    void wheelZoomFactorIsReciprocalWhenZoomingOut();
    void wheelZoomFactorAlwaysZooms();
};

void RangeGestureTest::panShiftsByFractionOfSpan()
{
    const auto raised = pannedRange({10.0, 30.0}, 0.25, false);
    QCOMPARE_NEAR(raised.min, 15.0);
    QCOMPARE_NEAR(raised.max, 35.0);

    const auto lowered = pannedRange({10.0, 30.0}, -0.5, false);
    QCOMPARE_NEAR(lowered.min, 0.0);
    QCOMPARE_NEAR(lowered.max, 20.0);
}

void RangeGestureTest::panInLogSpaceKeepsRatio()
{
    // Half of two decades is one decade.
    const auto range = pannedRange({1.0, 100.0}, 0.5, true);
    QCOMPARE_NEAR(range.min, 10.0);
    QCOMPARE_NEAR(range.max, 1000.0);
}

void RangeGestureTest::panOfReversedRangeFollowsItsDirection()
{
    // A positive fraction moves the range toward its max, which is below its min.
    const auto range = pannedRange({30.0, 10.0}, 0.25, false);
    QCOMPARE_NEAR(range.min, 25.0);
    QCOMPARE_NEAR(range.max, 5.0);
}

void RangeGestureTest::panOfNonPositiveLogRangeIsLinear()
{
    const auto range = pannedRange({-10.0, 10.0}, 0.5, true);
    QCOMPARE_NEAR(range.min, 0.0);
    QCOMPARE_NEAR(range.max, 20.0);
}

void RangeGestureTest::zeroPanReturnsRangeUnchanged()
{
    const auto range = pannedRange({0.3, 0.7}, 0.0, true);
    QCOMPARE(range.min, 0.3);
    QCOMPARE(range.max, 0.7);
}

void RangeGestureTest::zoomKeepsAnchorInPlace()
{
    // The pivot value, a quarter into the range, is 20.
    const auto range = zoomedRange({0.0, 80.0}, 0.5, 0.25, false);
    QCOMPARE_NEAR(range.min, 10.0);
    QCOMPARE_NEAR(range.max, 50.0);
    QCOMPARE_NEAR(range.min + 0.25 * (range.max - range.min), 20.0);
}

void RangeGestureTest::zoomInLogSpaceKeepsAnchorInPlace()
{
    // The pivot value, halfway through four decades, is 100.
    const auto range = zoomedRange({1.0, 10000.0}, 0.5, 0.5, true);
    QCOMPARE_NEAR(range.min, 10.0);
    QCOMPARE_NEAR(range.max, 1000.0);
}

void RangeGestureTest::zoomOutUndoesZoomIn()
{
    const auto zoomedIn = zoomedRange({-4.0, 12.0}, wheelZoomFactor(0.9, true), 0.3, false);
    const auto restored = zoomedRange(zoomedIn, wheelZoomFactor(0.9, false), 0.3, false);
    QCOMPARE_NEAR(restored.min, -4.0);
    QCOMPARE_NEAR(restored.max, 12.0);
}

void RangeGestureTest::zoomPastTheRangeOfADoubleReturnsRangeUnchanged_data()
{
    QTest::addColumn<qreal>("min");
    QTest::addColumn<qreal>("max");
    QTest::addColumn<bool>("logarithmic");

    // Tripling 400 decades reaches 10^-600 and 10^600, which a double stores as 0 and infinity.
    QTest::newRow("log") << 1e-200 << 1e200 << true;
    QTest::newRow("linear") << -1e308 << 1e308 << false;
}

void RangeGestureTest::zoomPastTheRangeOfADoubleReturnsRangeUnchanged()
{
    QFETCH(const qreal, min);
    QFETCH(const qreal, max);
    QFETCH(const bool, logarithmic);

    // Compared exactly: QCOMPARE takes any two values near zero for equal.
    const auto range = zoomedRange({min, max}, 3.0, 0.5, logarithmic);
    QVERIFY(range.min == min);
    QVERIFY(range.max == max);
}

void RangeGestureTest::panPastTheRangeOfADoubleReturnsRangeUnchanged_data()
{
    QTest::addColumn<qreal>("min");
    QTest::addColumn<qreal>("max");
    QTest::addColumn<qreal>("fraction");
    QTest::addColumn<bool>("logarithmic");

    QTest::newRow("log up") << 1e300 << 1e308 << 1.0 << true;
    QTest::newRow("log down") << 1e-308 << 1e-300 << -4.0 << true;
    QTest::newRow("linear up") << 1e307 << 1.5e308 << 1.0 << false;
    QTest::newRow("linear down") << -1.5e308 << -1e307 << -1.0 << false;
}

void RangeGestureTest::panPastTheRangeOfADoubleReturnsRangeUnchanged()
{
    QFETCH(const qreal, min);
    QFETCH(const qreal, max);
    QFETCH(const qreal, fraction);
    QFETCH(const bool, logarithmic);

    const auto range = pannedRange({min, max}, fraction, logarithmic);
    QVERIFY(range.min == min);
    QVERIFY(range.max == max);
}

void RangeGestureTest::zoomOfRangeWiderThanTheLargestDouble_data()
{
    QTest::addColumn<qreal>("min");
    QTest::addColumn<qreal>("max");
    QTest::addColumn<qreal>("pivot");
    QTest::addColumn<qreal>("expectedMin");
    QTest::addColumn<qreal>("expectedMax");

    // The span, 2e308, exceeds the largest double, but the zoomed bounds are finite. Halving the
    // span keeps the pivot value in place: 0 at the center, -5e307 a quarter into the range.
    QTest::newRow("center") << -1e308 << 1e308 << 0.5 << -5e307 << 5e307;
    QTest::newRow("off center") << -1e308 << 1e308 << 0.25 << -7.5e307 << 2.5e307;
    QTest::newRow("reversed") << 1e308 << -1e308 << 0.5 << 5e307 << -5e307;
}

void RangeGestureTest::zoomOfRangeWiderThanTheLargestDouble()
{
    QFETCH(const qreal, min);
    QFETCH(const qreal, max);
    QFETCH(const qreal, pivot);
    QFETCH(const qreal, expectedMin);
    QFETCH(const qreal, expectedMax);

    const auto range = zoomedRange({min, max}, 0.5, pivot, false);
    QCOMPARE_NEAR(range.min, expectedMin);
    QCOMPARE_NEAR(range.max, expectedMax);
}

void RangeGestureTest::panOfRangeWiderThanTheLargestDouble()
{
    // A quarter of the 2e308 span is 5e307; both shifted bounds are finite.
    const auto range = pannedRange({-1e308, 1e308}, -0.25, false);
    QCOMPARE_NEAR(range.min, -1.5e308);
    QCOMPARE_NEAR(range.max, 5e307);
}

void RangeGestureTest::repeatedLogZoomOutStaysUsable()
{
    auto range = Range{1.0, 1000.0};
    for (auto step = 0; step < 200; ++step) {
        range = zoomedRange(range, wheelZoomFactor(0.9, false), 0.5, true);
    }
    QVERIFY(std::isfinite(range.max));
    QVERIFY(range.min > 0.0);
    QVERIFY(range.min < range.max);

    // The range still zooms back in.
    const auto narrowed = zoomedRange(range, wheelZoomFactor(0.9, true), 0.5, true);
    QVERIFY(narrowed.min > range.min);
    QVERIFY(narrowed.max < range.max);
}

void RangeGestureTest::deepZoomInStaysZoomable_data()
{
    QTest::addColumn<qreal>("min");
    QTest::addColumn<qreal>("max");
    QTest::addColumn<qreal>("pivot");
    QTest::addColumn<bool>("logarithmic");

    QTest::newRow("linear far from zero") << 1e6 << 1e6 + 1.0 << 0.5 << false;
    QTest::newRow("linear off center") << -3.0 << 7.0 << 0.3 << false;
    QTest::newRow("linear toward zero") << 0.0 << 1.0 << 0.0 << false;
    QTest::newRow("log far from one") << 1e6 << 1e8 << 0.5 << true;
    QTest::newRow("log around one") << 0.5 << 2.0 << 0.5 << true;
    QTest::newRow("log toward large values") << 1e299 << 1e300 << 1.0 << true;
}

void RangeGestureTest::deepZoomInStaysZoomable()
{
    QFETCH(const qreal, min);
    QFETCH(const qreal, max);
    QFETCH(const qreal, pivot);
    QFETCH(const bool, logarithmic);

    auto range = Range{min, max};
    for (auto step = 0; step < 3000; ++step) {
        range = zoomedRange(range, wheelZoomFactor(0.5, true), pivot, logarithmic);
        QVERIFY2(range.min < range.max, qPrintable(QStringLiteral("step %1: [%2, %3]").arg(step).arg(range.min, 0, 'g', 17).arg(range.max, 0, 'g', 17)));
    }

    const auto widened = zoomedRange(range, wheelZoomFactor(0.99, false), pivot, logarithmic);
    QVERIFY(widened.max - widened.min > range.max - range.min);
}

void RangeGestureTest::panThatRoundsBoundsTogetherReturnsRangeUnchanged()
{
    // A one-ulp range at 1 shifted to 3, where both bounds round to the same double.
    const auto max = std::nextafter(1.0, 2.0);
    const auto range = pannedRange({1.0, max}, 2.0 / (max - 1.0), false);
    QVERIFY(range.min == 1.0);
    QVERIFY(range.max == max);
}

void RangeGestureTest::wheelZoomFactorIsReciprocalWhenZoomingOut()
{
    QCOMPARE_NEAR(wheelZoomFactor(0.8, true), 0.8);
    QCOMPARE_NEAR(wheelZoomFactor(0.8, false), 1.25);
}

void RangeGestureTest::wheelZoomFactorAlwaysZooms()
{
    QCOMPARE_NEAR(wheelZoomFactor(0.0, true), 0.01);
    QCOMPARE_NEAR(wheelZoomFactor(-1.0, true), 0.01);
    QCOMPARE_NEAR(wheelZoomFactor(1.0, true), 0.99);
    QCOMPARE_NEAR(wheelZoomFactor(2.0, true), 0.99);
}

} // namespace QAccelPlot

using QAccelPlot::RangeGestureTest;
QTEST_GUILESS_MAIN(RangeGestureTest)
#include "tst_range_gesture.moc"
