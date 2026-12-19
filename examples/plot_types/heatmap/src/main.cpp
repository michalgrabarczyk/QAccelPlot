//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "ExampleUtils.hpp"
#include "VisibleHistogram.hpp"

#include <QAccelPlot/series/BarSeries.hpp>
#include <QAccelPlot/series/HeatmapSeries.hpp>

#include <QDebug>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <utility>
#include <vector>

namespace {

constexpr auto kColumns = 400;
constexpr auto kRows = 300;
// The grid edges, matching xMin, xMax, yMin, and yMax in InterferencePage.qml.
constexpr auto kXMin = -10.0;
constexpr auto kXMax = 10.0;
constexpr auto kYMin = -7.5;
constexpr auto kYMax = 7.5;

constexpr auto kWavelength = 1.6;
constexpr auto kSourceX = 3.0;
constexpr auto kHistogramBins = 64;

// Amplitude at (x, y) of a circular wave from a source at (sourceX, 0). A 2D wave decays with the
// square root of the distance.
double wave(const double x, const double y, const double sourceX)
{
    constexpr auto kTwoPi = 6.283185307179586;
    const auto distance = std::hypot(x - sourceX, y);
    return std::cos(kTwoPi * distance / kWavelength) / std::sqrt(1.0 + distance);
}

// Two in-phase sources at x = ±kSourceX, sampled at the center of each cell, row 0 at kYMin.
std::vector<float> interferencePattern()
{
    auto values = std::vector<float>{};
    values.reserve(static_cast<std::size_t>(kColumns) * kRows);
    const auto cellWidth = (kXMax - kXMin) / kColumns;
    const auto cellHeight = (kYMax - kYMin) / kRows;
    for (auto row = 0; row < kRows; ++row) {
        const auto y = kYMin + (row + 0.5) * cellHeight;
        for (auto column = 0; column < kColumns; ++column) {
            const auto x = kXMin + (column + 0.5) * cellWidth;
            values.push_back(static_cast<float>(wave(x, y, -kSourceX) + wave(x, y, kSourceX)));
        }
    }
    return values;
}

constexpr auto kSweepColumns = 240;
constexpr auto kSweepRows = 180;
// The grid edges, matching LogBinsPage.qml.
constexpr auto kDuration = 10.0;
constexpr auto kLowestFrequency = 20.0;
constexpr auto kHighestFrequency = 20000.0;

// Level in dB of a bin centered at frequency, with a constant-Q response a twelfth of an octave
// wide, for a tone at toneFrequency with its second and third harmonics.
double binLevel(const double frequency, const double toneFrequency)
{
    constexpr auto kBandwidthOctaves = 1.0 / 12.0;
    constexpr auto kNoiseFloor = 1e-4; // -80 dB
    auto amplitude = kNoiseFloor;
    for (auto harmonic = 1; harmonic <= 3; ++harmonic) {
        const auto octaves = std::log2(frequency / (harmonic * toneFrequency)) / kBandwidthOctaves;
        amplitude += std::exp(-0.5 * octaves * octaves) / (harmonic * harmonic);
    }
    return 20.0 * std::log10(amplitude);
}

// An exponential sweep from 50 Hz to 5 kHz in bins of equal frequency ratio, row 0 at
// kLowestFrequency. Each bin is sampled at its time center and geometric frequency center.
std::vector<float> frequencySweep()
{
    auto values = std::vector<float>{};
    values.reserve(static_cast<std::size_t>(kSweepColumns) * kSweepRows);
    for (auto row = 0; row < kSweepRows; ++row) {
        const auto frequency = kLowestFrequency * std::pow(kHighestFrequency / kLowestFrequency, (row + 0.5) / kSweepRows);
        for (auto column = 0; column < kSweepColumns; ++column) {
            const auto time = kDuration * (column + 0.5) / kSweepColumns;
            values.push_back(static_cast<float>(binLevel(frequency, 50.0 * std::pow(100.0, time / kDuration))));
        }
    }
    return values;
}

constexpr auto kScanColumns = 512;
constexpr auto kScanRows = 256;
// The scan size in micrometers, matching MicroscopePage.qml. Pixels are square: 4 / 512 = 2 / 256.
constexpr auto kScanWidth = 4.0;
constexpr auto kScanHeight = 2.0;
constexpr auto kParticleCount = 70;

// A uniform value in [0, 1) from a 64-bit linear congruential generator, the same on every platform.
double nextUniform(std::uint64_t& state)
{
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<double>(state >> 11U) * (1.0 / 9007199254740992.0);
}

struct Particle {
    double x{};
    double y{};
    double radius{};
    double height{};
};

// Round particles at random positions on the scan, taller when wider.
std::vector<Particle> particles()
{
    auto state = std::uint64_t{2026};
    auto result = std::vector<Particle>{};
    result.reserve(kParticleCount);
    for (auto index = 0; index < kParticleCount; ++index) {
        const auto x = kScanWidth * nextUniform(state);
        const auto y = kScanHeight * nextUniform(state);
        const auto radius = 0.04 + 0.08 * nextUniform(state);
        result.push_back({x, y, radius, 100.0 * radius + 3.0 * nextUniform(state)});
    }
    return result;
}

// Sets NaN where the probe lost the surface: a few stretches of consecutive scan lines, each
// starting and ending at random columns.
void markFailedPixels(std::vector<float>& values)
{
    constexpr auto kDropoutCount = 4;
    auto state = std::uint64_t{58};
    for (auto dropout = 0; dropout < kDropoutCount; ++dropout) {
        const auto firstRow = static_cast<int>((kScanRows - 4) * nextUniform(state));
        const auto rowCount = 2 + static_cast<int>(3 * nextUniform(state));
        const auto firstColumn = static_cast<int>((kScanColumns - 120) * nextUniform(state));
        const auto columnCount = 40 + static_cast<int>(80 * nextUniform(state));
        for (auto row = firstRow; row < std::min(firstRow + rowCount, kScanRows); ++row) {
            const auto rowStart = values.begin() + static_cast<std::ptrdiff_t>(row) * kScanColumns;
            std::fill_n(rowStart + firstColumn, columnCount, std::numeric_limits<float>::quiet_NaN());
        }
    }
}

// Height in nm of a scanning probe image: round particles on a substrate with an atomic step,
// gentle roughness, a little noise, an offset per scan line, and NaN where a measurement failed.
// Row 0 is at y = 0.
std::vector<float> microscopeScan()
{
    constexpr auto kHalfPi = 1.5707963267948966;
    constexpr auto kStepHeight = 3.0;
    const auto scatteredParticles = particles();
    auto noise = std::uint64_t{7};
    auto values = std::vector<float>{};
    values.reserve(static_cast<std::size_t>(kScanColumns) * kScanRows);
    const auto pixelSize = kScanWidth / kScanColumns;
    for (auto row = 0; row < kScanRows; ++row) {
        const auto y = (row + 0.5) * pixelSize;
        const auto lineOffset = 0.6 * (nextUniform(noise) - 0.5);
        for (auto column = 0; column < kScanColumns; ++column) {
            const auto x = (column + 0.5) * pixelSize;
            const auto substrate = (x + 0.6 * y > 2.2 ? kStepHeight : 0.0) + 0.8 * std::sin(2.1 * x + 1.3 * y) + 0.5 * std::cos(3.7 * y - 0.9 * x) + lineOffset
                + 0.4 * nextUniform(noise);
            auto particleHeight = 0.0;
            for (const auto& particle : scatteredParticles) {
                const auto distance = std::hypot(x - particle.x, y - particle.y);
                if (distance < particle.radius) {
                    const auto profile = std::cos(kHalfPi * distance / particle.radius);
                    particleHeight = std::max(particleHeight, particle.height * profile * profile);
                }
            }
            values.push_back(static_cast<float>(substrate + 2.0 + particleHeight));
        }
    }
    markFailedPixels(values);
    return values;
}

} // namespace

int main(int argc, char* argv[])
{
    QLocale::setDefault(QLocale::English);
    QAccelPlotExample::configureGraphicsApi();

    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;
    QAccelPlotExample::setupEngineFailureHandler(app, engine);

    engine.load(QUrl(QStringLiteral("qrc:/app/qml/main.qml")));
    auto* root = engine.rootObjects().value(0);
    auto* interference = root ? root->findChild<QAccelPlot::HeatmapSeries*>(QStringLiteral("interferenceHeatmap")) : nullptr;
    auto* logBins = root ? root->findChild<QAccelPlot::HeatmapSeries*>(QStringLiteral("logBinsHeatmap")) : nullptr;
    auto* microscope = root ? root->findChild<QAccelPlot::HeatmapSeries*>(QStringLiteral("microscopeHeatmap")) : nullptr;
    auto* amplitudeHistogram = root ? root->findChild<QAccelPlot::BarSeries*>(QStringLiteral("amplitudeHistogram")) : nullptr;
    if (!interference || !logBins || !microscope || !amplitudeHistogram) {
        qCritical() << "Unable to find the heatmaps and the histogram";
        return EXIT_FAILURE;
    }
    auto pattern = interferencePattern();
    interference->setValuesF(std::vector<float>(pattern), kColumns, kRows);
    logBins->setValuesF(frequencySweep(), kSweepColumns, kSweepRows);
    microscope->setValuesF(microscopeScan(), kScanColumns, kScanRows);
    auto histogram = QAccelPlotExample::VisibleHistogram{interference, amplitudeHistogram, std::move(pattern), kHistogramBins};

    QAccelPlotExample::setupScreenshotHandler(app, engine);
    return QGuiApplication::exec();
}
