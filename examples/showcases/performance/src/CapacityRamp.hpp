//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "FrameMetricsRecorder.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace QAccelPlotExample {

/// \brief Steps the record count up through a page's count presets until a frame interval no longer fits one refresh.
///
/// A preset passes when the 95th percentile of its intervals between frames with new data
/// spans one refresh, rounded to the nearest whole refresh as the frame strip counts them. With
/// vsync, presents land on refreshes, so a p95 that rounds to two refreshes means at least one
/// frame in twenty missed one. A preset without any interval fails.
class CapacityRamp final {
public:
    /// \brief One preset that ran.
    struct Step {
        /// \brief Records across the page's series.
        std::int64_t recordCount{0};
        /// \brief 95th percentile of the intervals between frames with new data; unset without intervals.
        std::optional<std::int64_t> frameP95Nanoseconds;
        /// \brief Whether the p95 fit one refresh.
        bool passed{false};
        /// \brief The snapshots recorded at this preset, oldest first.
        std::vector<FrameMetricsRecorder::Snapshot> snapshots;
    };

    /// \brief Ramps through \a presets, in increasing order, on a display that refreshes every \a refreshPeriodNanoseconds.
    CapacityRamp(std::vector<std::int64_t> presets, std::int64_t refreshPeriodNanoseconds);

    /// \brief Returns the record count to run next, or nothing once the ramp has stopped.
    [[nodiscard]] std::optional<std::int64_t> nextCount() const;

    /// \brief Records the \a snapshots of the preset returned by nextCount() and moves on, or stops at a failed preset.
    void finishStep(std::vector<FrameMetricsRecorder::Snapshot> snapshots);

    /// \brief Returns the largest preset that passed, or nothing when none did.
    [[nodiscard]] std::optional<std::int64_t> largestPassingCount() const;

    /// \brief Returns the presets that ran, in order.
    [[nodiscard]] const std::vector<Step>& steps() const noexcept;

    /// \brief Returns the refresh period the presets are measured against.
    [[nodiscard]] std::int64_t refreshPeriodNanoseconds() const noexcept;

private:
    std::vector<std::int64_t> presets_;
    std::int64_t refreshPeriodNanoseconds_;
    std::vector<Step> steps_;
};

} // namespace QAccelPlotExample
