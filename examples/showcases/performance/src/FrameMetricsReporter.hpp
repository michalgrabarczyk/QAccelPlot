//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "FrameMetricsRecorder.hpp"

#include <QObject>
#include <QTimer>

#include <memory>

class QEvent;
class QQuickWindow;

namespace QAccelPlotExample {

class DisplayController;
class ShowcaseController;

/// \brief Feeds a \c FrameMetricsRecorder from the window's frames and shows a snapshot once per second.
///
/// Records the GUI thread's work on each frame, sync, render, swap, and GPU time from the render thread,
/// mouse and wheel input on the window, and the display's refresh period and vsync setting. Once
/// per report interval it takes a snapshot and sets the QML root's \c metrics property to its
/// values, unless the interval overlapped loading or a vsync change. \c ShowcaseController
/// reports applied datasets and loading.
class FrameMetricsReporter final : public QObject {
    Q_OBJECT

public:
    /// \brief Report interval in milliseconds.
    static constexpr auto kReportIntervalMilliseconds = 1000;

    /// \brief Records the frames of \a window into \a recorder and reports to \a root.
    ///
    /// \a showcase numbers the applied datasets and \a display tells the refresh period and vsync
    /// setting. Create it after \a showcase, so the GUI stage ends after the dataset is applied,
    /// and before the window is first exposed, so GPU timestamps can be enabled.
    FrameMetricsReporter(
        QQuickWindow* window, QObject* root, const ShowcaseController* showcase, DisplayController* display, std::shared_ptr<FrameMetricsRecorder> recorder);

    /// \brief Records the start of the GUI thread's work on a frame, and mouse presses, mouse moves, and wheel events.
    bool eventFilter(QObject* watched, QEvent* event) override;

signals:
    /// \brief Emitted once per report interval with the snapshot taken, including intervals the panel skips.
    void snapshotTaken(const FrameMetricsRecorder::Snapshot& snapshot);

private slots:
    void onLoadingChanged();

private:
    void connectFrameSignals(QQuickWindow* window, const ShowcaseController* showcase);
    void updateDisplay();
    void report();

    QObject* root_;
    DisplayController* display_;
    std::shared_ptr<FrameMetricsRecorder> recorder_;
    QTimer reportTimer_;
    bool intervalDisturbed_{true};
};

} // namespace QAccelPlotExample
