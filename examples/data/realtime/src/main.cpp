//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "ExampleUtils.hpp"

#include <QAccelPlot/series/LineCurve.hpp>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickWindow>

#include <cmath>
#include <cstdlib>
#include <vector>

namespace {

constexpr auto kDataPointsPerSecond = 200;
// The curve starts with this much history, a full span of the X axis.
constexpr auto kHistorySeconds = 20.0;
constexpr auto kPi = 3.14159265358979323846;

double vibrationAt(const double time)
{
    const auto amplitudeModulation = 1.0 + 0.12 * std::sin(2.0 * kPi * 0.11 * time);
    const auto base = amplitudeModulation * 0.72 * std::sin(2.0 * kPi * 0.9 * time);
    const auto harmonic = 0.16 * std::sin(2.0 * kPi * 3.1 * time + 0.4);
    const auto cycles = time / 4.0;
    const auto phase = cycles - std::floor(cycles);
    const auto impactPosition = (phase - 0.82) / 0.045;
    const auto impact = 0.95 * std::exp(-(impactPosition * impactPosition));
    return base + harmonic + impact;
}

// Feeds a curve with the data points of a simulated sensor.
class VibrationSensor {
public:
    explicit VibrationSensor(QAccelPlot::LineCurve& curve)
        : curve_(curve)
    {
    }

    // Appends only the data points measured since the last call. The curve keeps the older ones.
    void appendUntil(const double time)
    {
        auto points = std::vector<double>{};
        while (nextTime() <= time) {
            points.insert(points.end(), {nextTime(), vibrationAt(nextTime())});
            ++pointCount_;
        }
        curve_.appendData(points, static_cast<int>(points.size() / 2));
    }

private:
    double nextTime() const
    {
        return static_cast<double>(pointCount_) / kDataPointsPerSecond;
    }

    QAccelPlot::LineCurve& curve_;
    long long pointCount_{0};
};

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
    auto* curve = window ? window->findChild<QAccelPlot::LineCurve*>(QStringLiteral("vibrationCurve")) : nullptr;
    if (!curve) {
        return EXIT_FAILURE;
    }

    auto sensor = VibrationSensor{*curve};
    sensor.appendUntil(kHistorySeconds);

    auto clock = QElapsedTimer{};
    clock.start();
    // A screenshot shows only the history, so that it is the same every time.
    if (!QCoreApplication::arguments().contains(QStringLiteral("--screenshot"))) {
        // Runs on the UI thread before each frame, so the frame shows the new data points.
        QObject::connect(window, &QQuickWindow::afterAnimating, curve, [&sensor, &clock, window]() {
            sensor.appendUntil(kHistorySeconds + static_cast<double>(clock.elapsed()) / 1000.0);
            window->update();
        });
    }

    QAccelPlotExample::setupScreenshotHandler(app, engine);
    return QGuiApplication::exec();
}
