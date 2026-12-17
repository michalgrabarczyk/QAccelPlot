//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkReport.hpp"

#include <QJsonArray>
#include <QJsonValue>
#include <QLatin1String>

#include <cstdint>
#include <optional>
#include <utility>

namespace QAccelPlotExample {
namespace {

// Returns \a value, or null when it is unset.
QJsonValue jsonValue(const std::optional<double> value)
{
    return value ? QJsonValue{*value} : QJsonValue{QJsonValue::Null};
}

// Returns \a nanoseconds in milliseconds, or null when it is unset.
QJsonValue milliseconds(const std::optional<std::int64_t> nanoseconds)
{
    return nanoseconds ? QJsonValue{static_cast<double>(*nanoseconds) / 1e6} : QJsonValue{QJsonValue::Null};
}

// Returns the report entry for one snapshot or the summary.
QJsonObject metricsObject(const FrameMetricsRecorder::Snapshot& metrics)
{
    auto object = QJsonObject{};
    object.insert(QLatin1String("seconds"), static_cast<double>(metrics.intervalNanoseconds) / 1e9);
    object.insert(QLatin1String("fps"), metrics.fps);
    object.insert(QLatin1String("allPresentsFps"), metrics.allPresentsFps);
    object.insert(QLatin1String("updateRate"), metrics.updateRate);
    object.insert(QLatin1String("frameP50Ms"), milliseconds(metrics.frameIntervals.p50Nanoseconds));
    object.insert(QLatin1String("frameP95Ms"), milliseconds(metrics.frameIntervals.p95Nanoseconds));
    object.insert(QLatin1String("frameP99Ms"), milliseconds(metrics.frameIntervals.p99Nanoseconds));
    object.insert(QLatin1String("frameMaxMs"), milliseconds(metrics.frameIntervals.maxNanoseconds));
    object.insert(QLatin1String("onePercentLowFps"), jsonValue(metrics.frameIntervals.onePercentLowFps));
    object.insert(QLatin1String("hitchesPerMinute"), jsonValue(metrics.frameIntervals.hitchesPerMinute));
    object.insert(QLatin1String("missedRefreshesPerSecond"), jsonValue(metrics.missedRefreshesPerSecond));
    object.insert(QLatin1String("dataToScreenP50Ms"), milliseconds(metrics.dataToScreenP50Nanoseconds));
    object.insert(QLatin1String("dataToScreenP95Ms"), milliseconds(metrics.dataToScreenP95Nanoseconds));
    object.insert(QLatin1String("guiMs"), milliseconds(metrics.guiNanoseconds));
    object.insert(QLatin1String("syncMs"), milliseconds(metrics.syncNanoseconds));
    object.insert(QLatin1String("renderMs"), milliseconds(metrics.renderNanoseconds));
    object.insert(QLatin1String("swapMs"), milliseconds(metrics.swapNanoseconds));
    object.insert(QLatin1String("gpuMs"), milliseconds(metrics.gpuNanoseconds));
    object.insert(QLatin1String("guiIdle"), jsonValue(metrics.guiIdle));
    object.insert(QLatin1String("processCpu"), jsonValue(metrics.processCpu));
    object.insert(QLatin1String("inputToScreenMs"), milliseconds(metrics.inputToScreenNanoseconds));
    object.insert(QLatin1String("coldCostMs"), milliseconds(metrics.coldCostNanoseconds));
    object.insert(QLatin1String("dataCopyMs"), milliseconds(metrics.dataCopyNanoseconds));
    object.insert(QLatin1String("datasetBytes"), metrics.datasetBytes ? QJsonValue{static_cast<double>(*metrics.datasetBytes)} : QJsonValue{QJsonValue::Null});
    return object;
}

// Returns the mean of \a value over the snapshots that have one, weighted by their duration.
template <typename Value> std::optional<double> weightedMean(const std::vector<FrameMetricsRecorder::Snapshot>& snapshots, const Value value)
{
    auto sum = 0.0;
    auto weight = 0.0;
    for (const auto& snapshot : snapshots) {
        if (const auto sample = std::optional<double>{value(snapshot)}) {
            const auto seconds = static_cast<double>(snapshot.intervalNanoseconds) / 1e9;
            sum += *sample * seconds;
            weight += seconds;
        }
    }
    return weight > 0.0 ? std::optional{sum / weight} : std::nullopt;
}

// Returns the median of \a value over the snapshots that have one.
template <typename Value> std::optional<std::int64_t> medianOfSnapshots(const std::vector<FrameMetricsRecorder::Snapshot>& snapshots, const Value value)
{
    auto samples = std::vector<std::int64_t>{};
    for (const auto& snapshot : snapshots) {
        if (const auto sample = value(snapshot)) {
            samples.push_back(*sample);
        }
    }
    return intervalDistribution(std::move(samples)).p50Nanoseconds;
}

// Returns the last value of \a value that a snapshot has, or nothing.
template <typename Value> auto lastOfSnapshots(const std::vector<FrameMetricsRecorder::Snapshot>& snapshots, const Value value)
{
    auto last = decltype(value(snapshots.front())){};
    for (const auto& snapshot : snapshots) {
        if (const auto sample = value(snapshot)) {
            last = sample;
        }
    }
    return last;
}

// Returns the metrics of the whole run. Rates and shares are weighted by snapshot duration, frame
// intervals and data-to-screen percentiles cover every sample, and stage times are medians of the
// per-snapshot medians.
FrameMetricsRecorder::Snapshot summaryMetrics(const std::vector<FrameMetricsRecorder::Snapshot>& snapshots)
{
    auto metrics = FrameMetricsRecorder::Snapshot{};
    if (snapshots.empty()) {
        return metrics;
    }
    auto frameIntervals = std::vector<std::int64_t>{};
    auto dataToScreen = std::vector<std::int64_t>{};
    for (const auto& snapshot : snapshots) {
        metrics.intervalNanoseconds += snapshot.intervalNanoseconds;
        frameIntervals.insert(frameIntervals.end(), snapshot.frameIntervalSamples.begin(), snapshot.frameIntervalSamples.end());
        dataToScreen.insert(dataToScreen.end(), snapshot.dataToScreenSamples.begin(), snapshot.dataToScreenSamples.end());
    }
    metrics.fps = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.fps; }).value_or(0.0);
    metrics.allPresentsFps = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.allPresentsFps; }).value_or(0.0);
    metrics.updateRate = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.updateRate; }).value_or(0.0);
    metrics.frameIntervals = intervalDistribution(std::move(frameIntervals));
    metrics.missedRefreshesPerSecond = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.missedRefreshesPerSecond; });
    const auto latency = intervalDistribution(std::move(dataToScreen));
    metrics.dataToScreenP50Nanoseconds = latency.p50Nanoseconds;
    metrics.dataToScreenP95Nanoseconds = latency.p95Nanoseconds;
    metrics.guiNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.guiNanoseconds; });
    metrics.syncNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.syncNanoseconds; });
    metrics.renderNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.renderNanoseconds; });
    metrics.swapNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.swapNanoseconds; });
    metrics.gpuNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.gpuNanoseconds; });
    metrics.guiIdle = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.guiIdle; });
    metrics.processCpu = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.processCpu; });
    metrics.inputToScreenNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.inputToScreenNanoseconds; });
    metrics.coldCostNanoseconds = lastOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.coldCostNanoseconds; });
    metrics.dataCopyNanoseconds = medianOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.dataCopyNanoseconds; });
    metrics.datasetBytes = lastOfSnapshots(snapshots, [](const auto& snapshot) { return snapshot.datasetBytes; });
    return metrics;
}

// Returns the settings the run was started with.
QJsonObject settingsObject(const BenchmarkRun& run)
{
    auto settings = QJsonObject{};
    settings.insert(QLatin1String("page"), run.page);
    settings.insert(QLatin1String("recordCount"), static_cast<double>(run.recordCount));
    settings.insert(QLatin1String("seriesCount"), run.seriesCount);
    settings.insert(QLatin1String("ingestion"), run.ingestion);
    settings.insert(QLatin1String("vsync"), run.vsync);
    settings.insert(QLatin1String("warmUpSeconds"), run.warmUpSeconds);
    settings.insert(QLatin1String("runSeconds"), run.runSeconds);
    return settings;
}

// Returns the report's settings and environment of run.
QJsonObject runObject(const BenchmarkRun& run)
{
    auto report = QJsonObject{};
    report.insert(QLatin1String("settings"), settingsObject(run));
    report.insert(QLatin1String("qtVersion"), run.qtVersion);
    report.insert(QLatin1String("graphicsBackend"), run.graphicsBackend);
    report.insert(QLatin1String("refreshRateHz"), run.refreshRateHz);
    return report;
}

// Returns the report entry of one preset of a capacity ramp.
QJsonObject rampStepObject(const BenchmarkRun& run, const CapacityRamp::Step& step)
{
    auto stepRun = run;
    stepRun.recordCount = step.recordCount;
    const auto stepReport = buildBenchmarkReport(stepRun, step.snapshots);
    auto object = QJsonObject{};
    object.insert(QLatin1String("recordCount"), static_cast<double>(step.recordCount));
    object.insert(QLatin1String("frameP95Ms"), milliseconds(step.frameP95Nanoseconds));
    object.insert(QLatin1String("passed"), step.passed);
    object.insert(QLatin1String("summary"), stepReport.value(QLatin1String("summary")));
    object.insert(QLatin1String("snapshots"), stepReport.value(QLatin1String("snapshots")));
    return object;
}

} // namespace

QJsonObject buildBenchmarkReport(const BenchmarkRun& run, const std::vector<FrameMetricsRecorder::Snapshot>& snapshots)
{
    auto perSecond = QJsonArray{};
    for (const auto& snapshot : snapshots) {
        perSecond.append(metricsObject(snapshot));
    }

    auto report = runObject(run);
    report.insert(QLatin1String("summary"), metricsObject(summaryMetrics(snapshots)));
    report.insert(QLatin1String("snapshots"), perSecond);
    return report;
}

QJsonObject buildRampReport(const BenchmarkRun& run, const CapacityRamp& ramp)
{
    auto steps = QJsonArray{};
    for (const auto& step : ramp.steps()) {
        steps.append(rampStepObject(run, step));
    }
    const auto largest = ramp.largestPassingCount();

    auto result = QJsonObject{};
    result.insert(QLatin1String("refreshPeriodMs"), static_cast<double>(ramp.refreshPeriodNanoseconds()) / 1e6);
    result.insert(QLatin1String("largestPassingCount"), largest ? QJsonValue{static_cast<double>(*largest)} : QJsonValue{QJsonValue::Null});
    result.insert(QLatin1String("steps"), steps);

    auto report = runObject(run);
    auto settings = report.value(QLatin1String("settings")).toObject();
    settings.insert(QLatin1String("recordCount"), QJsonValue{QJsonValue::Null});
    report.insert(QLatin1String("settings"), settings);
    report.insert(QLatin1String("ramp"), result);
    return report;
}

} // namespace QAccelPlotExample
