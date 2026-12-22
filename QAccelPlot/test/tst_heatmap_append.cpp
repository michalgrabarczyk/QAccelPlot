//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/inspection/SeriesInspection.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QQmlComponent>
#include <QQmlEngine>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>
#include <memory>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr auto kInfinity = std::numeric_limits<double>::infinity();
constexpr auto kEpochSeconds = 1'789'032'600.0;

using Values = std::vector<double>;

// Returns the values of a heatmap row by row, read cell by cell.
Values cells(const HeatmapSeries& heatmap)
{
    auto values = Values{};
    for (auto row = 0; row < heatmap.rows(); ++row) {
        for (auto column = 0; column < heatmap.columns(); ++column) {
            values.push_back(heatmap.valueAt(row, column));
        }
    }
    return values;
}

void expectWarning()
{
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("^HeatmapSeries (received|cannot append|grid of|ignores)")});
}

} // namespace

class HeatmapAppendTest : public QObject {
    Q_OBJECT

private slots:
    void appendedColumnsKeepIndicesRowByRow();
    void appendedRowsFollowTheLastRow();
    void emptyHeatmapTakesItsSizeFromTheFirstBatch();
    void appendsJoinAFilledGrid();
    void mismatchedBatchesAreRejected();
    void logSpacingRejectsAppends();
    void capacityDropsTheOldest_data();
    void capacityDropsTheOldest();
    void batchLargerThanTheCapacityKeepsItsNewest();
    void loweringTheCapacityDropsTheOldest();
    void capacityHoldsForNewValues();
    void cellSpanDefaultsToOne();
    void cellSpanFollowsFromTheEdgesOfAFilledGrid();
    void cellSpanFollowsAReversedGrid();
    void explicitCellSpanWinsOverTheEdges();
    void changingCellSpanKeepsTheStartEdge();
    void invalidCellSpansAreIgnored();
    void edgesDoNotDrift();
    void settingAnEdgeMovesTheGrid();
    void newValuesKeepTheStartEdge();
    void clearedGridContinuesAtItsEnd();
    void edgesPlaceANewGridAfterClearing();
    void changingTheDirectionKeepsTheOtherEdges();
    void changingColumnsReshapesAppendedColumns();
    void appendingDiscardsDataBounds();
    void trimmedValuesDiscardDataBounds();
    void precisionFollowsTheFirstBatch();
    void postedBatchesAreAppendedInOrder();
    void oneChangePerBatch();
    void movingEdgesKeepsBindings();
    void valueRangeShrinksWithDroppedCells_data();
    void valueRangeShrinksWithDroppedCells();
    void valueRangeSwitchesToLogScale();
    void inspectionFollowsTheScrollingGrid();
};

void HeatmapAppendTest::appendedColumnsKeepIndicesRowByRow()
{
    auto heatmap = HeatmapSeries{};
    // Two columns of three rows, each from row 0 up.
    heatmap.appendColumns({1.0, 2.0, 3.0, 10.0, 20.0, 30.0}, 2);
    QCOMPARE(heatmap.columns(), 2);
    QCOMPARE(heatmap.rows(), 3);
    QCOMPARE(heatmap.count(), 6);
    QCOMPARE(cells(heatmap), (Values{1.0, 10.0, 2.0, 20.0, 3.0, 30.0}));

    heatmap.appendColumns({100.0, 200.0, 300.0}, 1);
    QCOMPARE(heatmap.columns(), 3);
    QCOMPARE(cells(heatmap), (Values{1.0, 10.0, 100.0, 2.0, 20.0, 200.0, 3.0, 30.0, 300.0}));
    QCOMPARE(heatmap.inspection()->recordAt(5).fields.value(QStringLiteral("value")).toDouble(), 200.0);
}

void HeatmapAppendTest::appendedRowsFollowTheLastRow()
{
    auto heatmap = HeatmapSeries{};
    heatmap.appendRows({1.0, 2.0, 3.0}, 1);
    heatmap.appendRows({4.0, 5.0, 6.0, 7.0, 8.0, 9.0}, 2);
    QCOMPARE(heatmap.columns(), 3);
    QCOMPARE(heatmap.rows(), 3);
    QCOMPARE(cells(heatmap), (Values{1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0}));
}

void HeatmapAppendTest::emptyHeatmapTakesItsSizeFromTheFirstBatch()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setColumns(7);
    heatmap.appendRows({1.0, 2.0}, 1);
    QCOMPARE(heatmap.columns(), 2);

    heatmap.clearData();
    QCOMPARE(heatmap.count(), 0);
    heatmap.appendRows({1.0, 2.0, 3.0}, 1);
    QCOMPARE(heatmap.columns(), 3);
    QCOMPARE(heatmap.rows(), 1);
}

void HeatmapAppendTest::appendsJoinAFilledGrid()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValues({1.0, 2.0, 3.0, 4.0}, 2, 2);
    heatmap.appendColumns({5.0, 6.0}, 1);
    QCOMPARE(cells(heatmap), (Values{1.0, 2.0, 5.0, 3.0, 4.0, 6.0}));
    heatmap.appendRows({7.0, 8.0, 9.0}, 1);
    QCOMPARE(cells(heatmap), (Values{1.0, 2.0, 5.0, 3.0, 4.0, 6.0, 7.0, 8.0, 9.0}));

    // Values of an incomplete last row are in no cell, so the appended row replaces them.
    heatmap.setValues({1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 3, 2);
    heatmap.setColumns(4);
    heatmap.appendRows({7.0, 8.0, 9.0, 10.0}, 1);
    QCOMPARE(cells(heatmap), (Values{1.0, 2.0, 3.0, 4.0, 7.0, 8.0, 9.0, 10.0}));
}

void HeatmapAppendTest::mismatchedBatchesAreRejected()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValues({1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 3, 2);
    const auto revision = heatmap.dataRevision();
    expectWarning();
    heatmap.appendRows({1.0, 2.0}, 1);
    expectWarning();
    heatmap.appendRowsF({1.0F, 2.0F, 3.0F}, 2);
    expectWarning();
    heatmap.appendColumns({1.0, 2.0, 3.0}, 1);
    expectWarning();
    heatmap.appendColumnsF({1.0F, 2.0F}, 0);
    expectWarning();
    heatmap.appendColumns({1.0, 2.0}, -1);
    expectWarning();
    heatmap.appendColumns({}, 1);
    // An empty batch is valid and changes nothing.
    heatmap.appendColumns({}, 0);
    QCOMPARE(heatmap.dataRevision(), revision);
    QCOMPARE(heatmap.xMax(), 3.0);

    auto empty = HeatmapSeries{};
    expectWarning();
    empty.appendRows({1.0, 2.0, 3.0}, 2);
    QCOMPARE(empty.count(), 0);
}

void HeatmapAppendTest::logSpacingRejectsAppends()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setXMin(1.0);
    heatmap.setXMax(100.0);
    heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries cannot append columns with Log spacing in that dimension.");
    heatmap.appendColumns({1.0}, 1);
    QCOMPARE(heatmap.count(), 0);
    // The other dimension may use it.
    heatmap.appendRows({1.0, 2.0}, 1);
    QCOMPARE(heatmap.count(), 2);
    QCOMPARE(heatmap.xMax(), 100.0);
}

void HeatmapAppendTest::capacityDropsTheOldest_data()
{
    QTest::addColumn<bool>("rows");
    QTest::newRow("rows") << true;
    QTest::newRow("columns") << false;
}

void HeatmapAppendTest::capacityDropsTheOldest()
{
    QFETCH(const bool, rows);
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(3);
    for (auto i = 0; i < 20; ++i) {
        const auto batch = Values{i * 10.0, i * 10.0 + 1.0};
        if (rows) {
            heatmap.appendRows(batch, 1);
        } else {
            heatmap.appendColumns(batch, 1);
        }
    }
    if (rows) {
        QCOMPARE(cells(heatmap), (Values{170.0, 171.0, 180.0, 181.0, 190.0, 191.0}));
        QCOMPARE(heatmap.yMin(), 17.0);
        QCOMPARE(heatmap.yMax(), 20.0);
        QCOMPARE(heatmap.xMax(), 2.0);
    } else {
        QCOMPARE(cells(heatmap), (Values{170.0, 180.0, 190.0, 171.0, 181.0, 191.0}));
        QCOMPARE(heatmap.xMin(), 17.0);
        QCOMPARE(heatmap.xMax(), 20.0);
        QCOMPARE(heatmap.yMax(), 2.0);
        QCOMPARE(heatmap.xDataRange()->min, 17.0);
        QCOMPARE(heatmap.xDataRange()->max, 20.0);
    }
}

void HeatmapAppendTest::batchLargerThanTheCapacityKeepsItsNewest()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(2);
    heatmap.appendColumns({0.0}, 1);
    heatmap.appendColumns({1.0, 2.0, 3.0, 4.0, 5.0}, 5);
    QCOMPARE(cells(heatmap), (Values{4.0, 5.0}));
    QCOMPARE(heatmap.xMin(), 4.0);
    QCOMPARE(heatmap.xMax(), 6.0);
}

void HeatmapAppendTest::loweringTheCapacityDropsTheOldest()
{
    auto heatmap = HeatmapSeries{};
    auto spy = QSignalSpy{&heatmap, &HeatmapSeries::capacityChanged};
    heatmap.setValues({1.0, 2.0, 3.0, 4.0}, 4, 1);
    // The scroll direction is unknown until the first append.
    heatmap.setCapacity(3);
    QCOMPARE(heatmap.count(), 4);
    heatmap.appendColumns({5.0}, 1);
    QCOMPARE(cells(heatmap), (Values{3.0, 4.0, 5.0}));

    heatmap.setCapacity(1);
    QCOMPARE(cells(heatmap), (Values{5.0}));
    QCOMPARE(heatmap.xMin(), 4.0);
    QCOMPARE(heatmap.dataValueMin(), 5.0);
    heatmap.setCapacity(-5);
    QCOMPARE(heatmap.capacity(), 0);
    QCOMPARE(spy.count(), 3);
    heatmap.appendColumns({6.0, 7.0}, 2);
    QCOMPARE(cells(heatmap), (Values{5.0, 6.0, 7.0}));
}

void HeatmapAppendTest::capacityHoldsForNewValues()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(2);
    heatmap.setXMin(10.0);
    heatmap.appendColumns({0.0, 0.0}, 1);
    heatmap.setValues({1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 3, 2);
    QCOMPARE(cells(heatmap), (Values{2.0, 3.0, 5.0, 6.0}));
    QCOMPARE(heatmap.xMin(), 11.0);
    QCOMPARE(heatmap.xMax(), 13.0);
}

void HeatmapAppendTest::cellSpanDefaultsToOne()
{
    auto heatmap = HeatmapSeries{};
    QCOMPARE(heatmap.cellSpan(), 1.0);
    heatmap.setXMin(5.0);
    // There are no cells to divide the distance to the end edge by.
    heatmap.setXMax(100.0);
    heatmap.appendColumns({1.0, 2.0}, 2);
    QCOMPARE(heatmap.cellSpan(), 1.0);
    QCOMPARE(heatmap.xMin(), 5.0);
    QCOMPARE(heatmap.xMax(), 7.0);
}

void HeatmapAppendTest::cellSpanFollowsFromTheEdgesOfAFilledGrid()
{
    auto heatmap = HeatmapSeries{};
    auto spy = QSignalSpy{&heatmap, &HeatmapSeries::cellSpanChanged};
    heatmap.setCapacity(4);
    heatmap.setXMin(10.0);
    heatmap.setXMax(12.0);
    heatmap.setValues({1.0, 2.0, 3.0, 4.0}, 4, 1);
    heatmap.appendColumns({5.0}, 1);
    QCOMPARE(heatmap.cellSpan(), 0.5);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(heatmap.xMin(), 10.5);
    QCOMPARE(heatmap.xMax(), 12.5);
}

void HeatmapAppendTest::cellSpanFollowsAReversedGrid()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setYMin(8.0);
    heatmap.setYMax(4.0);
    heatmap.setCapacity(2);
    heatmap.setValues({1.0, 2.0}, 1, 2);
    heatmap.appendRows({3.0}, 1);
    QCOMPARE(heatmap.cellSpan(), -2.0);
    QCOMPARE(heatmap.yMin(), 6.0);
    QCOMPARE(heatmap.yMax(), 2.0);
}

void HeatmapAppendTest::explicitCellSpanWinsOverTheEdges()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCellSpan(0.25);
    heatmap.setXMin(10.0);
    heatmap.setXMax(14.0);
    heatmap.setValues({1.0, 2.0}, 2, 1);
    // Without a scroll direction, the edges alone place the grid.
    QCOMPARE(heatmap.xMax(), 14.0);
    heatmap.appendColumns({3.0, 4.0}, 2);
    QCOMPARE(heatmap.xMin(), 10.0);
    QCOMPARE(heatmap.xMax(), 11.0);

    heatmap.resetCellSpan();
    QCOMPARE(heatmap.cellSpan(), 2.0);
    QCOMPARE(heatmap.xMin(), 10.0);
    QCOMPARE(heatmap.xMax(), 18.0);
}

void HeatmapAppendTest::changingCellSpanKeepsTheStartEdge()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(2);
    heatmap.appendRows({1.0, 2.0, 3.0}, 3);
    auto minSpy = QSignalSpy{&heatmap, &HeatmapSeries::yMinChanged};
    auto maxSpy = QSignalSpy{&heatmap, &HeatmapSeries::yMaxChanged};
    heatmap.setCellSpan(0.5);
    QCOMPARE(heatmap.yMin(), 1.0);
    QCOMPARE(heatmap.yMax(), 2.0);
    QCOMPARE(heatmap.yDataRange()->max, 2.0);
    QCOMPARE(minSpy.count(), 0);
    QCOMPARE(maxSpy.count(), 1);
    heatmap.appendRows({4.0}, 1);
    QCOMPARE(heatmap.yMin(), 1.5);
}

void HeatmapAppendTest::invalidCellSpansAreIgnored()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCellSpan(2.0);
    for (const auto span : {0.0, kInfinity, -kInfinity}) {
        expectWarning();
        heatmap.setCellSpan(span);
        QCOMPARE(heatmap.cellSpan(), 2.0);
    }
    heatmap.setCellSpan(kNaN);
    QCOMPARE(heatmap.cellSpan(), 1.0);
}

void HeatmapAppendTest::edgesDoNotDrift()
{
    constexpr auto kBatches = 2'000'000;
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(10);
    heatmap.setCellSpan(0.1);
    heatmap.setXMin(kEpochSeconds);
    const auto batch = Values{1.0};
    for (auto i = 0; i < kBatches; ++i) {
        heatmap.appendColumns(batch, 1);
    }
    // Doubles near the epoch time are 2.4e-7 apart, so adding 0.1 every time would end far off.
    QVERIFY(std::abs(heatmap.xMax() - (kEpochSeconds + 200'000.0)) < 5e-7);
    QVERIFY(std::abs(heatmap.xMin() - (kEpochSeconds + 199'999.0)) < 5e-7);
}

void HeatmapAppendTest::settingAnEdgeMovesTheGrid()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(3);
    heatmap.setXMin(0.0);
    heatmap.appendColumns({1.0, 2.0, 3.0, 4.0}, 4);
    QCOMPARE(heatmap.xMin(), 1.0);

    // The same value as before, although the grid has moved since.
    heatmap.setXMin(0.0);
    QCOMPARE(heatmap.xMin(), 0.0);
    QCOMPARE(heatmap.xMax(), 3.0);

    heatmap.setXMax(50.0);
    QCOMPARE(heatmap.xMin(), 47.0);
    QCOMPARE(heatmap.xMax(), 50.0);
    heatmap.appendColumns({5.0}, 1);
    QCOMPARE(heatmap.xMin(), 48.0);
    QCOMPARE(heatmap.xDataRange()->max, 51.0);

    heatmap.resetXMax();
    QCOMPARE(heatmap.xMax(), 51.0);
    heatmap.resetXMin();
    QCOMPARE(heatmap.xMin(), 0.0);
    QCOMPARE(heatmap.xMax(), 3.0);

    // The other dimension keeps its cells between its edges.
    heatmap.setYMax(9.0);
    QCOMPARE(heatmap.yMin(), 0.0);
    QCOMPARE(heatmap.yMax(), 9.0);
}

void HeatmapAppendTest::newValuesKeepTheStartEdge()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setXMin(3.0);
    heatmap.setCellSpan(2.0);
    heatmap.appendColumns({1.0, 2.0}, 2);
    heatmap.setValues({1.0, 2.0, 3.0, 4.0, 5.0}, 5, 1);
    QCOMPARE(heatmap.xMin(), 3.0);
    QCOMPARE(heatmap.xMax(), 13.0);
    heatmap.appendColumns({6.0}, 1);
    QCOMPARE(cells(heatmap), (Values{1.0, 2.0, 3.0, 4.0, 5.0, 6.0}));
    QCOMPARE(heatmap.xMax(), 15.0);
}

void HeatmapAppendTest::clearedGridContinuesAtItsEnd()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setXMin(3.0);
    heatmap.setXMax(4.0);
    heatmap.setValues({1.0, 2.0}, 2, 1);
    heatmap.appendColumns({3.0}, 1);
    QCOMPARE(heatmap.xMax(), 4.5);
    heatmap.clearData();
    QCOMPARE(heatmap.count(), 0);
    QVERIFY(!heatmap.xDataRange().has_value());
    heatmap.appendColumns({4.0, 5.0, 6.0, 7.0}, 2);
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(heatmap.cellSpan(), 0.5);
    QCOMPARE(heatmap.xMin(), 4.5);
    QCOMPARE(heatmap.xMax(), 5.5);
}

void HeatmapAppendTest::edgesPlaceANewGridAfterClearing()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setXMin(0.0);
    heatmap.setCapacity(2);
    heatmap.appendColumns({1.0, 2.0, 3.0}, 3);
    heatmap.clearData();
    heatmap.setXMin(0.0);
    heatmap.setXMax(20.0);
    heatmap.setValues({1.0, 2.0, 3.0, 4.0}, 4, 1);
    QCOMPARE(heatmap.xMin(), 0.0);
    QCOMPARE(heatmap.xMax(), 20.0);
    heatmap.appendColumns({5.0}, 1);
    QCOMPARE(heatmap.cellSpan(), 5.0);
    QCOMPARE(heatmap.xMin(), 15.0);
    QCOMPARE(heatmap.xMax(), 25.0);
}

void HeatmapAppendTest::changingTheDirectionKeepsTheOtherEdges()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(2);
    heatmap.setYMax(6.0);
    heatmap.appendColumns({1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 3);
    heatmap.appendRows({7.0, 8.0}, 1);
    QCOMPARE(cells(heatmap), (Values{4.0, 6.0, 7.0, 8.0}));
    QCOMPARE(heatmap.xMin(), 1.0);
    QCOMPARE(heatmap.xMax(), 3.0);
    QCOMPARE(heatmap.cellSpan(), 3.0);
    QCOMPARE(heatmap.yMin(), 3.0);
    QCOMPARE(heatmap.yMax(), 9.0);
}

void HeatmapAppendTest::changingColumnsReshapesAppendedColumns()
{
    auto heatmap = HeatmapSeries{};
    heatmap.appendColumns({1.0, 3.0, 5.0, 2.0, 4.0, 6.0}, 2);
    heatmap.setColumns(3);
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(cells(heatmap), (Values{1.0, 2.0, 3.0, 4.0, 5.0, 6.0}));
    QCOMPARE(heatmap.xMax(), 3.0);
}

void HeatmapAppendTest::appendingDiscardsDataBounds()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setColumns(2);
    heatmap.setData(Values{1.0, 2.0}, 2, {-5.0, 5.0, -6.0, 6.0});
    QCOMPARE(heatmap.xDataRange()->min, -5.0);
    heatmap.appendColumns({3.0}, 1);
    QCOMPARE(heatmap.xDataRange()->min, 0.0);
    QCOMPARE(heatmap.xDataRange()->max, 3.0);
    QCOMPARE(heatmap.yDataRange()->max, 1.0);
}

void HeatmapAppendTest::trimmedValuesDiscardDataBounds()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(2);
    heatmap.appendRows({1.0, 2.0}, 1);
    heatmap.setData(Values{1.0, 2.0, 3.0, 4.0}, 4, {-5.0, 5.0, -6.0, 6.0});
    QCOMPARE(heatmap.yDataRange()->min, -6.0);
    heatmap.setData(Values{1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 6, {-5.0, 5.0, -6.0, 6.0});
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(heatmap.yDataRange()->min, heatmap.yMin());
    QCOMPARE(heatmap.yDataRange()->max, heatmap.yMax());
}

void HeatmapAppendTest::precisionFollowsTheFirstBatch()
{
    constexpr auto kPrecise = 1e6 + 1e-3;
    auto doubles = HeatmapSeries{};
    doubles.appendColumns({kPrecise}, 1);
    doubles.appendColumnsF({2.5F}, 1);
    QCOMPARE(cells(doubles), (Values{kPrecise, 2.5}));

    auto floats = HeatmapSeries{};
    floats.appendRowsF({static_cast<float>(kPrecise)}, 1);
    QCOMPARE(floats.valueAt(0, 0), 1e6);
    floats.appendRows({kPrecise}, 1);
    QCOMPARE(floats.valueAt(0, 0), 1e6);
    QCOMPARE(floats.valueAt(1, 0), kPrecise);
}

void HeatmapAppendTest::postedBatchesAreAppendedInOrder()
{
    auto rows = HeatmapSeries{};
    auto columns = HeatmapSeries{};
    auto worker = std::thread{[&] {
        rows.postAppendRows({1.0, 2.0}, 1);
        rows.postAppendRowsF({3.0F, 4.0F}, 1);
        columns.postAppendColumns({1.0, 2.0}, 1);
        columns.postAppendColumnsF({3.0F, 4.0F}, 1);
    }};
    worker.join();
    QCOMPARE(rows.count(), 0);
    QTRY_COMPARE(columns.count(), 4);
    QCOMPARE(cells(rows), (Values{1.0, 2.0, 3.0, 4.0}));
    QCOMPARE(cells(columns), (Values{1.0, 3.0, 2.0, 4.0}));
}

void HeatmapAppendTest::oneChangePerBatch()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(3);
    heatmap.appendColumns({1.0, 2.0, 3.0}, 3);
    auto revision = QSignalSpy{&heatmap, &PlotSeries::dataRevisionChanged};
    auto columns = QSignalSpy{&heatmap, &HeatmapSeries::columnsChanged};
    auto count = QSignalSpy{&heatmap, &PlotSeries::countChanged};
    auto xMin = QSignalSpy{&heatmap, &HeatmapSeries::xMinChanged};
    auto xMax = QSignalSpy{&heatmap, &HeatmapSeries::xMaxChanged};
    connect(&heatmap, &HeatmapSeries::xMinChanged, &heatmap, [&heatmap] {
        QCOMPARE(heatmap.xMin(), 2.0);
        QCOMPARE(heatmap.xMax(), 5.0);
        QCOMPARE(heatmap.valueAt(0, 0), 3.0);
    });
    heatmap.appendColumns({4.0, 5.0}, 2);
    QCOMPARE(revision.count(), 1);
    QCOMPARE(columns.count(), 0);
    QCOMPARE(count.count(), 0);
    QCOMPARE(xMin.count(), 1);
    QCOMPARE(xMax.count(), 1);
}

void HeatmapAppendTest::movingEdgesKeepsBindings()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
import QtQuick
import QAccelPlot
QtObject {
    id: root
    property real start: 100
    property HeatmapSeries heatmap: HeatmapSeries { xMin: root.start; cellSpan: 0.5; capacity: 2 }
    property real end: heatmap.xMax
}
)",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* heatmap = root->property("heatmap").value<HeatmapSeries*>();
    QVERIFY(heatmap);
    heatmap->appendColumns({1.0, 2.0, 3.0}, 3);
    QCOMPARE(heatmap->xMin(), 100.5);
    QCOMPARE(root->property("end").toDouble(), 101.5);

    root->setProperty("start", 200.0);
    QCOMPARE(heatmap->xMin(), 200.0);
    QCOMPARE(root->property("end").toDouble(), 201.0);
}

void HeatmapAppendTest::valueRangeShrinksWithDroppedCells_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("floats") << false;
    QTest::newRow("doubles") << true;
}

void HeatmapAppendTest::valueRangeShrinksWithDroppedCells()
{
    QFETCH(const bool, doubles);
    constexpr auto kRows = 700;
    constexpr auto kCapacity = 10;
    auto heatmap = HeatmapSeries{};
    heatmap.setCapacity(kCapacity);
    // Appends a column of zeros except for the given extremes and an invalid cell.
    const auto append = [&](const double low, const double high) {
        auto column = Values(kRows, 0.0);
        column[1] = low;
        column[5] = kNaN;
        column[kRows - 2] = high;
        if (doubles) {
            heatmap.appendColumns(column, 1);
        } else {
            heatmap.appendColumnsF({column.cbegin(), column.cend()}, 1);
        }
    };
    append(-100.0, 100.0);
    for (auto i = 1; i < kCapacity; ++i) {
        append(-i, i);
        QCOMPARE(heatmap.dataValueMin(), -100.0);
        QCOMPARE(heatmap.dataValueMax(), 100.0);
    }
    append(-5.0, 50.0);
    QCOMPARE(heatmap.dataValueMin(), -9.0);
    QCOMPARE(heatmap.dataValueMax(), 50.0);
    for (auto i = 0; i < kCapacity; ++i) {
        append(-2.0, 3.0);
    }
    QCOMPARE(heatmap.dataValueMin(), -2.0);
    QCOMPARE(heatmap.dataValueMax(), 3.0);
}

void HeatmapAppendTest::valueRangeSwitchesToLogScale()
{
    auto heatmap = HeatmapSeries{};
    heatmap.appendRows(Values(3000, -4.0), 1);
    heatmap.appendRows(Values(3000, 5.0), 1);
    QCOMPARE(heatmap.dataValueMin(), -4.0);
    heatmap.colormap()->setLogScale(true);
    QCOMPARE(heatmap.dataValueMin(), 5.0);
    heatmap.colormap()->setLogScale(false);
    QCOMPARE(heatmap.dataValueMin(), -4.0);
}

void HeatmapAppendTest::inspectionFollowsTheScrollingGrid()
{
    auto xAxis = Axis{};
    xAxis.setViewportMin(0.0);
    xAxis.setViewportMax(10.0);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    yAxis.setViewportMin(0.0);
    yAxis.setViewportMax(10.0);
    auto heatmap = HeatmapSeries{};
    heatmap.setXAxis(&xAxis);
    heatmap.setYAxis(&yAxis);
    heatmap.setPlotRect({0, 0, 100, 100});
    heatmap.setCapacity(2);
    heatmap.setCellSpan(2.0);
    heatmap.setYMax(10.0);
    heatmap.appendColumns({1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 3);

    // Columns span x 2..4 and 4..6, rows y 0..5 and 5..10. Pixel y 25 lies in row 1.
    const auto record = heatmap.inspection()->recordAtPosition({50.0, 25.0});
    QCOMPARE(record.index, 3);
    QCOMPARE(record.fields.value(QStringLiteral("row")).toInt(), 1);
    QCOMPARE(record.fields.value(QStringLiteral("column")).toInt(), 1);
    QCOMPARE(record.fields.value(QStringLiteral("value")).toDouble(), 6.0);
    QCOMPARE(record.fields.value(QStringLiteral("x")).toDouble(), 5.0);
    const auto dataPoint = heatmap.inspection()->dataPointAtPosition({30.0, 25.0});
    QCOMPARE(dataPoint.index, 2);
    QCOMPARE(dataPoint.value, 4.0);
    QCOMPARE(dataPoint.x, 3.0);
    QCOMPARE(heatmap.inspection()->recordAtPosition({10.0, 25.0}).index, -1);
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::HeatmapAppendTest)

#include "tst_heatmap_append.moc"
