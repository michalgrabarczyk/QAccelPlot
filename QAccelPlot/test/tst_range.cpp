//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/Range.hpp"

#include <QtTest/QtTest>

#include <limits>
#include <optional>

namespace QAccelPlot {

namespace {

constexpr auto kInf = std::numeric_limits<double>::infinity();
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();

} // namespace

class RangeTest : public QObject {
    Q_OBJECT

private slots:
    void accumulatorCoversWhatItIncludes();
};

void RangeTest::accumulatorCoversWhatItIncludes()
{
    auto accumulator = RangeAccumulator{};
    QVERIFY(!accumulator.range());

    accumulator.include(kNaN);
    QVERIFY(!accumulator.range());

    accumulator.include(3.0);
    accumulator.include(-1.0);
    accumulator.include(std::nullopt);
    QCOMPARE(accumulator.range()->min, -1.0);
    QCOMPARE(accumulator.range()->max, 3.0);

    accumulator.include(Range{2.0, 7.0});
    QCOMPARE(accumulator.range()->min, -1.0);
    QCOMPARE(accumulator.range()->max, 7.0);

    auto resumed = RangeAccumulator{Range{5.0, 6.0}};
    resumed.include(kInf);
    QCOMPARE(resumed.range()->min, 5.0);
    QCOMPARE(resumed.range()->max, kInf);
}

} // namespace QAccelPlot

QTEST_APPLESS_MAIN(QAccelPlot::RangeTest)
#include "tst_range.moc"
