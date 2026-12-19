//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "FrameMetricsRecorder.hpp"
#include "SeriesFeeder.hpp"

#include <QElapsedTimer>
#include <QObject>

#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <optional>

class QQuickWindow;

namespace QAccelPlotExample {

/// \brief Feeds the visible showcase page, one batch per frame.
///
/// Reads \c activePage and the per-page settings objects from the QML root. Only the active
/// page's feeder runs; switching pages stops the previous one. Sets the root's \c loading
/// property while the page waits for data generated for its current settings. Reports every
/// applied dataset and loading to a \c FrameMetricsRecorder.
class ShowcaseController final : public QObject {
public:
    /// \brief Showcase pages, each fed by its own feeder.
    enum class Page { LineCurve, PointCloud, RectangleSeries, BarSeries, HeatmapSeries };

    /// \brief Connects to \a window's frames and looks up the pages below \a root.
    ///
    /// In \a screenshotMode every page replays one still frame generated at time zero.
    ShowcaseController(QQuickWindow* window, QObject* root, std::shared_ptr<FrameMetricsRecorder> recorder, bool screenshotMode);
    ~ShowcaseController() override;

    /// \brief Returns the sequence number of the dataset applied last, or 0 before the first.
    ///
    /// Datasets are numbered 1, 2, 3, and so on. Any thread may call it.
    std::uint64_t appliedSequence() const noexcept;

private:
    void onFrame();
    std::optional<Page> requestedPage() const;
    void activatePage(std::optional<Page> page, double timeSeconds);
    void setLoading(bool loading);
    PageFeeder& feeder(Page page);

    QObject* root_;
    std::shared_ptr<FrameMetricsRecorder> recorder_;
    std::array<std::unique_ptr<PageFeeder>, 5> feeders_;
    std::optional<Page> activePage_;
    QElapsedTimer elapsed_;
    bool screenshotMode_;
    bool loading_{true};
    std::atomic<std::uint64_t> appliedSequence_{0};
};

} // namespace QAccelPlotExample
