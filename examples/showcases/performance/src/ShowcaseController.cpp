//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "ShowcaseController.hpp"

#include "BarSeriesFeed.hpp"
#include "Clocks.hpp"
#include "HeatmapSeriesFeed.hpp"
#include "LineCurveFeed.hpp"
#include "PointCloudFeed.hpp"
#include "RectangleSeriesFeed.hpp"

#include <QAccelPlot/series/BarSeries.hpp>
#include <QAccelPlot/series/HeatmapSeries.hpp>
#include <QAccelPlot/series/LineCurve.hpp>
#include <QAccelPlot/series/PointCloud.hpp>
#include <QAccelPlot/series/RectangleSeries.hpp>

#include <QQuickWindow>
#include <QString>

#include <cstddef>
#include <utility>

namespace QAccelPlotExample {

ShowcaseController::ShowcaseController(QQuickWindow* window, QObject* root, std::shared_ptr<FrameMetricsRecorder> recorder, const bool screenshotMode)
    : QObject(window)
    , root_(root)
    , recorder_(std::move(recorder))
    , feeders_{std::make_unique<SeriesFeeder<LineCurveFeed>>(root, recorder_, screenshotMode),
          std::make_unique<SeriesFeeder<PointCloudFeed>>(root, recorder_, screenshotMode),
          std::make_unique<SeriesFeeder<RectangleSeriesFeed>>(root, recorder_, screenshotMode),
          std::make_unique<SeriesFeeder<BarSeriesFeed>>(root, recorder_, screenshotMode),
          std::make_unique<SeriesFeeder<HeatmapSeriesFeed>>(root, recorder_, screenshotMode)}
    , screenshotMode_(screenshotMode)
{
    elapsed_.start();
    // The first page loads from startup, so its first data counts as a cold cost too.
    recorder_->loadingStarted(steadyNanoseconds());
    // Pulls at most one batch per frame, so the worker never builds datasets the display cannot show.
    connect(window, &QQuickWindow::afterAnimating, this, &ShowcaseController::onFrame);
}

ShowcaseController::~ShowcaseController() = default;

std::uint64_t ShowcaseController::appliedSequence() const noexcept
{
    return appliedSequence_.load(std::memory_order_acquire);
}

void ShowcaseController::onFrame()
{
    const auto timeSeconds = screenshotMode_ ? 0.0 : static_cast<double>(elapsed_.elapsed()) / 1000.0;
    const auto page = requestedPage();
    if (page != activePage_) {
        activatePage(page, timeSeconds);
    }
    // Read before the update, so loading starts on the first frame after a settings change and
    // the frame that first draws the new data still counts as loading.
    setLoading(activePage_ && feeder(*activePage_).isLoading());
    if (activePage_ && feeder(*activePage_).update(timeSeconds)) {
        // Numbered after the series took the data, so a frame synchronized later shows it.
        const auto sequence = appliedSequence_.load(std::memory_order_relaxed) + 1;
        appliedSequence_.store(sequence, std::memory_order_release);
        recorder_->datasetApplied(sequence, steadyNanoseconds());
    }
}

std::optional<ShowcaseController::Page> ShowcaseController::requestedPage() const
{
    const auto name = root_->property("activePage").toString();
    if (name == QLatin1String("lineCurve")) {
        return Page::LineCurve;
    }
    if (name == QLatin1String("pointCloud")) {
        return Page::PointCloud;
    }
    if (name == QLatin1String("rectangleSeries")) {
        return Page::RectangleSeries;
    }
    if (name == QLatin1String("barSeries")) {
        return Page::BarSeries;
    }
    if (name == QLatin1String("heatmapSeries")) {
        return Page::HeatmapSeries;
    }
    return std::nullopt;
}

void ShowcaseController::activatePage(const std::optional<Page> page, const double timeSeconds)
{
    if (activePage_) {
        feeder(*activePage_).stop();
    }
    activePage_ = page;
    if (activePage_) {
        feeder(*activePage_).start(timeSeconds);
    }
}

void ShowcaseController::setLoading(const bool loading)
{
    if (loading == loading_) {
        return;
    }
    loading_ = loading;
    if (loading) {
        recorder_->loadingStarted(steadyNanoseconds());
    } else {
        recorder_->loadingEnded(steadyNanoseconds());
    }
    root_->setProperty("loading", loading);
}

PageFeeder& ShowcaseController::feeder(const Page page)
{
    return *feeders_[static_cast<std::size_t>(page)];
}

} // namespace QAccelPlotExample
