//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "BenchmarkCollector.hpp"
#include "BenchmarkOptions.hpp"
#include "BenchmarkReport.hpp"
#include "CapacityRamp.hpp"
#include "FrameMetricsRecorder.hpp"

#include <QJsonObject>
#include <QObject>
#include <QString>
#include <QTimer>

#include <cstdint>
#include <optional>

class QQuickWindow;

namespace QAccelPlotExample {

class DisplayController;
class FrameMetricsReporter;

/// \brief Runs the page the window shows with the benchmark settings, writes the JSON report, and quits.
///
/// Sets the page's record count, series count, and ingestion API, waits for loading to end,
/// warms up, and records the reporter's snapshots for the run time. A capacity ramp repeats this
/// for each count preset until a preset fails. Quits with status 0 after writing the report, or
/// with status 1 when the page stays loading for a minute or the report cannot be written.
class BenchmarkRunner final : public QObject {
    Q_OBJECT

public:
    /// \brief Seconds the page may stay loading before the benchmark fails.
    static constexpr auto kLoadingTimeoutSeconds = 60;

    /// \brief Starts the benchmark \a options on the page \a window shows, below the QML \a root.
    ///
    /// Create it after the page is selected and before the event loop runs, so the first frame
    /// already loads data for the benchmark settings. Owned by \a window.
    BenchmarkRunner(QQuickWindow* window, QObject* root, const FrameMetricsReporter* reporter, const DisplayController* display, BenchmarkOptions options);

private slots:
    void onLoadingChanged();

private:
    bool applySettings();
    void startStep(std::int64_t recordCount);
    void onSnapshot(const FrameMetricsRecorder::Snapshot& snapshot);
    void finishStep();
    bool loading() const;
    std::int64_t pageCount() const;
    BenchmarkRun run() const;
    void writeReport(const QJsonObject& report, const QString& result);
    void fail(const QString& message);

    QQuickWindow* window_;
    QObject* root_;
    const DisplayController* display_;
    BenchmarkOptions options_;
    QObject* settings_{nullptr};
    std::optional<CapacityRamp> ramp_;
    BenchmarkCollector collector_;
    QTimer loadingTimeout_;
    bool awaitingLoadingStart_{false};
    bool done_{false};
};

} // namespace QAccelPlotExample
