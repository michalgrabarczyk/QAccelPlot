//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/legend/LegendEntry.hpp"
#include "QAccelPlot/materials/BarMaterial.hpp"
#include "QAccelPlot/series/BarSeries.hpp"

#include <QDateTime>
#include <QQuickWindow>
#include <QSGGeometryNode>
#include <QtTest/QtTest>

#include <limits>
#include <memory>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kInf = std::numeric_limits<double>::infinity();
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();

// 2024-01-01 and 2024-01-02, at 00:00 UTC.
constexpr auto kFirstDayMs = 1'704'067'200'000.0;
constexpr auto kSecondDayMs = 1'704'153'600'000.0;

class RenderableBars final : public BarSeries {
public:
    using BarSeries::updatePaintNode;
};

QVariantMap bar(const QVariant& position, const QVariant& value)
{
    auto map = QVariantMap{};
    if (position.isValid()) {
        map.insert(QStringLiteral("position"), position);
    }
    if (value.isValid()) {
        map.insert(QStringLiteral("value"), value);
    }
    return map;
}

}

class BarSeriesDataTest : public QObject {
    Q_OBJECT

private slots:
    void defaultsMatchDocumentation();
    void variantListNumbersUseIndexPositions();
    void variantListObjectsReadPositionValueAndCategory();
    void variantListDatesAreEpochMilliseconds();
    void variantListUnreadableCoordinatesAreNaN();
    void variantListCategoriesAreValuesOrNames();
    void colormapReplacesCategoryLegendEntries();
    void movedDataWithWrongSizeIsRejected();
    void floatDataIsApplied();
    void postedDataIsAppliedFromWorkerThread();
    void clearDataRemovesBars();
    void replaceDataChangesOneBar();
    void replaceDataUpdatesTheRangesLikeSetData();
    void replaceDataSetsTheCategory();
    void replaceDataRejectsBadIndicesAndRangedBars();
    void barAtReturnsPositionValueAndCategory();
    void mismatchedCategoriesAreRejected();
    void rangesIncludeBarWidthOffsetAndBaseline();
    void barOffsetIgnoresNonFiniteValues_data();
    void barOffsetIgnoresNonFiniteValues();
    void negativeValuesExtendTheValueRange();
    void invalidBarsAreExcludedFromRanges();
    void horizontalBarsSwapTheAxes();
    void logValueAxisExcludesNonPositiveValues();
    void logPositionAxisUsesTheOffsetBarEdges_data();
    void logPositionAxisUsesTheOffsetBarEdges();
    void dataBoundsReplaceTheRangeScan();
    void propertiesClampAndNotify();
    void epochPositionsAreUploadedRelativeToAnOrigin();
    void geometryIsPassedToTheMaterial();
    void variantListObjectsWithFromAndToAreRanged();
    void rangedDataIsAppliedAndValidated();
    void postedRangedDataIsAppliedFromWorkerThread();
    void rangedBarsReportTheirEdgesAsRange();
    void rangedBarsOnALogPositionAxisSkipNonPositiveEdges();
    void rangedBarsAreUploadedAsTriples();
    void valueRangeIsScannedOnlyWithAColormap();
    void colorSourceSelectsTheScannedValues();
    void logColormapRangeSkipsNonPositiveSources();
    void colormapIsPassedToTheMaterial();
    void logColormapReceivesAbsoluteValues();
};

void BarSeriesDataTest::defaultsMatchDocumentation()
{
    const auto bars = BarSeries{};
    QCOMPARE(bars.orientation(), Qt::Vertical);
    QCOMPARE(bars.barWidth(), 0.8);
    QCOMPARE(bars.barOffset(), 0.0);
    QCOMPARE(bars.baselineValue(), 0.0);
    QCOMPARE(bars.minimumWidth(), 1.0);
    QVERIFY(!bars.antialiasing());
    QVERIFY(!bars.hoverColor().isValid());
    QCOMPARE(bars.legendSymbol(), PlotSeries::LegendSymbol::Fill);
    QCOMPARE(bars.count(), 0);
    QCOMPARE(bars.hoveredIndex(), -1);
    QCOMPARE(bars.colorSource(), BarSeries::ColorSource::Value);
    QVERIFY(!bars.colormap());
    QCOMPARE(bars.dataValueMin(), 0.0);
    QCOMPARE(bars.dataValueMax(), 1.0);
}

void BarSeriesDataTest::variantListNumbersUseIndexPositions()
{
    auto bars = BarSeries{};
    bars.setData(QVariantList{3.0, 5, QVariant{}});
    QCOMPARE(bars.count(), 3);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), 0.0);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("value")).toDouble(), 3.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("position")).toDouble(), 1.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("value")).toDouble(), 5.0);
    QVERIFY(std::isnan(bars.barAt(2).value(QStringLiteral("value")).toDouble()));
}

void BarSeriesDataTest::variantListObjectsReadPositionValueAndCategory()
{
    auto categorized = bar(10.0, 2.0);
    categorized.insert(QStringLiteral("category"), 1);
    auto bars = BarSeries{};
    bars.setData(QVariantList{categorized, bar({}, 4.0), bar(7.0, {})});

    QCOMPARE(bars.count(), 3);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), 10.0);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("category")).toInt(), 1);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("position")).toDouble(), 1.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("value")).toDouble(), 4.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), -1);
    QVERIFY(std::isnan(bars.barAt(2).value(QStringLiteral("value")).toDouble()));

    bars.setData(QVariantList{1.0, 2.0});
    QVERIFY(!bars.barAt(0).contains(QStringLiteral("category")));
}

void BarSeriesDataTest::variantListDatesAreEpochMilliseconds()
{
    const auto firstDay = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(kFirstDayMs));
    const auto secondDay = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(kSecondDayMs));
    auto bars = BarSeries{};
    bars.setData(QVariantList{bar(firstDay, secondDay), bar(QDate{2024, 1, 2}, 4.0), firstDay});
    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), kFirstDayMs);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("value")).toDouble(), kSecondDayMs);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("position")).toDouble(), kSecondDayMs);
    QCOMPARE(bars.barAt(2).value(QStringLiteral("position")).toDouble(), 2.0);
    QCOMPARE(bars.barAt(2).value(QStringLiteral("value")).toDouble(), kFirstDayMs);

    bars.setData(QVariantList{QVariantMap{{QStringLiteral("from"), firstDay}, {QStringLiteral("to"), secondDay}, {QStringLiteral("value"), 3.0}}});
    QCOMPARE(bars.barAt(0).value(QStringLiteral("from")).toDouble(), kFirstDayMs);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("to")).toDouble(), kSecondDayMs);
}

void BarSeriesDataTest::variantListUnreadableCoordinatesAreNaN()
{
    static auto messages = QStringList{};
    messages.clear();
    auto bars = BarSeries{};
    const auto previousHandler = qInstallMessageHandler([](QtMsgType, const QMessageLogContext&, const QString& message) { messages.append(message); });
    bars.setData(QVariantList{
        bar(QStringLiteral("7"), kNaN),
        bar(QStringLiteral("Mon"), 5.0),
        bar(QDateTime{}, 5.0),
        QStringLiteral("many"),
    });
    qInstallMessageHandler(previousHandler);

    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), 7.0);
    QVERIFY(std::isnan(bars.barAt(1).value(QStringLiteral("position")).toDouble()));
    QCOMPARE(bars.barAt(1).value(QStringLiteral("value")).toDouble(), 5.0);
    QVERIFY(std::isnan(bars.barAt(2).value(QStringLiteral("position")).toDouble()));
    QCOMPARE(bars.barAt(3).value(QStringLiteral("position")).toDouble(), 3.0);
    QVERIFY(std::isnan(bars.barAt(3).value(QStringLiteral("value")).toDouble()));
    // Only the first unreadable coordinate is reported.
    QCOMPARE(messages.size(), 1);
    QVERIFY2(messages[0].contains(QStringLiteral("BarSeries cannot read the position")), qPrintable(messages[0]));
    QVERIFY2(messages[0].contains(QStringLiteral("Mon")), qPrintable(messages[0]));
    QVERIFY2(messages[0].contains(QStringLiteral("of data point 1:")), qPrintable(messages[0]));
}

void BarSeriesDataTest::variantListCategoriesAreValuesOrNames()
{
    auto named = bar(0.0, 1.0);
    named.insert(QStringLiteral("category"), QStringLiteral("Loss"));
    auto unknown = bar(1.0, 1.0);
    unknown.insert(QStringLiteral("category"), QStringLiteral("Profit"));
    auto numbered = bar(2.0, 1.0);
    numbered.insert(QStringLiteral("category"), 1);
    auto bars = BarSeries{};
    bars.setCategories({new Category{5, QStringLiteral("Loss"), {}, &bars}});

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries ignores the category of data point 1: no category is named \"Profit\""));
    bars.setData(QVariantList{named, unknown, numbered});

    QCOMPARE(bars.barAt(0).value(QStringLiteral("category")).toInt(), 5);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("categoryName")).toString(), QStringLiteral("Loss"));
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), -1);
    QCOMPARE(bars.barAt(2).value(QStringLiteral("category")).toInt(), 1);

    bars.setDataPointCategories({QStringLiteral("Loss"), 2, QVariant{}});
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), 2);
    QCOMPARE(bars.barAt(2).value(QStringLiteral("category")).toInt(), -1);
}

void BarSeriesDataTest::colormapReplacesCategoryLegendEntries()
{
    auto bars = BarSeries{};
    bars.setCategories({new Category{0, QStringLiteral("Profit"), {}, &bars}, new Category{1, QStringLiteral("Loss"), {}, &bars}});
    QCOMPARE(bars.legendEntries().size(), 2);
    QCOMPARE(bars.legendEntries()[1].name, QStringLiteral("Loss"));

    auto legendChanged = QSignalSpy{&bars, &PlotSeries::legendEntryChanged};
    auto colormap = Colormap{};
    bars.setColormap(&colormap);
    QCOMPARE(legendChanged.count(), 1);
    QCOMPARE(bars.legendEntries().size(), 1);
    QVERIFY(bars.legendEntries()[0].name.isEmpty());
}

void BarSeriesDataTest::movedDataWithWrongSizeIsRejected()
{
    auto bars = BarSeries{};
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries received 1 categories for 2 bars.*"));
    bars.setDataF(std::vector<float>{0.0f, 1.0f, 2.0f, 3.0f}, std::vector<int>{0}, 2);
    QCOMPARE(bars.count(), 0);
}

void BarSeriesDataTest::floatDataIsApplied()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setDataF(std::vector<float>{1.0f, 4.0f, 2.0f, 6.0f}, std::vector<int>{1, 0}, 2);

    QCOMPARE(bars.count(), 2);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("value")).toDouble(), 6.0);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("category")).toInt(), 1);
    QCOMPARE(yAxis.dataMax(), 6.0);
}

void BarSeriesDataTest::postedDataIsAppliedFromWorkerThread()
{
    auto bars = BarSeries{};
    auto worker = std::thread{[&bars]() {
        bars.postData(std::vector<double>{1.0, 2.0}, 1);
        bars.postData(std::vector<double>{5.0, 6.0, 7.0, 8.0}, std::vector<int>{0, 1}, 2);
    }};
    worker.join();

    QCOMPARE(bars.count(), 0);
    QTRY_COMPARE(bars.count(), 2);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("position")).toDouble(), 7.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), 1);
}

void BarSeriesDataTest::clearDataRemovesBars()
{
    auto xAxis = Axis{};
    auto remaining = BarSeries{};
    remaining.setXAxis(&xAxis);
    remaining.setData(std::vector<double>{10.0, 1.0}, 1);
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setData(std::vector<double>{1.0, 2.0}, 1);
    QVERIFY(xAxis.dataMin() < 1.0);
    auto countSpy = QSignalSpy{&bars, &BarSeries::countChanged};

    bars.clearData();
    QCOMPARE(bars.count(), 0);
    QCOMPARE(countSpy.count(), 1);
    QCOMPARE(xAxis.dataMin(), 9.6);
}

void BarSeriesDataTest::replaceDataChangesOneBar()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setData(QVariantList{3.0, 5.0, 4.0});
    auto countSpy = QSignalSpy{&bars, &BarSeries::countChanged};
    auto revisionSpy = QSignalSpy{&bars, &BarSeries::dataRevisionChanged};

    bars.replaceData(1, 1.0, 7.0);
    QCOMPARE(countSpy.count(), 0);
    QCOMPARE(revisionSpy.count(), 1);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("value")).toDouble(), 7.0);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("value")).toDouble(), 3.0);
    QCOMPARE(yAxis.dataMax(), 7.0);

    // The replaced bar reached the top of the range, so the range shrinks again.
    bars.replaceData(1, 1.0, 2.0);
    QCOMPARE(yAxis.dataMax(), 4.0);

    bars.replaceData(2, 5.0, 4.0);
    QCOMPARE(bars.barAt(2).value(QStringLiteral("position")).toDouble(), 5.0);
    QCOMPARE(xAxis.dataMin(), -0.4);
    QCOMPARE(xAxis.dataMax(), 5.4);
}

void BarSeriesDataTest::replaceDataUpdatesTheRangesLikeSetData()
{
    const auto compareWithSetData = [](BarSeries& replaced, const QVariantList& data) {
        auto xAxis = Axis{};
        auto yAxis = Axis{};
        xAxis.setLogScale(replaced.xAxis()->logScale());
        yAxis.setLogScale(replaced.yAxis()->logScale());
        auto expected = BarSeries{};
        expected.setOrientation(replaced.orientation());
        expected.setBarWidth(replaced.barWidth());
        expected.setBarOffset(replaced.barOffset());
        expected.setBaselineValue(replaced.baselineValue());
        expected.setXAxis(&xAxis);
        expected.setYAxis(&yAxis);
        expected.setData(data);
        QCOMPARE(replaced.xDataRange().has_value(), expected.xDataRange().has_value());
        QCOMPARE(replaced.yDataRange().has_value(), expected.yDataRange().has_value());
        if (expected.xDataRange()) {
            QCOMPARE(replaced.xDataRange()->min, expected.xDataRange()->min);
            QCOMPARE(replaced.xDataRange()->max, expected.xDataRange()->max);
        }
        if (expected.yDataRange()) {
            QCOMPARE(replaced.yDataRange()->min, expected.yDataRange()->min);
            QCOMPARE(replaced.yDataRange()->max, expected.yDataRange()->max);
        }
    };

    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setLogScale(true);
    auto bars = BarSeries{};
    bars.setOrientation(Qt::Horizontal);
    bars.setBarOffset(0.25);
    bars.setBaselineValue(1.0);
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setData(QVariantList{bar(1.0, 10.0), bar(2.0, 20.0), bar(3.0, 30.0)});
    QVERIFY(bars.xDataRange());

    // Widens the value axis, then moves the last bar inward and gives the first a non-positive value.
    bars.replaceData(2, 3.0, 300.0);
    compareWithSetData(bars, {bar(1.0, 10.0), bar(2.0, 20.0), bar(3.0, 300.0)});
    bars.replaceData(2, 2.5, 30.0);
    compareWithSetData(bars, {bar(1.0, 10.0), bar(2.0, 20.0), bar(2.5, 30.0)});
    bars.replaceData(0, 0.0, -5.0);
    compareWithSetData(bars, {bar(0.0, -5.0), bar(2.0, 20.0), bar(2.5, 30.0)});
    bars.replaceData(1, kNaN, 20.0);
    compareWithSetData(bars, {bar(0.0, -5.0), bar(kNaN, 20.0), bar(2.5, 30.0)});
    bars.replaceData(1, -4.0, kInf);
    compareWithSetData(bars, {bar(0.0, -5.0), bar(-4.0, kInf), bar(2.5, 30.0)});
}

void BarSeriesDataTest::replaceDataSetsTheCategory()
{
    auto bars = BarSeries{};
    bars.setCategories({new Category{5, QStringLiteral("Loss"), {}, &bars}});
    bars.setData(QVariantList{1.0, 2.0, 3.0});
    QVERIFY(!bars.barAt(0).contains(QStringLiteral("category")));

    // The first category gives every other bar none.
    bars.replaceData(1, 1.0, 4.0, 2);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("category")).toInt(), -1);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), 2);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("value")).toDouble(), 4.0);

    bars.replaceData(1, 1.0, 5.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), 2);

    bars.replaceData(2, 2.0, 3.0, QStringLiteral("Loss"));
    QCOMPARE(bars.barAt(2).value(QStringLiteral("category")).toInt(), 5);
    QCOMPARE(bars.barAt(2).value(QStringLiteral("categoryName")).toString(), QStringLiteral("Loss"));

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries ignores the category of data point 2: no category is named \"Profit\""));
    bars.replaceData(2, 2.0, 3.0, QStringLiteral("Profit"));
    QCOMPARE(bars.barAt(2).value(QStringLiteral("category")).toInt(), -1);
}

void BarSeriesDataTest::replaceDataRejectsBadIndicesAndRangedBars()
{
    auto bars = BarSeries{};
    bars.setData(QVariantList{1.0, 2.0});
    auto revisionSpy = QSignalSpy{&bars, &BarSeries::dataRevisionChanged};

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries .* index 2 is out of range for 2 bars"));
    bars.replaceData(2, 2.0, 3.0);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries .* index -1 is out of range for 2 bars"));
    bars.replaceData(-1, 2.0, 3.0, 1);
    QCOMPARE(revisionSpy.count(), 0);

    bars.setRangedData(std::vector<double>{0.0, 1.0, 4.0}, 1);
    revisionSpy.clear();
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression(R"(BarSeries::replaceData\(\) replaces \(position, value\) bars, not ranged bars)"));
    bars.replaceData(0, 0.5, 2.0);
    QCOMPARE(revisionSpy.count(), 0);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("value")).toDouble(), 4.0);
}

void BarSeriesDataTest::barAtReturnsPositionValueAndCategory()
{
    auto bars = BarSeries{};
    bars.setData(std::vector<double>{1.5, -2.0}, std::vector<int>{3}, 1);
    const auto first = bars.barAt(0);
    QCOMPARE(first.value(QStringLiteral("position")).toDouble(), 1.5);
    QCOMPARE(first.value(QStringLiteral("value")).toDouble(), -2.0);
    QCOMPARE(first.value(QStringLiteral("category")).toInt(), 3);
    QVERIFY(bars.barAt(-1).isEmpty());
    QVERIFY(bars.barAt(1).isEmpty());
}

void BarSeriesDataTest::mismatchedCategoriesAreRejected()
{
    auto bars = BarSeries{};
    bars.setData(QVariantList{1.0, 2.0});
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries received 1 categories for 2 bars"));
    bars.setDataPointCategories({0});
    QVERIFY(!bars.barAt(0).contains(QStringLiteral("category")));

    bars.setDataPointCategories({0, 1});
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), 1);
    bars.setDataPointCategories({});
    QVERIFY(!bars.barAt(1).contains(QStringLiteral("category")));
}

void BarSeriesDataTest::rangesIncludeBarWidthOffsetAndBaseline()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setData(QVariantList{3.0, 5.0, 4.0});

    QCOMPARE(xAxis.dataMin(), -0.4);
    QCOMPARE(xAxis.dataMax(), 2.4);
    QCOMPARE(yAxis.dataMin(), 0.0);
    QCOMPARE(yAxis.dataMax(), 5.0);

    bars.setBarWidth(0.5);
    bars.setBarOffset(1.0);
    QCOMPARE(xAxis.dataMin(), 0.75);
    QCOMPARE(xAxis.dataMax(), 3.25);

    bars.setBaselineValue(2.0);
    QCOMPARE(yAxis.dataMin(), 2.0);
    bars.setBaselineValue(-kInf);
    QCOMPARE(yAxis.dataMin(), 3.0);
}

void BarSeriesDataTest::barOffsetIgnoresNonFiniteValues_data()
{
    QTest::addColumn<double>("offset");
    QTest::newRow("NaN") << kNaN;
    QTest::newRow("infinity") << kInf;
    QTest::newRow("negative infinity") << -kInf;
}

void BarSeriesDataTest::barOffsetIgnoresNonFiniteValues()
{
    QFETCH(const double, offset);
    auto xAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setData(QVariantList{3.0, 5.0, 4.0});
    bars.setBarOffset(1.0);
    const auto offsetChanged = QSignalSpy{&bars, &BarSeries::barOffsetChanged};

    bars.setBarOffset(offset);

    // Bars of the default width 0.8 at positions 0 to 2, shifted by 1.
    QVERIFY(xAxis.hasDataRange());
    QCOMPARE(xAxis.dataMin(), 0.6);
    QCOMPARE(xAxis.dataMax(), 3.4);
    QCOMPARE(bars.barOffset(), 1.0);
    QCOMPARE(offsetChanged.count(), 0);
}

void BarSeriesDataTest::negativeValuesExtendTheValueRange()
{
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setYAxis(&yAxis);
    bars.setData(QVariantList{-3.0, 2.0});
    QCOMPARE(yAxis.dataMin(), -3.0);
    QCOMPARE(yAxis.dataMax(), 2.0);
}

void BarSeriesDataTest::invalidBarsAreExcludedFromRanges()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setBarWidth(0.0);
    bars.setData(std::vector<double>{1.0, 2.0, kNaN, 50.0, kInf, 60.0, 20.0, kNaN, 5.0, kInf, 3.0, 4.0}, 6);

    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 5.0);
    QCOMPARE(yAxis.dataMin(), 0.0);
    QCOMPARE(yAxis.dataMax(), 4.0);
}

void BarSeriesDataTest::horizontalBarsSwapTheAxes()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setBarWidth(1.0);
    bars.setData(QVariantList{3.0, 7.0});
    QCOMPARE(yAxis.dataMax(), 7.0);

    auto spy = QSignalSpy{&bars, &BarSeries::orientationChanged};
    bars.setOrientation(Qt::Horizontal);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(xAxis.dataMin(), 0.0);
    QCOMPARE(xAxis.dataMax(), 7.0);
    QCOMPARE(yAxis.dataMin(), -0.5);
    QCOMPARE(yAxis.dataMax(), 1.5);
}

void BarSeriesDataTest::logValueAxisExcludesNonPositiveValues()
{
    auto yAxis = Axis{};
    yAxis.setViewportMin(1.0);
    yAxis.setViewportMax(1000.0);
    yAxis.setLogScale(true);
    auto bars = BarSeries{};
    bars.setYAxis(&yAxis);
    bars.setData(QVariantList{10.0, 500.0, -5.0});
    QCOMPARE(yAxis.dataMin(), 10.0);
    QCOMPARE(yAxis.dataMax(), 500.0);

    bars.setBaselineValue(2.0);
    QCOMPARE(yAxis.dataMin(), 2.0);

    yAxis.setLogScale(false);
    QCOMPARE(yAxis.dataMin(), -5.0);
}

void BarSeriesDataTest::logPositionAxisUsesTheOffsetBarEdges_data()
{
    QTest::addColumn<bool>("horizontal");
    QTest::addColumn<double>("firstPosition");
    QTest::addColumn<double>("offset");
    QTest::addColumn<double>("width");
    QTest::addColumn<double>("positionMin");
    QTest::addColumn<double>("positionMax");
    QTest::addColumn<double>("valueMax");

    // The first bar has the largest value, so valueMax shows whether it counts.
    QTest::newRow("offset into the domain") << false << 0.0 << 1.0 << 0.8 << 0.6 << 3.4 << 100.0;
    QTest::newRow("offset out of the domain") << false << 1.0 << -1.5 << 0.4 << 0.3 << 1.7 << 3.0;
    QTest::newRow("center inside, left edge outside") << false << 1.0 << -0.9 << 0.4 << 0.1 << 2.3 << 100.0;
    QTest::newRow("center outside, right edge inside") << false << 1.0 << -1.1 << 0.4 << 0.1 << 2.1 << 100.0;
    QTest::newRow("horizontal, offset into the domain") << true << 0.0 << 1.0 << 0.8 << 0.6 << 3.4 << 100.0;
    QTest::newRow("horizontal, offset out of the domain") << true << 1.0 << -1.5 << 0.4 << 0.3 << 1.7 << 3.0;
}

void BarSeriesDataTest::logPositionAxisUsesTheOffsetBarEdges()
{
    QFETCH(const bool, horizontal);
    QFETCH(const double, firstPosition);
    QFETCH(const double, offset);
    QFETCH(const double, width);
    QFETCH(const double, positionMin);
    QFETCH(const double, positionMax);
    QFETCH(const double, valueMax);

    auto positionAxis = Axis{};
    auto valueAxis = Axis{};
    positionAxis.setViewportMin(1.0);
    positionAxis.setViewportMax(1000.0);
    positionAxis.setLogScale(true);
    auto bars = BarSeries{};
    bars.setOrientation(horizontal ? Qt::Horizontal : Qt::Vertical);
    bars.setBarOffset(offset);
    bars.setBarWidth(width);
    bars.setXAxis(horizontal ? &valueAxis : &positionAxis);
    bars.setYAxis(horizontal ? &positionAxis : &valueAxis);
    bars.setData(std::vector<double>{firstPosition, 100.0, firstPosition + 1.0, 2.0, firstPosition + 2.0, 3.0}, 3);

    QCOMPARE(positionAxis.dataMin(), positionMin);
    QCOMPARE(positionAxis.dataMax(), positionMax);
    QCOMPARE(valueAxis.dataMax(), valueMax);

    positionAxis.rescaleToData();
    QVERIFY2(positionAxis.viewportMin() > 0.01, qPrintable(QString::number(positionAxis.viewportMin())));
}

void BarSeriesDataTest::dataBoundsReplaceTheRangeScan()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);

    bars.setData(std::vector<double>{1.0, 2.0}, 1, PlotSeries::DataBounds{-10.0, 10.0, -20.0, 20.0});
    QCOMPARE(bars.count(), 1);
    QCOMPARE(xAxis.dataMin(), -10.0);
    QCOMPARE(xAxis.dataMax(), 10.0);
    QCOMPARE(yAxis.dataMin(), -20.0);
    QCOMPARE(yAxis.dataMax(), 20.0);

    // The bounds described the bars as they were drawn; a geometry change scans them again.
    bars.setBarWidth(2.0);
    QCOMPARE(xAxis.dataMin(), 0.0);
    QCOMPARE(xAxis.dataMax(), 2.0);
    QCOMPARE(yAxis.dataMin(), 0.0);
    QCOMPARE(yAxis.dataMax(), 2.0);

    bars.setDataF(std::vector<float>{3.0f, 4.0f}, 1, PlotSeries::DataBounds{-1.0, 1.0, -2.0, 2.0});
    QCOMPARE(xAxis.dataMax(), 1.0);
    QCOMPARE(yAxis.dataMin(), -2.0);
}

void BarSeriesDataTest::propertiesClampAndNotify()
{
    auto bars = BarSeries{};
    auto widthSpy = QSignalSpy{&bars, &BarSeries::barWidthChanged};
    auto minimumSpy = QSignalSpy{&bars, &BarSeries::minimumWidthChanged};
    auto baselineSpy = QSignalSpy{&bars, &BarSeries::baselineValueChanged};

    bars.setBarWidth(-1.0);
    QCOMPARE(bars.barWidth(), 0.0);
    bars.setBarWidth(-2.0);
    QCOMPARE(widthSpy.count(), 1);

    bars.setMinimumWidth(-3.0);
    QCOMPARE(bars.minimumWidth(), 0.0);
    QCOMPARE(minimumSpy.count(), 1);

    bars.setBaselineValue(kNaN);
    QCOMPARE(bars.baselineValue(), 0.0);
    bars.setBaselineValue(-kInf);
    bars.setBaselineValue(-kInf);
    QCOMPARE(baselineSpy.count(), 1);
}

void BarSeriesDataTest::epochPositionsAreUploadedRelativeToAnOrigin()
{
    constexpr auto epoch = 1'789'032'600'000.0;
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(epoch);
    xAxis.setViewportMax(epoch + 10.0);
    auto window = QQuickWindow{};
    auto bars = RenderableBars{};
    bars.setParentItem(window.contentItem());
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setPlotRect({0, 0, 100, 100});
    bars.setBaselineValue(-2.0);
    bars.setData(std::vector<double>{epoch + 1.0, 5.0, epoch + 2.0, 6.0}, 2);

    auto node = std::unique_ptr<QSGNode>{bars.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);
    const auto* material = static_cast<BarMaterial*>(static_cast<QSGGeometryNode*>(node.get())->material());
    QCOMPARE(material->domainMin.x(), -1.0f);
    QCOMPARE(material->domainMax.x(), 9.0f);
    QCOMPARE(material->baseline, -7.0f);
}

void BarSeriesDataTest::geometryIsPassedToTheMaterial()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto window = QQuickWindow{};
    auto bars = RenderableBars{};
    bars.setParentItem(window.contentItem());
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setPlotRect({0, 0, 100, 100});
    bars.setDataF(std::vector<float>{1.0f, 5.0f}, 1);
    bars.setBarWidth(0.5);
    bars.setBarOffset(0.25);
    bars.setMinimumWidth(3.0);
    bars.setOrientation(Qt::Horizontal);

    auto node = std::unique_ptr<QSGNode>{bars.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);
    const auto* geometryNode = static_cast<QSGGeometryNode*>(node.get());
    const auto* material = static_cast<BarMaterial*>(geometryNode->material());
    QCOMPARE(geometryNode->geometry()->vertexCount(), 6);
    QCOMPARE(material->barWidth, 0.5f);
    QCOMPARE(material->barOffset, 0.25f);
    QCOMPARE(material->horizontal, 1.0f);
    QCOMPARE(material->minimumSize, QVector2D(0.0f, 3.0f));

    bars.setOrientation(Qt::Vertical);
    node.reset(bars.updatePaintNode(node.release(), nullptr));
    QCOMPARE(material->horizontal, 0.0f);
    QCOMPARE(material->minimumSize, QVector2D(3.0f, 0.0f));
}

void BarSeriesDataTest::variantListObjectsWithFromAndToAreRanged()
{
    auto bars = BarSeries{};
    bars.setData(QVariantList{
        QVariantMap{{QStringLiteral("from"), 0.0}, {QStringLiteral("to"), 1.0}, {QStringLiteral("value"), 3.0}},
        QVariantMap{{QStringLiteral("from"), 1.0}, {QStringLiteral("to"), 4.0}, {QStringLiteral("value"), 5.0}, {QStringLiteral("category"), 1}},
        bar(7.0, 2.0),
    });
    QCOMPARE(bars.count(), 3);
    const auto ranged = bars.barAt(1);
    QCOMPARE(ranged.value(QStringLiteral("from")).toDouble(), 1.0);
    QCOMPARE(ranged.value(QStringLiteral("to")).toDouble(), 4.0);
    QCOMPARE(ranged.value(QStringLiteral("value")).toDouble(), 5.0);
    QCOMPARE(ranged.value(QStringLiteral("category")).toInt(), 1);
    QVERIFY(!ranged.contains(QStringLiteral("position")));
    // In a ranged list, a bar without from and to has no range.
    QVERIFY(std::isnan(bars.barAt(2).value(QStringLiteral("from")).toDouble()));
    QCOMPARE(bars.barAt(2).value(QStringLiteral("value")).toDouble(), 2.0);

    bars.setData(QVariantList{3.0});
    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), 0.0);
    QVERIFY(!bars.barAt(0).contains(QStringLiteral("from")));
}

void BarSeriesDataTest::rangedDataIsAppliedAndValidated()
{
    auto bars = BarSeries{};
    bars.setRangedData(std::vector<double>{0.0, 1.0, 3.0, 1.0, 4.0, 5.0}, std::vector<int>{0, 1}, 2);
    QCOMPARE(bars.count(), 2);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("to")).toDouble(), 4.0);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("category")).toInt(), 1);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries received 4 values for 2 bars; expected 6"));
    bars.setRangedData(std::vector<double>{0.0, 1.0, 3.0, 5.0}, 2);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("BarSeries received 1 categories for 2 bars"));
    bars.setRangedData(std::vector<double>{0.0, 1.0, 3.0, 1.0, 4.0, 5.0}, std::vector<int>{0}, 2);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("to")).toDouble(), 4.0);

    // Position data replaces the ranged bars, from the double and the float setters.
    bars.setData(std::vector<double>{7.0, 8.0}, 1);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), 7.0);
    bars.setRangedData(std::vector<double>{0.0, 1.0, 3.0}, 1);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("to")).toDouble(), 1.0);
    bars.setDataF(std::vector<float>{7.0f, 8.0f}, 1);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("position")).toDouble(), 7.0);
    QCOMPARE(bars.barAt(0).value(QStringLiteral("value")).toDouble(), 8.0);
}

void BarSeriesDataTest::postedRangedDataIsAppliedFromWorkerThread()
{
    auto bars = BarSeries{};
    auto worker = std::thread{[&bars]() { bars.postRangedData(std::vector<double>{0.0, 1.0, 3.0, 1.0, 4.0, 5.0}, 2); }};
    worker.join();

    QCOMPARE(bars.count(), 0);
    QTRY_COMPARE(bars.count(), 2);
    QCOMPARE(bars.barAt(1).value(QStringLiteral("to")).toDouble(), 4.0);
}

void BarSeriesDataTest::rangedBarsReportTheirEdgesAsRange()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    // The width and offset of position bars do not widen or move ranged bars.
    bars.setBarWidth(2.0);
    bars.setBarOffset(1.0);
    // The bar with a NaN edge is not drawn. The infinite edge reaches the plot edge and has no place in the range.
    bars.setRangedData(std::vector<double>{2.0, 3.0, 3.0, 3.0, 6.0, 5.0, kNaN, 9.0, 8.0, 7.0, kInf, 4.0}, 4);

    QCOMPARE(xAxis.dataMin(), 2.0);
    QCOMPARE(xAxis.dataMax(), 7.0);
    QCOMPARE(yAxis.dataMin(), 0.0);
    QCOMPARE(yAxis.dataMax(), 5.0);

    bars.setOrientation(Qt::Horizontal);
    QCOMPARE(yAxis.dataMin(), 2.0);
    QCOMPARE(yAxis.dataMax(), 7.0);
    QCOMPARE(xAxis.dataMin(), 0.0);
    QCOMPARE(xAxis.dataMax(), 5.0);
}

void BarSeriesDataTest::rangedBarsOnALogPositionAxisSkipNonPositiveEdges()
{
    auto xAxis = Axis{};
    xAxis.setViewportMin(1.0);
    xAxis.setViewportMax(1000.0);
    xAxis.setLogScale(true);
    auto bars = BarSeries{};
    bars.setXAxis(&xAxis);
    bars.setRangedData(std::vector<double>{0.0, 1.0, 3.0, 1.0, 10.0, 5.0, 10.0, 100.0, 2.0}, 3);
    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 100.0);

    bars.setBarOffset(-5.0);
    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 100.0);
}

void BarSeriesDataTest::rangedBarsAreUploadedAsTriples()
{
    constexpr auto epoch = 1'789'032'600'000.0;
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(epoch);
    xAxis.setViewportMax(epoch + 10.0);
    auto window = QQuickWindow{};
    auto bars = RenderableBars{};
    bars.setParentItem(window.contentItem());
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setPlotRect({0, 0, 100, 100});
    bars.setRangedData(std::vector<double>{epoch + 1.0, epoch + 3.0, 5.0, epoch + 3.0, epoch + 4.0, 6.0}, 2);

    auto node = std::unique_ptr<QSGNode>{bars.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);
    const auto* geometryNode = static_cast<QSGGeometryNode*>(node.get());
    const auto* material = static_cast<BarMaterial*>(geometryNode->material());
    QCOMPARE(geometryNode->geometry()->vertexCount(), 12);
    QCOMPARE(material->ranged, 1.0f);
    // The edges are uploaded relative to the first one.
    QCOMPARE(material->domainMin.x(), -1.0f);
    QCOMPARE(material->domainMax.x(), 9.0f);

    bars.setData(std::vector<double>{epoch + 1.0, 5.0}, 1);
    node.reset(bars.updatePaintNode(node.release(), nullptr));
    QCOMPARE(material->ranged, 0.0f);
}

void BarSeriesDataTest::valueRangeIsScannedOnlyWithAColormap()
{
    auto bars = BarSeries{};
    auto spy = QSignalSpy{&bars, &ColormappedSeries::valueRangeChanged};
    bars.setData(std::vector<double>{1.0, 4.0, 2.0, -3.0}, 2);
    QCOMPARE(bars.dataValueMin(), 0.0);
    QCOMPARE(bars.dataValueMax(), 1.0);
    QCOMPARE(spy.count(), 0);

    auto colormap = Colormap{};
    bars.setColormap(&colormap);
    QCOMPARE(bars.dataValueMin(), -3.0);
    QCOMPARE(bars.dataValueMax(), 4.0);
    QCOMPARE(spy.count(), 1);

    bars.setData(std::vector<double>{1.0, 6.0}, 1);
    QCOMPARE(bars.dataValueMin(), 6.0);
    QCOMPARE(bars.dataValueMax(), 6.0);
    QCOMPARE(spy.count(), 2);

    colormap.setRange(0.0, 10.0);
    QCOMPARE(bars.dataValueMin(), 0.0);
    QCOMPARE(bars.dataValueMax(), 10.0);
}

void BarSeriesDataTest::colorSourceSelectsTheScannedValues()
{
    auto colormap = Colormap{};
    auto bars = BarSeries{};
    bars.setColormap(&colormap);
    // The bar with a NaN position is not drawn, and the infinite value has no place in the range.
    bars.setData(std::vector<double>{1.0, 4.0, 3.0, 2.0, kNaN, 9.0, 5.0, kInf}, 4);
    QCOMPARE(bars.dataValueMin(), 2.0);
    QCOMPARE(bars.dataValueMax(), 4.0);

    auto spy = QSignalSpy{&bars, &BarSeries::colorSourceChanged};
    auto rangeSpy = QSignalSpy{&bars, &ColormappedSeries::valueRangeChanged};
    bars.setColorSource(BarSeries::ColorSource::Position);
    bars.setColorSource(BarSeries::ColorSource::Position);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(rangeSpy.count(), 1);
    // Positions ignore barOffset.
    bars.setBarOffset(10.0);
    QCOMPARE(bars.dataValueMin(), 1.0);
    QCOMPARE(bars.dataValueMax(), 5.0);

    // Ranged bars contribute both edges; a bar with an infinite edge has no place in the range.
    bars.setRangedData(std::vector<double>{2.0, 3.0, 1.0, 3.0, 7.0, 2.0, 8.0, kInf, 3.0}, 3);
    QCOMPARE(bars.dataValueMin(), 2.0);
    QCOMPARE(bars.dataValueMax(), 7.0);
}

void BarSeriesDataTest::logColormapRangeSkipsNonPositiveSources()
{
    auto colormap = Colormap{};
    colormap.setLogScale(true);
    auto bars = BarSeries{};
    bars.setColormap(&colormap);
    bars.setData(std::vector<double>{-1.0, 5.0, 0.0, -3.0, 2.0, 0.0, 3.0, 20.0}, 4);
    QCOMPARE(bars.dataValueMin(), 5.0);
    QCOMPARE(bars.dataValueMax(), 20.0);

    bars.setColorSource(BarSeries::ColorSource::Position);
    QCOMPARE(bars.dataValueMin(), 2.0);
    QCOMPARE(bars.dataValueMax(), 3.0);

    colormap.setLogScale(false);
    QCOMPARE(bars.dataValueMin(), -1.0);
    QCOMPARE(bars.dataValueMax(), 3.0);
}

void BarSeriesDataTest::colormapIsPassedToTheMaterial()
{
    constexpr auto epoch = 1'789'032'600'000.0;
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(epoch);
    xAxis.setViewportMax(epoch + 10.0);
    auto window = QQuickWindow{};
    auto bars = RenderableBars{};
    bars.setParentItem(window.contentItem());
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setPlotRect({0, 0, 100, 100});
    bars.setData(std::vector<double>{epoch + 1.0, 5.0, epoch + 3.0, 6.0}, 2);

    auto node = std::unique_ptr<QSGNode>{bars.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);
    const auto* material = static_cast<BarMaterial*>(static_cast<QSGGeometryNode*>(node.get())->material());
    QCOMPARE(material->colorSource, 0.0f);

    auto colormap = Colormap{};
    bars.setColormap(&colormap);
    node.reset(bars.updatePaintNode(node.release(), nullptr));
    // Values and positions are uploaded relative to the first one, and the range is shifted to match.
    QCOMPARE(material->colorSource, 1.0f);
    QCOMPARE(material->valueMin, 0.0f);
    QCOMPARE(material->valueMax, 1.0f);
    QCOMPARE(material->valueLogScale, 0.0f);

    bars.setColorSource(BarSeries::ColorSource::Position);
    node.reset(bars.updatePaintNode(node.release(), nullptr));
    QCOMPARE(material->colorSource, 2.0f);
    QCOMPARE(material->valueMin, 0.0f);
    QCOMPARE(material->valueMax, 2.0f);
    QCOMPARE(material->valueOrigin, 0.0f);
}

void BarSeriesDataTest::logColormapReceivesAbsoluteValues()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(1000.0);
    xAxis.setViewportMax(1010.0);
    auto window = QQuickWindow{};
    auto bars = RenderableBars{};
    bars.setParentItem(window.contentItem());
    bars.setXAxis(&xAxis);
    bars.setYAxis(&yAxis);
    bars.setPlotRect({0, 0, 100, 100});
    bars.setColorSource(BarSeries::ColorSource::Position);
    bars.setData(std::vector<double>{1001.0, 5.0, 1003.0, 6.0}, 2);
    auto colormap = Colormap{};
    colormap.setLogScale(true);
    bars.setColormap(&colormap);

    auto node = std::unique_ptr<QSGNode>{bars.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);
    const auto* material = static_cast<BarMaterial*>(static_cast<QSGGeometryNode*>(node.get())->material());
    QCOMPARE(material->valueLogScale, 1.0f);
    QCOMPARE(material->valueMin, 1001.0f);
    QCOMPARE(material->valueMax, 1003.0f);
    QCOMPARE(material->valueOrigin, 1001.0f);
}

} // namespace QAccelPlot

using QAccelPlot::BarSeriesDataTest;
QTEST_MAIN(BarSeriesDataTest)
#include "tst_bar_series_data.moc"
