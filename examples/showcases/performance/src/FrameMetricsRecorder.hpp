//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <mutex>
#include <optional>
#include <vector>

namespace QAccelPlotExample {

/// \brief Percentiles, 1% low, and hitch rate of a set of intervals, each unset when the set is empty.
struct IntervalDistribution {
    /// \brief Median interval, by nearest rank.
    std::optional<std::int64_t> p50Nanoseconds;
    /// \brief 95th percentile interval, by nearest rank.
    std::optional<std::int64_t> p95Nanoseconds;
    /// \brief 99th percentile interval, by nearest rank.
    std::optional<std::int64_t> p99Nanoseconds;
    /// \brief Longest interval.
    std::optional<std::int64_t> maxNanoseconds;
    /// \brief 1000 divided by the mean of the slowest 1% of intervals in milliseconds.
    std::optional<double> onePercentLowFps;
    /// \brief Intervals of at least three times the median, per minute of the summed intervals.
    std::optional<double> hitchesPerMinute;
};

/// \brief Returns the distribution of \a intervals, given in nanoseconds in any order.
[[nodiscard]] IntervalDistribution intervalDistribution(std::vector<std::int64_t> intervals);

/// \brief Returns how many refreshes of \a refreshPeriodNanoseconds an interval of \a nanoseconds spans, rounded to the nearest whole refresh.
[[nodiscard]] std::int64_t refreshesSpanned(std::int64_t nanoseconds, std::int64_t refreshPeriodNanoseconds);

/// \brief How many display refreshes a frame interval spans.
enum class FramePacing {
    OnTime,    ///< One refresh or less.
    MissedOne, ///< Two refreshes.
    Hitch,     ///< Three refreshes or more.
};

/// \brief One interval of the frame strip.
struct StripInterval {
    /// \brief Time between two frames with new data.
    std::int64_t nanoseconds{0};
    /// \brief The refreshes the interval spans, rounded to the nearest whole refresh.
    FramePacing pacing{FramePacing::OnTime};
};

/// \brief Records frame, data, and input events and turns them into once-per-interval snapshots.
///
/// Every call takes a steady-clock timestamp from the caller; the recorder never reads a clock.
/// Every function is thread-safe, so the GUI thread, the render thread, and the worker can each
/// report their own events.
///
/// A frame with new data is a swapped frame whose sequence, captured by syncStarted(), is greater
/// than that of every earlier swapped frame. Intervals between frames with new data feed a rolling
/// window of the last 10 seconds, leaving out intervals that overlap loading.
class FrameMetricsRecorder final {
public:
    /// \brief Number of intervals the frame strip keeps.
    static constexpr auto kStripLength = std::size_t{240};

    /// \brief Metrics for one report interval, plus the rolling window and the most recent values.
    ///
    /// A metric that has no sample is unset, and the report shows it as unavailable.
    struct Snapshot {
        /// \brief Wall time since the previous snapshot.
        std::int64_t intervalNanoseconds{0};
        /// \brief Frames with new data per second.
        double fps{0.0};
        /// \brief Swapped frames per second, with or without new data.
        double allPresentsFps{0.0};
        /// \brief Applied datasets per second.
        double updateRate{0.0};
        /// \brief Distribution of the intervals between frames with new data in the rolling window.
        IntervalDistribution frameIntervals;
        /// \brief Refreshes that repeated an old frame, per second; unset without vsync.
        std::optional<double> missedRefreshesPerSecond;
        /// \brief The last kStripLength intervals between frames with new data, oldest first.
        std::vector<StripInterval> strip;
        /// \brief Median time from applying a dataset to swapping the first frame showing it, in the rolling window.
        std::optional<std::int64_t> dataToScreenP50Nanoseconds;
        /// \brief 95th percentile of the data-to-screen time in the rolling window.
        std::optional<std::int64_t> dataToScreenP95Nanoseconds;
        /// \brief Median time from guiWorkStarted() to guiWorkEnded(), or to syncStarted() without it.
        std::optional<std::int64_t> guiNanoseconds;
        /// \brief Median time from syncStarted() to syncEnded(), while the GUI thread is blocked.
        std::optional<std::int64_t> syncNanoseconds;
        /// \brief Median time from syncEnded() to renderingEnded(), the render thread's own work.
        std::optional<std::int64_t> renderNanoseconds;
        /// \brief Median time from renderingEnded() to frameSwapped(), which includes waiting for vsync.
        std::optional<std::int64_t> swapNanoseconds;
        /// \brief Median GPU time per frame; unset when the interval had no gpuTimeReported().
        std::optional<std::int64_t> gpuNanoseconds;
        /// \brief Share of wall time the GUI thread spent outside the GUI and sync stages.
        std::optional<double> guiIdle;
        /// \brief Process CPU time divided by wall time, so 2.0 is two busy cores.
        std::optional<double> processCpu;
        /// \brief Median time from an input event to the swap of the next frame synchronized after it.
        std::optional<std::int64_t> inputToScreenNanoseconds;
        /// \brief Most recent time from loadingStarted() to the first frame showing data for the new settings.
        std::optional<std::int64_t> coldCostNanoseconds;
        /// \brief Mean time the worker spent copying one dataset.
        std::optional<std::int64_t> dataCopyNanoseconds;
        /// \brief Byte size of the most recently copied dataset.
        std::optional<std::uint64_t> datasetBytes;
        /// \brief Intervals between frames with new data recorded during this report interval.
        std::vector<std::int64_t> frameIntervalSamples;
        /// \brief Data-to-screen times recorded during this report interval.
        std::vector<std::int64_t> dataToScreenSamples;
    };

    /// \brief Starts the first report interval at \a startNanoseconds, with the process CPU time at that moment.
    explicit FrameMetricsRecorder(std::int64_t startNanoseconds, std::optional<std::int64_t> processCpuNanoseconds = std::nullopt) noexcept;

    /// \brief Sets the display's refresh period and whether presents wait for vsync.
    ///
    /// The default is 60 Hz with vsync. A non-positive period is ignored. A change restarts the
    /// rolling window and the strip, and leaves out the interval that spans it and the
    /// data-to-screen times of datasets applied before it.
    void setDisplay(std::int64_t refreshPeriodNanoseconds, bool vsync);

    /// \brief Records that a settings change started loading data, which starts a cold-cost measurement.
    void loadingStarted(std::int64_t atNanoseconds);

    /// \brief Records that the series hold data for the current settings.
    ///
    /// The cold cost ends at the swap of the first frame showing the last dataset applied before this call.
    void loadingEnded(std::int64_t atNanoseconds);

    /// \brief Records that the dataset numbered \a sequence was applied; sequences increase from 1.
    void datasetApplied(std::uint64_t sequence, std::int64_t atNanoseconds);

    /// \brief Records that the worker spent \a nanoseconds copying one dataset of \a bytes.
    void datasetCopied(std::int64_t nanoseconds, std::uint64_t bytes);

    /// \brief Records a mouse press, move, or wheel event on the window.
    void inputReceived(std::int64_t atNanoseconds);

    /// \brief Records that the GUI thread started preparing a frame, before polish, which starts the GUI stage.
    void guiWorkStarted(std::int64_t atNanoseconds);

    /// \brief Records that the GUI thread finished its work for the frame, which ends the GUI stage.
    ///
    /// The time from here to syncStarted(), when the GUI thread waits for the render thread, is
    /// left out of the GUI stage and counts as idle. Without this call the stage ends at syncStarted().
    void guiWorkEnded(std::int64_t atNanoseconds);

    /// \brief Records that synchronization started for a frame showing the dataset numbered \a capturedSequence.
    ///
    /// Call it while the GUI thread is blocked, so no dataset is applied between the capture and the sync.
    void syncStarted(std::uint64_t capturedSequence, std::int64_t atNanoseconds);

    /// \brief Records that synchronization ended and the GUI thread was released.
    void syncEnded(std::int64_t atNanoseconds);

    /// \brief Records that the render thread recorded the frame and is about to submit and present it.
    ///
    /// Ends the render stage and starts the swap stage, which lasts until frameSwapped().
    void renderingEnded(std::int64_t atNanoseconds);

    /// \brief Records that the frame synchronized last was swapped.
    void frameSwapped(std::int64_t atNanoseconds);

    /// \brief Records the GPU time of one frame, where the graphics backend reports it.
    void gpuTimeReported(std::int64_t nanoseconds);

    /// \brief Returns the metrics since the previous snapshot and starts the next report interval.
    ///
    /// \a processCpuNanoseconds is the process's total CPU time so far, or unset where unavailable.
    [[nodiscard]] Snapshot takeSnapshot(std::int64_t atNanoseconds, std::optional<std::int64_t> processCpuNanoseconds);

private:
    struct WindowSample {
        std::int64_t swappedNanoseconds{0};
        std::int64_t nanoseconds{0};
    };

    /// \brief Ends the GUI stage of the current frame at atNanoseconds, if it is open.
    void endGuiStage(std::int64_t atNanoseconds);
    /// \brief Records the interval ending at the frame swapped at swappedNanoseconds.
    void recordInterval(std::int64_t swappedNanoseconds, std::int64_t nanoseconds);
    /// \brief Returns whether the span from fromNanoseconds to the frame being swapped overlaps loading.
    [[nodiscard]] bool overlapsLoading(std::int64_t fromNanoseconds) const;
    /// \brief Fills the per-second rates and shares of the interval ending at atNanoseconds.
    void fillRates(Snapshot& snapshot, std::int64_t atNanoseconds, std::optional<std::int64_t> processCpuNanoseconds) const;
    /// \brief Fills the medians of the interval and clears their samples.
    void takeMedians(Snapshot& snapshot);

    std::mutex mutex_;

    std::int64_t refreshPeriodNanoseconds_{16'666'667};
    bool vsync_{true};

    bool loading_{false};
    std::int64_t loadingStartedNanoseconds_{0};
    std::optional<std::int64_t> loadingEndedNanoseconds_;
    std::optional<std::uint64_t> coldSequence_;
    std::optional<std::int64_t> coldCostNanoseconds_;

    std::uint64_t lastAppliedSequence_{0};
    std::uint64_t lastSequenceBeforeDisplayChange_{0};
    std::int64_t lastAppliedNanoseconds_{0};
    std::optional<std::uint64_t> datasetBytes_;

    // The frame between guiWorkStarted() and frameSwapped().
    std::optional<std::int64_t> guiWorkStartedNanoseconds_;
    std::optional<std::int64_t> syncStartedNanoseconds_;
    std::optional<std::int64_t> syncEndedNanoseconds_;
    std::optional<std::int64_t> renderingEndedNanoseconds_;
    std::uint64_t capturedSequence_{0};
    std::optional<std::int64_t> capturedAppliedNanoseconds_;
    std::vector<std::int64_t> pendingInputs_;
    std::vector<std::int64_t> synchronizedInputs_;

    std::uint64_t lastShownSequence_{0};
    std::optional<std::int64_t> lastNewDataSwapNanoseconds_;
    std::deque<WindowSample> windowIntervals_;
    std::deque<WindowSample> windowDataToScreen_;
    std::deque<StripInterval> strip_;

    // Reset by every snapshot.
    std::int64_t intervalStartNanoseconds_{0};
    std::optional<std::int64_t> intervalStartProcessCpuNanoseconds_;
    std::uint64_t framesWithNewData_{0};
    std::uint64_t presentedFrames_{0};
    std::uint64_t appliedDatasets_{0};
    std::int64_t missedRefreshes_{0};
    std::int64_t guiBusyNanoseconds_{0};
    std::uint64_t copiedDatasets_{0};
    std::int64_t copyNanoseconds_{0};
    std::vector<std::int64_t> frameIntervalSamples_;
    std::vector<std::int64_t> dataToScreenSamples_;
    std::vector<std::int64_t> guiStages_;
    std::vector<std::int64_t> syncStages_;
    std::vector<std::int64_t> renderStages_;
    std::vector<std::int64_t> swapStages_;
    std::vector<std::int64_t> gpuTimes_;
    std::vector<std::int64_t> inputToScreen_;
};

/// \brief Returns the samples that \a member holds in each of \a snapshots, oldest first.
///
/// For example, gatherSamples(snapshots, &FrameMetricsRecorder::Snapshot::frameIntervalSamples)
/// returns every interval between frames with new data of a run.
[[nodiscard]] std::vector<std::int64_t> gatherSamples(
    const std::vector<FrameMetricsRecorder::Snapshot>& snapshots, std::vector<std::int64_t> FrameMetricsRecorder::Snapshot::* member);

} // namespace QAccelPlotExample
