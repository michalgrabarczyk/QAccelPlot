//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "CapacityRamp.hpp"

#include <algorithm>
#include <utility>

namespace QAccelPlotExample {
namespace {

// Returns true when p95, rounded to whole refreshes of refreshPeriod, spans at most one refresh.
bool fitsOneRefresh(const std::optional<std::int64_t> p95, const std::int64_t refreshPeriod)
{
    return p95 && refreshesSpanned(*p95, refreshPeriod) <= 1;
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
    step.frameP95Nanoseconds = intervalDistribution(gatherSamples(snapshots, &FrameMetricsRecorder::Snapshot::frameIntervalSamples)).p95Nanoseconds;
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
