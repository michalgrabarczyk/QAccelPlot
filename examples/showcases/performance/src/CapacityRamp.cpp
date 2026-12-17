//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "CapacityRamp.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace QAccelPlotExample {
namespace {

// Returns the 95th percentile of the intervals between frames with new data over all snapshots.
std::optional<std::int64_t> frameP95(const std::vector<FrameMetricsRecorder::Snapshot>& snapshots)
{
    auto intervals = std::vector<std::int64_t>{};
    for (const auto& snapshot : snapshots) {
        intervals.insert(intervals.end(), snapshot.frameIntervalSamples.begin(), snapshot.frameIntervalSamples.end());
    }
    return intervalDistribution(std::move(intervals)).p95Nanoseconds;
}

// Returns true when p95, rounded to whole refreshes of refreshPeriod, spans at most one refresh.
bool fitsOneRefresh(const std::optional<std::int64_t> p95, const std::int64_t refreshPeriod)
{
    return p95 && std::llround(static_cast<double>(*p95) / static_cast<double>(refreshPeriod)) <= 1;
}

} // namespace

CapacityRamp::CapacityRamp(std::vector<std::int64_t> presets, const std::int64_t refreshPeriodNanoseconds)
    : presets_(std::move(presets))
    , refreshPeriodNanoseconds_(refreshPeriodNanoseconds)
{
    std::sort(presets_.begin(), presets_.end());
}

std::optional<std::int64_t> CapacityRamp::nextCount() const
{
    const auto stopped = !steps_.empty() && !steps_.back().passed;
    if (stopped || steps_.size() >= presets_.size()) {
        return std::nullopt;
    }
    return presets_[steps_.size()];
}

void CapacityRamp::finishStep(std::vector<FrameMetricsRecorder::Snapshot> snapshots)
{
    const auto count = nextCount();
    if (!count) {
        return;
    }
    auto step = Step{};
    step.recordCount = *count;
    step.frameP95Nanoseconds = frameP95(snapshots);
    step.passed = fitsOneRefresh(step.frameP95Nanoseconds, refreshPeriodNanoseconds_);
    step.snapshots = std::move(snapshots);
    steps_.push_back(std::move(step));
}

std::optional<std::int64_t> CapacityRamp::largestPassingCount() const
{
    // The ramp stops at the first failed preset, so every earlier step passed.
    const auto passing = std::find_if(steps_.rbegin(), steps_.rend(), [](const Step& step) { return step.passed; });
    return passing != steps_.rend() ? std::optional{passing->recordCount} : std::nullopt;
}

const std::vector<CapacityRamp::Step>& CapacityRamp::steps() const noexcept
{
    return steps_;
}

std::int64_t CapacityRamp::refreshPeriodNanoseconds() const noexcept
{
    return refreshPeriodNanoseconds_;
}

} // namespace QAccelPlotExample
