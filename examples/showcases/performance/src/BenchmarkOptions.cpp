//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkOptions.hpp"

#include <QLatin1String>

#include <algorithm>
#include <array>
#include <cmath>

namespace QAccelPlotExample {
namespace {

const auto kBenchmark = QStringLiteral("--benchmark");
const auto kCount = QStringLiteral("--count");
const auto kSeries = QStringLiteral("--series");
const auto kIngestion = QStringLiteral("--ingestion");
const auto kWarmUpSeconds = QStringLiteral("--warm-up-seconds");
const auto kRunSeconds = QStringLiteral("--run-seconds");
const auto kRamp = QStringLiteral("--ramp");

// Names the page settings accept; see ingestionFromName() in Ingestion.cpp.
constexpr auto kIngestionNames = std::array{"floatMove", "floatCopy", "doubleMove", "floatPost"};

// Returns the value of "--name value" or "--name=value", or nothing when the option is absent.
std::optional<QString> optionValue(const QStringList& arguments, const QString& name)
{
    const auto prefix = name + QLatin1Char('=');
    for (auto i = 1; i < arguments.size(); ++i) {
        const auto& argument = arguments.at(i);
        if (argument.startsWith(prefix)) {
            return argument.mid(prefix.size());
        }
        if (argument == name) {
            return i + 1 < arguments.size() ? arguments.at(i + 1) : QString();
        }
    }
    return std::nullopt;
}

// Returns true when arguments hold the option name, with or without a value.
bool hasOption(const QStringList& arguments, const QString& name)
{
    return optionValue(arguments, name).has_value();
}

// Returns the error for a value of name that is not a whole number of at least 1.
QString wholeNumberError(const QString& name, const QString& text)
{
    return QStringLiteral("%1 requires a whole number of at least 1, got '%2'.").arg(name, text);
}

// Reads the record count, series count, and ingestion API into options; returns an error or an empty string.
QString readPageSettings(const QStringList& arguments, BenchmarkOptions& options)
{
    auto valid = false;
    if (const auto text = optionValue(arguments, kCount)) {
        const auto count = text->toLongLong(&valid);
        if (!valid || count < 1) {
            return wholeNumberError(kCount, *text);
        }
        options.recordCount = count;
    }
    if (const auto text = optionValue(arguments, kSeries)) {
        const auto series = text->toInt(&valid);
        if (!valid || series < 1) {
            return wholeNumberError(kSeries, *text);
        }
        options.seriesCount = series;
    }
    if (const auto name = optionValue(arguments, kIngestion)) {
        const auto known = std::any_of(kIngestionNames.begin(), kIngestionNames.end(), [&name](const char* known) { return *name == QLatin1String(known); });
        if (!known) {
            return QStringLiteral("Unknown ingestion API '%1'. Known: floatMove, floatCopy, doubleMove, floatPost.").arg(*name);
        }
        options.ingestion = name;
    }
    return {};
}

// Reads the option name into seconds, which must be finite and above 0, or at least 0 with
// allowZero; returns an error or an empty string.
QString readSeconds(const QStringList& arguments, const QString& name, const bool allowZero, double& seconds)
{
    const auto text = optionValue(arguments, name);
    if (!text) {
        return {};
    }
    auto valid = false;
    const auto value = text->toDouble(&valid);
    if (!valid || !std::isfinite(value) || value < 0.0 || (!allowZero && value == 0.0)) {
        return QStringLiteral("%1 requires a number of seconds %2, got '%3'.")
            .arg(name, allowZero ? QStringLiteral("of at least 0") : QStringLiteral("above 0"), *text);
    }
    seconds = value;
    return {};
}

// Returns why options cannot run with vsync, or an empty string.
QString rampError(const BenchmarkOptions& options, const bool vsync)
{
    if (!options.ramp) {
        return {};
    }
    if (!vsync) {
        return QStringLiteral("--ramp measures frames against the refresh period and requires vsync; remove --vsync=off.");
    }
    if (options.recordCount) {
        return QStringLiteral("--ramp steps through the page's count presets and takes no --count.");
    }
    return {};
}

// Returns the benchmark options found without --benchmark, which they need.
QStringList optionsWithoutBenchmark(const QStringList& arguments)
{
    auto found = QStringList{};
    for (const auto& name : {kCount, kSeries, kIngestion, kWarmUpSeconds, kRunSeconds, kRamp}) {
        if (hasOption(arguments, name)) {
            found.append(name);
        }
    }
    return found;
}

// Returns the error for arguments, which hold --benchmark with outputPath.
QString readOptions(const QStringList& arguments, const QString& outputPath, const bool vsync, BenchmarkOptions& options)
{
    if (outputPath.isEmpty() || outputPath.startsWith(QLatin1String("--"))) {
        return QStringLiteral("--benchmark requires the path of the JSON report.");
    }
    if (arguments.contains(QStringLiteral("--screenshot"))) {
        return QStringLiteral("--benchmark cannot run with --screenshot.");
    }
    options.outputPath = outputPath;
    options.ramp = arguments.contains(kRamp);
    auto error = readPageSettings(arguments, options);
    if (error.isEmpty()) {
        error = readSeconds(arguments, kWarmUpSeconds, true, options.warmUpSeconds);
    }
    if (error.isEmpty()) {
        error = readSeconds(arguments, kRunSeconds, false, options.runSeconds);
    }
    return error.isEmpty() ? rampError(options, vsync) : error;
}

} // namespace

BenchmarkArguments parseBenchmarkArguments(const QStringList& arguments, const bool vsync)
{
    auto result = BenchmarkArguments{};
    const auto outputPath = optionValue(arguments, kBenchmark);
    if (!outputPath) {
        if (const auto stray = optionsWithoutBenchmark(arguments); !stray.isEmpty()) {
            result.error = QStringLiteral("%1 requires --benchmark <report.json>.").arg(stray.join(QStringLiteral(", ")));
        }
        return result;
    }
    auto options = BenchmarkOptions{};
    result.error = readOptions(arguments, *outputPath, vsync, options);
    if (result.error.isEmpty()) {
        result.options = options;
    }
    return result;
}

} // namespace QAccelPlotExample
