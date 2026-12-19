//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "SnapshotMetrics.hpp"

namespace QAccelPlotExample {
namespace {

using Snapshot = FrameMetricsRecorder::Snapshot;

} // namespace

std::optional<double> toMilliseconds(const std::optional<std::int64_t>& nanoseconds)
{
    return nanoseconds ? std::optional{toMilliseconds(*nanoseconds)} : std::nullopt;
}

const std::vector<SnapshotMetric>& snapshotMetrics()
{
    static const auto metrics = std::vector<SnapshotMetric>{
        {"seconds", [](const Snapshot& snapshot) { return std::optional{static_cast<double>(snapshot.intervalNanoseconds) / 1e9}; }},
        {"fps", [](const Snapshot& snapshot) { return std::optional{snapshot.fps}; }},
        {"allPresentsFps", [](const Snapshot& snapshot) { return std::optional{snapshot.allPresentsFps}; }},
        {"updateRate", [](const Snapshot& snapshot) { return std::optional{snapshot.updateRate}; }},
        {"frameP50Ms", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.frameIntervals.p50Nanoseconds); }},
        {"frameP95Ms", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.frameIntervals.p95Nanoseconds); }},
        {"frameP99Ms", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.frameIntervals.p99Nanoseconds); }},
        {"frameMaxMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.frameIntervals.maxNanoseconds); }},
        {"onePercentLowFps", [](const Snapshot& snapshot) { return snapshot.frameIntervals.onePercentLowFps; }},
        {"hitchesPerMinute", [](const Snapshot& snapshot) { return snapshot.frameIntervals.hitchesPerMinute; }},
        {"missedRefreshesPerSecond", [](const Snapshot& snapshot) { return snapshot.missedRefreshesPerSecond; }},
        {"dataToScreenP50Ms", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.dataToScreenP50Nanoseconds); }},
        {"dataToScreenP95Ms", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.dataToScreenP95Nanoseconds); }},
        {"guiMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.guiNanoseconds); }},
        {"syncMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.syncNanoseconds); }},
        {"renderMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.renderNanoseconds); }},
        {"swapMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.swapNanoseconds); }},
        {"gpuMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.gpuNanoseconds); }},
        {"guiIdle", [](const Snapshot& snapshot) { return snapshot.guiIdle; }},
        {"processCpu", [](const Snapshot& snapshot) { return snapshot.processCpu; }},
        {"inputToScreenMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.inputToScreenNanoseconds); }},
        {"coldCostMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.coldCostNanoseconds); }},
        {"dataCopyMs", [](const Snapshot& snapshot) { return toMilliseconds(snapshot.dataCopyNanoseconds); }},
        {"datasetBytes",
            [](const Snapshot& snapshot) {
                return snapshot.datasetBytes ? std::optional{static_cast<double>(*snapshot.datasetBytes)} : std::optional<double>{};
            }},
    };
    return metrics;
}

} // namespace QAccelPlotExample
