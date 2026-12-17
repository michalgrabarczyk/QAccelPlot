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

/// \brief Returns \a nanoseconds in milliseconds.
[[nodiscard]] constexpr double toMilliseconds(const std::int64_t nanoseconds) noexcept
{
    return static_cast<double>(nanoseconds) / 1e6;
}

/// \brief Returns \a nanoseconds in milliseconds, or nothing when it is unset.
[[nodiscard]] std::optional<double> toMilliseconds(const std::optional<std::int64_t>& nanoseconds);

/// \brief One metric of a snapshot, as the metrics panel and the benchmark report show it.
struct SnapshotMetric {
    /// \brief Key in the panel's metrics and in the report; an \c Ms suffix marks milliseconds.
    const char* key{nullptr};
    /// \brief Returns the metric of a snapshot in the key's unit, or nothing when the snapshot has no sample.
    std::optional<double> (*value)(const FrameMetricsRecorder::Snapshot& snapshot){nullptr};
};

/// \brief Returns every metric of a snapshot, in report order.
[[nodiscard]] const std::vector<SnapshotMetric>& snapshotMetrics();

} // namespace QAccelPlotExample
