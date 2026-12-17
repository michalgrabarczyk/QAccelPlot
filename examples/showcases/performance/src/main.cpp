//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "DataDeliveryMetrics.hpp"
#include "DisplayController.hpp"
#include "DisplayOptions.hpp"
#include "ExampleUtils.hpp"
#include "ShowcaseController.hpp"

#include <QByteArray>
#include <QElapsedTimer>
#include <QGuiApplication>
#include <QLocale>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QStringList>
#include <QSurfaceFormat>
#include <QTimer>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <iterator>
#include <memory>
#include <utility>

using QAccelPlotExample::DataDeliveryMetrics;
using QAccelPlotExample::steadyNanoseconds;

namespace {

// Sets the swap interval the window starts with. Must run before QGuiApplication.
void setDefaultVsync(const bool vsync)
{
    auto format = QSurfaceFormat::defaultFormat();
    format.setSwapInterval(vsync ? 1 : 0);
    QSurfaceFormat::setDefaultFormat(format);
}

// Returns the command-line arguments. Reads argv, because the swap interval must be set
// before QGuiApplication exists.
QStringList commandLineArguments(const int argc, char* argv[])
{
    auto arguments = QStringList{};
    std::transform(argv, argv + argc, std::back_inserter(arguments), [](const char* argument) { return QString::fromLocal8Bit(argument); });
    return arguments;
}

struct FrameMetrics {
    std::atomic<int> presentedFrames{0};
    std::atomic<qint64> accumulatedIntervalNanoseconds{0};
    std::atomic<int> intervalSamples{0};
    std::atomic<qint64> previousSwapNanoseconds{0};
};

void setupPerformanceMetrics(QGuiApplication& app, QQuickWindow* window, QObject* root, const std::shared_ptr<FrameMetrics>& metrics,
    const std::shared_ptr<DataDeliveryMetrics>& deliveryMetrics)
{
    QObject::connect(
        window, &QQuickWindow::frameSwapped, &app,
        [metrics]() {
            const auto nowNanoseconds = steadyNanoseconds();
            const auto previousNanoseconds = metrics->previousSwapNanoseconds.exchange(nowNanoseconds, std::memory_order_relaxed);

            metrics->presentedFrames.fetch_add(1, std::memory_order_relaxed);
            if (previousNanoseconds > 0) {
                metrics->accumulatedIntervalNanoseconds.fetch_add(nowNanoseconds - previousNanoseconds, std::memory_order_relaxed);
                metrics->intervalSamples.fetch_add(1, std::memory_order_relaxed);
            }
        },
        Qt::DirectConnection);

    auto reportElapsed = std::make_shared<QElapsedTimer>();
    reportElapsed->start();
    auto* reportTimer = new QTimer(&app);
    reportTimer->setInterval(1000);
    auto settling = std::make_shared<bool>(false);
    QObject::connect(reportTimer, &QTimer::timeout, &app, [root, metrics, deliveryMetrics, reportElapsed, settling]() {
        const auto elapsedMilliseconds = reportElapsed->restart();
        const auto presentedFrames = metrics->presentedFrames.exchange(0, std::memory_order_relaxed);
        const auto accumulatedNanoseconds = metrics->accumulatedIntervalNanoseconds.exchange(0, std::memory_order_relaxed);
        const auto intervalSamples = metrics->intervalSamples.exchange(0, std::memory_order_relaxed);
        const auto deliverySnapshot = deliveryMetrics->takeSnapshot();
        // Keeps the previous values through loading and one interval after it, while the first
        // frames of the new data still create their GPU buffers.
        if (deliverySnapshot.loading) {
            *settling = true;
            return;
        }
        if (std::exchange(*settling, false)) {
            return;
        }

        const auto elapsedSeconds = elapsedMilliseconds > 0 ? static_cast<double>(elapsedMilliseconds) / 1000.0 : 1.0;
        const auto displayFps = qRound(presentedFrames / elapsedSeconds);
        const auto dataUpdateRate = qRound(static_cast<double>(deliverySnapshot.appliedBatches) / elapsedSeconds);
        const auto longestDataGapMs = static_cast<double>(deliverySnapshot.longestDataGapNanoseconds) / 1'000'000.0;
        const auto dataCopyMs = deliverySnapshot.copiedBatches > 0
            ? static_cast<double>(deliverySnapshot.copyNanoseconds) / (static_cast<double>(deliverySnapshot.copiedBatches) * 1'000'000.0)
            : 0.0;
        root->setProperty("fps", displayFps);
        root->setProperty("averageFrameTimeMs", intervalSamples > 0 ? static_cast<double>(accumulatedNanoseconds) / (intervalSamples * 1'000'000.0) : 0.0);
        root->setProperty("updateRate", dataUpdateRate);
        root->setProperty("longestDataGapMs", longestDataGapMs);
        root->setProperty("dataCopyMs", dataCopyMs);
    });
    reportTimer->start();
}

} // namespace

int main(int argc, char* argv[])
{
    QLocale::setDefault(QLocale::English);
    QAccelPlotExample::configureGraphicsApi();
    const auto arguments = commandLineArguments(argc, argv);
    const auto displayOptions = QAccelPlotExample::parseDisplayOptions(arguments);
    if (!displayOptions.error.isEmpty()) {
        std::fprintf(stderr, "%s\n", qPrintable(displayOptions.error));
        return 1;
    }
    const auto screenshotMode = arguments.contains(QStringLiteral("--screenshot"));
    setDefaultVsync(displayOptions.vsync);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QAccelPlotExample::setupEngineFailureHandler(app, engine);

    const auto initialProperties = QVariantMap{{QStringLiteral("metricsEnabled"), !screenshotMode}, {QStringLiteral("vsync"), displayOptions.vsync}};
    engine.setInitialProperties(initialProperties);
    engine.load(QUrl(QStringLiteral("qrc:/app/qml/main.qml")));
    auto* root = engine.rootObjects().value(0);
    auto* window = qobject_cast<QQuickWindow*>(root);

    if (window) {
        // Owned by the window.
        new QAccelPlotExample::DisplayController(window, root);
        auto deliveryMetrics = std::make_shared<DataDeliveryMetrics>();
        // Owned by the window, which stops the workers when it is destroyed.
        new QAccelPlotExample::ShowcaseController(window, root, deliveryMetrics, screenshotMode);
        if (!screenshotMode) {
            setupPerformanceMetrics(app, window, root, std::make_shared<FrameMetrics>(), deliveryMetrics);
        }
    }
    QAccelPlotExample::setupScreenshotHandler(app, engine);

    return QGuiApplication::exec();
}
