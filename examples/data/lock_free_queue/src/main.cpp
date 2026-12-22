//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "ExampleUtils.hpp"
#include "SimulatedDevice.hpp"

#include <QAccelPlot/series/LineCurve.hpp>

#include <QCoreApplication>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QTimer>

#include <chrono>
#include <cstdlib>
#include <memory>

namespace {

// Half a second of samples. The queue overflows when the UI thread is busy for longer.
constexpr auto kQueueCapacity = QAccelPlotExample::SimulatedDevice::kSampleRate / 2;
constexpr auto kValuesPerSample = 2;
// The curve starts with this much history, a full span of the X axis.
constexpr auto kHistorySeconds = 2;
constexpr auto kRefusedCountInterval = std::chrono::milliseconds{100};

} // namespace

int main(int argc, char* argv[])
{
    QLocale::setDefault(QLocale::English);
    QAccelPlotExample::configureGraphicsApi();

    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;
    QAccelPlotExample::setupEngineFailureHandler(app, engine);
    engine.load(QUrl(QStringLiteral("qrc:/app/qml/main.qml")));

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().value(0));
    auto* curve = window ? window->findChild<QAccelPlot::LineCurve*>(QStringLiteral("signalCurve")) : nullptr;
    if (!curve) {
        return EXIT_FAILURE;
    }

    const auto queue = std::make_shared<QAccelPlotExample::SimulatedDevice::Queue>(kQueueCapacity, kValuesPerSample);
    auto device = QAccelPlotExample::SimulatedDevice{queue};
    constexpr auto kHistoryCount = kHistorySeconds * QAccelPlotExample::SimulatedDevice::kSampleRate;
    curve->appendDataF(device.takeSamples(kHistoryCount), kHistoryCount);
    curve->setInputQueue(queue);

    auto refusedCountTimer = QTimer{};
    QObject::connect(
        &refusedCountTimer, &QTimer::timeout, window, [window, queue]() { window->setProperty("refusedCount", static_cast<int>(queue->refusedCount())); });
    // A screenshot shows only the history, so that it is the same every time.
    if (!QCoreApplication::arguments().contains(QStringLiteral("--screenshot"))) {
        device.start();
        refusedCountTimer.start(kRefusedCountInterval);
    }

    QAccelPlotExample::setupScreenshotHandler(app, engine);
    return QGuiApplication::exec();
}
