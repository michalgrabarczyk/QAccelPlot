//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkReport.hpp"

#include "SnapshotMetrics.hpp"

#include <QJsonArray>
#include <QJsonValue>
#include <QLatin1String>

#include <cstdint>
#include <optional>
#include <utility>

namespace QAccelPlotExample {
namespace {

// Returns \a value, or null when it is unset.
QJsonValue jsonValue(const std::optional<double>& value)
{
    return value ? QJsonValue{*value} : QJsonValue{QJsonValue::Null};
}

// Returns the report entry for one snapshot or the summary.
QJsonObject metricsObject(const FrameMetricsRecorder::Snapshot& metrics)
{
    auto object = QJsonObject{};
    for (const auto& metric : snapshotMetrics()) {
        object.insert(QLatin1String(metric.key), jsonValue(metric.value(metrics)));
    }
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
    for (const auto& snapshot : snapshots) {
        metrics.intervalNanoseconds += snapshot.intervalNanoseconds;
    }
    metrics.fps = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.fps; }).value_or(0.0);
    metrics.allPresentsFps = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.allPresentsFps; }).value_or(0.0);
    metrics.updateRate = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.updateRate; }).value_or(0.0);
    metrics.frameIntervals = intervalDistribution(gatherSamples(snapshots, &FrameMetricsRecorder::Snapshot::frameIntervalSamples));
    metrics.missedRefreshesPerSecond = weightedMean(snapshots, [](const auto& snapshot) { return snapshot.missedRefreshesPerSecond; });
    const auto latency = intervalDistribution(gatherSamples(snapshots, &FrameMetricsRecorder::Snapshot::dataToScreenSamples));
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
    object.insert(QLatin1String("frameP95Ms"), jsonValue(toMilliseconds(step.frameP95Nanoseconds)));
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
    result.insert(QLatin1String("refreshPeriodMs"), toMilliseconds(ramp.refreshPeriodNanoseconds()));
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
