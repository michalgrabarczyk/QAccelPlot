//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkCollector.hpp"

namespace QAccelPlotExample {

BenchmarkCollector::BenchmarkCollector(const std::int64_t warmUpNanoseconds, const std::int64_t runNanoseconds) noexcept
    : warmUpNanoseconds_(warmUpNanoseconds)
    , runNanoseconds_(runNanoseconds)
{
}

void BenchmarkCollector::loadingStarted() noexcept
{
    loadingEndedAt_.reset();
    snapshots_.clear();
    finished_ = false;
}

void BenchmarkCollector::loadingEnded(const std::int64_t atNanoseconds) noexcept
{
    loadingEndedAt_ = atNanoseconds;
}

void BenchmarkCollector::snapshotTaken(const FrameMetricsRecorder::Snapshot& snapshot, const std::int64_t atNanoseconds)
{
    if (finished_ || !loadingEndedAt_) {
        return;
    }
    const auto runStart = *loadingEndedAt_ + warmUpNanoseconds_;
    if (atNanoseconds - snapshot.intervalNanoseconds < runStart) {
        return;
    }
    snapshots_.push_back(snapshot);
    finished_ = atNanoseconds >= runStart + runNanoseconds_;
}

bool BenchmarkCollector::finished() const noexcept
{
    return finished_;
}

const std::vector<FrameMetricsRecorder::Snapshot>& BenchmarkCollector::snapshots() const noexcept
{
    return snapshots_;
}

} // namespace QAccelPlotExample
