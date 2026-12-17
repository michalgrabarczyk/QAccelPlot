//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "FrameMetricsReporter.hpp"

#include "Clocks.hpp"
#include "DisplayController.hpp"
#include "ShowcaseController.hpp"

#include <QEvent>
#include <QQmlProperty>
#include <QQuickWindow>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

#include <cmath>
#include <optional>
#include <utility>

#if QACCELPLOT_LAB_GPU_TIME
#include <QQuickGraphicsConfiguration>
#include <rhi/qrhi.h>
#endif

namespace QAccelPlotExample {
namespace {

// Returns nanoseconds as milliseconds, or an invalid QVariant, which QML reads as undefined, when unset.
QVariant milliseconds(const std::optional<std::int64_t>& nanoseconds)
{
    return nanoseconds ? QVariant(static_cast<double>(*nanoseconds) / 1e6) : QVariant();
}

// Returns value, or an invalid QVariant when unset.
template <typename T> QVariant optionalValue(const std::optional<T>& value)
{
    return value ? QVariant(static_cast<double>(*value)) : QVariant();
}

// Returns the values the metric panel shows, keyed as in the benchmark report, plus the strip.
QVariantMap panelValues(const FrameMetricsRecorder::Snapshot& snapshot)
{
    auto stripMs = QVariantList{};
    auto stripPacing = QVariantList{};
    stripMs.reserve(static_cast<qsizetype>(snapshot.strip.size()));
    stripPacing.reserve(static_cast<qsizetype>(snapshot.strip.size()));
    for (const auto& interval : snapshot.strip) {
        stripMs.append(static_cast<double>(interval.nanoseconds) / 1e6);
        stripPacing.append(static_cast<int>(interval.pacing));
    }
    const auto& frames = snapshot.frameIntervals;
    return {
        {QStringLiteral("fps"), snapshot.fps},
        {QStringLiteral("allPresentsFps"), snapshot.allPresentsFps},
        {QStringLiteral("updateRate"), snapshot.updateRate},
        {QStringLiteral("frameP50Ms"), milliseconds(frames.p50Nanoseconds)},
        {QStringLiteral("frameP95Ms"), milliseconds(frames.p95Nanoseconds)},
        {QStringLiteral("frameP99Ms"), milliseconds(frames.p99Nanoseconds)},
        {QStringLiteral("frameMaxMs"), milliseconds(frames.maxNanoseconds)},
        {QStringLiteral("onePercentLowFps"), optionalValue(frames.onePercentLowFps)},
        {QStringLiteral("hitchesPerMinute"), optionalValue(frames.hitchesPerMinute)},
        {QStringLiteral("missedRefreshesPerSecond"), optionalValue(snapshot.missedRefreshesPerSecond)},
        {QStringLiteral("dataToScreenP50Ms"), milliseconds(snapshot.dataToScreenP50Nanoseconds)},
        {QStringLiteral("dataToScreenP95Ms"), milliseconds(snapshot.dataToScreenP95Nanoseconds)},
        {QStringLiteral("guiMs"), milliseconds(snapshot.guiNanoseconds)},
        {QStringLiteral("syncMs"), milliseconds(snapshot.syncNanoseconds)},
        {QStringLiteral("renderMs"), milliseconds(snapshot.renderNanoseconds)},
        {QStringLiteral("swapMs"), milliseconds(snapshot.swapNanoseconds)},
        {QStringLiteral("gpuMs"), milliseconds(snapshot.gpuNanoseconds)},
        {QStringLiteral("guiIdle"), optionalValue(snapshot.guiIdle)},
        {QStringLiteral("processCpu"), optionalValue(snapshot.processCpu)},
        {QStringLiteral("inputToScreenMs"), milliseconds(snapshot.inputToScreenNanoseconds)},
        {QStringLiteral("coldCostMs"), milliseconds(snapshot.coldCostNanoseconds)},
        {QStringLiteral("dataCopyMs"), milliseconds(snapshot.dataCopyNanoseconds)},
        {QStringLiteral("datasetBytes"), optionalValue(snapshot.datasetBytes)},
        {QStringLiteral("stripMs"), stripMs},
        {QStringLiteral("stripPacing"), stripPacing},
    };
}

#if QACCELPLOT_LAB_GPU_TIME
// Reports the GPU time of the latest frame whose GPU work completed, which can lag a few frames.
void reportGpuTime(FrameMetricsRecorder& recorder, QQuickWindow& window)
{
    auto* swapChain = window.swapChain();
    auto* commandBuffer = swapChain ? swapChain->currentFrameCommandBuffer() : nullptr;
    const auto gpuSeconds = commandBuffer ? commandBuffer->lastCompletedGpuTime() : 0.0;
    if (gpuSeconds > 0.0) {
        recorder.gpuTimeReported(std::llround(gpuSeconds * 1e9));
    }
}
#endif

} // namespace

FrameMetricsReporter::FrameMetricsReporter(
    QQuickWindow* window, QObject* root, const ShowcaseController* showcase, DisplayController* display, std::shared_ptr<FrameMetricsRecorder> recorder)
    : QObject(window)
    , root_(root)
    , display_(display)
    , recorder_(std::move(recorder))
{
#if QACCELPLOT_LAB_GPU_TIME
    auto configuration = window->graphicsConfiguration();
    configuration.setTimestamps(true);
    window->setGraphicsConfiguration(configuration);
#endif
    connectFrameSignals(window, showcase);
    window->installEventFilter(this);

    updateDisplay();
    connect(display_, &DisplayController::vsyncChanged, this, &FrameMetricsReporter::updateDisplay);
    connect(display_, &DisplayController::refreshPeriodChanged, this, &FrameMetricsReporter::updateDisplay);
    QQmlProperty(root_, QStringLiteral("loading")).connectNotifySignal(this, SLOT(onLoadingChanged()));

    reportTimer_.setInterval(kReportIntervalMilliseconds);
    connect(&reportTimer_, &QTimer::timeout, this, &FrameMetricsReporter::report);
    reportTimer_.start();
}

bool FrameMetricsReporter::eventFilter(QObject* watched, QEvent* event)
{
    const auto type = event->type();
    // Both render loops polish, apply data, and synchronize from the window's update request.
    if (type == QEvent::UpdateRequest) {
        recorder_->guiWorkStarted(steadyNanoseconds());
    } else if (type == QEvent::MouseButtonPress || type == QEvent::MouseMove || type == QEvent::Wheel) {
        recorder_->inputReceived(steadyNanoseconds());
    }
    return QObject::eventFilter(watched, event);
}

void FrameMetricsReporter::onLoadingChanged()
{
    if (root_->property("loading").toBool()) {
        intervalDisturbed_ = true;
    }
}

void FrameMetricsReporter::connectFrameSignals(QQuickWindow* window, const ShowcaseController* showcase)
{
    // Emitted after polish and after ShowcaseController applied the dataset. With the threaded
    // render loop, the GUI thread then waits until the render thread starts the sync; that wait
    // is idle time, not GUI work.
    connect(window, &QQuickWindow::afterAnimating, this, [recorder = recorder_]() { recorder->guiWorkEnded(steadyNanoseconds()); });
    // The render thread emits these while the GUI thread is blocked or busy, so they connect
    // directly and record their own timestamps.
    connect(
        window, &QQuickWindow::beforeSynchronizing, this,
        [recorder = recorder_, showcase]() { recorder->syncStarted(showcase->appliedSequence(), steadyNanoseconds()); }, Qt::DirectConnection);
    connect(window, &QQuickWindow::afterSynchronizing, this, [recorder = recorder_]() { recorder->syncEnded(steadyNanoseconds()); }, Qt::DirectConnection);
    // Emitted once the frame's commands are recorded, before Qt submits them and presents.
    connect(window, &QQuickWindow::afterRendering, this, [recorder = recorder_]() { recorder->renderingEnded(steadyNanoseconds()); }, Qt::DirectConnection);
#if QACCELPLOT_LAB_GPU_TIME
    connect(
        window, &QQuickWindow::frameSwapped, this,
        [recorder = recorder_, window]() {
            recorder->frameSwapped(steadyNanoseconds());
            reportGpuTime(*recorder, *window);
        },
        Qt::DirectConnection);
#else
    connect(window, &QQuickWindow::frameSwapped, this, [recorder = recorder_]() { recorder->frameSwapped(steadyNanoseconds()); }, Qt::DirectConnection);
#endif
}

void FrameMetricsReporter::updateDisplay()
{
    const auto period = display_->refreshPeriodNanoseconds();
    recorder_->setDisplay(period, display_->vsync());
    root_->setProperty("refreshRateHz", 1e9 / static_cast<double>(period));
    intervalDisturbed_ = true;
}

void FrameMetricsReporter::report()
{
    const auto snapshot = recorder_->takeSnapshot(steadyNanoseconds(), processCpuNanoseconds());
    emit snapshotTaken(snapshot);
    // The rates of an interval that overlapped loading or a vsync change mix two settings. The
    // recorder already leaves such intervals out of its rolling window.
    if (std::exchange(intervalDisturbed_, root_->property("loading").toBool())) {
        return;
    }
    root_->setProperty("metrics", panelValues(snapshot));
}

} // namespace QAccelPlotExample
