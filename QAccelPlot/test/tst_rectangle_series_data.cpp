//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/legend/LegendEntry.hpp"
#include "QAccelPlot/materials/RectMaterial.hpp"
#include "QAccelPlot/series/RectangleSeries.hpp"

#include <QDateTime>
#include <QQuickWindow>
#include <QSGGeometryNode>
#include <QtTest/QtTest>

#include <array>
#include <limits>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {
class RenderableRectangles final : public RectangleSeries {
public:
    using RectangleSeries::updatePaintNode;
};
}

class RectangleSeriesDataTest : public QObject {
    Q_OBJECT

private slots:
    void hoverEnvironmentControlsAcceptance();
    void rawDoubleDataPreservesModernEpochPrecision();
    void variantListDataPreservesModernEpochPrecision();
    void variantListDatesAreEpochMilliseconds();
    void movedDataIsApplied();
    void noRangeDataDoesNotReportRanges();
    void floatDataIsApplied();
    void dataBoundsReplaceTheRangeScan();
    void floatDataIsUploadedWithoutOrigin();
    void postedFloatDataIsAppliedFromWorkerThread();
    void clearDataRemovesRectangles();
    void countChangedOnlyWhenCountChanges();
    void rectangleAtReturnsBounds();
    void missingEdgesAreUnbounded();
    void unreadableEdgesAreNaN();
    void unboundedAndInvalidEdgesAreExcludedFromRanges();
    void logAxisExcludesNonPositiveEdgesFromRanges();
    void variantListCategoriesAreStored();
    void variantListCategoriesAreValuesOrNames();
    void categoriesFollowTheData();
    void categoriesGiveOneLegendEntryEach();
    void mismatchedCategoriesAreRejected();
    void borderSettingsClampAndNotify();
    void scaleChangesRefreshRenderCoordinates_data();
    void scaleChangesRefreshRenderCoordinates();
};

void RectangleSeriesDataTest::hoverEnvironmentControlsAcceptance()
{
    constexpr auto variableName = "QACCELPLOT_HOVER_ENABLED";
    const auto wasSet = qEnvironmentVariableIsSet(variableName);
    const auto previousValue = qgetenv(variableName);

    qunsetenv(variableName);
    const auto defaultRectangles = RectangleSeries{};
    qputenv(variableName, "0");
    const auto hoverDisabledRectangles = RectangleSeries{};

    if (wasSet) {
        qputenv(variableName, previousValue);
    } else {
        qunsetenv(variableName);
    }

    QVERIFY(defaultRectangles.acceptHoverEvents());
    QVERIFY(!hoverDisabledRectangles.acceptHoverEvents());
}

void RectangleSeriesDataTest::rawDoubleDataPreservesModernEpochPrecision()
{
    constexpr auto epochMilliseconds = double{1'789'032'600'000.0};
    auto xAxis = Axis{};
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);

    const auto data = std::array<double, 8>{
        epochMilliseconds,
        0.0,
        epochMilliseconds + 1.0,
        1.0,
        epochMilliseconds + 2.0,
        0.0,
        epochMilliseconds + 3.0,
        1.0,
    };
    rectangles.setData(data.data(), 2);

    QCOMPARE(xAxis.dataMin(), epochMilliseconds);
    QCOMPARE(xAxis.dataMax(), epochMilliseconds + 3.0);
}

void RectangleSeriesDataTest::variantListDataPreservesModernEpochPrecision()
{
    constexpr auto epochMilliseconds = double{1'789'032'600'000.0};
    auto xAxis = Axis{};
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);

    auto rectMap = QVariantMap{};
    rectMap.insert(QStringLiteral("x1"), epochMilliseconds);
    rectMap.insert(QStringLiteral("y1"), 0.0);
    rectMap.insert(QStringLiteral("x2"), epochMilliseconds + 1.0);
    rectMap.insert(QStringLiteral("y2"), 1.0);
    rectangles.setData(QVariantList{rectMap});

    QCOMPARE(xAxis.dataMin(), epochMilliseconds);
    QCOMPARE(xAxis.dataMax(), epochMilliseconds + 1.0);
}

void RectangleSeriesDataTest::variantListDatesAreEpochMilliseconds()
{
    // 2024-01-01 and 2024-01-02, at 00:00 UTC.
    constexpr auto kFirstDayMs = 1'704'067'200'000.0;
    constexpr auto kSecondDayMs = 1'704'153'600'000.0;
    const auto firstDay = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(kFirstDayMs));
    auto rectangles = RectangleSeries{};
    rectangles.setData(QVariantList{
        QVariantMap{{QStringLiteral("x1"), firstDay}, {QStringLiteral("x2"), QDate{2024, 1, 2}}},
        QVariantMap{{QStringLiteral("y1"), firstDay}, {QStringLiteral("y2"), QDate{2024, 1, 2}}},
    });
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x1")).toDouble(), kFirstDayMs);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x2")).toDouble(), kSecondDayMs);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("y1")).toDouble(), kFirstDayMs);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("y2")).toDouble(), kSecondDayMs);
}

void RectangleSeriesDataTest::movedDataIsApplied()
{
    auto xAxis = Axis{};
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);

    rectangles.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0}, 2);

    QCOMPARE(rectangles.count(), 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("x2")).toDouble(), 7.0);
    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 7.0);
}

void RectangleSeriesDataTest::noRangeDataDoesNotReportRanges()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(0);
    xAxis.setViewportMax(100);
    yAxis.setViewportMin(0);
    yAxis.setViewportMax(100);
    auto window = QQuickWindow{};
    auto rectangles = RenderableRectangles{};
    rectangles.setParentItem(window.contentItem());
    rectangles.setXAxis(&xAxis);
    rectangles.setYAxis(&yAxis);
    rectangles.setPlotRect({0, 0, 100, 100});
    rectangles.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, 1);
    auto node = std::unique_ptr<QSGNode>{rectangles.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);

    rectangles.setData(std::vector<double>{10.0, 20.0, 30.0, 40.0, 50.0, 60.0, 70.0, 80.0}, std::vector<int>{1, 0}, 2);

    QCOMPARE(rectangles.count(), 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("x1")).toDouble(), 50.0);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("category")).toInt(), 0);
    QCOMPARE(xAxis.dataMin(), 10.0);
    QCOMPARE(xAxis.dataMax(), 70.0);
    QCOMPARE(yAxis.dataMin(), 20.0);
    QCOMPARE(yAxis.dataMax(), 80.0);

    node.reset(rectangles.updatePaintNode(node.release(), nullptr));
    const auto* material = static_cast<RectMaterial*>(static_cast<QSGGeometryNode*>(node.get())->material());
    QCOMPARE(material->rectCount, 2.0f);
    QCOMPARE(material->useVertexColor, 1.0f);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries received 3 coordinates for 1 rectangles; expected 4"));
    rectangles.setData(std::vector<double>{1.0, 2.0, 3.0}, {}, 1);
    QCOMPARE(rectangles.count(), 2);

    rectangles.setData(std::vector<double>{90.0, 91.0, 92.0, 93.0}, 1);
    QCOMPARE(rectangles.count(), 1);
    QVERIFY(!rectangles.rectangleAt(0).contains(QStringLiteral("category")));
    QCOMPARE(xAxis.dataMax(), 92.0);
}

void RectangleSeriesDataTest::floatDataIsApplied()
{
    constexpr auto kInf = std::numeric_limits<float>::infinity();
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);
    rectangles.setYAxis(&yAxis);

    rectangles.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f, 5.0f, -kInf, 7.0f, kInf}, 2);
    QCOMPARE(rectangles.count(), 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("x2")).toDouble(), 7.0);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("y1")).toDouble(), -std::numeric_limits<double>::infinity());
    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 7.0);
    QCOMPARE(yAxis.dataMin(), 2.0);
    QCOMPARE(yAxis.dataMax(), 4.0);

    const auto raw = std::array<float, 4>{10.0f, 20.0f, 30.0f, 40.0f};
    rectangles.setDataF(raw.data(), 1);
    QCOMPARE(rectangles.count(), 1);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("y2")).toDouble(), 40.0);
    QCOMPARE(xAxis.dataMin(), 10.0);

    rectangles.setDataF(std::vector<float>{0.0f, 0.0f, 1.0f, 1.0f}, std::vector<int>{3}, 1);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("category")).toInt(), 3);

    // Switching back to double data reads the double storage again.
    rectangles.setData(std::vector<double>{100.0, 200.0, 300.0, 400.0}, 1);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x1")).toDouble(), 100.0);
    QCOMPARE(xAxis.dataMin(), 100.0);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries received 3 coordinates for 1 rectangles; expected 4"));
    rectangles.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f}, 1);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries received a null data pointer for 1 rectangles"));
    rectangles.setDataF(nullptr, 1);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries received 2 categories for 1 rectangles"));
    rectangles.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, std::vector<int>{1, 2}, 1);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x1")).toDouble(), 100.0);
}

void RectangleSeriesDataTest::dataBoundsReplaceTheRangeScan()
{
    auto xAxis = Axis{};
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);
    rectangles.setDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, 1);
    QCOMPARE(xAxis.dataMax(), 3.0);

    rectangles.setDataF(std::vector<float>{10.0f, 20.0f, 30.0f, 40.0f}, 1, PlotSeries::DataBounds{0.0, 100.0, 0.0, 100.0});
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x1")).toDouble(), 10.0);
    QCOMPARE(xAxis.dataMin(), 0.0);
    QCOMPARE(xAxis.dataMax(), 100.0);

    // An update without bounds is scanned again.
    rectangles.setDataF(std::vector<float>{50.0f, 60.0f, 70.0f, 80.0f, 90.0f, 91.0f, 92.0f, 93.0f}, std::vector<int>{0, 1}, 2);
    QCOMPARE(rectangles.count(), 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("category")).toInt(), 1);
    QCOMPARE(xAxis.dataMin(), 50.0);
    QCOMPARE(xAxis.dataMax(), 92.0);

    const auto raw = std::array<float, 4>{-5.0f, -6.0f, -7.0f, -8.0f};
    rectangles.setDataF(raw.data(), 1, PlotSeries::DataBounds{-10.0, 10.0, -10.0, 10.0});
    QCOMPARE(rectangles.count(), 1);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("y2")).toDouble(), -8.0);
    QVERIFY(!rectangles.rectangleAt(0).contains(QStringLiteral("category")));
    QCOMPARE(xAxis.dataMin(), -10.0);
    QCOMPARE(xAxis.dataMax(), 10.0);
}

void RectangleSeriesDataTest::floatDataIsUploadedWithoutOrigin()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(1);
    xAxis.setViewportMax(1000);
    yAxis.setViewportMin(1);
    yAxis.setViewportMax(1000);
    auto window = QQuickWindow{};
    auto rectangles = RenderableRectangles{};
    rectangles.setParentItem(window.contentItem());
    rectangles.setXAxis(&xAxis);
    rectangles.setYAxis(&yAxis);
    rectangles.setPlotRect({0, 0, 100, 100});
    auto node = std::unique_ptr<QSGNode>{};
    const auto paintedDomainMin = [&rectangles, &node]() {
        node.reset(rectangles.updatePaintNode(node.release(), nullptr));
        return static_cast<RectMaterial*>(static_cast<QSGGeometryNode*>(node.get())->material())->domainMin;
    };

    rectangles.setData(std::vector<double>{10, 20, 100, 200}, 1);
    QCOMPARE(paintedDomainMin(), QVector2D(1 - 10, 1 - 20));

    rectangles.setDataF(std::vector<float>{10, 20, 100, 200}, 1);
    QCOMPARE(paintedDomainMin(), QVector2D(1, 1));

    xAxis.setLogScale(true);
    QCOMPARE(paintedDomainMin(), QVector2D(1, 1));

    rectangles.setData(std::vector<double>{10, 20, 100, 200}, 1);
    QCOMPARE(paintedDomainMin(), QVector2D(1, 1 - 20));
}

void RectangleSeriesDataTest::postedFloatDataIsAppliedFromWorkerThread()
{
    auto rectangles = RectangleSeries{};
    auto worker = std::thread{[&rectangles]() {
        rectangles.postDataF(std::vector<float>{1.0f, 2.0f, 3.0f, 4.0f}, 1);
        rectangles.postDataF(std::vector<float>{5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f}, std::vector<int>{4, 5}, 2);
    }};
    worker.join();

    QCOMPARE(rectangles.count(), 0);
    QTRY_COMPARE(rectangles.count(), 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("x1")).toDouble(), 9.0);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("category")).toInt(), 5);
}

void RectangleSeriesDataTest::clearDataRemovesRectangles()
{
    auto xAxis = Axis{};
    auto remaining = RectangleSeries{};
    remaining.setXAxis(&xAxis);
    remaining.setData(std::vector<double>{10.0, 0.0, 20.0, 1.0}, 1);
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);
    rectangles.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, 1);
    QCOMPARE(xAxis.dataMin(), 1.0);
    auto countSpy = QSignalSpy{&rectangles, &RectangleSeries::countChanged};

    rectangles.clearData();

    QCOMPARE(rectangles.count(), 0);
    QCOMPARE(countSpy.count(), 1);
    QVERIFY(rectangles.rectangleAt(0).isEmpty());
    QCOMPARE(xAxis.dataMin(), 10.0);
    QCOMPARE(xAxis.dataMax(), 20.0);
}

void RectangleSeriesDataTest::countChangedOnlyWhenCountChanges()
{
    auto rectangles = RectangleSeries{};
    auto countSpy = QSignalSpy{&rectangles, &RectangleSeries::countChanged};

    rectangles.setData(std::vector<double>{1.0, 2.0, 3.0, 4.0}, 1);
    rectangles.setData(std::vector<double>{5.0, 6.0, 7.0, 8.0}, 1);
    QCOMPARE(countSpy.count(), 1);

    rectangles.setData(QVariantList{});
    QCOMPARE(countSpy.count(), 2);
}

void RectangleSeriesDataTest::rectangleAtReturnsBounds()
{
    auto rectangles = RectangleSeries{};
    auto rectMap = QVariantMap{};
    rectMap.insert(QStringLiteral("x1"), 1.5);
    rectMap.insert(QStringLiteral("y1"), -2.0);
    rectMap.insert(QStringLiteral("x2"), 3.5);
    rectMap.insert(QStringLiteral("y2"), 4.0);
    rectangles.setData(QVariantList{rectMap});

    QCOMPARE(rectangles.rectangleAt(0), rectMap);
    QVERIFY(rectangles.rectangleAt(-1).isEmpty());
    QVERIFY(rectangles.rectangleAt(1).isEmpty());
}

void RectangleSeriesDataTest::missingEdgesAreUnbounded()
{
    constexpr auto kInf = std::numeric_limits<double>::infinity();
    auto rectangles = RectangleSeries{};
    auto span = QVariantMap{};
    span.insert(QStringLiteral("x1"), 8.0);
    span.insert(QStringLiteral("x2"), 12.0);
    auto band = QVariantMap{};
    band.insert(QStringLiteral("x1"), QVariant::fromValue(nullptr));
    band.insert(QStringLiteral("y1"), 1.0);
    band.insert(QStringLiteral("y2"), 2.0);
    rectangles.setData(QVariantList{span, band});

    const auto first = rectangles.rectangleAt(0);
    QCOMPARE(first.value(QStringLiteral("x1")).toDouble(), 8.0);
    QCOMPARE(first.value(QStringLiteral("y1")).toDouble(), -kInf);
    QCOMPARE(first.value(QStringLiteral("x2")).toDouble(), 12.0);
    QCOMPARE(first.value(QStringLiteral("y2")).toDouble(), kInf);
    const auto second = rectangles.rectangleAt(1);
    QCOMPARE(second.value(QStringLiteral("x1")).toDouble(), -kInf);
    QCOMPARE(second.value(QStringLiteral("x2")).toDouble(), kInf);
}

void RectangleSeriesDataTest::unreadableEdgesAreNaN()
{
    auto rectangles = RectangleSeries{};
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries cannot read the x1 .*Mon.* of data point 1: a coordinate is a number or a Date"));
    rectangles.setData(QVariantList{
        QVariantMap{{QStringLiteral("x1"), QStringLiteral("7")}},
        QVariantMap{{QStringLiteral("x1"), QStringLiteral("Mon")}, {QStringLiteral("x2"), QDateTime{}}, {QStringLiteral("y1"), 1.0}},
    });
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x1")).toDouble(), 7.0);
    QVERIFY(std::isnan(rectangles.rectangleAt(1).value(QStringLiteral("x1")).toDouble()));
    QVERIFY(std::isnan(rectangles.rectangleAt(1).value(QStringLiteral("x2")).toDouble()));
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("y1")).toDouble(), 1.0);
}

void RectangleSeriesDataTest::unboundedAndInvalidEdgesAreExcludedFromRanges()
{
    constexpr auto kInf = std::numeric_limits<double>::infinity();
    constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto other = RectangleSeries{};
    other.setYAxis(&yAxis);
    other.setData(std::vector<double>{0.0, 100.0, 1.0, 200.0}, 1);
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);
    rectangles.setYAxis(&yAxis);

    rectangles.setData(std::vector<double>{8.0, -kInf, 12.0, kInf, -kInf, 5.0, 20.0, 6.0, -50.0, -50.0, 50.0, kNaN}, 3);

    QCOMPARE(xAxis.dataMin(), 8.0);
    QCOMPARE(xAxis.dataMax(), 20.0);
    QCOMPARE(yAxis.dataMin(), 5.0);
    QCOMPARE(yAxis.dataMax(), 200.0);

    // Only full-height spans: the list stops contributing a Y range.
    rectangles.setData(std::vector<double>{8.0, -kInf, 12.0, kInf}, 1);
    QCOMPARE(yAxis.dataMin(), 100.0);
    QCOMPARE(yAxis.dataMax(), 200.0);
}

void RectangleSeriesDataTest::logAxisExcludesNonPositiveEdgesFromRanges()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    yAxis.setViewportMin(1.0);
    yAxis.setViewportMax(1000.0);
    yAxis.setLogScale(true);
    auto rectangles = RectangleSeries{};
    rectangles.setXAxis(&xAxis);
    rectangles.setYAxis(&yAxis);

    rectangles.setData(std::vector<double>{-2.0, 0.0, 1.0, 500.0, 2.0, 10.0, 3.0, 20.0}, 2);
    QCOMPARE(xAxis.dataMin(), -2.0);
    QCOMPARE(xAxis.dataMax(), 3.0);
    QCOMPARE(yAxis.dataMin(), 10.0);
    QCOMPARE(yAxis.dataMax(), 500.0);

    rectangles.setDataF(std::vector<float>{0.0F, -1.0F, 1.0F, 50.0F}, 1);
    QCOMPARE(yAxis.dataMin(), 50.0);
    QCOMPARE(yAxis.dataMax(), 50.0);

    yAxis.setLogScale(false);
    QCOMPARE(yAxis.dataMin(), -1.0);

    xAxis.setLogScale(true);
    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 1.0);
}

void RectangleSeriesDataTest::variantListCategoriesAreStored()
{
    auto rectangles = RectangleSeries{};
    auto first = QVariantMap{};
    first.insert(QStringLiteral("x2"), 1.0);
    first.insert(QStringLiteral("category"), 2);
    auto second = QVariantMap{};
    second.insert(QStringLiteral("x2"), 2.0);
    rectangles.setData(QVariantList{first, second});

    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("category")).toInt(), 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("category")).toInt(), -1);

    rectangles.setData(QVariantList{second});
    QVERIFY(!rectangles.rectangleAt(0).contains(QStringLiteral("category")));
}

void RectangleSeriesDataTest::variantListCategoriesAreValuesOrNames()
{
    auto rectangles = RectangleSeries{};
    rectangles.setCategories({new Category{10, QStringLiteral("Running"), {}, &rectangles}, new Category{20, QStringLiteral("Alarm"), {}, &rectangles}});
    const auto rect = [](const QVariant& category) { return QVariantMap{{QStringLiteral("x2"), 1.0}, {QStringLiteral("category"), category}}; };

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries ignores the category of data point 2: no category is named \"Idle\""));
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries ignores the category .*1\\.5.* of data point 3"));
    rectangles.setData(QVariantList{rect(QStringLiteral("Alarm")), rect(10), rect(QStringLiteral("Idle")), rect(1.5), rect(3.0)});

    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("category")).toInt(), 20);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("categoryName")).toString(), QStringLiteral("Alarm"));
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("categoryName")).toString(), QStringLiteral("Running"));
    QCOMPARE(rectangles.rectangleAt(2).value(QStringLiteral("category")).toInt(), -1);
    QCOMPARE(rectangles.rectangleAt(3).value(QStringLiteral("category")).toInt(), -1);
    QCOMPARE(rectangles.rectangleAt(4).value(QStringLiteral("category")).toInt(), 3);
    QVERIFY(!rectangles.rectangleAt(4).contains(QStringLiteral("categoryName")));

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("no category is named \"Idle\""));
    rectangles.setData(QVariantList{rect(QStringLiteral("Idle"))});
    QVERIFY(!rectangles.rectangleAt(0).contains(QStringLiteral("category")));
}

void RectangleSeriesDataTest::categoriesFollowTheData()
{
    auto rectangles = RectangleSeries{};
    rectangles.setCategories({new Category{4, QStringLiteral("Idle"), {}, &rectangles}});
    rectangles.setData(std::vector<double>{0.0, 0.0, 1.0, 1.0, 2.0, 2.0, 3.0, 3.0}, std::vector<int>{1, 0}, 2);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("category")).toInt(), 0);

    rectangles.setDataPointCategories({3, QStringLiteral("Idle")});
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("category")).toInt(), 3);
    QCOMPARE(rectangles.rectangleAt(1).value(QStringLiteral("category")).toInt(), 4);

    rectangles.setDataPointCategories({});
    QVERIFY(!rectangles.rectangleAt(0).contains(QStringLiteral("category")));

    rectangles.setDataPointCategories({5, 6});
    rectangles.setData(std::vector<double>{0.0, 0.0, 1.0, 1.0}, 1);
    QVERIFY(!rectangles.rectangleAt(0).contains(QStringLiteral("category")));

    auto worker = std::thread{[&rectangles]() { rectangles.postData(std::vector<double>{0.0, 0.0, 1.0, 1.0}, std::vector<int>{7}, 1); }};
    worker.join();
    QTRY_COMPARE(rectangles.rectangleAt(0).value(QStringLiteral("category")).toInt(), 7);
}

void RectangleSeriesDataTest::categoriesGiveOneLegendEntryEach()
{
    auto rectangles = RectangleSeries{};
    rectangles.setColor(Qt::gray);
    QCOMPARE(rectangles.legendEntries().size(), 1);

    auto legendChanged = QSignalSpy{&rectangles, &PlotSeries::legendEntryChanged};
    auto categoriesChanged = QSignalSpy{&rectangles, &RectangleSeries::categoriesChanged};
    auto* running = new Category{0, QStringLiteral("Running"), Qt::green, &rectangles};
    rectangles.setCategories({running, new Category{7, {}, {}, &rectangles}});
    QCOMPARE(legendChanged.count(), 1);
    QCOMPARE(categoriesChanged.count(), 1);

    auto entries = rectangles.legendEntries();
    QCOMPARE(entries.size(), 2);
    QCOMPARE(entries[0].name, QStringLiteral("Running"));
    QCOMPARE(entries[0].color, QColor{Qt::green});
    QCOMPARE(entries[1].name, QStringLiteral("7"));
    QCOMPARE(entries[1].color, QColor{Qt::gray});
    QCOMPARE(entries[1].symbol, PlotSeries::LegendSymbol::Fill);

    running->setColor(Qt::yellow);
    QCOMPARE(categoriesChanged.count(), 2);
    entries = rectangles.legendEntries();
    QCOMPARE(entries[0].color, QColor{Qt::yellow});

    delete running;
    QCOMPARE(rectangles.legendEntries().size(), 1);
    QCOMPARE(categoriesChanged.count(), 3);
}

void RectangleSeriesDataTest::mismatchedCategoriesAreRejected()
{
    auto rectangles = RectangleSeries{};
    rectangles.setData(std::vector<double>{0.0, 0.0, 1.0, 1.0}, std::vector<int>{1}, 1);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries received 2 categories for 1 rectangles"));
    rectangles.setData(std::vector<double>{5.0, 5.0, 6.0, 6.0}, std::vector<int>{1, 2}, 1);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression("RectangleSeries received 3 categories for 1 rectangles"));
    rectangles.setDataPointCategories({1, 2, 3});

    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("x1")).toDouble(), 0.0);
    QCOMPARE(rectangles.rectangleAt(0).value(QStringLiteral("category")).toInt(), 1);
}

void RectangleSeriesDataTest::borderSettingsClampAndNotify()
{
    auto rectangles = RectangleSeries{};
    auto* border = rectangles.border();
    QCOMPARE(border->width(), 0.0);
    QCOMPARE(border->color(), QColor{Qt::black});
    auto widthSpy = QSignalSpy{border, &Border::widthChanged};
    auto colorSpy = QSignalSpy{border, &Border::colorChanged};

    border->setWidth(2.0);
    border->setWidth(2.0);
    border->setColor(Qt::white);
    QCOMPARE(widthSpy.count(), 1);
    QCOMPARE(colorSpy.count(), 1);

    border->setWidth(-1.0);
    QCOMPARE(border->width(), 0.0);
}

void RectangleSeriesDataTest::scaleChangesRefreshRenderCoordinates_data()
{
    QTest::addColumn<bool>("horizontal");
    QTest::addColumn<bool>("logScale");
    QTest::newRow("x-linear-to-log") << true << true;
    QTest::newRow("x-log-to-linear") << true << false;
    QTest::newRow("y-linear-to-log") << false << true;
    QTest::newRow("y-log-to-linear") << false << false;
}

void RectangleSeriesDataTest::scaleChangesRefreshRenderCoordinates()
{
    QFETCH(const bool, horizontal);
    QFETCH(const bool, logScale);
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    xAxis.setViewportMin(1);
    xAxis.setViewportMax(1000);
    yAxis.setViewportMin(1);
    yAxis.setViewportMax(1000);
    auto& changedAxis = horizontal ? xAxis : yAxis;
    changedAxis.setLogScale(!logScale);
    auto window = QQuickWindow{};
    auto rectangles = RenderableRectangles{};
    rectangles.setParentItem(window.contentItem());
    rectangles.setXAxis(&xAxis);
    rectangles.setYAxis(&yAxis);
    rectangles.setPlotRect({0, 0, 100, 100});
    const auto data = std::array<double, 4>{10, 20, 100, 200};
    rectangles.setData(data.data(), 1);
    auto node = std::unique_ptr<QSGNode>{rectangles.updatePaintNode(nullptr, nullptr)};
    QVERIFY(node);

    changedAxis.setLogScale(logScale);
    node.reset(rectangles.updatePaintNode(node.release(), nullptr));

    auto* geometry = static_cast<QSGGeometryNode*>(node.get());
    const auto* material = static_cast<RectMaterial*>(geometry->material());
    const auto expectedMin = QVector2D{float(1 - (xAxis.logScale() ? 0 : 10)), float(1 - (yAxis.logScale() ? 0 : 20))};
    QCOMPARE(material->domainMin, expectedMin);
    QCOMPARE(material->logScaleX, xAxis.logScale() ? 1.0f : 0.0f);
    QCOMPARE(material->logScaleY, yAxis.logScale() ? 1.0f : 0.0f);
}

} // namespace QAccelPlot

using QAccelPlot::RectangleSeriesDataTest;
QTEST_MAIN(RectangleSeriesDataTest)
#include "tst_rectangle_series_data.moc"
