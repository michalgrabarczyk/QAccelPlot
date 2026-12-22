//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include <QAccelPlot/series/BandSeries.hpp>
#include <QAccelPlot/series/BarSeries.hpp>
#include <QAccelPlot/series/LineCurve.hpp>
#include <QAccelPlot/series/PointCloud.hpp>
#include <QAccelPlot/series/RectangleSeries.hpp>
#include <QAccelPlot/transitions/DrawTransition.hpp>
#include <QAccelPlot/transitions/MorphTransition.hpp>

#include <QtTest>

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <random>
#include <vector>

using namespace QAccelPlot;

namespace {

constexpr auto kInfinity = std::numeric_limits<double>::infinity();
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();

// A series with neither XY data points nor native records.
class PlainSeries final : public PlotSeries { };

// Binds a standalone series to axes with a given viewport and a pixel size.
void bind(PlotSeries& series, Axis& x, Axis& y, const QRectF& viewport, const QSizeF& size)
{
    y.setSide(Axis::Left);
    x.setViewportMin(viewport.left());
    x.setViewportMax(viewport.right());
    y.setViewportMin(viewport.top());
    y.setViewportMax(viewport.bottom());
    series.setXAxis(&x);
    series.setYAxis(&y);
    series.setSize(size);
}

std::vector<double> randomPoints(const int count, const unsigned seed)
{
    auto generator = std::mt19937{seed};
    auto distribution = std::uniform_real_distribution<double>{-100, 100};
    auto data = std::vector<double>(static_cast<std::size_t>(count) * 2);
    for (auto& value : data) {
        value = distribution(generator);
    }
    return data;
}

// Compares every query of a series against a linear scan of its records.
void compareAgainstScan(PlotSeries& series, const std::vector<double>& data, const int count)
{
    auto* inspection = series.inspection();
    auto generator = std::mt19937{7};
    auto distribution = std::uniform_real_distribution<double>{0, 1};
    for (auto query = 0; query < 60; ++query) {
        const auto position = QPointF{distribution(generator) * 800, distribution(generator) * 200};
        auto nearest = -1;
        auto nearestDistance = 20.0;
        auto nearestX = -1;
        auto nearestXDistance = kInfinity;
        auto nearestY = -1;
        auto nearestYDistance = kInfinity;
        auto inside = 0;
        for (auto i = 0; i < count; ++i) {
            const auto point = inspection->dataPointAt(i);
            const auto pixel = QPointF{point.pixelX, point.pixelY};
            const auto distance = std::hypot(pixel.x() - position.x(), pixel.y() - position.y());
            if (distance <= nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
            if (std::abs(pixel.x() - position.x()) <= nearestXDistance) {
                nearestXDistance = std::abs(pixel.x() - position.x());
                nearestX = i;
            }
            if (std::abs(pixel.y() - position.y()) <= nearestYDistance) {
                nearestYDistance = std::abs(pixel.y() - position.y());
                nearestY = i;
            }
            const auto x = data[static_cast<std::size_t>(i) * 2];
            const auto y = data[static_cast<std::size_t>(i) * 2 + 1];
            inside += x >= -30 && x <= 40 && y >= -20 && y <= 30 ? 1 : 0;
        }
        QCOMPARE(inspection->nearest(position, 20).index, nearest);
        QCOMPARE(inspection->nearestByX(position.x()).index, nearestX);
        QCOMPARE(inspection->nearestByY(position.y()).index, nearestY);
        QCOMPARE(inspection->summarize(-30, 40, -20, 30).count, inside);
    }
}

} // namespace

class TestSeriesInspection : public QObject {
    Q_OBJECT
private slots:
    void precisionAndGaps();
    void summariesAndPages();
    void inclusiveLimits();
    void replacementAndScale();
    void bracketEnds();
    void interpolation();
    void stepInterpolation();
    void argumentsAndAxisLifetime();
    void transition();
    void unorderedScan();
    void unorderedIndex();
    void coincidentPoints();
    void zeroRadiusMapping();
    void appendedRecords();
    void appendedBatches();
    void fullCurve();
    void orderRestoredByDroppedRecords();
    void replacedRecords();
    void replacedRecordsInIndex();
    void replacedRecordsInBlocks();
    void orderedAlongY();
    void queriesAcrossTheOrder();
    void nativeRecords();
};

void TestSeriesInspection::precisionAndGaps()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{1e12, 0}, QPointF{1e12 + 1, 10}}, {1000, 200});
    curve.setData(std::vector<double>{1e12, 1, 1e12 + .25, kNaN, 1e12 + .5, 4, 1e12 + .5, 5}, 4);
    curve.gaps()->setNanMode(NanGapMode::Connect);
    auto* inspection = curve.inspection();
    // Ordered X is searched in place: there is nothing to prepare.
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->indexBytes(), quint64{0});
    QCOMPARE(inspection->dataPointAt(2).index, 2);
    QCOMPARE(inspection->dataPointAt(2).x, 1e12 + .5);
    const auto gap = inspection->dataPointAt(1);
    QCOMPARE(gap.status, InspectionStatus::NoMatch);
    QCOMPARE(gap.x, 1e12 + .25);
    QVERIFY(std::isnan(gap.y));
    QCOMPARE(inspection->dataPointAt(4).status, InspectionStatus::InvalidArgument);
    // Equal distances resolve to the highest index.
    QCOMPARE(inspection->nearestByX(500, 0).index, 3);
    QCOMPARE(inspection->nearest({500, 120}, 1).index, 2);
    const auto bracket = inspection->bracketByX(300);
    QCOMPARE(bracket.left.index, 0);
    QCOMPARE(bracket.right.index, 2);
    QVERIFY(!bracket.adjacent);
    QVERIFY(!bracket.interpolated.valid());
}

void TestSeriesInspection::summariesAndPages()
{
    auto cloud = PointCloud{};
    cloud.setData(std::vector<double>{0, 1, 1, 2, 2, 3, 3, 4}, 4);
    auto* inspection = cloud.inspection();
    const auto stats = inspection->summarize(0, 3, 0, 4);
    QVERIFY(stats.valid());
    QCOMPARE(stats.count, 4);
    QCOMPARE(stats.minimumIndex, 0);
    QCOMPARE(stats.maximumIndex, 3);
    QCOMPARE(stats.mean, 2.5);
    QVERIFY(std::abs(stats.standardDeviation - std::sqrt(1.25)) < 1e-12);
    // Reversed limits are swapped and a degenerate region is still a region.
    QCOMPARE(inspection->summarizeRange(2, 1).count, 2);
    QCOMPARE(inspection->summarize(2, 2, 3, 3).count, 1);
    const auto empty = inspection->summarize(20, 20, 0, 0);
    QCOMPARE(empty.status, InspectionStatus::NoMatch);
    QCOMPARE(empty.count, 0);
    QVERIFY(std::isnan(empty.mean));

    const auto first = inspection->indices(0, 3, 0, 4, 0, 3);
    QVERIFY(first.valid());
    QCOMPARE(first.total, 4);
    QCOMPARE(first.limit, 3);
    QVERIFY(first.hasMore);
    QVERIFY(first.sourceOrder);
    QCOMPARE(first.indices, (QList<int>{0, 1, 2}));
    const auto second = inspection->indices(0, 3, 0, 4, 3, 3);
    QVERIFY(!second.hasMore);
    QCOMPARE(second.indices, (QList<int>{3}));
    // The page size is clamped and the effective value reported.
    QCOMPARE(inspection->indices(0, 3, 0, 4, 0, 1000000).limit, 4096);
    QCOMPARE(inspection->indices(0, 3, 0, 4, -1, 10).status, InspectionStatus::InvalidArgument);
    QCOMPARE(inspection->indices(0, 3, 0, 4, 0, 0).status, InspectionStatus::InvalidArgument);
    QCOMPARE(inspection->indices(kNaN, 3, 0, 4).status, InspectionStatus::InvalidArgument);
}

void TestSeriesInspection::inclusiveLimits()
{
    // 0.2 + (0.9 - 0.2) < 0.9, so limits stored as position and size would drop the sample at 0.9.
    auto cloud = PointCloud{};
    cloud.setData(std::vector<double>{0.2, 1, 0.9, 1}, 2);
    QCOMPARE(cloud.inspection()->summarize(0.2, 0.9, 0, 2).count, 2);
    QCOMPARE(cloud.inspection()->summarizeRange(0.2, 0.9).count, 2);
    QCOMPARE(cloud.inspection()->indices(0.2, 0.9, 1, 1).total, 2);
}

void TestSeriesInspection::replacementAndScale()
{
    auto cloud = PointCloud{};
    auto x = Axis{};
    auto y = Axis{};
    bind(cloud, x, y, {QPointF{0, 0}, QPointF{1, 1}}, {100, 100});
    auto revisions = QSignalSpy{&cloud, &PlotSeries::dataRevisionChanged};
    cloud.setDataF(std::vector<float>{-1, 2, 1, 3}, 2);
    const auto oldRevision = cloud.dataRevision();
    cloud.setDataF(std::vector<float>{-1, 8, 1, 9}, 2);
    QVERIFY(cloud.dataRevision() > oldRevision);
    QCOMPARE(revisions.count(), 2);
    auto* inspection = cloud.inspection();
    QCOMPARE(inspection->indices(-2, 2, 0, 10, 0, 10, oldRevision).status, InspectionStatus::Stale);
    QCOMPARE(inspection->indices(-2, 2, 0, 10, 0, 10, cloud.dataRevision()).total, 2);
    QCOMPARE(inspection->summarizeRange(-2, 2).maximum, 9.0);
    // A logarithmic axis invalidates the nonpositive sample.
    auto status = QSignalSpy{inspection, &SeriesInspection::statusChanged};
    x.setLogScale(true);
    QVERIFY(status.count() > 0);
    QCOMPARE(inspection->summarizeRange(-2, 2).count, 1);
    QCOMPARE(inspection->dataPointAt(0).status, InspectionStatus::NoMatch);
    cloud.clearData();
    QCOMPARE(inspection->summarizeRange(-2, 2).count, 0);
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
}

void TestSeriesInspection::bracketEnds()
{
    for (const auto ordered : {true, false}) {
        auto cloud = PointCloud{};
        auto x = Axis{};
        auto y = Axis{};
        bind(cloud, x, y, {QPointF{0, 0}, QPointF{4, 10}}, {400, 100});
        // The unordered variant holds the same samples and exercises the scanning queries.
        cloud.setData(ordered ? std::vector<double>{1, 1, 2, 2, 3, 3} : std::vector<double>{3, 3, 1, 1, 2, 2}, 3);
        auto* inspection = cloud.inspection();
        const auto xAt = [&](const double dataX, const bool left) {
            const auto bracket = inspection->bracketByX(x.coordToPixel(dataX, 400));
            return left ? bracket.left.x : bracket.right.x;
        };
        // Before the first sample only a right neighbor exists.
        const auto before = inspection->bracketByX(x.coordToPixel(0.5, 400));
        QVERIFY(before.valid());
        QVERIFY(!before.left.valid());
        QCOMPARE(before.right.x, 1.0);
        // A sample exactly under the cursor is the left neighbor, at both ends alike.
        QCOMPARE(xAt(1.0, true), 1.0);
        QCOMPARE(xAt(1.0, false), 2.0);
        QCOMPARE(xAt(1.5, true), 1.0);
        QCOMPARE(xAt(1.5, false), 2.0);
        QCOMPARE(xAt(3.0, true), 3.0);
        const auto last = inspection->bracketByX(x.coordToPixel(3.0, 400));
        QVERIFY(last.valid());
        QVERIFY(!last.right.valid());
        const auto after = inspection->bracketByX(x.coordToPixel(3.5, 400));
        QCOMPARE(after.left.x, 3.0);
        QVERIFY(!after.right.valid());
    }
    auto empty = PointCloud{};
    auto x = Axis{};
    auto y = Axis{};
    bind(empty, x, y, {QPointF{0, 0}, QPointF{4, 10}}, {400, 100});
    QCOMPARE(empty.inspection()->bracketByX(100).status, InspectionStatus::NoMatch);
}

void TestSeriesInspection::interpolation()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{0, 1}, QPointF{10, 1000}}, {1000, 300});
    curve.setData(std::vector<double>{2, 10, 4, 1000}, 2);
    auto* inspection = curve.inspection();
    auto bracket = inspection->bracketByX(300);
    QVERIFY(bracket.adjacent);
    QVERIFY(bracket.interpolated.valid());
    QVERIFY(bracket.interpolated.interpolated);
    QCOMPARE(bracket.interpolated.index, 0);
    QCOMPARE(bracket.interpolated.x, 3.0);
    QCOMPARE(bracket.interpolated.y, 505.0);
    // On a logarithmic axis the drawn segment is straight in log space.
    y.setLogScale(true);
    bracket = inspection->bracketByX(300);
    QVERIFY(std::abs(bracket.interpolated.y - 100.0) < 1e-9);
    QCOMPARE(bracket.interpolated.pixelX, 300.0);
}

void TestSeriesInspection::stepInterpolation()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{0, 0}, QPointF{10, 10}}, {1000, 100});
    curve.setData(std::vector<double>{2, 1, 4, 9}, 2);
    auto* inspection = curve.inspection();
    const auto alongX = [&](const qreal dataX) { return inspection->bracketByX(dataX * 100).interpolated; };
    const auto alongY = [&](const qreal dataY) { return inspection->bracketByY(100 - dataY * 10).interpolated; };

    // Along X the readout is the value the step holds, and index is the data point holding it.
    curve.setStepMode(StepMode::After);
    QCOMPARE(alongX(3).index, 0);
    QCOMPARE(alongX(3).y, 1.0);
    QCOMPARE(alongX(3).x, 3.0);
    QCOMPARE(alongX(3).pixelX, 300.0);
    QCOMPARE(alongX(3).pixelY, 90.0);
    curve.setStepMode(StepMode::Before);
    QCOMPARE(alongX(3).index, 1);
    QCOMPARE(alongX(3).y, 9.0);
    QCOMPARE(alongX(2).index, 0);
    QCOMPARE(alongX(2).y, 1.0);
    curve.setStepMode(StepMode::Center);
    QCOMPARE(alongX(2.9).index, 0);
    QCOMPARE(alongX(2.9).y, 1.0);
    QCOMPARE(alongX(3.1).index, 1);
    QCOMPARE(alongX(3.1).y, 9.0);

    // Along Y the readout is on the riser between the two values.
    curve.setStepMode(StepMode::After);
    QCOMPARE(alongY(4).index, 1);
    QCOMPARE(alongY(4).x, 4.0);
    curve.setStepMode(StepMode::Before);
    QCOMPARE(alongY(4).index, 0);
    QCOMPARE(alongY(4).x, 2.0);
    curve.setStepMode(StepMode::Center);
    QCOMPARE(alongY(4).index, 0);
    QVERIFY(std::abs(alongY(4).x - 3.0) < 1e-9);
    QCOMPARE(alongY(6).index, 1);

    // A centered step on a log X axis changes value halfway on screen, at the geometric mean.
    x.setLogScale(true);
    x.setViewportMin(1);
    x.setViewportMax(100);
    curve.setData(std::vector<double>{2, 1, 50, 9}, 2);
    const auto pixelOf = [](const qreal dataX) { return std::log10(dataX) / 2 * 1000; };
    QCOMPARE(inspection->bracketByX(pixelOf(9)).interpolated.y, 1.0);
    QCOMPARE(inspection->bracketByX(pixelOf(11)).interpolated.y, 9.0);
}

void TestSeriesInspection::argumentsAndAxisLifetime()
{
    auto cloud = PointCloud{};
    auto x = std::make_unique<Axis>();
    auto y = Axis{};
    bind(cloud, *x, y, {QPointF{-2, 0}, QPointF{2, 1}}, {100, 100});
    cloud.setData(std::vector<double>{-1, 2, 1, 3}, 2);
    auto* inspection = cloud.inspection();
    QCOMPARE(inspection->bracketByX(kNaN).status, InspectionStatus::InvalidArgument);
    QCOMPARE(inspection->nearestByX(kNaN).status, InspectionStatus::InvalidArgument);
    QCOMPARE(inspection->nearest({1, 1}, -1).status, InspectionStatus::InvalidArgument);
    QCOMPARE(inspection->summarize(0, 1, kNaN, 1).status, InspectionStatus::InvalidArgument);
    // A no-match result carries no coordinates.
    const auto miss = inspection->nearest({50, 50}, 0);
    QCOMPARE(miss.status, InspectionStatus::NoMatch);
    QCOMPARE(miss.index, -1);
    QVERIFY(std::isnan(miss.x) && std::isnan(miss.distance));
    x->setLogScale(true);
    QCOMPARE(inspection->summarizeRange(-2, 2).count, 1);
    // Without an X axis pixel queries cannot run, but data-space queries still do.
    x.reset();
    QCOMPARE(inspection->nearestByX(50).status, InspectionStatus::Unavailable);
    QCOMPARE(inspection->summarizeRange(-2, 2).count, 2);
    auto oldAxis = Axis{};
    auto newAxis = Axis{};
    cloud.setXAxis(&oldAxis);
    cloud.setXAxis(&newAxis);
    auto changed = QSignalSpy{inspection, &SeriesInspection::statusChanged};
    oldAxis.setLogScale(true);
    QCOMPARE(changed.count(), 0);
}

void TestSeriesInspection::transition()
{
    auto curve = LineCurve{};
    auto animation = DrawTransition{};
    animation.setDuration(10000);
    curve.setEnterTransition(&animation);
    curve.setData(std::vector<double>{1, 2, 3, 4}, 2);
    auto* inspection = curve.inspection();
    QCOMPARE(inspection->dataPointAt(0).status, InspectionStatus::Unavailable);
    QCOMPARE(inspection->status(), InspectionStatus::Unavailable);
    QCOMPARE(inspection->summarizeRange(0, 10).status, InspectionStatus::Unavailable);
    animation.cancel();
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->dataPointAt(1).x, 3.0);
    QCOMPARE(inspection->dataPointAt(1).y, 4.0);
    QCOMPARE(inspection->summarizeRange(0, 10).count, 2);
}

void TestSeriesInspection::unorderedScan()
{
    auto cloud = PointCloud{};
    auto x = Axis{};
    auto y = Axis{};
    bind(cloud, x, y, {QPointF{-100, -100}, QPointF{100, 100}}, {800, 200});
    const auto count = 2000;
    const auto data = randomPoints(count, 42);
    cloud.setData(data.data(), count);
    // Small unordered series are scanned per query and never report Preparing.
    QCOMPARE(cloud.inspection()->status(), InspectionStatus::Ready);
    compareAgainstScan(cloud, data, count);
    QVERIFY(cloud.inspection()->indices(-30, 40, -20, 30).sourceOrder);
}

void TestSeriesInspection::unorderedIndex()
{
    auto cloud = PointCloud{};
    auto x = Axis{};
    auto y = Axis{};
    bind(cloud, x, y, {QPointF{-100, -100}, QPointF{100, 100}}, {800, 200});
    const auto count = 30000;
    const auto data = randomPoints(count, 43);
    cloud.setData(data.data(), count);
    auto* inspection = cloud.inspection();
    QCOMPARE(inspection->status(), InspectionStatus::Idle);
    QCOMPARE(inspection->nearestByX(100).status, InspectionStatus::Preparing);
    QCOMPARE(inspection->status(), InspectionStatus::Preparing);
    QTRY_COMPARE(inspection->status(), InspectionStatus::Ready);
    // The index stays well below the 44 bytes per point of the first implementation.
    QVERIFY(inspection->indexBytes() > 0);
    QVERIFY(inspection->indexBytes() < quint64{40} * count);
    compareAgainstScan(cloud, data, count);

    // Pages cover every match exactly once, in traversal order.
    auto collected = QList<int>{};
    auto page = InspectionPage{};
    do {
        page = inspection->indices(-30, 40, -20, 30, static_cast<int>(collected.size()), 1000, cloud.dataRevision());
        QVERIFY(page.valid());
        QVERIFY(!page.sourceOrder);
        collected += page.indices;
    } while (page.hasMore);
    QCOMPARE(collected.size(), page.total);
    std::sort(collected.begin(), collected.end());
    QVERIFY(std::adjacent_find(collected.cbegin(), collected.cend()) == collected.cend());

    // Replacing the data drops the index; an ordered replacement needs none and builds none.
    cloud.setData(std::vector<double>{0, 0, 1, 1}, 2);
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->nearestByX(100).index, 0);
    QTest::qWait(50);
    QCOMPARE(inspection->indexBytes(), quint64{0});
}

void TestSeriesInspection::coincidentPoints()
{
    auto cloud = PointCloud{};
    auto x = Axis{};
    auto y = Axis{};
    bind(cloud, x, y, {QPointF{0, 0}, QPointF{10, 10}}, {100, 100});
    const auto count = 100000;
    cloud.setData(std::vector<double>(static_cast<std::size_t>(count) * 2, 5), count);
    auto* inspection = cloud.inspection();
    QCOMPARE(inspection->nearest({50, 50}, 0).index, count - 1);
    QCOMPARE(inspection->nearest({53, 54}, 5).index, count - 1);
    QCOMPARE(inspection->nearestByX(50, 0).index, count - 1);
    QCOMPARE(inspection->summarize(5, 5, 5, 5).count, count);
    QCOMPARE(inspection->indices(5, 5, 5, 5, count - 10, 20).indices.size(), 10);
}

void TestSeriesInspection::zeroRadiusMapping()
{
    auto cloud = PointCloud{};
    auto x = Axis{};
    auto y = Axis{};
    bind(cloud, x, y, {QPointF{.001, .001}, QPointF{10000, 10000}}, {801, 397});
    cloud.setData(std::vector<double>{.003, 3.14, 7.13, .011, 1234.56, 4.78}, 3);
    for (const auto logarithmic : {false, true}) {
        x.setLogScale(logarithmic);
        y.setLogScale(logarithmic);
        for (auto index = 0; index < 3; ++index) {
            const auto point = cloud.inspection()->dataPointAt(index);
            const auto position = QPointF{point.pixelX, point.pixelY};
            QCOMPARE(cloud.inspection()->nearest(position, 0).index, index);
            QCOMPARE(cloud.inspection()->nearestByX(position.x(), 0).index, index);
        }
    }
}

void TestSeriesInspection::appendedRecords()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    const auto count = 200000;
    bind(curve, x, y, {QPointF{0, -2}, QPointF{count + 200.0, 2}}, {1000, 200});
    auto data = std::vector<double>(static_cast<std::size_t>(count) * 2);
    for (auto i = 0; i < count; ++i) {
        data[static_cast<std::size_t>(i) * 2] = i;
        data[static_cast<std::size_t>(i) * 2 + 1] = std::sin(i * 0.01);
    }
    curve.setData(std::move(data), count);
    auto* inspection = curve.inspection();
    const auto before = inspection->summarizeRange(-kInfinity, kInfinity);
    QCOMPARE(before.count, count);
    // A live stream stays queryable on every append, without the event loop running.
    for (auto i = 0; i < 100; ++i) {
        curve.appendData(count + i, 5);
        QCOMPARE(inspection->status(), InspectionStatus::Ready);
        QCOMPARE(inspection->nearestByX(x.coordToPixel(count + i, 1000)).index, count + i);
    }
    const auto after = inspection->summarizeRange(-kInfinity, kInfinity);
    QCOMPARE(after.count, count + 100);
    QCOMPARE(after.maximum, 5.0);
    QCOMPARE(after.maximumIndex, count + 99);
    QCOMPARE(inspection->indices(count, kInfinity, -kInfinity, kInfinity).total, 100);
    // An append that breaks the order falls back to an index.
    curve.appendData(0.5, 0);
    QCOMPARE(inspection->status(), InspectionStatus::Idle);
    QCOMPARE(inspection->summarizeRange(0, 1).status, InspectionStatus::Preparing);
    QTRY_COMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->summarizeRange(0, 1).count, 3);
}

void TestSeriesInspection::appendedBatches()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    // Static, because MSVC 2019 can't use other constants in a lambda that doesn't capture them.
    static constexpr auto kCount = 5000;
    bind(curve, x, y, {QPointF{0, -10}, QPointF{3.0 * kCount, 10}}, {1000, 200});
    // Data points at x in [first, first + kCount), with a peak of the given height at the first one.
    const auto batch = [](const int first, const double peak) {
        auto data = std::vector<double>{};
        for (auto i = 0; i < kCount; ++i) {
            data.insert(data.end(), {static_cast<double>(first + i), i == 0 ? peak : 0.0});
        }
        return data;
    };
    curve.setData(batch(0, 1.0), kCount);
    auto* inspection = curve.inspection();
    QCOMPARE(inspection->summarizeRange(-kInfinity, kInfinity).maximum, 1.0);

    // The peak lies in the block of cached statistics that the previous data points filled only partly.
    curve.appendData(batch(kCount, 2.0), kCount);
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    const auto summary = inspection->summarizeRange(-kInfinity, kInfinity);
    QCOMPARE(summary.count, 2 * kCount);
    QCOMPARE(summary.maximum, 2.0);
    QCOMPARE(summary.maximumIndex, kCount);

    // The break of the order lies inside the batch, so its last data points are in order.
    auto unordered = batch(2 * kCount, 3.0);
    unordered[2000] = 0.5;
    curve.appendData(unordered, kCount);
    QTRY_COMPARE(inspection->summarizeRange(0.4, 0.6).count, 1);
}

// Compares the queries on a full curve with those on one given the kept data points at once.
void TestSeriesInspection::fullCurve()
{
    constexpr auto kCapacity = 3000;
    auto curve = LineCurve{};
    auto expected = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{0, -2}, QPointF{kCapacity, 2}}, {1000, 200});
    bind(expected, x, y, {QPointF{0, -2}, QPointF{kCapacity, 2}}, {1000, 200});
    curve.setCapacity(kCapacity);
    auto* inspection = curve.inspection();
    auto* reference = expected.inspection();

    auto all = std::vector<double>{};
    auto total = 0;
    for (const auto batch : {2500, 700, 1, 511, 1, 512, 1024, 100, 5000, 7, 2999, 3000, 300}) {
        auto data = std::vector<double>{};
        for (auto i = 0; i < batch; ++i, ++total) {
            data.insert(data.end(), {static_cast<double>(total), total % 83 == 0 ? kNaN : std::sin(total * 0.01) + 0.001 * (total % 7)});
        }
        all.insert(all.end(), data.cbegin(), data.cend());
        curve.appendData(data, batch);
        const auto kept = std::min(total, kCapacity);
        expected.setData(all.data() + (static_cast<std::size_t>(total - kept) * 2), kept);
        const auto oldest = static_cast<double>(total - kept);
        x.setViewportMin(oldest);
        x.setViewportMax(oldest + kCapacity);

        QCOMPARE(inspection->status(), InspectionStatus::Ready);
        for (const auto& [from, to] : {std::pair{-kInfinity, kInfinity}, std::pair{oldest + 100, oldest + 2400}, std::pair{oldest, oldest + 513}}) {
            const auto actual = inspection->summarizeRange(from, to);
            const auto wanted = reference->summarizeRange(from, to);
            QCOMPARE(actual.count, wanted.count);
            QCOMPARE(actual.minimum, wanted.minimum);
            QCOMPARE(actual.maximum, wanted.maximum);
            QCOMPARE(actual.minimumIndex, wanted.minimumIndex);
            QCOMPARE(actual.maximumIndex, wanted.maximumIndex);
            QCOMPARE(inspection->indices(from, to, 0, 1, 700, 50).indices, reference->indices(from, to, 0, 1, 700, 50).indices);
        }
        for (auto pixel = 0.0; pixel < 1000.0; pixel += 90.0) {
            QCOMPARE(inspection->nearest({pixel, 60.0}, 500).index, reference->nearest({pixel, 60.0}, 500).index);
            QCOMPARE(inspection->nearestByX(pixel).index, reference->nearestByX(pixel).index);
        }
    }
}

void TestSeriesInspection::orderRestoredByDroppedRecords()
{
    constexpr auto kCapacity = 30000;
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{0, -2}, QPointF{kCapacity, 2}}, {1000, 200});
    curve.setCapacity(kCapacity);
    const auto append = [&curve](const int first, const int count) {
        auto data = std::vector<double>{};
        for (auto i = first; i < first + count; ++i) {
            data.insert(data.end(), {static_cast<double>(i), std::sin(i * 0.01)});
        }
        curve.appendData(data, count);
    };
    append(1, kCapacity);
    auto* inspection = curve.inspection();
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    curve.appendData(0, 0);
    QCOMPARE(inspection->status(), InspectionStatus::Idle);

    for (auto i = 0; i < 4; ++i) {
        append(kCapacity * (i + 1), kCapacity / 2);
    }
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
}

void TestSeriesInspection::replacedRecords()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{0, -10}, QPointF{10, 10}}, {1000, 200});
    curve.setData(std::vector<double>{1, 0, 2, 0, 3, 0, 4, 0}, 4);
    auto* inspection = curve.inspection();
    const auto pixelX = [&](const double value) { return x.coordToPixel(value, 1000); };

    curve.replaceData(1, 2.5, 1);
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->nearestByX(pixelX(2.4)).index, 1);

    // A replacement that breaks the X order is not searched in place anymore.
    curve.replaceData(2, 8, 5);
    QCOMPARE(inspection->nearestByX(pixelX(3.9)).index, 3);
    QCOMPARE(inspection->nearestByX(pixelX(7.9)).index, 2);
    QCOMPARE(inspection->summarizeRange(-kInfinity, kInfinity).maximum, 5.0);
}

void TestSeriesInspection::replacedRecordsInIndex()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    bind(curve, x, y, {QPointF{-100, -100}, QPointF{100, 100}}, {800, 200});
    const auto count = 30000;
    auto data = randomPoints(count, 45);
    curve.setData(std::vector<double>(data), count);
    auto* inspection = curve.inspection();
    QCOMPARE(inspection->nearest({400, 100}, 20).status, InspectionStatus::Preparing);
    QTRY_COMPARE(inspection->status(), InspectionStatus::Ready);

    // A replaced data point moves within the ready index, which stays ready.
    const auto moved = 1234;
    const auto slot = static_cast<std::size_t>(moved) * 2;
    const auto old = QPointF{x.coordToPixel(data[slot], 800), y.coordToPixel(data[slot + 1], 200)};
    QCOMPARE(inspection->nearest(old, 0).index, moved);
    curve.replaceData(moved, 99.5, -99.5);
    data[slot] = 99.5;
    data[slot + 1] = -99.5;
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    QVERIFY(inspection->nearest(old, 0).index != moved);
    QCOMPARE(inspection->nearest({x.coordToPixel(99.5, 800), y.coordToPixel(-99.5, 200)}, 0).index, moved);
    QVERIFY(inspection->indices(99.4, 99.6, -99.6, -99.4).indices.contains(moved));
    for (auto i = 0; i < 200; ++i) {
        const auto index = (i * 7919) % count;
        const auto value = -90.0 + i * 0.9;
        curve.replaceData(index, value, -value);
        data[static_cast<std::size_t>(index) * 2] = value;
        data[static_cast<std::size_t>(index) * 2 + 1] = -value;
    }
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    compareAgainstScan(curve, data, count);

    // A data point that turns invalid leaves the index, which is rebuilt.
    curve.replaceData(moved, kNaN, 0);
    QCOMPARE(inspection->nearest({x.coordToPixel(99.5, 800), y.coordToPixel(-99.5, 200)}, 0).status, InspectionStatus::Preparing);
    QTRY_COMPARE(inspection->status(), InspectionStatus::Ready);
    QVERIFY(inspection->nearest({x.coordToPixel(99.5, 800), y.coordToPixel(-99.5, 200)}, 0).index != moved);
}

void TestSeriesInspection::replacedRecordsInBlocks()
{
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    const auto count = 100000;
    bind(curve, x, y, {QPointF{0, -20}, QPointF{double{count}, 20}}, {1000, 200});
    auto data = std::vector<double>(static_cast<std::size_t>(count) * 2);
    for (auto i = 0; i < count; ++i) {
        data[static_cast<std::size_t>(i) * 2] = i;
        data[static_cast<std::size_t>(i) * 2 + 1] = std::sin(i * 0.01);
    }
    curve.setData(std::move(data), count);
    auto* inspection = curve.inspection();
    QVERIFY(inspection->summarizeRange(-kInfinity, kInfinity).maximum <= 1.0);

    // A replacement that keeps the X order is searched in place with updated block statistics.
    curve.replaceData(50000, 50000, 10);
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    const auto summary = inspection->summarizeRange(-kInfinity, kInfinity);
    QCOMPARE(summary.maximum, 10.0);
    QCOMPARE(summary.maximumIndex, 50000);
    QCOMPARE(inspection->nearestByX(x.coordToPixel(50000, 1000)).y, 10.0);

    // A replacement that breaks the X order falls back to an index for queries along X.
    curve.replaceData(50000, 70000.5, 10);
    QCOMPARE(inspection->nearestByX(x.coordToPixel(70000.5, 1000)).status, InspectionStatus::Preparing);
    QTRY_COMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->nearestByX(x.coordToPixel(70000.5, 1000)).index, 50000);
}

void TestSeriesInspection::orderedAlongY()
{
    // A depth profile: Y is the independent variable and increases, X oscillates.
    auto curve = LineCurve{};
    auto x = Axis{};
    auto y = Axis{};
    const auto count = 100000;
    bind(curve, x, y, {QPointF{-2, 0}, QPointF{2, count + 100.0}}, {400, 1000});
    auto data = std::vector<double>(static_cast<std::size_t>(count) * 2);
    for (auto i = 0; i < count; ++i) {
        data[static_cast<std::size_t>(i) * 2] = std::sin(i * 0.01);
        data[static_cast<std::size_t>(i) * 2 + 1] = i;
    }
    curve.setData(std::move(data), count);
    auto* inspection = curve.inspection();
    const auto pixelY = [&](const double value) { return y.coordToPixel(value, 1000); };

    // Queries along Y, on-screen queries, and regions are searched in place: no index, no preparation.
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
    QCOMPARE(inspection->nearestByY(pixelY(40000.2)).index, 40000);
    const auto bracket = inspection->bracketByY(pixelY(40000.5));
    QCOMPARE(bracket.left.index, 40000);
    QCOMPARE(bracket.right.index, 40001);
    QVERIFY(bracket.adjacent);
    QVERIFY(bracket.interpolated.valid());
    QVERIFY(std::abs(bracket.interpolated.y - 40000.5) < 1e-6);
    QVERIFY(std::abs(bracket.interpolated.x - (std::sin(400.0) + std::sin(400.01)) / 2) < 1e-6);
    QVERIFY(!inspection->bracketByY(pixelY(-5)).left.valid());
    QVERIFY(!inspection->bracketByY(pixelY(count + 5.0)).right.valid());
    const auto point = inspection->dataPointAt(70000);
    const auto target = QPointF{point.pixelX, point.pixelY};
    QCOMPARE(inspection->nearest(target, 0).index, 70000);
    QCOMPARE(inspection->summarize(-kInfinity, kInfinity, 1000, 1999).count, 1000);
    QCOMPARE(inspection->summarize(0, kInfinity, 0, 313).count, 314);
    const auto page = inspection->indices(-kInfinity, kInfinity, 500, 600, 0, 10);
    QVERIFY(page.sourceOrder);
    QCOMPARE(page.total, 101);
    QCOMPARE(page.indices.first(), 500);
    QVERIFY(inspection->indexBytes() < quint64{1} * count);

    // Appending along Y keeps the series queryable.
    curve.appendData(0.25, count + 10.0);
    QCOMPARE(inspection->nearestByY(pixelY(count + 10.0)).index, count);
    QCOMPARE(inspection->status(), InspectionStatus::Ready);
}

void TestSeriesInspection::queriesAcrossTheOrder()
{
    // Records ordered along X: a query along Y cannot use that order.
    for (const auto count : {2000, 30000}) {
        auto cloud = PointCloud{};
        auto x = Axis{};
        auto y = Axis{};
        bind(cloud, x, y, {QPointF{-100, -100}, QPointF{100, 100}}, {800, 200});
        auto data = randomPoints(count, 44);
        for (auto i = 0; i < count; ++i) {
            data[static_cast<std::size_t>(i) * 2] = -100.0 + 200.0 * i / count;
        }
        cloud.setData(data.data(), count);
        auto* inspection = cloud.inspection();
        // Queries along X and regions stay in place, whatever the size.
        QCOMPARE(inspection->status(), InspectionStatus::Ready);
        QVERIFY(inspection->nearestByX(400).valid());
        QVERIFY(inspection->summarizeRange(-10, 10).valid());
        // A small series is scanned along Y; a large one is indexed first.
        if (count > 20000) {
            QCOMPARE(inspection->nearestByY(100).status, InspectionStatus::Preparing);
            QCOMPARE(inspection->bracketByY(100).status, InspectionStatus::Preparing);
            QCOMPARE(inspection->status(), InspectionStatus::Ready);
            QTRY_VERIFY(inspection->nearestByY(100).valid());
        }
        compareAgainstScan(cloud, data, count);
        const auto bracket = inspection->bracketByY(100);
        QVERIFY(bracket.left.valid() && bracket.right.valid());
        QVERIFY(bracket.left.y <= 0.0 && bracket.right.y > 0.0);
    }
}

void TestSeriesInspection::nativeRecords()
{
    auto rectangles = RectangleSeries{};
    rectangles.setData(std::vector<double>{1, 2, 3, 4}, 1);
    const auto rect = rectangles.inspection()->recordAt(0);
    QVERIFY(rect.valid());
    QCOMPARE(rect.index, 0);
    QCOMPARE(rect.dataRevision, rectangles.dataRevision());
    QCOMPARE(rect.fields.value("x1").toDouble(), 1.0);
    QCOMPARE(rect.fields.value("y2").toDouble(), 4.0);
    QCOMPARE(rectangles.inspection()->recordAt(1).status, InspectionStatus::InvalidArgument);

    auto bars = BarSeries{};
    bars.setData(std::vector<double>{1e12 + .125, 7}, 1);
    QCOMPARE(bars.inspection()->recordAt(0).fields.value("position").toDouble(), 1e12 + .125);

    auto bands = BandSeries{};
    auto x = Axis{};
    auto y = Axis{};
    bind(bands, x, y, {QPointF{0, 0}, QPointF{10, 10}}, {100, 100});
    bands.setData(std::vector<double>{1, 2, 4, 3, 6, 8}, 2);
    QCOMPARE(bands.inspection()->recordAt(1).fields.value("low").toDouble(), 6.0);
    // A band is continuous, so a hit between samples is interpolated and has no source index.
    const auto hit = bands.inspection()->recordAtPosition({20, 50});
    QVERIFY(hit.valid());
    QVERIFY(hit.interpolated);
    QCOMPARE(hit.index, -1);
    QCOMPARE(bands.inspection()->recordAtPosition({20, 5}).status, InspectionStatus::NoMatch);

    // Series with native records are ready; the XY queries report themselves as unsupported.
    QCOMPARE(rectangles.inspection()->status(), InspectionStatus::Ready);
    QCOMPARE(bars.inspection()->status(), InspectionStatus::Ready);
    QCOMPARE(bands.inspection()->status(), InspectionStatus::Ready);
    // A series that answers no query is unsupported.
    auto plain = PlainSeries{};
    QCOMPARE(plain.inspection()->status(), InspectionStatus::Unsupported);
    QCOMPARE(bars.inspection()->nearest({1, 1}).status, InspectionStatus::Unsupported);
    QCOMPARE(bands.inspection()->summarizeRange(0, 5).status, InspectionStatus::Unsupported);
    QCOMPARE(bands.inspection()->dataPointAt(0).status, InspectionStatus::Unsupported);
    // Only heatmaps match data points by position.
    QCOMPARE(bands.inspection()->dataPointAtPosition({20, 50}).status, InspectionStatus::Unsupported);
    // XY series have no native records.
    auto curve = LineCurve{};
    QCOMPARE(curve.inspection()->recordAt(0).status, InspectionStatus::Unsupported);
    QCOMPARE(curve.inspection()->dataPointAtPosition({0, 0}).status, InspectionStatus::Unsupported);
}

QTEST_MAIN(TestSeriesInspection)
#include "tst_series_inspection.moc"
