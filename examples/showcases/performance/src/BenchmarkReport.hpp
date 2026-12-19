//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "CapacityRamp.hpp"
#include "FrameMetricsRecorder.hpp"

#include <QJsonObject>
#include <QString>

#include <cstdint>
#include <vector>

namespace QAccelPlotExample {

/// \brief The settings and environment of one benchmark run.
struct BenchmarkRun {
    /// \brief Object name of the page, such as \c lineCurve.
    QString page;
    /// \brief Records across the page's series.
    std::int64_t recordCount{0};
    /// \brief Number of series on the page.
    int seriesCount{0};
    /// \brief Name of the ingestion in the page settings, such as \c floatPost.
    QString ingestion;
    /// \brief Whether presents waited for vsync.
    bool vsync{true};
    /// \brief Seconds run before the first recorded snapshot.
    double warmUpSeconds{0.0};
    /// \brief Seconds recorded.
    double runSeconds{0.0};
    /// \brief Qt version the lab runs with.
    QString qtVersion;
    /// \brief Graphics API of the scene graph, such as \c d3d11.
    QString graphicsBackend;
    /// \brief Refresh rate of the window's screen.
    double refreshRateHz{0.0};
};

/// \brief Returns the metrics of a whole run from its per-second \a snapshots.
///
/// Rates and shares are means weighted by snapshot duration. Frame interval and data-to-screen
/// percentiles, 1% low, and hitches cover every sample. Stage, input, and copy times are medians
/// of the per-snapshot values, and cold cost and dataset size are the last values set.
[[nodiscard]] FrameMetricsRecorder::Snapshot summarizeRun(const std::vector<FrameMetricsRecorder::Snapshot>& snapshots);

/// \brief Returns the JSON report of \a run with its per-second \a snapshots and a summary of the whole run.
///
/// The report holds \c settings, \c qtVersion, \c graphicsBackend, \c refreshRateHz, \c summary,
/// and \c snapshots. The summary and each snapshot carry the same metric keys. Durations are in
/// milliseconds with an \c Ms suffix, and a metric without samples is \c null.
[[nodiscard]] QJsonObject buildBenchmarkReport(const BenchmarkRun& run, const std::vector<FrameMetricsRecorder::Snapshot>& snapshots);

/// \brief Returns the JSON report of a capacity \a ramp run with the settings of \a run.
///
/// Holds the same \c settings, with a null \c recordCount, and environment as buildBenchmarkReport(),
/// plus \c ramp with \c refreshPeriodMs, \c largestPassingCount, which is \c null when no preset
/// passed, and \c steps. Each step holds \c recordCount, \c frameP95Ms, \c passed, and that
/// preset's \c summary and \c snapshots.
[[nodiscard]] QJsonObject buildRampReport(const BenchmarkRun& run, const CapacityRamp& ramp);

} // namespace QAccelPlotExample
