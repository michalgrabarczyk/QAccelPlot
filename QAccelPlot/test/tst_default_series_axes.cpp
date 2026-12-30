//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/series/BandSeries.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/series/CandlestickSeries.hpp"
#include "QAccelPlot/series/ErrorBarSeries.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"
#include "QAccelPlot/series/LineCurve.hpp"
#include "QAccelPlot/series/PointCloud.hpp"
#include "QAccelPlot/series/RectangleSeries.hpp"

#include <QImage>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

using MakeSeries = std::function<std::unique_ptr<PlotSeries>()>;

// Returns a function that creates a Series holding count data points of the interleaved values.
template <typename Series> MakeSeries seriesWith(std::vector<double> values, const int count)
{
    return [values = std::move(values), count] {
        auto series = std::make_unique<Series>();
        series->PlotSeries::setData(values.data(), count);
        return series;
    };
}

// A plot with a primary axis on each side it needs, both fitting their viewport to the data.
struct Rig {
    Rig()
    {
        for (auto* axis : {&x, &y}) {
            axis->setAutoRescale(true);
        }
        plot.setSize({300.0, 200.0});
        plot.setXAxis(&x);
        plot.setYAxis(&y);
    }

    // The axes are declared first, so that they outlive the plot and the series.
    Axis x;
    Axis y;
    PlotView plot;
};

// Collects the warnings about missing axes logged while it is in scope.
class MissingAxisWarnings {
public:
    MissingAxisWarnings()
        : previous_{qInstallMessageHandler(&MissingAxisWarnings::handle)}
    {
        messages().clear();
    }

    ~MissingAxisWarnings()
    {
        qInstallMessageHandler(previous_);
    }
    Q_DISABLE_COPY_MOVE(MissingAxisWarnings)

    // Returns the warnings since the last call.
    [[nodiscard]] static QStringList take()
    {
        return std::exchange(messages(), {});
    }

private:
    static QStringList& messages()
    {
        static auto list = QStringList{};
        return list;
    }

    static void handle(const QtMsgType type, [[maybe_unused]] const QMessageLogContext& context, const QString& message)
    {
        if (type == QtWarningMsg && message.contains(QStringLiteral("Axis"))) {
            messages().append(message);
        }
    }

    QtMessageHandler previous_;
};

std::unique_ptr<QObject> createScene(QQmlEngine& engine, const QByteArray& source)
{
    auto component = QQmlComponent{&engine};
    component.setData(source, QUrl{});
    auto root = std::unique_ptr<QObject>{component.create()};
    if (!root) {
        qWarning() << component.errorString();
    }
    return root;
}

std::unique_ptr<LineCurve> curveWithData()
{
    auto curve = std::make_unique<LineCurve>();
    curve->setData(QList<QPointF>{{0.0, 10.0}, {50.0, 90.0}, {100.0, 40.0}});
    return curve;
}

} // namespace

class DefaultSeriesAxesTest : public QObject {
    Q_OBJECT

private slots:
    void everySeriesTypeUsesThePlotAxes_data();
    void everySeriesTypeUsesThePlotAxes();
    void seriesConstructedWithPlotParentUsesThePlotAxes();
    void assignedAxisWinsOverTheDefault();
    void defaultFollowsReplacedPlotAxis();
    void defaultFollowsDestroyedPlotAxis();
    void defaultFollowsTheSeriesToAnotherPlot();
    void destroyedSeriesReportsNoAxisChange();
    void secondaryAxesAreNoDefault();
    void declarationOrderDoesNotMatter();
    void seriesOnAnotherAxisNeverTouchesThePrimaryAxis();
    void undefinedRestoresTheDefault();
    void nullMeansNoAxis();
    void destroyedAssignedAxisDoesNotFallBackToTheDefault();
    void seriesWithoutAxisWarnsOnce();
    void seriesWithNothingToDrawDoesNotWarn();
    void heatmapWarnsWhenItsDataArrivesLater();
    void seriesTakenOutOfItsPlotDoesNotWarn();
    void axisHandlerMayDestroyAnotherSeries();
    void axisHandlerMayReplaceTheOtherAxisDuringRegistration();
    void axisHandlerMayRemoveTheSeriesDuringRegistration();
};

void DefaultSeriesAxesTest::everySeriesTypeUsesThePlotAxes_data()
{
    QTest::addColumn<MakeSeries>("makeSeries");
    QTest::addColumn<QPointF>("yRange");

    QTest::newRow("LineCurve") << seriesWith<LineCurve>({2.0, 10.0, 8.0, 90.0}, 2) << QPointF{10.0, 90.0};
    QTest::newRow("PointCloud") << seriesWith<PointCloud>({2.0, 10.0, 8.0, 90.0}, 2) << QPointF{10.0, 90.0};
    QTest::newRow("RectangleSeries") << seriesWith<RectangleSeries>({2.0, 10.0, 8.0, 90.0}, 1) << QPointF{10.0, 90.0};
    QTest::newRow("BarSeries") << seriesWith<BarSeries>({2.0, 10.0, 8.0, 90.0}, 2) << QPointF{0.0, 90.0};
    QTest::newRow("BandSeries") << seriesWith<BandSeries>({2.0, 10.0, 60.0, 8.0, 30.0, 90.0}, 2) << QPointF{10.0, 90.0};
    QTest::newRow("ErrorBarSeries") << seriesWith<ErrorBarSeries>({2.0, 20.0, 10.0, 60.0, 8.0, 40.0, 30.0, 90.0}, 2) << QPointF{10.0, 90.0};
    QTest::newRow("CandlestickSeries") << seriesWith<CandlestickSeries>({2.0, 20.0, 60.0, 10.0, 50.0, 8.0, 40.0, 90.0, 30.0, 50.0}, 2) << QPointF{10.0, 90.0};
    QTest::newRow("HeatmapSeries") << MakeSeries{[] {
        auto heatmap = std::make_unique<HeatmapSeries>();
        heatmap->setXMin(2.0);
        heatmap->setXMax(8.0);
        heatmap->setYMin(10.0);
        heatmap->setYMax(90.0);
        heatmap->setValues(std::vector<double>{1.0, 2.0, 3.0, 4.0}, 2, 2);
        return heatmap;
    }} << QPointF{10.0, 90.0};
}

void DefaultSeriesAxesTest::everySeriesTypeUsesThePlotAxes()
{
    QFETCH(const MakeSeries, makeSeries);
    QFETCH(const QPointF, yRange);
    auto rig = Rig{};
    auto window = QQuickWindow{};
    window.resize(300, 200);
    rig.plot.setParentItem(window.contentItem());
    const auto series = makeSeries();
    auto xChanged = QSignalSpy{series.get(), &PlotSeries::xAxisChanged};
    auto yChanged = QSignalSpy{series.get(), &PlotSeries::yAxisChanged};

    series->setParentItem(&rig.plot);

    QCOMPARE(series->xAxis(), &rig.x);
    QCOMPARE(series->yAxis(), &rig.y);
    QCOMPARE(xChanged.count(), 1);
    QCOMPARE(yChanged.count(), 1);
    QCOMPARE(rig.y.viewportMin(), yRange.x());
    QCOMPARE(rig.y.viewportMax(), yRange.y());

    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom series materials require a hardware scene graph backend");
    }
    const auto drawn = window.grabWindow();
    series->setVisible(false);
    QVERIFY(!drawn.isNull());
    QVERIFY(drawn != window.grabWindow());
}

void DefaultSeriesAxesTest::seriesConstructedWithPlotParentUsesThePlotAxes()
{
    auto rig = Rig{};
    auto* curve = new LineCurve{&rig.plot};

    QTRY_COMPARE(curve->xAxis(), &rig.x);
    QCOMPARE(curve->yAxis(), &rig.y);
}

void DefaultSeriesAxesTest::assignedAxisWinsOverTheDefault()
{
    auto rig = Rig{};
    auto y2 = Axis{};
    rig.plot.setY2Axis(&y2);
    const auto curve = curveWithData();
    curve->setYAxis(&y2);

    curve->setParentItem(&rig.plot);

    QCOMPARE(curve->xAxis(), &rig.x);
    QCOMPARE(curve->yAxis(), &y2);
    QCOMPARE(y2.dataMax(), 90.0);
    QCOMPARE(rig.y.dataMax(), 1.0);

    auto replacement = Axis{};
    rig.plot.setYAxis(&replacement);
    QCOMPARE(curve->yAxis(), &y2);
    rig.plot.setYAxis(nullptr);
}

void DefaultSeriesAxesTest::defaultFollowsReplacedPlotAxis()
{
    auto rig = Rig{};
    const auto curve = curveWithData();
    curve->setParentItem(&rig.plot);
    auto changed = QSignalSpy{curve.get(), &PlotSeries::yAxisChanged};
    auto replacement = Axis{};
    replacement.setAutoRescale(true);

    rig.plot.setYAxis(&replacement);

    QCOMPARE(curve->yAxis(), &replacement);
    QCOMPARE(changed.count(), 1);
    QCOMPARE(replacement.viewportMin(), 10.0);
    QCOMPARE(replacement.viewportMax(), 90.0);
    QCOMPARE(rig.y.dataMin(), 0.0);
    QCOMPARE(rig.y.dataMax(), 1.0);

    rig.plot.setYAxis(nullptr);
    QCOMPARE(curve->yAxis(), nullptr);
    QCOMPARE(changed.count(), 2);
}

void DefaultSeriesAxesTest::defaultFollowsDestroyedPlotAxis()
{
    auto rig = Rig{};
    auto temporary = std::make_unique<Axis>();
    rig.plot.setYAxis(temporary.get());
    const auto curve = curveWithData();
    curve->setParentItem(&rig.plot);
    auto changed = QSignalSpy{curve.get(), &PlotSeries::yAxisChanged};

    temporary.reset();

    QCOMPARE(curve->yAxis(), nullptr);
    QCOMPARE(changed.count(), 1);

    rig.plot.setYAxis(&rig.y);
    QCOMPARE(curve->yAxis(), &rig.y);
    QCOMPARE(rig.y.viewportMax(), 90.0);
}

void DefaultSeriesAxesTest::defaultFollowsTheSeriesToAnotherPlot()
{
    auto first = Rig{};
    auto second = Rig{};
    const auto curve = curveWithData();
    curve->setParentItem(&first.plot);

    curve->setParentItem(&second.plot);
    QCOMPARE(curve->yAxis(), &second.y);
    QCOMPARE(first.y.dataMax(), 1.0);
    QCOMPARE(second.y.viewportMax(), 90.0);

    curve->setParentItem(nullptr);
    QCOMPARE(curve->xAxis(), nullptr);
    QCOMPARE(curve->yAxis(), nullptr);
}

void DefaultSeriesAxesTest::destroyedSeriesReportsNoAxisChange()
{
    auto rig = Rig{};
    auto curve = curveWithData();
    curve->setParentItem(&rig.plot);
    auto changed = QSignalSpy{curve.get(), &PlotSeries::xAxisChanged};

    curve.reset();

    QCOMPARE(changed.count(), 0);
    QCOMPARE(rig.y.dataMax(), 1.0);
}

void DefaultSeriesAxesTest::secondaryAxesAreNoDefault()
{
    auto x2 = Axis{};
    auto y2 = Axis{};
    auto plot = PlotView{};
    plot.setX2Axis(&x2);
    plot.setY2Axis(&y2);
    const auto curve = curveWithData();

    curve->setParentItem(&plot);

    QCOMPARE(curve->xAxis(), nullptr);
    QCOMPARE(curve->yAxis(), nullptr);
}

void DefaultSeriesAxesTest::declarationOrderDoesNotMatter()
{
    auto engine = QQmlEngine{};
    const auto root = createScene(engine, R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.PlotView {
            id: plot
            readonly property bool usesPlotAxes: curve.xAxis === plot.xAxis && curve.yAxis === plot.yAxis
            QAccelPlot.LineCurve {
                id: curve
                Component.onCompleted: setData([Qt.point(0, 10), Qt.point(50, 90)])
            }
            xAxis: QAccelPlot.Axis { autoRescale: true }
            yAxis: QAccelPlot.Axis { autoRescale: true }
        }
    )");
    QVERIFY(root);
    const auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot && plot->yAxis());
    QVERIFY(root->property("usesPlotAxes").toBool());
    QCOMPARE(plot->yAxis()->viewportMin(), 10.0);
    QCOMPARE(plot->yAxis()->viewportMax(), 90.0);
}

void DefaultSeriesAxesTest::seriesOnAnotherAxisNeverTouchesThePrimaryAxis()
{
    auto engine = QQmlEngine{};
    const auto root = createScene(engine, R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.PlotView {
            id: plot
            property int changes: 0
            readonly property bool usesSecondAxis: curve.yAxis === plot.y2Axis
            xAxis: QAccelPlot.Axis {}
            yAxis: QAccelPlot.Axis {}
            y2Axis: QAccelPlot.Axis {}
            QAccelPlot.LineCurve {
                id: curve
                yAxis: plot.y2Axis
                onYAxisChanged: ++plot.changes
            }
        }
    )");
    QVERIFY(root);
    QVERIFY(root->property("usesSecondAxis").toBool());
    QCOMPARE(root->property("changes").toInt(), 1);
}

void DefaultSeriesAxesTest::undefinedRestoresTheDefault()
{
    auto engine = QQmlEngine{};
    const auto root = createScene(engine, R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.PlotView {
            id: plot
            property bool secondary: true
            readonly property bool usesPrimary: curve.xAxis === plot.xAxis && curve.yAxis === plot.yAxis
            readonly property bool usesSecondary: curve.xAxis === plot.x2Axis && curve.yAxis === plot.y2Axis
            xAxis: QAccelPlot.Axis {}
            yAxis: QAccelPlot.Axis {}
            x2Axis: QAccelPlot.Axis {}
            y2Axis: QAccelPlot.Axis {}
            QAccelPlot.LineCurve {
                id: curve
                xAxis: plot.secondary ? plot.x2Axis : undefined
                yAxis: plot.secondary ? plot.y2Axis : undefined
            }
        }
    )");
    QVERIFY(root);
    QVERIFY(root->property("usesSecondary").toBool());

    root->setProperty("secondary", false);

    QVERIFY(root->property("usesPrimary").toBool());
}

void DefaultSeriesAxesTest::nullMeansNoAxis()
{
    auto engine = QQmlEngine{};
    const auto root = createScene(engine, R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.PlotView {
            id: plot
            property alias curveYAxis: curve.yAxis
            xAxis: QAccelPlot.Axis {}
            yAxis: QAccelPlot.Axis { autoRescale: true }
            QAccelPlot.LineCurve {
                id: curve
                yAxis: plot.y2Axis
                Component.onCompleted: setData([Qt.point(0, 10), Qt.point(50, 90)])
            }
        }
    )");
    QVERIFY(root);
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    QCOMPARE(root->property("curveYAxis").value<Axis*>(), nullptr);
    QCOMPARE(plot->yAxis()->viewportMax(), 1.0);

    auto y2 = Axis{};
    plot->setY2Axis(&y2);
    QCOMPARE(root->property("curveYAxis").value<Axis*>(), &y2);
    plot->setY2Axis(nullptr);
    QCOMPARE(root->property("curveYAxis").value<Axis*>(), nullptr);
}

void DefaultSeriesAxesTest::destroyedAssignedAxisDoesNotFallBackToTheDefault()
{
    auto rig = Rig{};
    auto assigned = std::make_unique<Axis>();
    const auto curve = curveWithData();
    curve->setYAxis(assigned.get());
    curve->setParentItem(&rig.plot);

    assigned.reset();

    QCOMPARE(curve->yAxis(), nullptr);
    curve->resetYAxis();
    QCOMPARE(curve->yAxis(), &rig.y);
}

void DefaultSeriesAxesTest::seriesWithoutAxisWarnsOnce()
{
    const auto warnings = MissingAxisWarnings{};
    auto rig = Rig{};
    auto window = QQuickWindow{};
    window.resize(300, 200);
    rig.plot.setParentItem(window.contentItem());
    const auto curve = curveWithData();
    curve->setName(QStringLiteral("Speed"));
    curve->setParentItem(&rig.plot);
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{});

    curve->setYAxis(nullptr);
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{QStringLiteral("LineCurve \"Speed\" has data but no yAxis; the series is not drawn.")});

    // Still missing: streaming more data does not repeat the warning.
    curve->setData(QList<QPointF>{{0.0, 10.0}, {50.0, 90.0}});
    curve->appendData(100.0, 40.0);
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{});

    curve->resetYAxis();
    curve->setXAxis(nullptr);
    curve->setYAxis(nullptr);
    curve->setName({});
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{QStringLiteral("LineCurve has data but no xAxis or yAxis; the series is not drawn.")});
}

void DefaultSeriesAxesTest::seriesWithNothingToDrawDoesNotWarn()
{
    const auto warnings = MissingAxisWarnings{};
    auto window = QQuickWindow{};
    window.resize(300, 200);
    auto plot = PlotView{};
    plot.setSize({300.0, 200.0});
    plot.setParentItem(window.contentItem());
    auto curve = LineCurve{};
    curve.setParentItem(&plot);
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{});

    curve.setVisible(false);
    curve.setData(QList<QPointF>{{0.0, 10.0}, {50.0, 90.0}});
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{});

    curve.setVisible(true);
    window.grabWindow();
    QCOMPARE(warnings.take().size(), 1);
}

void DefaultSeriesAxesTest::heatmapWarnsWhenItsDataArrivesLater()
{
    const auto warnings = MissingAxisWarnings{};
    auto rig = Rig{};
    auto window = QQuickWindow{};
    window.resize(300, 200);
    rig.plot.setParentItem(window.contentItem());
    auto heatmap = HeatmapSeries{};
    heatmap.setYAxis(nullptr);
    heatmap.setParentItem(&rig.plot);
    window.grabWindow();
    QCOMPARE(warnings.take(), QStringList{});

    heatmap.setValues(std::vector<double>{1.0, 2.0, 3.0, 4.0}, 2, 2);
    window.grabWindow();
    QCOMPARE(warnings.take().size(), 1);
}

void DefaultSeriesAxesTest::seriesTakenOutOfItsPlotDoesNotWarn()
{
    const auto warnings = MissingAxisWarnings{};
    auto rig = Rig{};
    auto window = QQuickWindow{};
    window.resize(300, 200);
    rig.plot.setParentItem(window.contentItem());
    const auto curve = curveWithData();
    curve->setParentItem(&rig.plot);

    curve->setParentItem(window.contentItem());
    window.grabWindow();

    QCOMPARE(curve->yAxis(), nullptr);
    QCOMPARE(warnings.take(), QStringList{});
}

void DefaultSeriesAxesTest::axisHandlerMayDestroyAnotherSeries()
{
    auto rig = Rig{};
    const auto first = curveWithData();
    auto second = curveWithData();
    const auto third = curveWithData();
    for (auto* curve : {first.get(), second.get(), third.get()}) {
        curve->setParentItem(&rig.plot);
    }
    connect(first.get(), &PlotSeries::yAxisChanged, this, [&] { second.reset(); });
    auto replacement = Axis{};

    rig.plot.setYAxis(&replacement);

    QCOMPARE(rig.plot.series(), (QList<PlotSeries*>{first.get(), third.get()}));
    QCOMPARE(first->yAxis(), &replacement);
    QCOMPARE(third->yAxis(), &replacement);
    rig.plot.setYAxis(nullptr);
}

void DefaultSeriesAxesTest::axisHandlerMayReplaceTheOtherAxisDuringRegistration()
{
    auto rig = Rig{};
    auto replacement = Axis{};
    const auto curve = curveWithData();
    connect(curve.get(), &PlotSeries::xAxisChanged, this, [&] { rig.plot.setYAxis(&replacement); });

    curve->setParentItem(&rig.plot);

    QCOMPARE(curve->yAxis(), &replacement);
    disconnect(curve.get(), nullptr, this, nullptr);
    rig.plot.setYAxis(nullptr);
}

void DefaultSeriesAxesTest::axisHandlerMayRemoveTheSeriesDuringRegistration()
{
    auto rig = Rig{};
    const auto curve = curveWithData();
    connect(curve.get(), &PlotSeries::xAxisChanged, this, [&] { curve->setParentItem(nullptr); });

    curve->setParentItem(&rig.plot);

    QVERIFY(rig.plot.series().isEmpty());
    QCOMPARE(curve->xAxis(), nullptr);
    QCOMPARE(curve->yAxis(), nullptr);
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::DefaultSeriesAxesTest)

#include "tst_default_series_axes.moc"
