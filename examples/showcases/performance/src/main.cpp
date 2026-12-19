//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkOptions.hpp"
#include "BenchmarkRunner.hpp"
#include "Clocks.hpp"
#include "DisplayController.hpp"
#include "DisplayOptions.hpp"
#include "ExampleUtils.hpp"
#include "FrameMetricsRecorder.hpp"
#include "FrameMetricsReporter.hpp"
#include "ShowcaseController.hpp"

#include <QGuiApplication>
#include <QLocale>
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QStringList>
#include <QSurfaceFormat>

#include <algorithm>
#include <cstdio>
#include <iterator>
#include <memory>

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
    const auto benchmark = QAccelPlotExample::parseBenchmarkArguments(arguments, displayOptions.vsync);
    if (!benchmark.error.isEmpty()) {
        std::fprintf(stderr, "%s\n", qPrintable(benchmark.error));
        return 1;
    }
    const auto screenshotMode = arguments.contains(QStringLiteral("--screenshot"));
    setDefaultVsync(displayOptions.vsync);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QAccelPlotExample::setupEngineFailureHandler(app, engine);

    const auto initialProperties = QVariantMap{{QStringLiteral("metricsEnabled"), !screenshotMode}, {QStringLiteral("vsync"), displayOptions.vsync},
        {QStringLiteral("stripLength"), static_cast<int>(QAccelPlotExample::FrameMetricsRecorder::kStripLength)}};
    engine.setInitialProperties(initialProperties);
    engine.load(QUrl(QStringLiteral("qrc:/app/qml/main.qml")));
    auto* root = engine.rootObjects().value(0);
    auto* window = qobject_cast<QQuickWindow*>(root);

    QAccelPlotExample::DisplayController* display = nullptr;
    QAccelPlotExample::FrameMetricsReporter* reporter = nullptr;
    if (window) {
        // Owned by the window.
        display = new QAccelPlotExample::DisplayController(window, root);
        auto recorder
            = std::make_shared<QAccelPlotExample::FrameMetricsRecorder>(QAccelPlotExample::steadyNanoseconds(), QAccelPlotExample::processCpuNanoseconds());
        // Owned by the window, which stops the workers when it is destroyed.
        auto* showcase = new QAccelPlotExample::ShowcaseController(window, root, recorder, screenshotMode);
        if (!screenshotMode) {
            // Owned by the window.
            reporter = new QAccelPlotExample::FrameMetricsReporter(window, root, showcase, display, recorder);
        }
    }
    QAccelPlotExample::setupScreenshotHandler(app, engine);
    if (benchmark.options && reporter) {
        // Owned by the window. Created after --page selected the page and before the first frame.
        new QAccelPlotExample::BenchmarkRunner(window, root, reporter, display, *benchmark.options);
    }

    return QGuiApplication::exec();
}
