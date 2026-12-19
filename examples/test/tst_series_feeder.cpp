//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "DatasetParts.hpp"
#include "FrameMetricsRecorder.hpp"
#include "PageScene.hpp"
#include "SeriesFeeder.hpp"

#include <QAccelPlot/series/LineCurve.hpp>

#include <QElapsedTimer>
#include <QList>
#include <QQuickItem>
#include <QtTest/QtTest>

#include <chrono>
#include <cstddef>
#include <memory>
#include <thread>
#include <vector>

using QAccelPlotExample::CommonOptions;
using QAccelPlotExample::FrameMetricsRecorder;
using QAccelPlotExample::PageScene;
using QAccelPlotExample::SeriesPart;

namespace {

// Generates empty parts, one per series, tagged with the requested count.
struct CountGenerator {
    struct Parameters {
        int count{0};

        friend bool operator==(const Parameters& a, const Parameters& b)
        {
            return a.count == b.count;
        }
    };

    struct Batch {
        std::vector<SeriesPart> parts;

        std::size_t byteSize() const
        {
            return 1;
        }
    };

    void generate(Batch& batch, [[maybe_unused]] const Parameters& parameters, [[maybe_unused]] const double timeSeconds)
    {
        batch.parts.assign(1, SeriesPart{});
    }
};

// Feeds one LineCurve on a page whose settings name only the record count.
struct CountFeed {
    using Generator = CountGenerator;
    using Series = QAccelPlot::LineCurve;

    static constexpr auto kSettingsProperty = "countSettings";
    static constexpr auto kPlotName = "countPlot";

    static CountGenerator::Parameters parameters([[maybe_unused]] const PageScene& scene, const CommonOptions& options)
    {
        return {options.count};
    }

    static void apply([[maybe_unused]] QAccelPlot::LineCurve& curve, [[maybe_unused]] SeriesPart& part, [[maybe_unused]] const CommonOptions& options)
    {
    }
};

using Feeder = QAccelPlotExample::SeriesFeeder<CountFeed>;

// Calls update() until the feeder applies a batch, for at most five seconds.
bool updateUntilApplied(Feeder& feeder)
{
    auto timer = QElapsedTimer{};
    timer.start();
    while (timer.elapsed() < 5000) {
        if (feeder.update(0.0)) {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds{1});
    }
    return false;
}

} // namespace

class SeriesFeederTest : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void loadsUntilDataForTheSettingsIsApplied();
    void loadsFromTheFirstCheckAfterASettingsChange();

private:
    QObject root_;
    QObject* settings_{nullptr};
    QAccelPlot::LineCurve* curve_{nullptr};
};

void SeriesFeederTest::initTestCase()
{
    settings_ = new QObject(&root_);
    settings_->setProperty("count", 1);
    settings_->setProperty("seriesCount", 1);
    settings_->setProperty("ingestion", QStringLiteral("floatMove"));
    settings_->setProperty("hoverEnabled", false);
    root_.setProperty(CountFeed::kSettingsProperty, QVariant::fromValue(settings_));

    auto* plot = new QQuickItem();
    plot->setParent(&root_);
    plot->setObjectName(QLatin1String(CountFeed::kPlotName));
    curve_ = new QAccelPlot::LineCurve(plot);
    plot->setProperty("series", QVariant::fromValue(QList<QAccelPlot::PlotSeries*>{curve_}));
}

void SeriesFeederTest::cleanupTestCase()
{
    settings_ = nullptr;
    curve_ = nullptr;
}

void SeriesFeederTest::loadsUntilDataForTheSettingsIsApplied()
{
    settings_->setProperty("count", 1);
    auto feeder = Feeder(&root_, std::make_shared<FrameMetricsRecorder>(0), true);
    QVERIFY(feeder.isLoading());
    feeder.start(0.0);
    QVERIFY(updateUntilApplied(feeder));
    QVERIFY(!feeder.isLoading());
    feeder.stop();
}

void SeriesFeederTest::loadsFromTheFirstCheckAfterASettingsChange()
{
    settings_->setProperty("count", 1);
    auto feeder = Feeder(&root_, std::make_shared<FrameMetricsRecorder>(0), true);
    feeder.start(0.0);
    QVERIFY(updateUntilApplied(feeder));
    QVERIFY(!feeder.isLoading());

    // The showcase reads isLoading() before update(), so the change must show before any update.
    settings_->setProperty("count", 2);
    QVERIFY(feeder.isLoading());
    QVERIFY(updateUntilApplied(feeder));
    // A batch built for the old count may arrive first; loading ends with one built for the new count.
    while (feeder.isLoading()) {
        QVERIFY(updateUntilApplied(feeder));
    }
    feeder.stop();
}

QTEST_MAIN(SeriesFeederTest)
#include "tst_series_feeder.moc"
