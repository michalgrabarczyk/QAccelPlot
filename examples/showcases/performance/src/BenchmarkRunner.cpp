//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkRunner.hpp"

#include "Clocks.hpp"
#include "DisplayController.hpp"
#include "ExampleUtils.hpp"
#include "FrameMetricsReporter.hpp"
#include "SnapshotMetrics.hpp"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QQmlProperty>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QVariant>
#include <QVariantList>
#include <QtGlobal>

#include <cmath>
#include <cstdio>
#include <utility>
#include <vector>

namespace QAccelPlotExample {
namespace {

// Returns seconds as steady-clock nanoseconds.
std::int64_t nanoseconds(const double seconds)
{
    return std::llround(seconds * 1e9);
}

// Prints one line of progress or error to stderr, which a terminal shows even for this GUI application.
void printLine(const QString& line)
{
    std::fprintf(stderr, "%s\n", qPrintable(line));
    std::fflush(stderr);
}

// Returns nanoseconds as milliseconds with one decimal, or "n/a" when unset.
QString millisecondsText(const std::optional<std::int64_t> nanoseconds)
{
    return nanoseconds ? QString::number(toMilliseconds(*nanoseconds), 'f', 1) + QStringLiteral(" ms") : QStringLiteral("n/a");
}

} // namespace

BenchmarkRunner::BenchmarkRunner(
    QQuickWindow* window, QObject* root, const FrameMetricsReporter* reporter, const DisplayController* display, BenchmarkOptions options)
    : QObject(window)
    , window_(window)
    , root_(root)
    , display_(display)
    , options_(std::move(options))
    , collector_(nanoseconds(options_.warmUpSeconds), nanoseconds(options_.runSeconds))
{
    loadingTimeout_.setSingleShot(true);
    loadingTimeout_.setInterval(kLoadingTimeoutSeconds * 1000);
    connect(&loadingTimeout_, &QTimer::timeout, this,
        [this]() { fail(QStringLiteral("The page did not finish loading within %1 s.").arg(kLoadingTimeoutSeconds)); });
    connect(reporter, &FrameMetricsReporter::snapshotTaken, this, &BenchmarkRunner::onSnapshot);
    QQmlProperty(root_, QStringLiteral("loading")).connectNotifySignal(this, SLOT(onLoadingChanged()));

    if (!applySettings()) {
        return;
    }
    if (options_.ramp) {
        auto presets = std::vector<std::int64_t>{};
        const auto maximum = settings_->property("maximumCount").toLongLong();
        for (const auto& preset : settings_->property("countPresets").toList()) {
            if (preset.toLongLong() <= maximum) {
                presets.push_back(preset.toLongLong());
            }
        }
        ramp_.emplace(std::move(presets), display_->refreshPeriodNanoseconds());
    }
    const auto count = ramp_ ? ramp_->nextCount() : std::optional{options_.recordCount.value_or(pageCount())};
    if (!count) {
        fail(QStringLiteral("The page has no count presets to ramp through."));
        return;
    }
    startStep(*count);
}

void BenchmarkRunner::onLoadingChanged()
{
    if (loading()) {
        awaitingLoadingStart_ = false;
        collector_.loadingStarted();
        loadingTimeout_.start();
    } else if (!awaitingLoadingStart_) {
        collector_.loadingEnded(steadyNanoseconds());
        loadingTimeout_.stop();
    }
}

bool BenchmarkRunner::applySettings()
{
    settings_ = root_->property("activeSettings").value<QObject*>();
    if (!settings_) {
        fail(QStringLiteral("The window shows no benchmark page."));
        return false;
    }
    if (options_.recordCount && *options_.recordCount > settings_->property("maximumCount").toLongLong()) {
        fail(QStringLiteral("--count %1 exceeds the page's maximum of %2.").arg(*options_.recordCount).arg(settings_->property("maximumCount").toLongLong()));
        return false;
    }
    if (options_.seriesCount) {
        settings_->setProperty("seriesCount", *options_.seriesCount);
    }
    if (options_.ingestion) {
        settings_->setProperty("ingestion", *options_.ingestion);
    }
    return true;
}

void BenchmarkRunner::startStep(const std::int64_t recordCount)
{
    // The showcase notices a changed count on its next frame, so loading has not started yet.
    const auto changed = pageCount() != recordCount;
    settings_->setProperty("count", QVariant::fromValue(recordCount));
    collector_ = BenchmarkCollector(nanoseconds(options_.warmUpSeconds), nanoseconds(options_.runSeconds));
    awaitingLoadingStart_ = changed && !loading();
    if (!awaitingLoadingStart_ && !loading()) {
        collector_.loadingEnded(steadyNanoseconds());
        return;
    }
    loadingTimeout_.start();
}

void BenchmarkRunner::onSnapshot(const FrameMetricsRecorder::Snapshot& snapshot)
{
    if (done_) {
        return;
    }
    collector_.snapshotTaken(snapshot, steadyNanoseconds());
    if (collector_.finished()) {
        finishStep();
    }
}

void BenchmarkRunner::finishStep()
{
    if (!ramp_) {
        const auto report = buildBenchmarkReport(run(), collector_.snapshots());
        const auto summary = report.value(QStringLiteral("summary")).toObject();
        writeReport(report,
            QStringLiteral("FPS %1, frame p95 %2 ms")
                .arg(summary.value(QStringLiteral("fps")).toDouble(), 0, 'f', 1)
                .arg(summary.value(QStringLiteral("frameP95Ms")).toDouble(), 0, 'f', 1));
        return;
    }
    ramp_->finishStep(collector_.snapshots());
    const auto& step = ramp_->steps().back();
    printLine(QStringLiteral("Ramp: %1 records, frame p95 %2, %3")
            .arg(step.recordCount)
            .arg(millisecondsText(step.frameP95Nanoseconds), step.passed ? QStringLiteral("passed") : QStringLiteral("failed")));
    if (const auto next = ramp_->nextCount()) {
        startStep(*next);
        return;
    }
    const auto largest = ramp_->largestPassingCount();
    writeReport(buildRampReport(run(), *ramp_), largest ? QStringLiteral("largest passing count %1").arg(*largest) : QStringLiteral("no preset passed"));
}

bool BenchmarkRunner::loading() const
{
    return root_->property("loading").toBool();
}

std::int64_t BenchmarkRunner::pageCount() const
{
    return settings_->property("count").toLongLong();
}

BenchmarkRun BenchmarkRunner::run() const
{
    auto run = BenchmarkRun{};
    run.page = root_->property("activePage").toString();
    run.recordCount = pageCount();
    run.seriesCount = settings_->property("seriesCount").toInt();
    run.ingestion = settings_->property("ingestion").toString();
    run.vsync = display_->vsync();
    run.warmUpSeconds = options_.warmUpSeconds;
    run.runSeconds = options_.runSeconds;
    run.qtVersion = QString::fromLatin1(qVersion());
    run.graphicsBackend = graphicsApiName(window_->rendererInterface()->graphicsApi());
    run.refreshRateHz = 1e9 / static_cast<double>(display_->refreshPeriodNanoseconds());
    return run;
}

void BenchmarkRunner::writeReport(const QJsonObject& report, const QString& result)
{
    done_ = true;
    const auto info = QFileInfo(options_.outputPath);
    auto file = QFile(info.absoluteFilePath());
    if (!QDir().mkpath(info.absolutePath()) || !file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        fail(QStringLiteral("Unable to write the benchmark report to %1.").arg(info.absoluteFilePath()));
        return;
    }
    file.write(QJsonDocument(report).toJson(QJsonDocument::Indented));
    file.close();
    printLine(QStringLiteral("Benchmark: %1. Report: %2").arg(result, info.absoluteFilePath()));
    QCoreApplication::exit(0);
}

void BenchmarkRunner::fail(const QString& message)
{
    done_ = true;
    loadingTimeout_.stop();
    printLine(QStringLiteral("Benchmark failed: %1").arg(message));
    // Before the event loop runs, a direct exit() would be ignored.
    QMetaObject::invokeMethod(QCoreApplication::instance(), []() { QCoreApplication::exit(1); }, Qt::QueuedConnection);
}

} // namespace QAccelPlotExample
