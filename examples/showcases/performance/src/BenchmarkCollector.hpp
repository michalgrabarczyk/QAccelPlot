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

/// \brief Collects the snapshots of one benchmark run: a warm-up after loading, then a fixed run time.
///
/// Every call takes a steady-clock timestamp from the caller. Snapshots taken while loading, or
/// that started before the warm-up ended, are dropped. The run ends with the first snapshot that
/// ends at or after the end of the warm-up plus the run time.
class BenchmarkCollector final {
public:
    /// \brief Starts waiting for loading to end, then warms up for \a warmUpNanoseconds and records for \a runNanoseconds.
    BenchmarkCollector(std::int64_t warmUpNanoseconds, std::int64_t runNanoseconds) noexcept;

    /// \brief Records that the page started loading again, which drops the snapshots collected so far.
    void loadingStarted() noexcept;

    /// \brief Records that the page holds data for its settings, which starts the warm-up.
    void loadingEnded(std::int64_t atNanoseconds) noexcept;

    /// \brief Offers \a snapshot, taken at \a atNanoseconds, to the run.
    void snapshotTaken(const FrameMetricsRecorder::Snapshot& snapshot, std::int64_t atNanoseconds);

    /// \brief Returns \c true once the run time is recorded.
    [[nodiscard]] bool finished() const noexcept;

    /// \brief Returns the snapshots recorded after the warm-up, oldest first.
    [[nodiscard]] const std::vector<FrameMetricsRecorder::Snapshot>& snapshots() const noexcept;

private:
    std::int64_t warmUpNanoseconds_;
    std::int64_t runNanoseconds_;
    std::optional<std::int64_t> loadingEndedAt_;
    std::vector<FrameMetricsRecorder::Snapshot> snapshots_;
    bool finished_{false};
};

} // namespace QAccelPlotExample
