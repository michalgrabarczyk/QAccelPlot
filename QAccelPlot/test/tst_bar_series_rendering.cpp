//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/series/BarSeries.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <limits>
#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kScenePrefix = R"(
import QtQuick
import QAccelPlot

PlotView {
    id: plot
    width: 400
    height: 300
    plotAreaColor: "black"
    axesAreaColor: "#202020"
    grid.gridVisible: false
    grid.subGridVisible: false

    xAxis: Axis { viewportMin: 0; viewportMax: 10 }
    yAxis: Axis { viewportMin: 0; viewportMax: 10 }
)";

// Red bars at x = 2 (0..6) and x = 5 (from the baseline 2 down to 1), and a blue bar at x = 8
// that starts at the plot bottom.
constexpr auto kVerticalScene = R"(
    BarSeries {
        objectName: "bars"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        barWidth: 1
        Component.onCompleted: setData([{ position: 2, value: 6 }, { position: 5, value: 1 }])
    }

    BarSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "blue"
        barWidth: 1
        baselineValue: -Infinity
        Component.onCompleted: setData([{ position: 8, value: 3 }])
    }
}
)";

// A red horizontal bar at y = 2 from 0 to 6, and a NaN bar at y = 7 that is not drawn.
constexpr auto kHorizontalScene = R"(
    BarSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        orientation: Qt.Horizontal
        color: "red"
        barWidth: 1
        Component.onCompleted: setData([{ position: 2, value: 6 }, { position: 7, value: NaN }])
    }
}
)";

// A red bar far narrower than a pixel at x = 5, and blue and lime bars that pick category colors.
constexpr auto kNarrowAndCategoryScene = R"(
    BarSeries {
        objectName: "narrow"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        barWidth: 0.0001
        minimumWidth: 8
        Component.onCompleted: setData([{ position: 5, value: 8 }])
    }

    BarSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "blue"
        categories: [Category { value: 0; color: "lime" }]
        barWidth: 1
        Component.onCompleted: setData([{ position: 2, value: 4 }, { position: 8, value: 4, category: 0 }])
    }
}
)";

// Two red bars with a 3 px white outline that turn yellow while hovered.
constexpr auto kBorderAndHoverScene = R"(
    BarSeries {
        objectName: "hoverable"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        hoverColor: "yellow"
        border.width: 3
        border.color: "white"
        barWidth: 2
        Component.onCompleted: setData([{ position: 3, value: 8 }, { position: 7, value: 8 }])
    }
}
)";

// Red ranged bars over x 1..2 (up to 6) and x 2..7 (up to 3), and one without an end that is not drawn.
// The width and offset of position bars do not apply to them.
constexpr auto kRangedScene = R"(
    BarSeries {
        objectName: "ranged"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        barWidth: 4
        barOffset: 3
        Component.onCompleted: setData([{ from: 1, to: 2, value: 6 }, { from: 2, to: 7, value: 3 }, { from: 8, value: 9 }])
    }
}
)";

// Bars at x = 2, 5, and 8 with values 10, 5, and 20 under a blue-to-red colormap from 0 to 10. The
// colormap overrides the lime color and the yellow category color, and white marks the hovered bar.
constexpr auto kColormapScene = R"(
    BarSeries {
        objectName: "mapped"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "lime"
        categories: [Category { value: 0; color: "yellow" }]
        hoverColor: "white"
        barWidth: 1
        colormap: Colormap {
            min: 0
            max: 10
            stops: [GradientStop { position: 0; color: "blue" }, GradientStop { position: 1; color: "red" }]
        }
        Component.onCompleted: setData([{ position: 2, value: 10, category: 0 }, { position: 5, value: 5 }, { position: 8, value: 20 }])
    }
}
)";

constexpr auto kAntialiasingScene = R"(
    BarSeries {
        objectName: "smoothed"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
    }
}
)";

// Ranged bars over x 0..0.8 and 1..100 colored by position under a blue-to-red log colormap from 1 to 100.
constexpr auto kLogColormapScene = R"(
    BarSeries {
        objectName: "logMapped"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "lime"
        colorSource: BarSeries.Position
        colormap: Colormap {
            min: 1
            max: 100
            logScale: true
            stops: [GradientStop { position: 0; color: "blue" }, GradientStop { position: 1; color: "red" }]
        }
        Component.onCompleted: setData([{ from: 0, to: 0.8, value: 5 }, { from: 1, to: 100, value: 5 }])
    }
}
)";

// Ranged bars over x 1..29 (value 3) and 2..1e30 (value 8) colored by position under a
// blue-to-red colormap from 0 to 10. Both start inside the range and end beyond it.
constexpr auto kStraddlingColormapScene = R"(
    BarSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "lime"
        colorSource: BarSeries.Position
        colormap: Colormap {
            min: 0
            max: 10
            stops: [GradientStop { position: 0; color: "blue" }, GradientStop { position: 1; color: "red" }]
        }
        Component.onCompleted: setData([{ from: 1, to: 29, value: 3 }, { from: 2, to: 1e30, value: 8 }])
    }
}
)";

// Bars from the baseline 5 at x = 2 (value 0, yellow category), 5 (value -Inf), and 8 (value 10)
// colored by value under a blue-to-red log colormap from 1 to 100. The colormap cannot map the
// first two values. White marks the hovered bar.
constexpr auto kInvalidValueScene = R"(
    BarSeries {
        objectName: "invalid"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "lime"
        categories: [Category { value: 0; color: "yellow" }]
        hoverColor: "white"
        barWidth: 1
        baselineValue: 5
        colormap: Colormap {
            objectName: "colormap"
            min: 1
            max: 100
            logScale: true
            stops: [GradientStop { position: 0; color: "blue" }, GradientStop { position: 1; color: "red" }]
        }
        Component.onCompleted: setData([{ position: 2, value: 0, category: 0 }, { position: 5, value: -Infinity }, { position: 8, value: 10 }])
    }
}
)";

// Bars from the baseline 5 at x = 2 (value +Inf, yellow category), 5 (value -Inf), and 8 (value 3)
// colored by value under a blue-to-red colormap from -4 to 10. The colormap cannot map infinite values.
constexpr auto kInfiniteValueScene = R"(
    BarSeries {
        objectName: "infinite"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "lime"
        categories: [Category { value: 0; color: "yellow" }]
        barWidth: 1
        baselineValue: 5
        colormap: Colormap {
            objectName: "colormap"
            min: -4
            max: 10
            stops: [GradientStop { position: 0; color: "blue" }, GradientStop { position: 1; color: "red" }]
        }
        Component.onCompleted: setData([{ position: 2, value: Infinity, category: 0 }, { position: 5, value: -Infinity }, { position: 8, value: 3 }])
    }
}
)";

// Shows a PlotView built from kScenePrefix and \a sceneBody in a 400 × 300 window.
class SceneWindow {
public:
    explicit SceneWindow(const char* sceneBody)
    {
        window_.setColor(Qt::black);
        window_.resize(400, 300);
        component_.setData(QByteArray{kScenePrefix} + sceneBody, QUrl{});
        root_.reset(component_.create());
        plot_ = qobject_cast<PlotView*>(root_.get());
        if (plot_) {
            plot_->setParentItem(window_.contentItem());
            window_.show();
        }
    }

    bool isSoftware() const
    {
        return window_.rendererInterface()->graphicsApi() == QSGRendererInterface::Software;
    }

    QString error() const
    {
        return component_.errorString();
    }

    QQuickWindow& window()
    {
        return window_;
    }

    PlotView* plot() const
    {
        return plot_;
    }

    QImage grab()
    {
        return window_.grabWindow();
    }

    QPoint pixel(const qreal x, const qreal y) const
    {
        return {qRound(plot_->dataToPixelX(x)), qRound(plot_->dataToPixelY(y))};
    }

private:
    QQuickWindow window_;
    QQmlEngine engine_;
    QQmlComponent component_{&engine_};
    std::unique_ptr<QObject> root_;
    PlotView* plot_{nullptr};
};

bool isColor(const QColor& pixel, const QColor& expected)
{
    constexpr auto kTolerance = 60;
    return std::abs(pixel.red() - expected.red()) < kTolerance && std::abs(pixel.green() - expected.green()) < kTolerance
        && std::abs(pixel.blue() - expected.blue()) < kTolerance;
}

} // namespace

class BarSeriesRenderingTest : public QObject {
    Q_OBJECT

private slots:
    void verticalBarsSpanFromBaselineToValue();
    void geometryChangesMoveTheBars();
    void logValueAxisStartsBarsAtThePlotEdge();
    void horizontalBarsGrowAlongX();
    void narrowBarsKeepMinimumWidthAndCategoriesSelectColors();
    void replacedBarsTakeTheirNewCategoryColor();
    void borderAndHoverColorApplyToBars();
    void rangedBarsSpanTheirOwnRange();
    void colormapColorsBarsByValue();
    void colormapColorsBarsByPosition();
    void logColormapPlacesRangedBarsByTheirMiddle();
    void rangedBarsWithTheirMiddleBeyondTheRangeTakeItsEnd();
    void antialiasingCoversFractionalEdgePixels();
    void invalidColorFillsBarsWhoseValueTheColormapCannotMap();
    void invalidColorFillsBarsWhosePositionTheColormapCannotMap();
    void floatAndDoubleValuesTakeTheInvalidColorAlike();
    void infiniteColorSourcesAreUnmappable();
};

void BarSeriesRenderingTest::verticalBarsSpanFromBaselineToValue()
{
    auto scene = SceneWindow{kVerticalScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 7.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.7, 3.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 0.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 1.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 2.0)), Qt::blue));

    // Scrolled up, the -Infinity baseline still reaches the plot bottom; the red bar starts below the view.
    plot->yAxis()->setViewportMin(1.0);
    image = scene.grab();
    const auto bottom = plot->plotRect().toAlignedRect().bottom() - 2;
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 0.0).x(), bottom), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 0.0).x(), bottom), Qt::red));
}

void BarSeriesRenderingTest::geometryChangesMoveTheBars()
{
    auto scene = SceneWindow{kVerticalScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<QQuickItem*>(QStringLiteral("bars"));
    QVERIFY(bars);

    bars->setProperty("barOffset", 1.0);
    bars->setProperty("barWidth", 0.4);
    bars->setProperty("baselineValue", 4.0);
    const auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(3.0, 5.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(3.0, 3.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 5.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(3.3, 5.0)), Qt::black));
    // The bar at x = 5 now spans from the baseline 4 down to its value 1.
    QVERIFY(isColor(image.pixelColor(scene.pixel(6.0, 2.0)), Qt::red));
}

void BarSeriesRenderingTest::logValueAxisStartsBarsAtThePlotEdge()
{
    auto scene = SceneWindow{kVerticalScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    plot->yAxis()->setViewportMin(0.1);
    plot->yAxis()->setViewportMax(100.0);
    plot->yAxis()->setLogScale(true);
    const auto image = scene.grab();
    const auto bottom = plot->plotRect().toAlignedRect().bottom() - 2;
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 0.0).x(), bottom), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 20.0)), Qt::black));
}

void BarSeriesRenderingTest::horizontalBarsGrowAlongX()
{
    auto scene = SceneWindow{kHorizontalScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.plot(), qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    const auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(3.0, 2.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(0.5, 2.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(7.0, 2.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(3.0, 2.7)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(3.0, 7.0)), Qt::black));
}

void BarSeriesRenderingTest::narrowBarsKeepMinimumWidthAndCategoriesSelectColors()
{
    auto scene = SceneWindow{kNarrowAndCategoryScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    const auto narrow = scene.pixel(5.0, 4.0);
    auto image = scene.grab();
    for (const auto offset : {-3, 0, 3}) {
        QVERIFY(isColor(image.pixelColor(narrow.x() + offset, narrow.y()), Qt::red));
    }
    for (const auto offset : {-7, 7}) {
        QVERIFY(isColor(image.pixelColor(narrow.x() + offset, narrow.y()), Qt::black));
    }
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 2.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 2.0)), Qt::green));

    // The minimum applies across the bar only, so the bar keeps its length.
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 8.5)), Qt::black));

    plot->findChild<QQuickItem*>(QStringLiteral("narrow"))->setProperty("minimumWidth", 0.0);
    image = scene.grab();
    auto redPixels = 0;
    for (auto offset = -3; offset <= 3; ++offset) {
        redPixels += isColor(image.pixelColor(narrow.x() + offset, narrow.y()), Qt::red) ? 1 : 0;
    }
    QVERIFY(redPixels <= 1);
}

void BarSeriesRenderingTest::replacedBarsTakeTheirNewCategoryColor()
{
    auto scene = SceneWindow{kNarrowAndCategoryScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* categorized = static_cast<BarSeries*>(nullptr);
    for (auto* series : plot->findChildren<BarSeries*>()) {
        if (series->objectName().isEmpty()) {
            categorized = series;
        }
    }
    QVERIFY(categorized);
    QVERIFY(isColor(scene.grab().pixelColor(scene.pixel(2.0, 2.0)), Qt::blue));

    categorized->replaceData(0, 2.0, 4.0, 0);
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 2.0)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 2.0)), Qt::green));

    // Keeping the category moves the bar without changing its color.
    categorized->replaceData(1, 8.0, 6.0);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 5.0)), Qt::green));

    categorized->replaceData(1, 8.0, 6.0, QVariant{});
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 5.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 2.0)), Qt::green));
}

void BarSeriesRenderingTest::borderAndHoverColorApplyToBars()
{
    auto scene = SceneWindow{kBorderAndHoverScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<QQuickItem*>(QStringLiteral("hoverable"));
    QVERIFY(bars);

    const auto first = scene.pixel(3.0, 4.0);
    const auto second = scene.pixel(7.0, 4.0);
    const auto leftEdge = scene.pixel(2.0, 4.0);
    const auto topEdge = scene.pixel(3.0, 8.0);
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(first), Qt::red));
    QVERIFY(isColor(image.pixelColor(leftEdge.x() + 1, leftEdge.y()), Qt::white));
    QVERIFY(isColor(image.pixelColor(topEdge.x(), topEdge.y() + 1), Qt::white));

    const auto hover = [bars](const QEvent::Type type, const QPoint& windowPosition) {
        const auto position = bars->mapFromScene(windowPosition);
        auto event = QAccelPlotTest::hoverEvent(type, position, position);
        QCoreApplication::sendEvent(bars, &event);
    };
    hover(QEvent::HoverEnter, second);
    QCOMPARE(bars->property("hoveredIndex").toInt(), 1);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(first), Qt::red));
    QVERIFY(isColor(image.pixelColor(second), Qt::yellow));
}

void BarSeriesRenderingTest::rangedBarsSpanTheirOwnRange()
{
    auto scene = SceneWindow{kRangedScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.5, 5.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(0.5, 5.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.5, 5.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.5, 2.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(6.5, 2.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(7.5, 2.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.5, 5.0)), Qt::black));

    // On a logarithmic position axis the edges follow the scale.
    plot->xAxis()->setViewportMin(1.0);
    plot->xAxis()->setViewportMax(100.0);
    plot->xAxis()->setLogScale(true);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.5, 5.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.5, 5.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 2.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(10.0, 2.0)), Qt::black));
}

void BarSeriesRenderingTest::colormapColorsBarsByValue()
{
    auto scene = SceneWindow{kColormapScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<QQuickItem*>(QStringLiteral("mapped"));
    QVERIFY(bars);

    const auto purple = QColor{128, 0, 128};
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 2.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 2.0)), purple));
    // Beyond the range, the bar takes the color at its end.
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 2.0)), Qt::red));

    const auto position = bars->mapFromScene(scene.pixel(5.0, 2.0));
    auto event = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, position, position);
    QCoreApplication::sendEvent(bars, &event);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 2.0)), Qt::white));

    // Without a colormap, the bars take their color and category colors again.
    qobject_cast<BarSeries*>(bars)->setColormap(nullptr);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 2.0)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 2.0)), Qt::green));
}

void BarSeriesRenderingTest::colormapColorsBarsByPosition()
{
    auto scene = SceneWindow{kColormapScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<QQuickItem*>(QStringLiteral("mapped"));
    QVERIFY(bars);

    // Positions 2, 5, and 8 lie at 0.2, 0.5, and 0.8 of the colormap; barOffset does not move them.
    bars->setProperty("colorSource", static_cast<int>(BarSeries::ColorSource::Position));
    bars->setProperty("barOffset", 0.5);
    const auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.5, 2.0)), QColor{51, 0, 204}));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.5, 2.0)), QColor{128, 0, 128}));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.5, 2.0)), QColor{204, 0, 51}));
}

void BarSeriesRenderingTest::logColormapPlacesRangedBarsByTheirMiddle()
{
    auto scene = SceneWindow{kLogColormapScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.plot(), qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    const auto image = scene.grab();
    // A log-scale colormap cannot place the edge at 0, so that bar keeps its color.
    QVERIFY(isColor(image.pixelColor(scene.pixel(0.4, 2.0)), Qt::green));
    // The bar from 1 to 100 sits at the middle of the log ramp, not at its arithmetic middle 50.5.
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 2.0)), QColor{128, 0, 128}));
}

void BarSeriesRenderingTest::rangedBarsWithTheirMiddleBeyondTheRangeTakeItsEnd()
{
    auto scene = SceneWindow{kStraddlingColormapScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.plot(), qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    const auto image = scene.grab();
    // The middles 15 and 5e29 lie beyond the range, so neither bar takes a color from inside it.
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.5, 1.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 6.0)), Qt::red));
}

void BarSeriesRenderingTest::antialiasingCoversFractionalEdgePixels()
{
    auto scene = SceneWindow{kAntialiasingScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<BarSeries*>(QStringLiteral("smoothed"));
    QVERIFY(bars);

    // The left edge lies a quarter pixel right of the center of column `edge`.
    const auto edge = qFloor(plot->dataToPixelX(3.0));
    const auto left = plot->pixelToDataX(edge + 0.75);
    const auto right = plot->pixelToDataX(edge + 40.75);
    bars->setBarWidth(right - left);
    static_cast<PlotSeries*>(bars)->setData(std::vector<double>{0.5 * (left + right), 8.0}, 1);
    const auto y = scene.pixel(0.0, 5.0).y();

    auto image = scene.grab();
    QVERIFY(image.pixelColor(edge, y).red() < 10);
    QVERIFY(isColor(image.pixelColor(edge + 1, y), Qt::red));

    bars->setAntialiasing(true);
    image = scene.grab();
    const auto covered = image.pixelColor(edge, y).red();
    QVERIFY2(covered > 30 && covered < 110, qPrintable(QStringLiteral("red %1 for a quarter-covered pixel").arg(covered)));
    QVERIFY(isColor(image.pixelColor(edge + 1, y), Qt::red));
}

void BarSeriesRenderingTest::invalidColorFillsBarsWhoseValueTheColormapCannotMap()
{
    auto scene = SceneWindow{kInvalidValueScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<QQuickItem*>(QStringLiteral("invalid"));
    QVERIFY(bars);
    auto* colormap = plot->findChild<Colormap*>(QStringLiteral("colormap"));
    QVERIFY(colormap);

    // While the invalid color is unset, the bars keep their category color and color.
    const auto purple = QColor{128, 0, 128};
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 7.0)), purple));

    colormap->setInvalidColor(Qt::magenta);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 7.0)), purple));

    // The hover color wins over the invalid color.
    const auto position = bars->mapFromScene(scene.pixel(2.0, 3.0));
    auto event = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, position, position);
    QCoreApplication::sendEvent(bars, &event);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::white));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::magenta));

    // A translucent invalid color blends over the black plot area.
    colormap->setInvalidColor(QColor{255, 255, 255, 128});
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), QColor{128, 128, 128}));

    // Unsetting it restores the color.
    colormap->resetInvalidColor();
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::green));
}

void BarSeriesRenderingTest::invalidColorFillsBarsWhosePositionTheColormapCannotMap()
{
    auto scene = SceneWindow{kInvalidValueScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = qobject_cast<BarSeries*>(plot->findChild<QQuickItem*>(QStringLiteral("invalid")));
    QVERIFY(bars);
    auto* colormap = plot->findChild<Colormap*>(QStringLiteral("colormap"));
    QVERIFY(colormap);

    // Ranged bars over x -1..2 (above the baseline) and -Inf..2 (below it), whose edges the log
    // colormap cannot map, and over x 2..50, whose middle lies at the middle of the log ramp.
    constexpr auto kInf = std::numeric_limits<double>::infinity();
    bars->setProperty("colorSource", static_cast<int>(BarSeries::ColorSource::Position));
    bars->setRangedData({-1.0, 2.0, 8.0, -kInf, 2.0, 2.0, 2.0, 50.0, 8.0}, 3);
    const auto purple = QColor{128, 0, 128};
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.0, 6.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.0, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene.pixel(6.0, 6.5)), purple));

    colormap->setInvalidColor(Qt::magenta);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.0, 6.5)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.0, 3.5)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(6.0, 6.5)), purple));

    // The hover color wins over the invalid color.
    const auto position = bars->mapFromScene(scene.pixel(1.0, 6.5));
    auto event = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, position, position);
    QCoreApplication::sendEvent(bars, &event);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.0, 6.5)), Qt::white));
    QVERIFY(isColor(image.pixelColor(scene.pixel(1.0, 3.5)), Qt::magenta));
}

void BarSeriesRenderingTest::floatAndDoubleValuesTakeTheInvalidColorAlike()
{
    auto scene = SceneWindow{kInvalidValueScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = qobject_cast<BarSeries*>(plot->findChild<QQuickItem*>(QStringLiteral("invalid")));
    QVERIFY(bars);
    auto* colormap = plot->findChild<Colormap*>(QStringLiteral("colormap"));
    QVERIFY(colormap);
    colormap->setInvalidColor(Qt::magenta);

    // Bars at x = 2, 5, and 8 with values 0, -Inf, and 10, as floats and then as doubles.
    const auto purple = QColor{128, 0, 128};
    bars->setDataF({2.0f, 0.0f, 5.0f, -std::numeric_limits<float>::infinity(), 8.0f, 10.0f}, 3);
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 7.0)), purple));

    bars->setData({2.0, 0.0, 5.0, -std::numeric_limits<double>::infinity(), 8.0, 10.0}, 3);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 7.0)), purple));
}

void BarSeriesRenderingTest::infiniteColorSourcesAreUnmappable()
{
    auto scene = SceneWindow{kInfiniteValueScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = qobject_cast<BarSeries*>(plot->findChild<QQuickItem*>(QStringLiteral("infinite")));
    QVERIFY(bars);
    auto* colormap = plot->findChild<Colormap*>(QStringLiteral("colormap"));
    QVERIFY(colormap);

    // While the invalid color is unset, infinite values keep their category color and color.
    const auto purple = QColor{128, 0, 128};
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 7.0)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 4.0)), purple));

    colormap->setInvalidColor(Qt::magenta);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 7.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 4.0)), purple));

    // Ranged bars over x 1..+Inf (above the baseline) and -Inf..9 (below it), whose middles are infinite.
    constexpr auto kInf = std::numeric_limits<double>::infinity();
    bars->setProperty("colorSource", static_cast<int>(BarSeries::ColorSource::Position));
    bars->setRangedData({1.0, kInf, 8.0, -kInf, 9.0, 2.0}, 2);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 7.5)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 2.5)), Qt::magenta));
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::BarSeriesRenderingTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_bar_series_rendering.moc"
