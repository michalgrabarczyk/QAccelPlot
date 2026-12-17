//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QString>
#include <QStringList>

#include <cstdint>
#include <optional>

namespace QAccelPlotExample {

/// \brief Settings of a benchmark run, read from the command line.
///
/// A setting left unset keeps the page's default.
struct BenchmarkOptions {
    /// \brief Path the JSON report is written to.
    QString outputPath;
    /// \brief Records across the page's series.
    std::optional<std::int64_t> recordCount;
    /// \brief Number of series the records are split across.
    std::optional<int> seriesCount;
    /// \brief Name of the ingestion API, as in the page settings, such as \c floatPost.
    std::optional<QString> ingestion;
    /// \brief Seconds run after loading before snapshots are recorded.
    double warmUpSeconds{3.0};
    /// \brief Seconds recorded.
    double runSeconds{10.0};
    /// \brief Whether to step the record count through the page's count presets instead of running one count.
    bool ramp{false};
};

/// \brief Benchmark settings read from the command line, or why they were rejected.
struct BenchmarkArguments {
    /// \brief The benchmark to run; unset without \c --benchmark or when the arguments were rejected.
    std::optional<BenchmarkOptions> options;
    /// \brief Why the arguments were rejected; empty when they were accepted.
    QString error;
};

/// \brief Reads the benchmark settings from the application's \a arguments.
///
/// \c --benchmark starts benchmark mode and names the report. \a vsync is the display setting
/// already read from the arguments; the capacity ramp requires it.
BenchmarkArguments parseBenchmarkArguments(const QStringList& arguments, bool vsync);

} // namespace QAccelPlotExample
