//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "FrameMetricsRecorder.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <utility>

namespace QAccelPlotExample {
namespace {

constexpr auto kWindowNanoseconds = std::int64_t{10'000'000'000};
constexpr auto kHitchMedians = std::int64_t{3};

// Returns the nearest-rank percentile \a fraction of \a sorted, which must not be empty.
std::int64_t percentile(const std::vector<std::int64_t>& sorted, const double fraction)
{
    const auto rank = static_cast<std::size_t>(std::ceil(fraction * static_cast<double>(sorted.size())));
    return sorted[std::clamp(rank, std::size_t{1}, sorted.size()) - 1];
}

// Returns the median of \a values, or nothing when it is empty.
std::optional<std::int64_t> medianOf(std::vector<std::int64_t> values)
{
    if (values.empty()) {
        return std::nullopt;
    }
    std::sort(values.begin(), values.end());
    return percentile(values, 0.50);
}

// Removes the samples of frames swapped before \a cutoffNanoseconds.
template <typename Sample> void dropSamplesBefore(std::deque<Sample>& samples, const std::int64_t cutoffNanoseconds)
{
    while (!samples.empty() && samples.front().swappedNanoseconds < cutoffNanoseconds) {
        samples.pop_front();
    }
}

// Returns the values of \a samples.
template <typename Sample> std::vector<std::int64_t> sampleValues(const std::deque<Sample>& samples)
{
    auto values = std::vector<std::int64_t>{};
    values.reserve(samples.size());
    for (const auto& sample : samples) {
        values.push_back(sample.nanoseconds);
    }
    return values;
}

// Returns the pacing of an interval spanning \a refreshes display refreshes.
FramePacing pacingFor(const std::int64_t refreshes)
{
    if (refreshes <= 1) {
        return FramePacing::OnTime;
    }
    return refreshes == 2 ? FramePacing::MissedOne : FramePacing::Hitch;
}

} // namespace

IntervalDistribution intervalDistribution(std::vector<std::int64_t> intervals)
{
    auto distribution = IntervalDistribution{};
    if (intervals.empty()) {
        return distribution;
    }
    std::sort(intervals.begin(), intervals.end());
    distribution.p50Nanoseconds = percentile(intervals, 0.50);
    distribution.p95Nanoseconds = percentile(intervals, 0.95);
    distribution.p99Nanoseconds = percentile(intervals, 0.99);
    distribution.maxNanoseconds = intervals.back();

    const auto slowestCount = static_cast<std::size_t>(std::ceil(0.01 * static_cast<double>(intervals.size())));
    const auto slowestBegin = intervals.end() - static_cast<std::ptrdiff_t>(slowestCount);
    const auto slowestSum = std::accumulate(slowestBegin, intervals.end(), 0.0);
    distribution.onePercentLowFps = 1e9 / (slowestSum / static_cast<double>(slowestCount));

    const auto hitchThreshold = kHitchMedians * *distribution.p50Nanoseconds;
    const auto hitches = intervals.end() - std::lower_bound(intervals.begin(), intervals.end(), hitchThreshold);
    const auto coveredNanoseconds = std::accumulate(intervals.begin(), intervals.end(), std::int64_t{0});
    distribution.hitchesPerMinute = static_cast<double>(hitches) * 60e9 / static_cast<double>(coveredNanoseconds);
    return distribution;
}

std::int64_t refreshesSpanned(const std::int64_t nanoseconds, const std::int64_t refreshPeriodNanoseconds)
{
    return std::llround(static_cast<double>(nanoseconds) / static_cast<double>(refreshPeriodNanoseconds));
}

FrameMetricsRecorder::FrameMetricsRecorder(const std::int64_t startNanoseconds, const std::optional<std::int64_t> processCpuNanoseconds) noexcept
    : intervalStartNanoseconds_(startNanoseconds)
    , intervalStartProcessCpuNanoseconds_(processCpuNanoseconds)
{
}

void FrameMetricsRecorder::setDisplay(const std::int64_t refreshPeriodNanoseconds, const bool vsync)
{
    const auto lock = std::lock_guard{mutex_};
    const auto period = refreshPeriodNanoseconds > 0 ? refreshPeriodNanoseconds : refreshPeriodNanoseconds_;
    if (period == refreshPeriodNanoseconds_ && vsync == vsync_) {
        return;
    }
    refreshPeriodNanoseconds_ = period;
    vsync_ = vsync;
    // Intervals measured with the old setting would mix two distributions.
    lastNewDataSwapNanoseconds_.reset();
    lastSequenceBeforeDisplayChange_ = lastAppliedSequence_;
    windowIntervals_.clear();
    windowDataToScreen_.clear();
    strip_.clear();
}

void FrameMetricsRecorder::loadingStarted(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    if (loading_) {
        return;
    }
    loading_ = true;
    loadingStartedNanoseconds_ = atNanoseconds;
    coldSequence_.reset();
}

void FrameMetricsRecorder::loadingEnded(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    if (!loading_) {
        return;
    }
    loading_ = false;
    loadingEndedNanoseconds_ = atNanoseconds;
    if (lastAppliedSequence_ == 0 || lastAppliedNanoseconds_ < loadingStartedNanoseconds_) {
        return;
    }
    // With the threaded render loop, the frame showing the new data may already have been swapped.
    if (lastShownSequence_ >= lastAppliedSequence_ && lastNewDataSwapNanoseconds_) {
        coldCostNanoseconds_ = *lastNewDataSwapNanoseconds_ - loadingStartedNanoseconds_;
    } else {
        coldSequence_ = lastAppliedSequence_;
    }
}

void FrameMetricsRecorder::datasetApplied(const std::uint64_t sequence, const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    ++appliedDatasets_;
    lastAppliedSequence_ = sequence;
    lastAppliedNanoseconds_ = atNanoseconds;
}

void FrameMetricsRecorder::datasetCopied(const std::int64_t nanoseconds, const std::uint64_t bytes)
{
    const auto lock = std::lock_guard{mutex_};
    ++copiedDatasets_;
    copyNanoseconds_ += nanoseconds;
    datasetBytes_ = bytes;
}

void FrameMetricsRecorder::inputReceived(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    pendingInputs_.push_back(atNanoseconds);
}

void FrameMetricsRecorder::guiWorkStarted(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    guiWorkStartedNanoseconds_ = atNanoseconds;
}

void FrameMetricsRecorder::guiWorkEnded(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    endGuiStage(atNanoseconds);
}

void FrameMetricsRecorder::syncStarted(const std::uint64_t capturedSequence, const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    endGuiStage(atNanoseconds);
    syncStartedNanoseconds_ = atNanoseconds;
    synchronizedInputs_.insert(synchronizedInputs_.end(), pendingInputs_.begin(), pendingInputs_.end());
    pendingInputs_.clear();
    capturedSequence_ = capturedSequence;
    capturedAppliedNanoseconds_.reset();
    if (capturedSequence == lastAppliedSequence_) {
        capturedAppliedNanoseconds_ = lastAppliedNanoseconds_;
    }
}

void FrameMetricsRecorder::syncEnded(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    if (syncStartedNanoseconds_) {
        syncStages_.push_back(atNanoseconds - *syncStartedNanoseconds_);
        guiBusyNanoseconds_ += syncStages_.back();
        syncStartedNanoseconds_.reset();
    }
    syncEndedNanoseconds_ = atNanoseconds;
}

void FrameMetricsRecorder::renderingEnded(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    if (syncEndedNanoseconds_) {
        renderStages_.push_back(atNanoseconds - *syncEndedNanoseconds_);
        syncEndedNanoseconds_.reset();
    }
    renderingEndedNanoseconds_ = atNanoseconds;
}

void FrameMetricsRecorder::frameSwapped(const std::int64_t atNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    ++presentedFrames_;
    for (const auto inputAt : synchronizedInputs_) {
        inputToScreen_.push_back(atNanoseconds - inputAt);
    }
    synchronizedInputs_.clear();
    if (renderingEndedNanoseconds_) {
        swapStages_.push_back(atNanoseconds - *renderingEndedNanoseconds_);
        renderingEndedNanoseconds_.reset();
    }
    syncEndedNanoseconds_.reset();
    if (capturedSequence_ <= lastShownSequence_) {
        return;
    }

    lastShownSequence_ = capturedSequence_;
    ++framesWithNewData_;
    if (lastNewDataSwapNanoseconds_ && !overlapsLoading(*lastNewDataSwapNanoseconds_)) {
        recordInterval(atNanoseconds, atNanoseconds - *lastNewDataSwapNanoseconds_);
    }
    lastNewDataSwapNanoseconds_ = atNanoseconds;
    if (coldSequence_ && capturedSequence_ >= *coldSequence_) {
        coldCostNanoseconds_ = atNanoseconds - loadingStartedNanoseconds_;
        coldSequence_.reset();
    }
    const auto appliedAfterDisplayChange = capturedSequence_ > lastSequenceBeforeDisplayChange_;
    if (capturedAppliedNanoseconds_ && appliedAfterDisplayChange && !overlapsLoading(*capturedAppliedNanoseconds_)) {
        windowDataToScreen_.push_back({atNanoseconds, atNanoseconds - *capturedAppliedNanoseconds_});
        dataToScreenSamples_.push_back(windowDataToScreen_.back().nanoseconds);
    }
}

void FrameMetricsRecorder::gpuTimeReported(const std::int64_t nanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    gpuTimes_.push_back(nanoseconds);
}

FrameMetricsRecorder::Snapshot FrameMetricsRecorder::takeSnapshot(const std::int64_t atNanoseconds, const std::optional<std::int64_t> processCpuNanoseconds)
{
    const auto lock = std::lock_guard{mutex_};
    auto snapshot = Snapshot{};
    fillRates(snapshot, atNanoseconds, processCpuNanoseconds);
    takeMedians(snapshot);

    dropSamplesBefore(windowIntervals_, atNanoseconds - kWindowNanoseconds);
    dropSamplesBefore(windowDataToScreen_, atNanoseconds - kWindowNanoseconds);
    snapshot.frameIntervals = intervalDistribution(sampleValues(windowIntervals_));
    const auto dataToScreen = intervalDistribution(sampleValues(windowDataToScreen_));
    snapshot.dataToScreenP50Nanoseconds = dataToScreen.p50Nanoseconds;
    snapshot.dataToScreenP95Nanoseconds = dataToScreen.p95Nanoseconds;
    snapshot.strip.assign(strip_.begin(), strip_.end());
    snapshot.coldCostNanoseconds = coldCostNanoseconds_;
    snapshot.datasetBytes = datasetBytes_;
    if (copiedDatasets_ > 0) {
        snapshot.dataCopyNanoseconds = copyNanoseconds_ / static_cast<std::int64_t>(copiedDatasets_);
    }
    snapshot.frameIntervalSamples = std::exchange(frameIntervalSamples_, {});
    snapshot.dataToScreenSamples = std::exchange(dataToScreenSamples_, {});

    intervalStartNanoseconds_ = atNanoseconds;
    intervalStartProcessCpuNanoseconds_ = processCpuNanoseconds;
    framesWithNewData_ = 0;
    presentedFrames_ = 0;
    appliedDatasets_ = 0;
    missedRefreshes_ = 0;
    guiBusyNanoseconds_ = 0;
    copiedDatasets_ = 0;
    copyNanoseconds_ = 0;
    return snapshot;
}

void FrameMetricsRecorder::endGuiStage(const std::int64_t atNanoseconds)
{
    if (guiWorkStartedNanoseconds_) {
        guiStages_.push_back(atNanoseconds - *guiWorkStartedNanoseconds_);
        guiBusyNanoseconds_ += guiStages_.back();
        guiWorkStartedNanoseconds_.reset();
    }
}

void FrameMetricsRecorder::recordInterval(const std::int64_t swappedNanoseconds, const std::int64_t nanoseconds)
{
    windowIntervals_.push_back({swappedNanoseconds, nanoseconds});
    frameIntervalSamples_.push_back(nanoseconds);

    const auto refreshes = refreshesSpanned(nanoseconds, refreshPeriodNanoseconds_);
    missedRefreshes_ += std::max<std::int64_t>(refreshes - 1, 0);
    strip_.push_back({nanoseconds, pacingFor(refreshes)});
    if (strip_.size() > kStripLength) {
        strip_.pop_front();
    }
}

bool FrameMetricsRecorder::overlapsLoading(const std::int64_t fromNanoseconds) const
{
    return loading_ || (loadingEndedNanoseconds_ && fromNanoseconds < *loadingEndedNanoseconds_);
}

void FrameMetricsRecorder::fillRates(Snapshot& snapshot, const std::int64_t atNanoseconds, const std::optional<std::int64_t> processCpuNanoseconds) const
{
    snapshot.intervalNanoseconds = atNanoseconds - intervalStartNanoseconds_;
    if (snapshot.intervalNanoseconds <= 0) {
        return;
    }
    const auto wallNanoseconds = static_cast<double>(snapshot.intervalNanoseconds);
    const auto seconds = wallNanoseconds / 1e9;
    snapshot.fps = static_cast<double>(framesWithNewData_) / seconds;
    snapshot.allPresentsFps = static_cast<double>(presentedFrames_) / seconds;
    snapshot.updateRate = static_cast<double>(appliedDatasets_) / seconds;
    if (vsync_) {
        snapshot.missedRefreshesPerSecond = static_cast<double>(missedRefreshes_) / seconds;
    }
    snapshot.guiIdle = 1.0 - static_cast<double>(guiBusyNanoseconds_) / wallNanoseconds;
    if (processCpuNanoseconds && intervalStartProcessCpuNanoseconds_) {
        snapshot.processCpu = static_cast<double>(*processCpuNanoseconds - *intervalStartProcessCpuNanoseconds_) / wallNanoseconds;
    }
}

void FrameMetricsRecorder::takeMedians(Snapshot& snapshot)
{
    snapshot.guiNanoseconds = medianOf(std::exchange(guiStages_, {}));
    snapshot.syncNanoseconds = medianOf(std::exchange(syncStages_, {}));
    snapshot.renderNanoseconds = medianOf(std::exchange(renderStages_, {}));
    snapshot.swapNanoseconds = medianOf(std::exchange(swapStages_, {}));
    snapshot.gpuNanoseconds = medianOf(std::exchange(gpuTimes_, {}));
    snapshot.inputToScreenNanoseconds = medianOf(std::exchange(inputToScreen_, {}));
}

std::vector<std::int64_t> gatherSamples(
    const std::vector<FrameMetricsRecorder::Snapshot>& snapshots, std::vector<std::int64_t> FrameMetricsRecorder::Snapshot::* const member)
{
    auto samples = std::vector<std::int64_t>{};
    for (const auto& snapshot : snapshots) {
        const auto& values = snapshot.*member;
        samples.insert(samples.end(), values.begin(), values.end());
    }
    return samples;
}

} // namespace QAccelPlotExample
