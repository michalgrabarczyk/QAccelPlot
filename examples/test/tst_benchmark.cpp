//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkCollector.hpp"
#include "BenchmarkReport.hpp"
#include "CapacityRamp.hpp"

#include <QJsonArray>
#include <QJsonObject>
#include <QtTest/QtTest>

#include <cstdint>
#include <vector>

namespace {

using Snapshot = QAccelPlotExample::FrameMetricsRecorder::Snapshot;

constexpr auto kMs = std::int64_t{1'000'000};
constexpr auto kSecond = 1000 * kMs;
constexpr auto kSixtyHertz = std::int64_t{16'666'667};

// Returns a one-second snapshot whose fps tells it apart from others.
Snapshot snapshotWithFps(const double fps)
{
    auto snapshot = Snapshot{};
    snapshot.intervalNanoseconds = kSecond;
    snapshot.fps = fps;
    return snapshot;
}

// Returns a one-second snapshot whose intervals between frames with new data are all intervalNanoseconds.
Snapshot snapshotWithIntervals(const std::int64_t intervalNanoseconds, const int count = 60)
{
    auto snapshot = Snapshot{};
    snapshot.intervalNanoseconds = kSecond;
    snapshot.frameIntervalSamples.assign(static_cast<std::size_t>(count), intervalNanoseconds);
    return snapshot;
}

// Returns snapshots where 6 of 60 intervals miss a refresh, so the p95 is two refreshes.
std::vector<Snapshot> missingTenPercent()
{
    auto snapshot = snapshotWithIntervals(kSixtyHertz, 54);
    snapshot.frameIntervalSamples.insert(snapshot.frameIntervalSamples.end(), 6, 2 * kSixtyHertz);
    return {snapshot};
}

// Returns the settings of a ramp on the LineCurve page.
QAccelPlotExample::BenchmarkRun rampRun()
{
    auto run = QAccelPlotExample::BenchmarkRun{};
    run.page = QStringLiteral("lineCurve");
    run.seriesCount = 1;
    run.ingestion = QStringLiteral("floatMove");
    run.warmUpSeconds = 3.0;
    run.runSeconds = 10.0;
    run.qtVersion = QStringLiteral("6.7.3");
    run.graphicsBackend = QStringLiteral("d3d11");
    run.refreshRateHz = 60.0;
    return run;
}

// Returns the fps of each snapshot, which the tests use as an identifier.
std::vector<double> fpsOf(const std::vector<Snapshot>& snapshots)
{
    auto fps = std::vector<double>{};
    for (const auto& snapshot : snapshots) {
        fps.push_back(snapshot.fps);
    }
    return fps;
}

} // namespace

class BenchmarkTest : public QObject {
    Q_OBJECT

private slots:
    void collectorIgnoresSnapshotsWhileLoading();
    void collectorDropsSnapshotsThatStartedDuringWarmUp();
    void collectorFinishesWithTheSnapshotThatEndsTheRunTime();
    void collectorStartsOverWhenLoadingStartsAgain();
    void rampStartsAtTheSmallestPreset();
    void rampMovesOnWhileFramesFitOneRefresh();
    void rampStopsAtTheFirstPresetThatMissesRefreshes();
    void rampCountsTheP95InWholeRefreshes_data();
    void rampCountsTheP95InWholeRefreshes();
    void rampFailsAPresetWithoutFrames();
    void rampWithoutPassingPresetHasNoCapacity();
    void rampEndsAfterTheLastPreset();
    void rampReportListsEveryStepAndTheLargestPassingCount();
    void rampReportWithoutPassingPresetHasNoCapacity();
};

void BenchmarkTest::collectorIgnoresSnapshotsWhileLoading()
{
    auto collector = QAccelPlotExample::BenchmarkCollector(0, 2 * kSecond);
    collector.snapshotTaken(snapshotWithFps(1.0), 1 * kSecond);
    collector.snapshotTaken(snapshotWithFps(2.0), 2 * kSecond);
    collector.loadingEnded(2 * kSecond + 100 * kMs);
    collector.snapshotTaken(snapshotWithFps(3.0), 3 * kSecond);

    QCOMPARE(fpsOf(collector.snapshots()), std::vector<double>{});
    QVERIFY(!collector.finished());
}

void BenchmarkTest::collectorDropsSnapshotsThatStartedDuringWarmUp()
{
    // Loading ends at 1.5 s and the warm-up at 3.5 s; snapshots end every second at 0.2 past.
    auto collector = QAccelPlotExample::BenchmarkCollector(2 * kSecond, 10 * kSecond);
    collector.loadingEnded(1500 * kMs);
    collector.snapshotTaken(snapshotWithFps(2.0), 2200 * kMs);
    collector.snapshotTaken(snapshotWithFps(3.0), 3200 * kMs);
    collector.snapshotTaken(snapshotWithFps(4.0), 4200 * kMs);
    collector.snapshotTaken(snapshotWithFps(5.0), 5200 * kMs);

    QCOMPARE(fpsOf(collector.snapshots()), (std::vector<double>{5.0}));
}

void BenchmarkTest::collectorFinishesWithTheSnapshotThatEndsTheRunTime()
{
    // The warm-up ends at 1 s and the run time at 4 s; snapshots end every second at 0.2 past.
    auto collector = QAccelPlotExample::BenchmarkCollector(kSecond, 3 * kSecond);
    collector.loadingEnded(0);
    for (auto second = 1; second <= 3; ++second) {
        collector.snapshotTaken(snapshotWithFps(second), second * kSecond + 200 * kMs);
        QVERIFY(!collector.finished());
    }
    collector.snapshotTaken(snapshotWithFps(4.0), 4200 * kMs);
    QVERIFY(collector.finished());
    collector.snapshotTaken(snapshotWithFps(5.0), 5200 * kMs);

    QCOMPARE(fpsOf(collector.snapshots()), (std::vector<double>{2.0, 3.0, 4.0}));
}

void BenchmarkTest::collectorStartsOverWhenLoadingStartsAgain()
{
    auto collector = QAccelPlotExample::BenchmarkCollector(0, 2 * kSecond);
    collector.loadingEnded(0);
    collector.snapshotTaken(snapshotWithFps(1.0), kSecond);
    collector.loadingStarted();
    collector.snapshotTaken(snapshotWithFps(2.0), 2 * kSecond);
    collector.loadingEnded(2 * kSecond);
    collector.snapshotTaken(snapshotWithFps(3.0), 3 * kSecond);
    QVERIFY(!collector.finished());
    collector.snapshotTaken(snapshotWithFps(4.0), 4 * kSecond);

    QVERIFY(collector.finished());
    QCOMPARE(fpsOf(collector.snapshots()), (std::vector<double>{3.0, 4.0}));
}

void BenchmarkTest::rampStartsAtTheSmallestPreset()
{
    const auto ramp = QAccelPlotExample::CapacityRamp({1'000'000, 1000, 100'000}, kSixtyHertz);
    QCOMPARE(ramp.nextCount(), std::optional<std::int64_t>{1000});
    QCOMPARE(ramp.largestPassingCount(), std::optional<std::int64_t>{});
}

void BenchmarkTest::rampMovesOnWhileFramesFitOneRefresh()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000, 100'000, 1'000'000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz)});
    QCOMPARE(ramp.nextCount(), std::optional<std::int64_t>{100'000});
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz)});

    QCOMPARE(ramp.nextCount(), std::optional<std::int64_t>{1'000'000});
    QCOMPARE(ramp.largestPassingCount(), std::optional<std::int64_t>{100'000});
}

void BenchmarkTest::rampStopsAtTheFirstPresetThatMissesRefreshes()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000, 100'000, 1'000'000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz)});
    ramp.finishStep(missingTenPercent());

    QCOMPARE(ramp.nextCount(), std::optional<std::int64_t>{});
    QCOMPARE(ramp.largestPassingCount(), std::optional<std::int64_t>{1000});
    const auto& steps = ramp.steps();
    QCOMPARE(steps.size(), std::size_t{2});
    QCOMPARE(steps[0].recordCount, std::int64_t{1000});
    QVERIFY(steps[0].passed);
    QCOMPARE(steps[0].frameP95Nanoseconds, std::optional<std::int64_t>{kSixtyHertz});
    QCOMPARE(steps[1].recordCount, std::int64_t{100'000});
    QVERIFY(!steps[1].passed);
    QCOMPARE(steps[1].frameP95Nanoseconds, std::optional<std::int64_t>{2 * kSixtyHertz});
    QCOMPARE(steps[1].snapshots.size(), std::size_t{1});
}

void BenchmarkTest::rampCountsTheP95InWholeRefreshes_data()
{
    QTest::addColumn<std::int64_t>("p95");
    QTest::addColumn<bool>("passes");
    // Swap times jitter around the refresh, so a p95 slightly above one refresh still fits it.
    QTest::newRow("jittered refresh") << std::int64_t{17'300'000} << true;
    QTest::newRow("just under one and a half") << std::int64_t{24'900'000} << true;
    QTest::newRow("just over one and a half") << std::int64_t{25'100'000} << false;
}

void BenchmarkTest::rampCountsTheP95InWholeRefreshes()
{
    QFETCH(const std::int64_t, p95);
    QFETCH(const bool, passes);
    auto ramp = QAccelPlotExample::CapacityRamp({1000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(p95)});
    QCOMPARE(ramp.steps().front().passed, passes);
}

void BenchmarkTest::rampFailsAPresetWithoutFrames()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000, 100'000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz, 0)});

    QVERIFY(!ramp.steps().front().passed);
    QCOMPARE(ramp.steps().front().frameP95Nanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(ramp.nextCount(), std::optional<std::int64_t>{});
}

void BenchmarkTest::rampWithoutPassingPresetHasNoCapacity()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000, 100'000}, kSixtyHertz);
    ramp.finishStep(missingTenPercent());
    QCOMPARE(ramp.largestPassingCount(), std::optional<std::int64_t>{});
}

void BenchmarkTest::rampEndsAfterTheLastPreset()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000, 100'000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz)});
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz)});

    QCOMPARE(ramp.nextCount(), std::optional<std::int64_t>{});
    QCOMPARE(ramp.largestPassingCount(), std::optional<std::int64_t>{100'000});
}

void BenchmarkTest::rampReportListsEveryStepAndTheLargestPassingCount()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000, 100'000, 1'000'000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz), snapshotWithIntervals(kSixtyHertz)});
    ramp.finishStep(missingTenPercent());

    const auto report = QAccelPlotExample::buildRampReport(rampRun(), ramp);
    const auto settings = report.value(QStringLiteral("settings")).toObject();
    QCOMPARE(settings.value(QStringLiteral("page")).toString(), QStringLiteral("lineCurve"));
    QVERIFY(settings.value(QStringLiteral("recordCount")).isNull());
    QCOMPARE(settings.value(QStringLiteral("vsync")).toBool(), true);
    QCOMPARE(report.value(QStringLiteral("refreshRateHz")).toDouble(), 60.0);
    QVERIFY(!report.contains(QStringLiteral("summary")));

    const auto result = report.value(QStringLiteral("ramp")).toObject();
    QCOMPARE(result.value(QStringLiteral("refreshPeriodMs")).toDouble(), 16.666667);
    QCOMPARE(result.value(QStringLiteral("largestPassingCount")).toDouble(), 1000.0);
    const auto steps = result.value(QStringLiteral("steps")).toArray();
    QCOMPARE(steps.size(), 2);
    const auto first = steps.at(0).toObject();
    QCOMPARE(first.value(QStringLiteral("recordCount")).toDouble(), 1000.0);
    QCOMPARE(first.value(QStringLiteral("frameP95Ms")).toDouble(), 16.666667);
    QCOMPARE(first.value(QStringLiteral("passed")).toBool(), true);
    QCOMPARE(first.value(QStringLiteral("summary")).toObject().value(QStringLiteral("seconds")).toDouble(), 2.0);
    QCOMPARE(first.value(QStringLiteral("snapshots")).toArray().size(), 2);
    const auto second = steps.at(1).toObject();
    QCOMPARE(second.value(QStringLiteral("recordCount")).toDouble(), 100'000.0);
    QCOMPARE(second.value(QStringLiteral("frameP95Ms")).toDouble(), 33.333334);
    QCOMPARE(second.value(QStringLiteral("passed")).toBool(), false);
}

void BenchmarkTest::rampReportWithoutPassingPresetHasNoCapacity()
{
    auto ramp = QAccelPlotExample::CapacityRamp({1000}, kSixtyHertz);
    ramp.finishStep({snapshotWithIntervals(kSixtyHertz, 0)});

    const auto result = QAccelPlotExample::buildRampReport(rampRun(), ramp).value(QStringLiteral("ramp")).toObject();
    QVERIFY(result.value(QStringLiteral("largestPassingCount")).isNull());
    QVERIFY(result.value(QStringLiteral("steps")).toArray().at(0).toObject().value(QStringLiteral("frameP95Ms")).isNull());
}

QTEST_GUILESS_MAIN(BenchmarkTest)
#include "tst_benchmark.moc"
