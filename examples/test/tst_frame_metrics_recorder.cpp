//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkReport.hpp"
#include "FrameMetricsRecorder.hpp"

#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>
#include <QtTest/QtTest>

#include <cstdint>
#include <vector>

using QAccelPlotExample::BenchmarkRun;
using QAccelPlotExample::FrameMetricsRecorder;
using QAccelPlotExample::FramePacing;

namespace {

constexpr auto kMs = std::int64_t{1'000'000};
constexpr auto kSecond = std::int64_t{1'000'000'000};

// Synchronizes and swaps one frame showing \a sequence, with the swap at \a swapAt.
void presentFrame(FrameMetricsRecorder& recorder, const std::uint64_t sequence, const std::int64_t swapAt)
{
    recorder.syncStarted(sequence, swapAt - 2 * kMs);
    recorder.syncEnded(swapAt - kMs);
    recorder.frameSwapped(swapAt);
}

// Presents frames with new data, one per entry of \a intervals, after a first frame at \a startAt.
// Returns the swap time of the last frame.
std::int64_t presentIntervals(FrameMetricsRecorder& recorder, std::uint64_t& sequence, std::int64_t startAt, const std::vector<std::int64_t>& intervals)
{
    recorder.datasetApplied(++sequence, startAt - 3 * kMs);
    presentFrame(recorder, sequence, startAt);
    for (const auto interval : intervals) {
        startAt += interval;
        recorder.datasetApplied(++sequence, startAt - 3 * kMs);
        presentFrame(recorder, sequence, startAt);
    }
    return startAt;
}

// Returns intervals from \a longest milliseconds down to 1 ms, longest first.
std::vector<std::int64_t> descendingMilliseconds(const int longest)
{
    auto intervals = std::vector<std::int64_t>{};
    for (auto ms = longest; ms >= 1; --ms) {
        intervals.push_back(ms * kMs);
    }
    return intervals;
}

// Returns the settings of a LineCurve benchmark run.
BenchmarkRun lineCurveRun()
{
    auto run = BenchmarkRun{};
    run.page = QStringLiteral("lineCurve");
    run.recordCount = 10'000'000;
    run.seriesCount = 4;
    run.ingestion = QStringLiteral("floatPost");
    run.vsync = true;
    run.warmUpSeconds = 5.0;
    run.runSeconds = 30.0;
    run.qtVersion = QStringLiteral("6.7.3");
    run.graphicsBackend = QStringLiteral("d3d11");
    run.refreshRateHz = 60.0;
    return run;
}

// Verifies that \a metrics holds every metric key and nothing else.
void verifyMetricKeys(const QJsonObject& metrics)
{
    const auto keys = QStringList{QStringLiteral("seconds"), QStringLiteral("fps"), QStringLiteral("allPresentsFps"), QStringLiteral("updateRate"),
        QStringLiteral("frameP50Ms"), QStringLiteral("frameP95Ms"), QStringLiteral("frameP99Ms"), QStringLiteral("frameMaxMs"),
        QStringLiteral("onePercentLowFps"), QStringLiteral("hitchesPerMinute"), QStringLiteral("missedRefreshesPerSecond"), QStringLiteral("dataToScreenP50Ms"),
        QStringLiteral("dataToScreenP95Ms"), QStringLiteral("guiMs"), QStringLiteral("syncMs"), QStringLiteral("renderMs"), QStringLiteral("swapMs"),
        QStringLiteral("gpuMs"), QStringLiteral("guiIdle"), QStringLiteral("processCpu"), QStringLiteral("inputToScreenMs"), QStringLiteral("coldCostMs"),
        QStringLiteral("dataCopyMs"), QStringLiteral("datasetBytes")};
    for (const auto& key : keys) {
        QVERIFY2(metrics.contains(key), qPrintable(key));
    }
    QCOMPARE(metrics.size(), keys.size());
}

} // namespace

class FrameMetricsRecorderTest : public QObject {
    Q_OBJECT

private slots:
    void frameWithoutNewDataCountsOnlyAsPresent();
    void reportsPercentilesOfFrameIntervals();
    void countsHitchesAtThreeTimesTheMedian();
    void countsNoHitchJustBelowThreeTimesTheMedian();
    void countsMissedRefreshesWithVsync();
    void reportsNoMissedRefreshesWithoutVsync();
    void measuresDataToScreenToTheFirstFrameShowingIt();
    void skipsDataToScreenForDatasetsNeverShown();
    void excludesIntervalsOverlappingLoading();
    void measuresColdCostToTheFirstFrameOfNewData();
    void measuresColdCostWhenLoadingEndsAfterTheSwap();
    void reportsStageMediansAndGuiIdle();
    void guiStageEndsWhereGuiWorkEnds();
    void reportsGpuTimeAsUnavailableUntilReported();
    void measuresInputToTheNextSynchronizedFrame();
    void reportsProcessCpuOverTheInterval();
    void reportsCopyTimeAndDatasetSize();
    void snapshotsResetIntervalCountersAndKeepTheWindow();
    void windowForgetsFramesOlderThanTenSeconds();
    void stripClassifiesIntervalsByRefreshes();
    void stripKeepsTheLast240Intervals();
    void displayChangeRestartsTheWindow();
    void displayChangeDropsDataToScreenOfEarlierDatasets();
    void reportCarriesRunSettingsAndEveryMetric();
    void reportSummarizesTheWholeRun();
};

void FrameMetricsRecorderTest::frameWithoutNewDataCountsOnlyAsPresent()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.datasetApplied(1, 5 * kMs);
    presentFrame(recorder, 1, 10 * kMs);
    presentFrame(recorder, 1, 20 * kMs);
    recorder.datasetApplied(2, 25 * kMs);
    presentFrame(recorder, 2, 30 * kMs);

    const auto snapshot = recorder.takeSnapshot(kSecond / 2, std::nullopt);
    QCOMPARE(snapshot.fps, 4.0);
    QCOMPARE(snapshot.allPresentsFps, 6.0);
    QCOMPARE(snapshot.updateRate, 4.0);
}

void FrameMetricsRecorderTest::reportsPercentilesOfFrameIntervals()
{
    auto recorder = FrameMetricsRecorder{0};
    auto sequence = std::uint64_t{0};
    const auto lastSwap = presentIntervals(recorder, sequence, 10 * kMs, descendingMilliseconds(100));

    const auto distribution = recorder.takeSnapshot(lastSwap, std::nullopt).frameIntervals;
    QCOMPARE(distribution.p50Nanoseconds, std::optional{50 * kMs});
    QCOMPARE(distribution.p95Nanoseconds, std::optional{95 * kMs});
    QCOMPARE(distribution.p99Nanoseconds, std::optional{99 * kMs});
    QCOMPARE(distribution.maxNanoseconds, std::optional{100 * kMs});
    QCOMPARE(distribution.onePercentLowFps, std::optional{10.0});
}

void FrameMetricsRecorderTest::countsHitchesAtThreeTimesTheMedian()
{
    auto recorder = FrameMetricsRecorder{0};
    auto sequence = std::uint64_t{0};
    auto intervals = std::vector<std::int64_t>(57, 10 * kMs);
    intervals.push_back(30 * kMs);
    const auto lastSwap = presentIntervals(recorder, sequence, 10 * kMs, intervals);

    // One hitch in 600 ms of intervals.
    QCOMPARE(recorder.takeSnapshot(lastSwap, std::nullopt).frameIntervals.hitchesPerMinute, std::optional{100.0});
}

void FrameMetricsRecorderTest::countsNoHitchJustBelowThreeTimesTheMedian()
{
    auto recorder = FrameMetricsRecorder{0};
    auto sequence = std::uint64_t{0};
    auto intervals = std::vector<std::int64_t>(57, 10 * kMs);
    intervals.push_back(30 * kMs - 1);
    const auto lastSwap = presentIntervals(recorder, sequence, 10 * kMs, intervals);

    QCOMPARE(recorder.takeSnapshot(lastSwap, std::nullopt).frameIntervals.hitchesPerMinute, std::optional{0.0});
}

void FrameMetricsRecorderTest::countsMissedRefreshesWithVsync()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(16 * kMs, true);
    auto sequence = std::uint64_t{0};
    // Missed: none, one, two, none.
    (void)presentIntervals(recorder, sequence, 10 * kMs, {16 * kMs, 32 * kMs, 48 * kMs, 17 * kMs});

    QCOMPARE(recorder.takeSnapshot(kSecond / 2, std::nullopt).missedRefreshesPerSecond, std::optional{6.0});
}

void FrameMetricsRecorderTest::reportsNoMissedRefreshesWithoutVsync()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(16 * kMs, false);
    auto sequence = std::uint64_t{0};
    (void)presentIntervals(recorder, sequence, 10 * kMs, {16 * kMs, 32 * kMs});

    QCOMPARE(recorder.takeSnapshot(kSecond / 2, std::nullopt).missedRefreshesPerSecond, std::optional<double>{});
}

void FrameMetricsRecorderTest::measuresDataToScreenToTheFirstFrameShowingIt()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.datasetApplied(1, 0);
    presentFrame(recorder, 1, 12 * kMs);
    presentFrame(recorder, 1, 28 * kMs);
    recorder.datasetApplied(2, 30 * kMs);
    presentFrame(recorder, 2, 40 * kMs);

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.dataToScreenP50Nanoseconds, std::optional{10 * kMs});
    QCOMPARE(snapshot.dataToScreenP95Nanoseconds, std::optional{12 * kMs});
}

void FrameMetricsRecorderTest::skipsDataToScreenForDatasetsNeverShown()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.datasetApplied(1, 0);
    recorder.datasetApplied(2, 8 * kMs);
    presentFrame(recorder, 2, 10 * kMs);

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.dataToScreenP50Nanoseconds, std::optional{2 * kMs});
    QCOMPARE(snapshot.dataToScreenP95Nanoseconds, std::optional{2 * kMs});
}

void FrameMetricsRecorderTest::excludesIntervalsOverlappingLoading()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(10 * kMs, true);
    auto sequence = std::uint64_t{0};
    (void)presentIntervals(recorder, sequence, 10 * kMs, {10 * kMs, 10 * kMs});
    recorder.loadingStarted(35 * kMs);
    presentFrame(recorder, sequence, 40 * kMs);
    recorder.datasetApplied(++sequence, 100 * kMs);
    presentFrame(recorder, sequence, 240 * kMs);
    recorder.loadingEnded(245 * kMs);
    (void)presentIntervals(recorder, sequence, 250 * kMs, {10 * kMs});

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.frameIntervals.maxNanoseconds, std::optional{10 * kMs});
    QCOMPARE(snapshot.missedRefreshesPerSecond, std::optional{0.0});
    QCOMPARE(snapshot.dataToScreenP95Nanoseconds, std::optional{3 * kMs});
}

void FrameMetricsRecorderTest::measuresColdCostToTheFirstFrameOfNewData()
{
    auto recorder = FrameMetricsRecorder{0};
    QCOMPARE(recorder.takeSnapshot(50 * kMs, std::nullopt).coldCostNanoseconds, std::optional<std::int64_t>{});

    recorder.loadingStarted(100 * kMs);
    // A dataset built for the old settings.
    recorder.datasetApplied(1, 200 * kMs);
    presentFrame(recorder, 1, 210 * kMs);
    recorder.datasetApplied(2, 300 * kMs);
    recorder.loadingEnded(305 * kMs);
    presentFrame(recorder, 2, 320 * kMs);
    presentFrame(recorder, 2, 340 * kMs);

    QCOMPARE(recorder.takeSnapshot(kSecond, std::nullopt).coldCostNanoseconds, std::optional{220 * kMs});
    QCOMPARE(recorder.takeSnapshot(2 * kSecond, std::nullopt).coldCostNanoseconds, std::optional{220 * kMs});
}

void FrameMetricsRecorderTest::measuresColdCostWhenLoadingEndsAfterTheSwap()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.loadingStarted(100 * kMs);
    recorder.datasetApplied(1, 300 * kMs);
    presentFrame(recorder, 1, 320 * kMs);
    presentFrame(recorder, 1, 330 * kMs);
    recorder.loadingEnded(335 * kMs);

    QCOMPARE(recorder.takeSnapshot(kSecond, std::nullopt).coldCostNanoseconds, std::optional{220 * kMs});
}

void FrameMetricsRecorderTest::reportsStageMediansAndGuiIdle()
{
    struct Frame {
        std::int64_t guiWorkStarted;
        std::int64_t syncStarted;
        std::int64_t syncEnded;
        std::int64_t renderingEnded;
        std::int64_t swapped;
    };

    // GUI 4, 3, 5; sync 2, 3, 1; render 3, 1, 2; swap 7, 3, 12; GUI busy 18 ms in all.
    const auto frames = std::vector<Frame>{{0, 4, 6, 9, 16}, {20, 23, 26, 27, 30}, {40, 45, 46, 48, 60}};
    auto recorder = FrameMetricsRecorder{0};
    for (const auto& frame : frames) {
        recorder.guiWorkStarted(frame.guiWorkStarted * kMs);
        recorder.syncStarted(0, frame.syncStarted * kMs);
        recorder.syncEnded(frame.syncEnded * kMs);
        recorder.renderingEnded(frame.renderingEnded * kMs);
        recorder.frameSwapped(frame.swapped * kMs);
    }

    const auto snapshot = recorder.takeSnapshot(100 * kMs, std::nullopt);
    QCOMPARE(snapshot.guiNanoseconds, std::optional{4 * kMs});
    QCOMPARE(snapshot.syncNanoseconds, std::optional{2 * kMs});
    QCOMPARE(snapshot.renderNanoseconds, std::optional{2 * kMs});
    QCOMPARE(snapshot.swapNanoseconds, std::optional{7 * kMs});
    QVERIFY(snapshot.guiIdle.has_value());
    QCOMPARE(snapshot.guiIdle.value_or(-1.0), 0.82);
}

void FrameMetricsRecorderTest::guiStageEndsWhereGuiWorkEnds()
{
    auto recorder = FrameMetricsRecorder{0};
    // The GUI thread works 3 ms, then waits 10 ms for the render thread to start the sync.
    recorder.guiWorkStarted(0);
    recorder.guiWorkEnded(3 * kMs);
    recorder.syncStarted(0, 13 * kMs);
    recorder.syncEnded(15 * kMs);
    recorder.frameSwapped(16 * kMs);

    const auto snapshot = recorder.takeSnapshot(100 * kMs, std::nullopt);
    QCOMPARE(snapshot.guiNanoseconds, std::optional{3 * kMs});
    QVERIFY(snapshot.guiIdle.has_value());
    QCOMPARE(snapshot.guiIdle.value_or(-1.0), 0.95);
}

void FrameMetricsRecorderTest::reportsGpuTimeAsUnavailableUntilReported()
{
    auto recorder = FrameMetricsRecorder{0};
    presentFrame(recorder, 0, 10 * kMs);
    QCOMPARE(recorder.takeSnapshot(kSecond, std::nullopt).gpuNanoseconds, std::optional<std::int64_t>{});

    recorder.gpuTimeReported(7 * kMs);
    recorder.gpuTimeReported(5 * kMs);
    recorder.gpuTimeReported(9 * kMs);
    QCOMPARE(recorder.takeSnapshot(2 * kSecond, std::nullopt).gpuNanoseconds, std::optional{7 * kMs});
}

void FrameMetricsRecorderTest::measuresInputToTheNextSynchronizedFrame()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.syncStarted(0, 18 * kMs);
    recorder.syncEnded(19 * kMs);
    // Arrives while the render thread draws a frame synchronized before it.
    recorder.inputReceived(20 * kMs);
    recorder.frameSwapped(25 * kMs);
    presentFrame(recorder, 0, 41 * kMs);
    presentFrame(recorder, 0, 60 * kMs);

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.inputToScreenNanoseconds, std::optional{21 * kMs});
    QCOMPARE(recorder.takeSnapshot(2 * kSecond, std::nullopt).inputToScreenNanoseconds, std::optional<std::int64_t>{});
}

void FrameMetricsRecorderTest::reportsProcessCpuOverTheInterval()
{
    auto recorder = FrameMetricsRecorder{0, 100 * kMs};
    QCOMPARE(recorder.takeSnapshot(kSecond / 2, 300 * kMs).processCpu, std::optional{0.4});
    QCOMPARE(recorder.takeSnapshot(kSecond, std::nullopt).processCpu, std::optional<double>{});
}

void FrameMetricsRecorderTest::reportsCopyTimeAndDatasetSize()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.datasetCopied(30 * kMs, 4000);
    recorder.datasetCopied(50 * kMs, 8000);

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.dataCopyNanoseconds, std::optional{40 * kMs});
    QCOMPARE(snapshot.datasetBytes, std::optional{std::uint64_t{8000}});

    const auto next = recorder.takeSnapshot(2 * kSecond, std::nullopt);
    QCOMPARE(next.dataCopyNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(next.datasetBytes, std::optional{std::uint64_t{8000}});
}

void FrameMetricsRecorderTest::snapshotsResetIntervalCountersAndKeepTheWindow()
{
    auto recorder = FrameMetricsRecorder{0, 0};
    recorder.setDisplay(10 * kMs, true);
    auto sequence = std::uint64_t{0};
    recorder.guiWorkStarted(0);
    recorder.inputReceived(kMs);
    recorder.gpuTimeReported(kMs);
    recorder.datasetCopied(kMs, 100);
    (void)presentIntervals(recorder, sequence, 10 * kMs, {10 * kMs, 20 * kMs});
    (void)recorder.takeSnapshot(kSecond, kSecond / 2);

    const auto snapshot = recorder.takeSnapshot(2 * kSecond, kSecond / 2);
    QCOMPARE(snapshot.fps, 0.0);
    QCOMPARE(snapshot.allPresentsFps, 0.0);
    QCOMPARE(snapshot.updateRate, 0.0);
    QCOMPARE(snapshot.missedRefreshesPerSecond, std::optional{0.0});
    QCOMPARE(snapshot.guiNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.syncNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.renderNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.swapNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.gpuNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.inputToScreenNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.dataCopyNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(snapshot.guiIdle, std::optional{1.0});
    QCOMPARE(snapshot.processCpu, std::optional{0.0});
    QCOMPARE(snapshot.frameIntervals.maxNanoseconds, std::optional{20 * kMs});
    QCOMPARE(snapshot.dataToScreenP50Nanoseconds, std::optional{3 * kMs});
}

void FrameMetricsRecorderTest::windowForgetsFramesOlderThanTenSeconds()
{
    auto recorder = FrameMetricsRecorder{0};
    auto sequence = std::uint64_t{0};
    // A 30 ms interval swapped at 1.03 s, then 500 intervals of 20 ms up to 11.03 s.
    auto intervals = std::vector<std::int64_t>(501, 20 * kMs);
    intervals.front() = 30 * kMs;
    (void)presentIntervals(recorder, sequence, kSecond, intervals);

    const auto snapshot = recorder.takeSnapshot(11 * kSecond + 35 * kMs, std::nullopt);
    QCOMPARE(snapshot.frameIntervals.maxNanoseconds, std::optional{20 * kMs});
    QCOMPARE(snapshot.dataToScreenP50Nanoseconds, std::optional{3 * kMs});

    const auto later = recorder.takeSnapshot(22 * kSecond, std::nullopt);
    QCOMPARE(later.frameIntervals.maxNanoseconds, std::optional<std::int64_t>{});
    QCOMPARE(later.dataToScreenP95Nanoseconds, std::optional<std::int64_t>{});
}

void FrameMetricsRecorderTest::stripClassifiesIntervalsByRefreshes()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(10 * kMs, true);
    auto sequence = std::uint64_t{0};
    (void)presentIntervals(recorder, sequence, 10 * kMs, {10 * kMs, 20 * kMs, 30 * kMs, 14 * kMs, 26 * kMs});

    const auto strip = recorder.takeSnapshot(kSecond, std::nullopt).strip;
    QCOMPARE(strip.size(), std::size_t{5});
    QCOMPARE(strip[0].nanoseconds, 10 * kMs);
    QCOMPARE(strip[0].pacing, FramePacing::OnTime);
    QCOMPARE(strip[1].pacing, FramePacing::MissedOne);
    QCOMPARE(strip[2].pacing, FramePacing::Hitch);
    QCOMPARE(strip[3].pacing, FramePacing::OnTime);
    QCOMPARE(strip[4].nanoseconds, 26 * kMs);
    QCOMPARE(strip[4].pacing, FramePacing::Hitch);
}

void FrameMetricsRecorderTest::stripKeepsTheLast240Intervals()
{
    auto recorder = FrameMetricsRecorder{0};
    auto sequence = std::uint64_t{0};
    auto intervals = std::vector<std::int64_t>{};
    for (auto index = 1; index <= 300; ++index) {
        intervals.push_back(index * kMs / 10);
    }
    (void)presentIntervals(recorder, sequence, 10 * kMs, intervals);

    const auto strip = recorder.takeSnapshot(kSecond, std::nullopt).strip;
    QCOMPARE(strip.size(), std::size_t{240});
    QCOMPARE(strip.front().nanoseconds, 61 * kMs / 10);
    QCOMPARE(strip.back().nanoseconds, 30 * kMs);
}

void FrameMetricsRecorderTest::displayChangeRestartsTheWindow()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(10 * kMs, true);
    auto sequence = std::uint64_t{0};
    const auto lastSwap = presentIntervals(recorder, sequence, 10 * kMs, {10 * kMs, 30 * kMs});
    recorder.setDisplay(10 * kMs, false);
    // The first interval spans the change, so only the two after it count.
    (void)presentIntervals(recorder, sequence, lastSwap + 40 * kMs, {5 * kMs, 6 * kMs});

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.frameIntervals.maxNanoseconds, std::optional{6 * kMs});
    QCOMPARE(snapshot.strip.size(), std::size_t{2});
    QCOMPARE(snapshot.strip.front().nanoseconds, 5 * kMs);
}

void FrameMetricsRecorderTest::displayChangeDropsDataToScreenOfEarlierDatasets()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(10 * kMs, true);
    // Applied with vsync on and shown with it off.
    recorder.datasetApplied(1, 5 * kMs);
    recorder.setDisplay(10 * kMs, false);
    presentFrame(recorder, 1, 30 * kMs);
    // Captured by a sync before the change and swapped after it.
    recorder.datasetApplied(2, 35 * kMs);
    recorder.syncStarted(2, 36 * kMs);
    recorder.setDisplay(10 * kMs, true);
    recorder.syncEnded(37 * kMs);
    recorder.frameSwapped(50 * kMs);
    recorder.datasetApplied(3, 57 * kMs);
    presentFrame(recorder, 3, 60 * kMs);

    const auto snapshot = recorder.takeSnapshot(kSecond, std::nullopt);
    QCOMPARE(snapshot.dataToScreenSamples, std::vector<std::int64_t>{3 * kMs});
    QCOMPARE(snapshot.dataToScreenP95Nanoseconds, std::optional{3 * kMs});
}

void FrameMetricsRecorderTest::reportCarriesRunSettingsAndEveryMetric()
{
    auto recorder = FrameMetricsRecorder{0};
    auto sequence = std::uint64_t{0};
    (void)presentIntervals(recorder, sequence, 10 * kMs, {10 * kMs});
    auto snapshots = std::vector<FrameMetricsRecorder::Snapshot>{recorder.takeSnapshot(kSecond, std::nullopt)};
    snapshots.push_back(recorder.takeSnapshot(2 * kSecond, std::nullopt));

    const auto report = QAccelPlotExample::buildBenchmarkReport(lineCurveRun(), snapshots);
    const auto settings = report.value(QStringLiteral("settings")).toObject();
    QCOMPARE(settings.value(QStringLiteral("page")).toString(), QStringLiteral("lineCurve"));
    QCOMPARE(settings.value(QStringLiteral("recordCount")).toDouble(), 10'000'000.0);
    QCOMPARE(settings.value(QStringLiteral("seriesCount")).toInt(), 4);
    QCOMPARE(settings.value(QStringLiteral("ingestion")).toString(), QStringLiteral("floatPost"));
    QCOMPARE(settings.value(QStringLiteral("vsync")).toBool(), true);
    QCOMPARE(settings.value(QStringLiteral("warmUpSeconds")).toDouble(), 5.0);
    QCOMPARE(settings.value(QStringLiteral("runSeconds")).toDouble(), 30.0);
    QCOMPARE(report.value(QStringLiteral("qtVersion")).toString(), QStringLiteral("6.7.3"));
    QCOMPARE(report.value(QStringLiteral("graphicsBackend")).toString(), QStringLiteral("d3d11"));
    QCOMPARE(report.value(QStringLiteral("refreshRateHz")).toDouble(), 60.0);

    verifyMetricKeys(report.value(QStringLiteral("summary")).toObject());
    const auto perSecond = report.value(QStringLiteral("snapshots")).toArray();
    QCOMPARE(perSecond.size(), 2);
    for (const auto& snapshot : perSecond) {
        verifyMetricKeys(snapshot.toObject());
    }
}

void FrameMetricsRecorderTest::reportSummarizesTheWholeRun()
{
    auto recorder = FrameMetricsRecorder{0};
    recorder.setDisplay(10 * kMs, true);
    auto sequence = std::uint64_t{0};
    // Warm-up, left out of the report: 30 intervals of 30 ms.
    auto lastSwap = presentIntervals(recorder, sequence, 10 * kMs, std::vector<std::int64_t>(30, 30 * kMs));
    (void)recorder.takeSnapshot(kSecond, std::nullopt);
    // The run: 99 frames in the first second, one 100 ms interval in the second.
    for (auto frame = 0; frame < 99; ++frame) {
        lastSwap += 10 * kMs;
        recorder.datasetApplied(++sequence, lastSwap - 3 * kMs);
        presentFrame(recorder, sequence, lastSwap);
    }
    auto snapshots = std::vector<FrameMetricsRecorder::Snapshot>{recorder.takeSnapshot(2 * kSecond, std::nullopt)};
    recorder.datasetApplied(++sequence, lastSwap + 97 * kMs);
    presentFrame(recorder, sequence, lastSwap + 100 * kMs);
    snapshots.push_back(recorder.takeSnapshot(3 * kSecond, std::nullopt));

    const auto summary = QAccelPlotExample::buildBenchmarkReport(lineCurveRun(), snapshots).value(QStringLiteral("summary")).toObject();
    QCOMPARE(summary.value(QStringLiteral("seconds")).toDouble(), 2.0);
    QCOMPARE(summary.value(QStringLiteral("fps")).toDouble(), 50.0);
    // Missed: none in the first second, nine in the second.
    QCOMPARE(summary.value(QStringLiteral("missedRefreshesPerSecond")).toDouble(), 4.5);
    QCOMPARE(summary.value(QStringLiteral("frameP50Ms")).toDouble(), 10.0);
    QCOMPARE(summary.value(QStringLiteral("frameP95Ms")).toDouble(), 10.0);
    QCOMPARE(summary.value(QStringLiteral("frameMaxMs")).toDouble(), 100.0);
    QCOMPARE(summary.value(QStringLiteral("dataToScreenP95Ms")).toDouble(), 3.0);
    QCOMPARE(summary.value(QStringLiteral("syncMs")).toDouble(), 1.0);
    QVERIFY(summary.value(QStringLiteral("gpuMs")).isNull());
}

QTEST_GUILESS_MAIN(FrameMetricsRecorderTest)
#include "tst_frame_metrics_recorder.moc"
