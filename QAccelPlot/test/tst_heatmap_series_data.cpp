//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/inspection/SeriesInspection.hpp"
#include "QAccelPlot/legend/LegendEntry.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QJSEngine>
#include <QSignalSpy>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kNaN = std::numeric_limits<float>::quiet_NaN();

// A 3 × 2 grid: row 0 holds 1, 2, 3 and row 1 holds 4, 5, 6.
std::vector<float> sixValues()
{
    return {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
}

// Two values that differ below single precision: as floats both round to 1e6.
constexpr auto kSameFloatLow = 1e6 + 1e-3;
constexpr auto kSameFloatHigh = 1e6 + 2e-3;

std::vector<double> doubleValues()
{
    return {kSameFloatLow, kSameFloatHigh};
}

// Binds \a heatmap to axes that show x 0..10 and y 0..10 in a 100 × 100 plot area.
struct InspectableHeatmap {
    Axis xAxis;
    Axis yAxis;
    HeatmapSeries heatmap;

    InspectableHeatmap()
    {
        xAxis.setViewportMin(0.0);
        xAxis.setViewportMax(10.0);
        yAxis.setOrientation(Qt::Vertical);
        yAxis.setViewportMin(0.0);
        yAxis.setViewportMax(10.0);
        heatmap.setXAxis(&xAxis);
        heatmap.setYAxis(&yAxis);
        heatmap.setPlotRect({0, 0, 100, 100});
    }
};

// Checks that every readback of a heatmap holding doubleValues() in one row returns the exact doubles.
void verifyDoubleReadback(InspectableHeatmap& rig)
{
    auto& heatmap = rig.heatmap;
    QCOMPARE(heatmap.columns(), 2);
    QCOMPARE(heatmap.rows(), 1);
    QCOMPARE(heatmap.valueAt(0, 0), kSameFloatLow);
    QCOMPARE(heatmap.valueAt(0, 1), kSameFloatHigh);
    QCOMPARE(heatmap.dataValueMin(), kSameFloatLow);
    QCOMPARE(heatmap.dataValueMax(), kSameFloatHigh);

    // Columns span x 0..5 and 5..10; the row spans y 0..10.
    heatmap.setXMax(10.0);
    heatmap.setYMax(10.0);
    auto* inspection = heatmap.inspection();
    QCOMPARE(inspection->recordAt(1).fields.value(QStringLiteral("value")).toDouble(), kSameFloatHigh);
    QCOMPARE(inspection->recordAtPosition({25.0, 50.0}).fields.value(QStringLiteral("value")).toDouble(), kSameFloatLow);
    QCOMPARE(inspection->dataPointAtPosition({75.0, 50.0}).value, kSameFloatHigh);
}

} // namespace

class HeatmapSeriesDataTest : public QObject {
    Q_OBJECT

private slots:
    void defaultsRenderWithOwnColormap();
    void setValuesStoresShapeAndValues();
    void listValuesDeriveRows();
    void mismatchedShapesAreRejected();
    void plotSeriesSettersKeepColumns();
    void plotSeriesSettersRejectIncompleteRows();
    void dataBoundsReplaceTheEdgesUntilTheNextChange();
    void changingColumnsReshapesTheValues();
    void countIsTheCellCount();
    void shapeSignalsSeeTheNewState();
    void boundSignalsSeeTheNewState();
    void postedValuesAreAppliedFromWorkerThread();
    void clearDataKeepsColumns();
    void unsetBoundsUseIndexSpace();
    void boundsAreReportedAsDataRanges();
    void logAxisRangeStartsAboveZero();
    void logAxisRangeSkipsEdgeRoundedFromZero();
    void logSpacingNeedsPositiveEdges();
    void logSpacingRecordsUseGeometricCenters();
    void recordAtPositionOnLogAxes();
    void valueRangeSkipsNonFiniteValues();
    void valueRangeFollowsColormapBounds();
    void logValueRangeSkipsNonPositiveValues();
    void logValueRangeWithoutPositiveValuesIsTheDefault();
    void logValueRangeSkipsSubnormalValues();
    void sharedLogColormapResolvesPerSeries();
    void recordsDescribeCells();
    void recordAtPositionFindsTheCell();
    void nonFiniteCellsAreStillRecords();
    void infiniteEdgesHaveNoCells();
    void dataPointAtPositionReportsTheCellCenter();
    void dataPointWithNonPositiveCenterOnLogAxis();
    void doubleValuesReadBackExactly();
    void postedDoubleValuesReadBackExactly();
    void plotSeriesDoubleSettersReadBackExactly();
    void qmlValuesReadBackExactly();
    void floatValuesReadBackAsFloats();
};

void HeatmapSeriesDataTest::defaultsRenderWithOwnColormap()
{
    auto heatmap = HeatmapSeries{};
    QCOMPARE(heatmap.columns(), 0);
    QCOMPARE(heatmap.rows(), 0);
    QCOMPARE(heatmap.xMin(), 0.0);
    QCOMPARE(heatmap.yMax(), 0.0);
    QVERIFY(heatmap.colormap());
    QCOMPARE(heatmap.colormap()->parent(), &heatmap);
    QCOMPARE(heatmap.colormap()->preset(), Colormap::Preset::Viridis);
    // A color bar is its key, so it has no legend entry.
    QVERIFY(!heatmap.legendEntry());

    heatmap.setColormap(nullptr);
    QVERIFY(!heatmap.colormap());
}

void HeatmapSeriesDataTest::setValuesStoresShapeAndValues()
{
    auto heatmap = HeatmapSeries{};
    auto columnsSpy = QSignalSpy{&heatmap, &HeatmapSeries::columnsChanged};
    auto rowsSpy = QSignalSpy{&heatmap, &HeatmapSeries::rowsChanged};
    const auto revision = heatmap.dataRevision();

    heatmap.setValuesF(sixValues(), 3, 2);
    QCOMPARE(heatmap.columns(), 3);
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(columnsSpy.count(), 1);
    QCOMPARE(rowsSpy.count(), 1);
    QVERIFY(heatmap.dataRevision() > revision);
    QCOMPARE(heatmap.valueAt(0, 0), 1.0);
    QCOMPARE(heatmap.valueAt(0, 2), 3.0);
    QCOMPARE(heatmap.valueAt(1, 0), 4.0);
    QVERIFY(std::isnan(heatmap.valueAt(2, 0)));
    QVERIFY(std::isnan(heatmap.valueAt(0, 3)));
    QVERIFY(std::isnan(heatmap.valueAt(-1, 0)));

    heatmap.setValuesF(sixValues(), 3, 2);
    QCOMPARE(columnsSpy.count(), 1);
    QCOMPARE(rowsSpy.count(), 1);
}

void HeatmapSeriesDataTest::listValuesDeriveRows()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValues(QList<qreal>{1, 2, 3, 4, 5, 6}, 2);
    QCOMPARE(heatmap.columns(), 2);
    QCOMPARE(heatmap.rows(), 3);
    QCOMPARE(heatmap.valueAt(2, 1), 6.0);

    heatmap.setValues(QList<qreal>{}, 4);
    QCOMPARE(heatmap.columns(), 2);
    QCOMPARE(heatmap.rows(), 0);
}

void HeatmapSeriesDataTest::mismatchedShapesAreRejected()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);

    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries received 6 values for 4 x 2 cells");
    heatmap.setValuesF(sixValues(), 4, 2);
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries columns and rows cannot be negative: -3 x -2");
    heatmap.setValues({}, -3, -2);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("HeatmapSeries grid of 65536 x 65536 cells exceeds"));
    heatmap.setValues({}, 65536, 65536);
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries received 5 values, which is not a whole number of rows of 2 columns");
    heatmap.setValues(QList<qreal>{1, 2, 3, 4, 5}, 2);
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries received 2 values, which is not a whole number of rows of 0 columns");
    heatmap.setValues(QList<qreal>{1, 2}, 0);

    QCOMPARE(heatmap.columns(), 3);
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(heatmap.valueAt(1, 2), 6.0);
}

void HeatmapSeriesDataTest::plotSeriesSettersKeepColumns()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setColumns(2);

    const auto doubles = std::vector<double>{1.0, 2.0, 3.0, 4.0};
    heatmap.setData(doubles.data(), 4);
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(heatmap.valueAt(1, 1), 4.0);

    heatmap.setData(std::vector<double>{5.0, 6.0}, 2);
    QCOMPARE(heatmap.rows(), 1);
    QCOMPARE(heatmap.valueAt(0, 0), 5.0);

    const auto floats = std::vector<float>{7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f};
    heatmap.setDataF(floats.data(), 6);
    QCOMPARE(heatmap.rows(), 3);
    QCOMPARE(heatmap.valueAt(2, 1), 12.0);

    heatmap.setDataF(std::vector<float>{13.0f, 14.0f}, 2);
    QCOMPARE(heatmap.columns(), 2);
    QCOMPARE(heatmap.rows(), 1);
    QCOMPARE(heatmap.valueAt(0, 1), 14.0);
}

void HeatmapSeriesDataTest::plotSeriesSettersRejectIncompleteRows()
{
    auto heatmap = HeatmapSeries{};
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries received 2 values, which is not a whole number of rows of 0 columns");
    heatmap.setDataF(std::vector<float>{1.0f, 2.0f}, 2);
    QCOMPARE(heatmap.rows(), 0);

    heatmap.setColumns(2);
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries received 3 values, which is not a whole number of rows of 2 columns");
    heatmap.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f}, 3);
    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries received 3 values for 2 cells; expected 2");
    heatmap.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f}, 2);
    QCOMPARE(heatmap.rows(), 0);
}

void HeatmapSeriesDataTest::dataBoundsReplaceTheEdgesUntilTheNextChange()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setColumns(2);
    const auto bounds = PlotSeries::DataBounds{-1.0, 1.0, -2.0, 2.0};

    heatmap.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, 4, bounds);
    QCOMPARE(heatmap.xDataRange()->min, -1.0);
    QCOMPARE(heatmap.xDataRange()->max, 1.0);
    QCOMPARE(heatmap.yDataRange()->max, 2.0);

    heatmap.setXMax(5.0);
    QCOMPARE(heatmap.xDataRange()->min, 0.0);
    QCOMPARE(heatmap.xDataRange()->max, 5.0);
    QCOMPARE(heatmap.yDataRange()->min, 0.0);
    QCOMPARE(heatmap.yDataRange()->max, 2.0);

    heatmap.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, 4, bounds);
    QCOMPARE(heatmap.xDataRange()->max, 1.0);
    heatmap.setColumns(4);
    QCOMPARE(heatmap.xDataRange()->max, 5.0);
    QCOMPARE(heatmap.yDataRange()->max, 1.0);
}

void HeatmapSeriesDataTest::changingColumnsReshapesTheValues()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    auto rowsSpy = QSignalSpy{&heatmap, &HeatmapSeries::rowsChanged};

    heatmap.setColumns(2);
    QCOMPARE(heatmap.rows(), 3);
    QCOMPARE(heatmap.valueAt(1, 0), 3.0);
    QCOMPARE(rowsSpy.count(), 1);

    // The incomplete last row of 4 columns is kept but not part of the grid.
    heatmap.setColumns(4);
    QCOMPARE(heatmap.rows(), 1);
    QVERIFY(std::isnan(heatmap.valueAt(1, 0)));
    QCOMPARE(heatmap.dataValueMin(), 1.0);
    QCOMPARE(heatmap.dataValueMax(), 4.0);

    heatmap.setColumns(-1);
    QCOMPARE(heatmap.columns(), 0);
    QCOMPARE(heatmap.rows(), 0);

    heatmap.setColumns(3);
    QCOMPARE(heatmap.rows(), 2);
    QCOMPARE(heatmap.valueAt(1, 2), 6.0);
}

void HeatmapSeriesDataTest::countIsTheCellCount()
{
    auto heatmap = HeatmapSeries{};
    auto countSpy = QSignalSpy{&heatmap, &PlotSeries::countChanged};

    heatmap.setValuesF(sixValues(), 3, 2);
    QCOMPARE(heatmap.count(), 6);
    QCOMPARE(heatmap.property("count").toInt(), 6);
    QCOMPARE(countSpy.count(), 1);

    heatmap.setColumns(2);
    QCOMPARE(heatmap.count(), 6);
    QCOMPARE(countSpy.count(), 1);

    // The incomplete last row is not counted.
    heatmap.setColumns(4);
    QCOMPARE(heatmap.count(), 4);
    QCOMPARE(countSpy.count(), 2);

    heatmap.clearData();
    QCOMPARE(heatmap.count(), 0);
    QCOMPARE(countSpy.count(), 3);
}

void HeatmapSeriesDataTest::shapeSignalsSeeTheNewState()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    const auto revision = heatmap.dataRevision();
    auto handled = false;
    QObject::connect(&heatmap, &HeatmapSeries::rowsChanged, &heatmap, [&] {
        handled = true;
        QCOMPARE(heatmap.dataValueMin(), 10.0);
        QCOMPARE(heatmap.dataValueMax(), 18.0);
        QCOMPARE(heatmap.yDataRange()->max, 3.0);
        QVERIFY(heatmap.dataRevision() > revision);
    });

    heatmap.setValuesF({10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f, 18.0f}, 3, 3);
    QVERIFY(handled);
}

void HeatmapSeriesDataTest::boundSignalsSeeTheNewState()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    QCOMPARE(heatmap.xDataRange()->min, 0.0);
    const auto revision = heatmap.dataRevision();
    auto handled = false;
    QObject::connect(&heatmap, &HeatmapSeries::xMinChanged, &heatmap, [&] {
        handled = true;
        QCOMPARE(heatmap.xDataRange()->min, -4.0);
        QVERIFY(heatmap.dataRevision() > revision);
    });

    heatmap.setXMin(-4.0);
    QVERIFY(handled);
}

void HeatmapSeriesDataTest::postedValuesAreAppliedFromWorkerThread()
{
    auto heatmap = HeatmapSeries{};
    auto worker = std::thread{[&heatmap] { heatmap.postValuesF(sixValues(), 2, 3); }};
    worker.join();
    QCOMPARE(heatmap.rows(), 0);
    QTRY_COMPARE(heatmap.rows(), 3);
    QCOMPARE(heatmap.columns(), 2);
    QCOMPARE(heatmap.valueAt(2, 1), 6.0);
}

void HeatmapSeriesDataTest::clearDataKeepsColumns()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    heatmap.clearData();
    QCOMPARE(heatmap.columns(), 3);
    QCOMPARE(heatmap.rows(), 0);
    QVERIFY(!heatmap.xDataRange());
}

void HeatmapSeriesDataTest::unsetBoundsUseIndexSpace()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    QCOMPARE(heatmap.xDataRange()->min, 0.0);
    QCOMPARE(heatmap.xDataRange()->max, 3.0);
    QCOMPARE(heatmap.yDataRange()->min, 0.0);
    QCOMPARE(heatmap.yDataRange()->max, 2.0);

    heatmap.setXMax(30.0);
    QCOMPARE(heatmap.xDataRange()->min, 0.0);
    QCOMPARE(heatmap.xDataRange()->max, 30.0);
}

void HeatmapSeriesDataTest::boundsAreReportedAsDataRanges()
{
    auto heatmap = HeatmapSeries{};
    auto xMinSpy = QSignalSpy{&heatmap, &HeatmapSeries::xMinChanged};
    heatmap.setValuesF(sixValues(), 3, 2);
    heatmap.setXMin(10.0);
    heatmap.setXMax(-5.0);
    heatmap.setYMin(1.0);
    heatmap.setYMax(2.0);
    QCOMPARE(xMinSpy.count(), 1);
    heatmap.setXMin(10.0);
    QCOMPARE(xMinSpy.count(), 1);

    // Reversed edges flip the grid; the data range is ordered.
    QCOMPARE(heatmap.xDataRange()->min, -5.0);
    QCOMPARE(heatmap.xDataRange()->max, 10.0);
    QCOMPARE(heatmap.yDataRange()->min, 1.0);
    QCOMPARE(heatmap.yDataRange()->max, 2.0);

    heatmap.setXMin(std::numeric_limits<qreal>::quiet_NaN());
    QCOMPARE(xMinSpy.count(), 2);
    QCOMPARE(heatmap.xDataRange()->min, -5.0);
    QCOMPARE(heatmap.xDataRange()->max, 0.0);
}

void HeatmapSeriesDataTest::logAxisRangeStartsAboveZero()
{
    auto rig = InspectableHeatmap{};
    rig.heatmap.setValuesF(sixValues(), 3, 2);
    rig.xAxis.setViewportMin(1.0);
    rig.xAxis.setLogScale(true);
    // Index space: column edges 0, 1, 2, 3.
    QCOMPARE(rig.heatmap.xDataRange()->min, 1.0);
    QCOMPARE(rig.heatmap.xDataRange()->max, 3.0);
    QCOMPARE(rig.heatmap.yDataRange()->min, 0.0);

    // Column edges -15, -5, 5, 15.
    rig.heatmap.setXMin(-15.0);
    rig.heatmap.setXMax(15.0);
    QCOMPARE(rig.heatmap.xDataRange()->min, 5.0);
    QCOMPARE(rig.heatmap.xDataRange()->max, 15.0);

    rig.heatmap.setXMin(2.0);
    rig.heatmap.setXMax(8.0);
    QCOMPARE(rig.heatmap.xDataRange()->min, 2.0);
    QCOMPARE(rig.heatmap.xDataRange()->max, 8.0);

    rig.heatmap.setXMin(-8.0);
    rig.heatmap.setXMax(0.0);
    QVERIFY(!rig.heatmap.xDataRange());

    rig.xAxis.setLogScale(false);
    QCOMPARE(rig.heatmap.xDataRange()->min, -8.0);
    QCOMPARE(rig.heatmap.xDataRange()->max, 0.0);
}

void HeatmapSeriesDataTest::logAxisRangeSkipsEdgeRoundedFromZero()
{
    auto rig = InspectableHeatmap{};
    rig.heatmap.setValuesF(std::vector<float>(100, 1.0f), 10, 10);
    rig.heatmap.setXMin(-0.3);
    rig.heatmap.setXMax(0.7);
    rig.heatmap.setYMin(-0.3);
    rig.heatmap.setYMax(0.7);
    rig.xAxis.setViewportMin(1.0);
    rig.yAxis.setViewportMin(1.0);
    rig.xAxis.setLogScale(true);
    rig.yAxis.setLogScale(true);

    rig.xAxis.rescaleToData();
    rig.yAxis.rescaleToData();
    QCOMPARE(rig.xAxis.viewportMin(), 0.1);
    QCOMPARE(rig.xAxis.viewportMax(), 0.7);
    QCOMPARE(rig.yAxis.viewportMin(), 0.1);
    QCOMPARE(rig.yAxis.viewportMax(), 0.7);

    // An edge that is small but truly above zero stays the start of the range.
    rig.heatmap.setXMin(-0.2999);
    rig.heatmap.setXMax(0.7001);
    QVERIFY(std::abs(rig.heatmap.xDataRange()->min - 1e-4) < 1e-9);
}

void HeatmapSeriesDataTest::logSpacingNeedsPositiveEdges()
{
    auto heatmap = HeatmapSeries{};
    auto spacingSpy = QSignalSpy{&heatmap, &HeatmapSeries::xSpacingChanged};
    heatmap.setValuesF(sixValues(), 3, 2);
    heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    QCOMPARE(spacingSpy.count(), 1);
    QCOMPARE(heatmap.xSpacing(), HeatmapSeries::Spacing::Log);
    QCOMPARE(heatmap.ySpacing(), HeatmapSeries::Spacing::Linear);

    // The unset xMin resolves to 0.
    QVERIFY(!heatmap.xDataRange());
    QVERIFY(heatmap.yDataRange());
    QCOMPARE(heatmap.inspection()->recordAt(0).status, InspectionStatus::Unavailable);

    heatmap.setXMin(1.0);
    heatmap.setXMax(1000.0);
    QCOMPARE(heatmap.xDataRange()->min, 1.0);
    QCOMPARE(heatmap.xDataRange()->max, 1000.0);
    QCOMPARE(heatmap.inspection()->recordAt(0).status, InspectionStatus::Ready);

    heatmap.setXMax(-1000.0);
    QVERIFY(!heatmap.xDataRange());
}

void HeatmapSeriesDataTest::logSpacingRecordsUseGeometricCenters()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    heatmap.setXMin(1.0);
    heatmap.setXMax(1000.0);
    heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    heatmap.setYMin(10.0);
    heatmap.setYMax(20.0);

    const auto record = heatmap.inspection()->recordAt(4);
    QCOMPARE(record.fields.value(QStringLiteral("x")).toDouble(), std::pow(10.0, 1.5));
    QCOMPARE(record.fields.value(QStringLiteral("y")).toDouble(), 17.5);
    QCOMPARE(heatmap.inspection()->recordAt(2).fields.value(QStringLiteral("x")).toDouble(), std::pow(10.0, 2.5));
}

void HeatmapSeriesDataTest::recordAtPositionOnLogAxes()
{
    auto rig = InspectableHeatmap{};
    rig.heatmap.setValuesF(sixValues(), 3, 2);
    rig.heatmap.setYMax(10.0);
    rig.xAxis.setViewportMin(1.0);
    rig.xAxis.setViewportMax(1000.0);
    rig.xAxis.setLogScale(true);

    // Log cells on a log axis: columns 1..10, 10..100, 100..1000, each a third of the width.
    rig.heatmap.setXMin(1.0);
    rig.heatmap.setXMax(1000.0);
    rig.heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({30.0, 95.0}).index, 0);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({36.0, 95.0}).index, 1);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({70.0, 95.0}).index, 2);
    // Column 1 is centered at its geometric center, data 10^1.5, which is pixel 50.
    const auto dataPoint = rig.heatmap.inspection()->dataPointAtPosition({36.0, 95.0});
    QCOMPARE(dataPoint.index, 1);
    QCOMPARE(dataPoint.x, std::pow(10.0, 1.5));
    QCOMPARE(dataPoint.pixelX, 50.0);

    // Linear cells on a log axis: columns 0..300, 300..600, 600..900. Pixel 80 is data 251, pixel 85 is 355.
    rig.heatmap.setXSpacing(HeatmapSeries::Spacing::Linear);
    rig.heatmap.setXMin(0.0);
    rig.heatmap.setXMax(900.0);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({5.0, 95.0}).index, 0);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({80.0, 95.0}).index, 0);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({85.0, 95.0}).index, 1);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({97.0, 95.0}).index, 2);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({99.0, 95.0}).status, InspectionStatus::NoMatch);

    // Log cells on a linear axis: columns 1..10, 10..100, 100..1000.
    rig.xAxis.setLogScale(false);
    rig.xAxis.setViewportMin(0.0);
    rig.xAxis.setViewportMax(1000.0);
    rig.heatmap.setXMin(1.0);
    rig.heatmap.setXMax(1000.0);
    rig.heatmap.setXSpacing(HeatmapSeries::Spacing::Log);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({0.05, 95.0}).status, InspectionStatus::NoMatch);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({0.5, 95.0}).index, 0);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({5.0, 95.0}).index, 1);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({50.0, 95.0}).index, 2);
}

void HeatmapSeriesDataTest::valueRangeSkipsNonFiniteValues()
{
    auto heatmap = HeatmapSeries{};
    auto rangeSpy = QSignalSpy{&heatmap, &ColormappedSeries::valueRangeChanged};
    heatmap.setValuesF({kNaN, -2.0f, std::numeric_limits<float>::infinity(), 7.0f}, 2, 2);
    QCOMPARE(heatmap.dataValueMin(), -2.0);
    QCOMPARE(heatmap.dataValueMax(), 7.0);
    QCOMPARE(rangeSpy.count(), 1);

    heatmap.setValuesF({kNaN, kNaN}, 2, 1);
    QCOMPARE(heatmap.dataValueMin(), 0.0);
    QCOMPARE(heatmap.dataValueMax(), 1.0);
}

void HeatmapSeriesDataTest::valueRangeFollowsColormapBounds()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    heatmap.colormap()->setMin(-10.0);
    QCOMPARE(heatmap.dataValueMin(), -10.0);
    QCOMPARE(heatmap.dataValueMax(), 6.0);

    auto shared = Colormap{};
    shared.setRange(0.0, 100.0);
    heatmap.setColormap(&shared);
    QCOMPARE(heatmap.dataValueMin(), 0.0);
    QCOMPARE(heatmap.dataValueMax(), 100.0);
}

void HeatmapSeriesDataTest::logValueRangeSkipsNonPositiveValues()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF({0.0f, 1.0f, 10.0f, 100.0f}, 2, 2);
    QCOMPARE(heatmap.dataValueMin(), 0.0);
    QCOMPARE(heatmap.dataValueMax(), 100.0);

    auto rangeSpy = QSignalSpy{&heatmap, &ColormappedSeries::valueRangeChanged};
    heatmap.colormap()->setLogScale(true);
    QCOMPARE(heatmap.dataValueMin(), 1.0);
    QCOMPARE(heatmap.dataValueMax(), 100.0);
    QCOMPARE(rangeSpy.count(), 1);

    heatmap.colormap()->setLogScale(false);
    QCOMPARE(heatmap.dataValueMin(), 0.0);
    QCOMPARE(rangeSpy.count(), 2);
}

void HeatmapSeriesDataTest::logValueRangeWithoutPositiveValuesIsTheDefault()
{
    auto heatmap = HeatmapSeries{};
    heatmap.colormap()->setLogScale(true);
    heatmap.setValuesF({-5.0f, 0.0f, kNaN, -1.0f}, 2, 2);
    QCOMPARE(heatmap.dataValueMin(), 0.0);
    QCOMPARE(heatmap.dataValueMax(), 1.0);
}

void HeatmapSeriesDataTest::logValueRangeSkipsSubnormalValues()
{
    auto heatmap = HeatmapSeries{};
    heatmap.colormap()->setLogScale(true);
    heatmap.setValuesF({std::numeric_limits<float>::denorm_min(), 2.0f, 4.0f, 8.0f}, 2, 2);
    QCOMPARE(heatmap.dataValueMin(), 2.0);
    QCOMPARE(heatmap.dataValueMax(), 8.0);
}

void HeatmapSeriesDataTest::sharedLogColormapResolvesPerSeries()
{
    auto shared = Colormap{};
    shared.setLogScale(true);
    auto first = HeatmapSeries{};
    auto second = HeatmapSeries{};
    first.setColormap(&shared);
    second.setColormap(&shared);
    first.setValuesF({0.0f, 1.0f, 10.0f, 100.0f}, 2, 2);
    second.setValuesF({-3.0f, 5.0f, 50.0f, 500.0f}, 2, 2);
    QCOMPARE(first.dataValueMin(), 1.0);
    QCOMPARE(first.dataValueMax(), 100.0);
    QCOMPARE(second.dataValueMin(), 5.0);
    QCOMPARE(second.dataValueMax(), 500.0);
}

void HeatmapSeriesDataTest::recordsDescribeCells()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(sixValues(), 3, 2);
    heatmap.setXMin(0.0);
    heatmap.setXMax(6.0);
    heatmap.setYMin(10.0);
    heatmap.setYMax(20.0);

    const auto record = heatmap.inspection()->recordAt(5);
    QCOMPARE(record.status, InspectionStatus::Ready);
    QCOMPARE(record.index, 5);
    QCOMPARE(record.dataRevision, heatmap.dataRevision());
    QCOMPARE(record.fields.value(QStringLiteral("row")).toInt(), 1);
    QCOMPARE(record.fields.value(QStringLiteral("column")).toInt(), 2);
    QCOMPARE(record.fields.value(QStringLiteral("x")).toDouble(), 5.0);
    QCOMPARE(record.fields.value(QStringLiteral("y")).toDouble(), 17.5);
    QCOMPARE(record.fields.value(QStringLiteral("value")).toDouble(), 6.0);

    QCOMPARE(heatmap.inspection()->recordAt(6).status, InspectionStatus::InvalidArgument);
    QCOMPARE(heatmap.inspection()->recordAt(-1).status, InspectionStatus::InvalidArgument);
}

void HeatmapSeriesDataTest::recordAtPositionFindsTheCell()
{
    auto rig = InspectableHeatmap{};
    // Cells of 2 × 5 data units starting at x = 2: columns span 2..4, 4..6, 6..8.
    rig.heatmap.setValuesF(sixValues(), 3, 2);
    rig.heatmap.setXMin(2.0);
    rig.heatmap.setXMax(8.0);
    rig.heatmap.setYMin(0.0);
    rig.heatmap.setYMax(10.0);

    // Pixel (50, 25) is data (5, 7.5): column 1, row 1.
    const auto record = rig.heatmap.inspection()->recordAtPosition({50.0, 25.0});
    QCOMPARE(record.status, InspectionStatus::Ready);
    QCOMPARE(record.index, 4);
    QCOMPARE(record.fields.value(QStringLiteral("value")).toDouble(), 5.0);

    // Data (2.5, 2.5): column 0, row 0.
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({25.0, 75.0}).index, 0);
    // Left of the grid and below it there is no cell.
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({10.0, 50.0}).status, InspectionStatus::NoMatch);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({90.0, 50.0}).status, InspectionStatus::NoMatch);
}

void HeatmapSeriesDataTest::nonFiniteCellsAreStillRecords()
{
    auto rig = InspectableHeatmap{};
    rig.heatmap.setValuesF({kNaN, 1.0f}, 2, 1);
    rig.heatmap.setXMax(10.0);
    rig.heatmap.setYMax(10.0);

    const auto record = rig.heatmap.inspection()->recordAtPosition({25.0, 50.0});
    QCOMPARE(record.status, InspectionStatus::Ready);
    QCOMPARE(record.index, 0);
    QVERIFY(std::isnan(record.fields.value(QStringLiteral("value")).toDouble()));
}

void HeatmapSeriesDataTest::infiniteEdgesHaveNoCells()
{
    constexpr auto kInfinity = std::numeric_limits<qreal>::infinity();
    auto rig = InspectableHeatmap{};
    rig.heatmap.setValuesF(sixValues(), 3, 2);
    rig.heatmap.setXMax(6.0);
    rig.heatmap.setYMax(10.0);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({5.0, 95.0}).status, InspectionStatus::Ready);

    rig.heatmap.setXMax(kInfinity);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({5.0, 95.0}).status, InspectionStatus::NoMatch);
    QCOMPARE(rig.heatmap.inspection()->dataPointAtPosition({5.0, 95.0}).status, InspectionStatus::NoMatch);
    QCOMPARE(rig.heatmap.inspection()->recordAt(0).status, InspectionStatus::Unavailable);
    QVERIFY(!rig.heatmap.xDataRange());

    rig.heatmap.setXMax(6.0);
    rig.heatmap.setYMin(-kInfinity);
    QCOMPARE(rig.heatmap.inspection()->recordAtPosition({5.0, 95.0}).status, InspectionStatus::NoMatch);
    QCOMPARE(rig.heatmap.inspection()->recordAt(0).status, InspectionStatus::Unavailable);
    QCOMPARE(rig.heatmap.inspection()->recordAt(6).status, InspectionStatus::InvalidArgument);

    rig.heatmap.setYMin(0.0);
    QCOMPARE(rig.heatmap.inspection()->recordAt(0).status, InspectionStatus::Ready);
}

void HeatmapSeriesDataTest::dataPointAtPositionReportsTheCellCenter()
{
    auto rig = InspectableHeatmap{};
    // Columns span 2..4, 4..6, 6..8; rows span 0..5, 5..10.
    rig.heatmap.setValuesF(sixValues(), 3, 2);
    rig.heatmap.setXMin(2.0);
    rig.heatmap.setXMax(8.0);
    rig.heatmap.setYMin(0.0);
    rig.heatmap.setYMax(10.0);
    auto* inspection = rig.heatmap.inspection();
    QCOMPARE(inspection->status(), InspectionStatus::Ready);

    // Pixel (52, 22) is data (5.2, 7.8): column 1, row 1, centered at data (5, 7.5), pixel (50, 25).
    const auto dataPoint = inspection->dataPointAtPosition({52.0, 22.0});
    QCOMPARE(dataPoint.status, InspectionStatus::Ready);
    QCOMPARE(dataPoint.dataRevision, rig.heatmap.dataRevision());
    QCOMPARE(dataPoint.index, 4);
    QCOMPARE(dataPoint.x, 5.0);
    QCOMPARE(dataPoint.y, 7.5);
    QCOMPARE(dataPoint.pixelX, 50.0);
    QCOMPARE(dataPoint.pixelY, 25.0);
    QCOMPARE(dataPoint.value, 5.0);
    QCOMPARE(dataPoint.distance, std::hypot(2.0, 3.0));
    QVERIFY(!dataPoint.interpolated);

    const auto outside = inspection->dataPointAtPosition({10.0, 50.0});
    QCOMPARE(outside.status, InspectionStatus::NoMatch);
    QCOMPARE(outside.dataRevision, rig.heatmap.dataRevision());
    QCOMPARE(inspection->dataPointAtPosition({std::numeric_limits<qreal>::quiet_NaN(), 50.0}).status, InspectionStatus::InvalidArgument);

    // A cell with a non-finite value still matches.
    rig.heatmap.setValuesF({kNaN, 1.0f}, 2, 1);
    const auto invalidCell = inspection->dataPointAtPosition({25.0, 50.0});
    QCOMPARE(invalidCell.status, InspectionStatus::Ready);
    QVERIFY(std::isnan(invalidCell.value));
}

void HeatmapSeriesDataTest::dataPointWithNonPositiveCenterOnLogAxis()
{
    auto rig = InspectableHeatmap{};
    // Cells span -4..2 and 2..8 in both dimensions, on log axes showing 1..10.
    rig.heatmap.setValuesF({1.0f, 2.0f, 3.0f, 4.0f}, 2, 2);
    rig.heatmap.setXMin(-4.0);
    rig.heatmap.setXMax(8.0);
    rig.heatmap.setYMin(-4.0);
    rig.heatmap.setYMax(8.0);
    rig.xAxis.setViewportRange(1.0, 10.0);
    rig.xAxis.setLogScale(true);
    rig.yAxis.setViewportRange(1.0, 10.0);
    rig.yAxis.setLogScale(true);
    auto* inspection = rig.heatmap.inspection();
    const auto edgePixels = 100.0 * std::log10(2.0);

    // The marker sits at the middle of the visible part of cell 0, and the data keeps the true center.
    const auto clipped = inspection->dataPointAtPosition({10.0, 90.0});
    QCOMPARE(clipped.status, InspectionStatus::Ready);
    QCOMPARE(clipped.index, 0);
    QCOMPARE(clipped.x, -1.0);
    QCOMPARE(clipped.y, -1.0);
    QCOMPARE(clipped.pixelY, 100.0 - edgePixels / 2.0);
    QCOMPARE(clipped.pixelX, edgePixels / 2.0);
    QCOMPARE(clipped.distance, std::hypot(edgePixels / 2.0 - 10.0, 10.0 - edgePixels / 2.0));

    // A positive center is placed directly.
    const auto positive = inspection->dataPointAtPosition({60.0, 20.0});
    QCOMPARE(positive.index, 3);
    QCOMPARE(positive.pixelX, 100.0 * std::log10(5.0));
    QCOMPARE(positive.pixelY, 100.0 - 100.0 * std::log10(5.0));

    // The viewport ends inside the cell, so the whole axis is its visible part.
    rig.yAxis.setViewportRange(1.0, 1.5);
    QCOMPARE(inspection->dataPointAtPosition({10.0, 90.0}).pixelY, 50.0);

    // Row 1 spans 2..-4 when the edges are descending.
    rig.yAxis.setViewportRange(1.0, 10.0);
    rig.heatmap.setYMin(8.0);
    rig.heatmap.setYMax(-4.0);
    const auto descending = inspection->dataPointAtPosition({10.0, 90.0});
    QCOMPARE(descending.index, 2);
    QCOMPARE(descending.pixelY, 100.0 - edgePixels / 2.0);

    // Below a viewport that excludes the cell, the marker sits at the cell's nearest placeable edge.
    rig.heatmap.setYMin(-4.0);
    rig.heatmap.setYMax(8.0);
    rig.yAxis.setViewportRange(10.0, 100.0);
    const auto offscreen = inspection->dataPointAtPosition({10.0, 190.0});
    QCOMPARE(offscreen.index, 0);
    QCOMPARE(offscreen.pixelY, 200.0 - edgePixels);

    // Rounding puts data just above zero in column 0, whose computed upper edge is exactly 0.
    rig.heatmap.setValuesF({1.0f, 2.0f, 3.0f, 4.0f, 5.0f}, 5, 1);
    rig.heatmap.setXMin(-0.3);
    rig.heatmap.setXMax(1.2);
    rig.xAxis.setViewportRange(1e-30, 1e-20);
    rig.yAxis.setViewportRange(1.0, 10.0);
    const auto rounded = inspection->dataPointAtPosition({50.0, 50.0});
    QCOMPARE(rounded.index, 0);
    QCOMPARE(rounded.pixelX, 25.0);
}

void HeatmapSeriesDataTest::doubleValuesReadBackExactly()
{
    auto rig = InspectableHeatmap{};
    rig.heatmap.setValues(doubleValues(), 2, 1);
    verifyDoubleReadback(rig);
}

void HeatmapSeriesDataTest::postedDoubleValuesReadBackExactly()
{
    auto rig = InspectableHeatmap{};
    auto worker = std::thread{[&rig] { rig.heatmap.postValues(doubleValues(), 2, 1); }};
    worker.join();
    QTRY_COMPARE(rig.heatmap.rows(), 1);
    verifyDoubleReadback(rig);
}

void HeatmapSeriesDataTest::plotSeriesDoubleSettersReadBackExactly()
{
    auto copied = InspectableHeatmap{};
    copied.heatmap.setColumns(2);
    const auto values = doubleValues();
    copied.heatmap.setData(values.data(), 2);
    verifyDoubleReadback(copied);

    auto moved = InspectableHeatmap{};
    moved.heatmap.setColumns(2);
    moved.heatmap.setData(doubleValues(), 2);
    verifyDoubleReadback(moved);
}

void HeatmapSeriesDataTest::qmlValuesReadBackExactly()
{
    auto rig = InspectableHeatmap{};
    auto engine = QJSEngine{};
    QJSEngine::setObjectOwnership(&rig.heatmap, QJSEngine::CppOwnership);
    engine.globalObject().setProperty(QStringLiteral("heatmap"), engine.newQObject(&rig.heatmap));
    const auto result = engine.evaluate(QStringLiteral("heatmap.setValues([1e6 + 1e-3, 1e6 + 2e-3], 2)"));
    QVERIFY2(!result.isError(), qPrintable(result.toString()));
    verifyDoubleReadback(rig);
}

void HeatmapSeriesDataTest::floatValuesReadBackAsFloats()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValues(doubleValues(), 2, 1);
    heatmap.setValuesF({static_cast<float>(kSameFloatLow), static_cast<float>(kSameFloatHigh)}, 2, 1);
    QCOMPARE(heatmap.valueAt(0, 0), 1e6);
    QCOMPARE(heatmap.valueAt(0, 1), 1e6);
    QCOMPARE(heatmap.dataValueMin(), 1e6);
    QCOMPARE(heatmap.dataValueMax(), 1e6);

    heatmap.setDataF(std::vector<float>{static_cast<float>(kSameFloatHigh), 2.5f}, 2);
    QCOMPARE(heatmap.valueAt(0, 0), 1e6);
    QCOMPARE(heatmap.valueAt(0, 1), 2.5);
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::HeatmapSeriesDataTest)

#include "tst_heatmap_series_data.moc"
