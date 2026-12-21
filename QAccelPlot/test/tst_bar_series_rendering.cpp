//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/series/BarBorder.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/series/Category.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <memory>
#include <utility>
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

// Red bars with a 3 px white border at x = 2, 5, and 8. The bar at 2 is in a category with a cyan
// border, the one at 5 in a category that sets only a blue fill, and the one at 8 in none.
constexpr auto kCategoryBorderScene = R"(
    BarSeries {
        objectName: "bordered"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        border.width: 3
        border.color: "white"
        categories: [Category { value: 0; borderColor: "cyan" }, Category { value: 1; color: "blue" }]
        barWidth: 2
        Component.onCompleted: setData([{ position: 2, value: 8, category: 0 }, { position: 5, value: 8, category: 1 }, { position: 8, value: 8 }])
    }
}
)";

// A bar at x = 5 with value 10 under a blue-to-red colormap, in a category with a cyan border.
constexpr auto kColormapCategoryBorderScene = R"(
    BarSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "lime"
        border.width: 3
        border.color: "white"
        categories: [Category { value: 0; color: "yellow"; borderColor: "cyan" }]
        barWidth: 2
        colormap: Colormap {
            min: 0
            max: 10
            stops: [GradientStop { position: 0; color: "blue" }, GradientStop { position: 1; color: "red" }]
        }
        Component.onCompleted: setData([{ position: 5, value: 10, category: 0 }])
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

// Red bars from the baseline 4 with a 4 px white border: at position 3 up to 8, and at position 7
// down to 1.
constexpr auto kEdgesScene = R"(
    BarSeries {
        objectName: "edged"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        hoverColor: "yellow"
        baselineValue: 4
        border.width: 4
        border.color: "white"
        barWidth: 2
        Component.onCompleted: setData([{ position: 3, value: 8 }, { position: 7, value: 1 }])
    }
}
)";

// The bars of kEdgesScene as ranged bars over x 2..4 and 6..8, capped at their value ends.
constexpr auto kRangedEdgesScene = R"(
    BarSeries {
        objectName: "edged"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        baselineValue: 4
        border.width: 4
        border.color: "white"
        border.edges: BarSeries.ValueEdge
        Component.onCompleted: setData([{ from: 2, to: 4, value: 8 }, { from: 6, to: 8, value: 1 }])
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

// Over and under colors of the extremes tests, apart from the blue-to-red ramp and the lime color.
const auto kOver = QColor{Qt::magenta};
const auto kUnder = QColor{Qt::cyan};

bool isColor(const QColor& pixel, const QColor& expected)
{
    constexpr auto kTolerance = 60;
    return std::abs(pixel.red() - expected.red()) < kTolerance && std::abs(pixel.green() - expected.green()) < kTolerance
        && std::abs(pixel.blue() - expected.blue()) < kTolerance;
}

// Pixels a probe sits inside a bar's edge, within the 4 px border of kEdgesScene.
constexpr auto kEdgeInset = 2;

// Returns the pixel kEdgeInset pixels from \a edge towards \a inside.
QPoint insetPixel(const QPoint& edge, const QPoint& inside)
{
    const auto step = [](const int from, const int to) {
        if (to == from) {
            return 0;
        }
        return to > from ? kEdgeInset : -kEdgeInset;
    };
    return edge + QPoint{step(edge.x(), inside.x()), step(edge.y(), inside.y())};
}

// Pixels just inside each edge of one bar, and its middle.
struct BarProbes {
    QPoint valueEnd;
    QPoint baseEnd;
    QPoint lowerSide;
    QPoint upperSide;
    QPoint middle;
};

// Returns the probes of the bar at \a position, \a halfWidth wide either way, from \a baseline to \a value.
BarProbes barProbes(const SceneWindow& scene, const bool horizontal, const qreal position, const qreal halfWidth, const qreal baseline, const qreal value)
{
    const auto at = [&scene, horizontal](const qreal barPosition, const qreal barValue) {
        return horizontal ? scene.pixel(barValue, barPosition) : scene.pixel(barPosition, barValue);
    };
    const auto mid = 0.5 * (baseline + value);
    const auto middle = at(position, mid);
    return {insetPixel(at(position, value), middle), insetPixel(at(position, baseline), middle), insetPixel(at(position - halfWidth, mid), middle),
        insetPixel(at(position + halfWidth, mid), middle), middle};
}

// Sets the \c border.edges of \a bars to \a edges.
void setEdges(QQuickItem* bars, const BarSeries::Edges edges)
{
    auto* border = bars->property("border").value<QObject*>();
    QVERIFY(border);
    QVERIFY(border->setProperty("edges", QVariant::fromValue(edges)));
}

} // namespace

// Shows kColormapScene with the value axis over -10..10 and bars at x = 2, 4, 6, and 8 rising
// from -10 to the given values, colored by the scene's blue-to-red colormap over 0..10.
class ExtremesScene {
public:
    explicit ExtremesScene(const std::vector<double>& values)
        : scene_(kColormapScene)
    {
        if (scene_.isSoftware() || !scene_.plot()) {
            return;
        }
        scene_.plot()->yAxis()->setViewportMin(-10.0);
        bars_ = qobject_cast<BarSeries*>(scene_.plot()->findChild<QQuickItem*>(QStringLiteral("mapped")));
        if (bars_) {
            bars_->setBaselineValue(-10.0);
            setValues(values);
        }
    }

    bool isSoftware() const
    {
        return scene_.isSoftware();
    }

    // Returns an empty string once the scene is shown, otherwise what went wrong.
    QString failure()
    {
        if (!scene_.plot()) {
            return scene_.error();
        }
        if (!bars_) {
            return QStringLiteral("no bars");
        }
        return QTest::qWaitForWindowExposed(&scene_.window()) ? QString{} : QStringLiteral("window not exposed");
    }

    BarSeries* bars() const
    {
        return bars_;
    }

    Colormap* colormap() const
    {
        return bars_->colormap();
    }

    // Replaces the bar values with values as doubles, or as floats when floats is set.
    void setValues(const std::vector<double>& values, const bool floats = false)
    {
        auto data = std::vector<double>{};
        for (auto index = std::size_t{0}; index < values.size(); ++index) {
            data.push_back(2.0 + 2.0 * static_cast<double>(index));
            data.push_back(values[index]);
        }
        const auto count = static_cast<int>(values.size());
        if (floats) {
            bars_->setDataF(std::vector<float>(data.begin(), data.end()), count);
        } else {
            bars_->setData(std::move(data), count);
        }
    }

    // Checks that the bars at x = 2, 4, ... show the expected colors, away from the axis ticks.
    void verifyBars(const std::initializer_list<QColor> expected)
    {
        const auto image = scene_.grab();
        auto x = 2.0;
        for (const auto& color : expected) {
            const auto pixel = image.pixelColor(scene_.pixel(x + 0.25, -5.0));
            QVERIFY2(isColor(pixel, color), qPrintable(QStringLiteral("bar at x = %1: %2, expected %3").arg(x).arg(pixel.name(), color.name())));
            x += 2.0;
        }
    }

    // Hovers the bar at data position x.
    void hover(const qreal x)
    {
        const auto position = bars_->mapFromScene(scene_.pixel(x + 0.25, -5.0));
        auto event = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, position, position);
        QCoreApplication::sendEvent(bars_, &event);
    }

private:
    SceneWindow scene_;
    BarSeries* bars_{nullptr};
};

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
    void categoryBorderColorsStrokeTheirBars();
    void categoryBorderColorAppliesUnderAColormap();
    void categoryColorsBeyondOneTextureRowApply();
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
    void barsPastTheBoundsTakeOverAndUnder();
    void reversedValueRangeKeepsOverPastMax();
    void reversedRampKeepsOverAndUnderOnTheSameValues();
    void logScaleTakesUnderBelowMinAndInvalidAtZero();
    void unsetUnderKeepsClampingBelowMin();
    void translucentOverColorBlends();
    void resetOverColorRestoresClamping();
    void hoverColorWinsOverOverColor();
    void logScaleComparesValuesBeforeTheLogarithm();
    void doubleValuesPastTheBoundsInsideAWideSpread();
    void thresholdsInsideTheRangeTakeOverAndUnder();
    void thresholdsStayPutWhenTheRangeMoves();
    void thresholdsIgnoreReversal();
    void doubleValuesPastTheThresholdsInsideAWideSpread();
    void edgesPickTheStrokedBarEdges_data();
    void edgesPickTheStrokedBarEdges();
    void oneStrokedEndKeepsItsWidthOnShortBars();
    void rangedBarsCapTheirValueEnds();
    void zeroBorderWidthStrokesNoEdge();
    void hoverRecolorsTheFillAndKeepsTheCap();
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

void BarSeriesRenderingTest::categoryBorderColorsStrokeTheirBars()
{
    auto scene = SceneWindow{kCategoryBorderScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = qobject_cast<BarSeries*>(plot->findChild<QQuickItem*>(QStringLiteral("bordered")));
    QVERIFY(bars);

    // Pixels just inside the left edge and just below the top edge of the bar at \a position.
    const auto leftBorder = [&scene](const double position) { return scene.pixel(position - 1.0, 4.0) + QPoint{1, 0}; };
    const auto topBorder = [&scene](const double position) { return scene.pixel(position, 8.0) + QPoint{0, 1}; };
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 4.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(leftBorder(2.0)), Qt::cyan));
    QVERIFY(isColor(image.pixelColor(topBorder(2.0)), Qt::cyan));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 4.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(leftBorder(5.0)), Qt::white));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 4.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(leftBorder(8.0)), Qt::white));

    // Setting and unsetting category border colors, and changing the series one, redraw at once.
    auto categories = bars->categories();
    categories.at(&categories, 1)->setBorderColor(Qt::magenta);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(leftBorder(5.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 4.0)), Qt::blue));
    categories.at(&categories, 0)->resetBorderColor();
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(leftBorder(2.0)), Qt::white));
    bars->border()->setColor(Qt::green);
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(leftBorder(2.0)), Qt::green));
    QVERIFY(isColor(image.pixelColor(leftBorder(5.0)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(leftBorder(8.0)), Qt::green));
}

void BarSeriesRenderingTest::categoryColorsBeyondOneTextureRowApply()
{
    auto scene = SceneWindow{kCategoryBorderScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = qobject_cast<BarSeries*>(plot->findChild<QQuickItem*>(QStringLiteral("bordered")));
    QVERIFY(bars);

    // More categories than one row of the color lookup texture holds; the last one is lime with a
    // cyan border, the others gray with a blue border.
    constexpr auto kCategoryCount = 10000;
    auto owner = QObject{};
    auto categories = QList<Category*>{};
    for (auto value = 0; value < kCategoryCount; ++value) {
        const auto last = value == kCategoryCount - 1;
        auto* category = new Category{value, QString{}, last ? QColor{Qt::green} : QColor{Qt::gray}, &owner};
        category->setBorderColor(last ? Qt::cyan : Qt::blue);
        categories.append(category);
    }
    bars->setCategories(categories);
    bars->replaceData(0, 2.0, 8.0, kCategoryCount - 1);

    const auto leftBorder = [&scene](const double position) { return scene.pixel(position - 1.0, 4.0) + QPoint{1, 0}; };
    auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(2.0, 4.0)), Qt::green));
    QVERIFY(isColor(image.pixelColor(leftBorder(2.0)), Qt::cyan));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 4.0)), Qt::gray));
    QVERIFY(isColor(image.pixelColor(leftBorder(5.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene.pixel(8.0, 4.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(leftBorder(8.0)), Qt::white));
}

void BarSeriesRenderingTest::categoryBorderColorAppliesUnderAColormap()
{
    auto scene = SceneWindow{kColormapCategoryBorderScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    const auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 4.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene.pixel(4.0, 4.0) + QPoint{1, 0}), Qt::cyan));
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 10.0) + QPoint{0, 1}), Qt::cyan));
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

    colormap->extremes()->setInvalidColor(Qt::magenta);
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
    colormap->extremes()->setInvalidColor(QColor{255, 255, 255, 128});
    image = scene.grab();
    QVERIFY(isColor(image.pixelColor(scene.pixel(5.0, 3.0)), QColor{128, 128, 128}));

    // Unsetting it restores the color.
    colormap->extremes()->resetInvalidColor();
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

    colormap->extremes()->setInvalidColor(Qt::magenta);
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
    colormap->extremes()->setInvalidColor(Qt::magenta);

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

    colormap->extremes()->setInvalidColor(Qt::magenta);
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

void BarSeriesRenderingTest::barsPastTheBoundsTakeOverAndUnder()
{
    auto scene = ExtremesScene{{-2.0, 0.0, 10.0, 12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.colormap()->extremes()->setUnderColor(kUnder);
    scene.verifyBars({kUnder, Qt::blue, Qt::red, kOver});

    scene.setValues({-2.0, 0.0, 10.0, 12.0}, true);
    scene.verifyBars({kUnder, Qt::blue, Qt::red, kOver});

    // Colored by position, the bars at x = 2 and 8 lie past the range 3..7.
    scene.colormap()->setRange(3.0, 7.0);
    scene.bars()->setColorSource(BarSeries::ColorSource::Position);
    scene.verifyBars({kUnder, QColor{64, 0, 191}, QColor{191, 0, 64}, kOver});
    scene.colormap()->setRange(2.0, 8.0);
    scene.verifyBars({Qt::blue, QColor{85, 0, 170}, QColor{170, 0, 85}, Qt::red});
}

void BarSeriesRenderingTest::reversedValueRangeKeepsOverPastMax()
{
    auto scene = ExtremesScene{{-2.0, 0.0, 10.0, 12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    // -2 lies past max (0) and 12 past min (10).
    scene.colormap()->setRange(10.0, 0.0);
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.colormap()->extremes()->setUnderColor(kUnder);
    scene.verifyBars({kOver, Qt::red, Qt::blue, kUnder});
}

void BarSeriesRenderingTest::reversedRampKeepsOverAndUnderOnTheSameValues()
{
    auto scene = ExtremesScene{{-2.0, 0.0, 10.0, 12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->setReversed(true);
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.colormap()->extremes()->setUnderColor(kUnder);
    scene.verifyBars({kUnder, Qt::red, Qt::blue, kOver});
}

void BarSeriesRenderingTest::logScaleTakesUnderBelowMinAndInvalidAtZero()
{
    auto scene = ExtremesScene{{0.0, 0.5, 1000.0, 10.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->setRange(1.0, 100.0);
    scene.colormap()->setLogScale(true);
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.colormap()->extremes()->setUnderColor(kUnder);
    scene.colormap()->extremes()->setInvalidColor(Qt::yellow);
    const auto purple = QColor{128, 0, 128};
    scene.verifyBars({Qt::yellow, kUnder, kOver, purple});
}

void BarSeriesRenderingTest::unsetUnderKeepsClampingBelowMin()
{
    auto scene = ExtremesScene{{-2.0, 12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.verifyBars({Qt::blue, kOver});
}

void BarSeriesRenderingTest::translucentOverColorBlends()
{
    auto scene = ExtremesScene{{12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->extremes()->setOverColor(QColor{255, 255, 255, 128});
    // Half white over the black plot area.
    scene.verifyBars({QColor{128, 128, 128}});
}

void BarSeriesRenderingTest::resetOverColorRestoresClamping()
{
    auto scene = ExtremesScene{{12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.verifyBars({kOver});
    scene.colormap()->extremes()->resetOverColor();
    scene.verifyBars({Qt::red});
}

void BarSeriesRenderingTest::hoverColorWinsOverOverColor()
{
    auto scene = ExtremesScene{{12.0, 12.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.hover(4.0);
    scene.verifyBars({kOver, Qt::white});
}

void BarSeriesRenderingTest::logScaleComparesValuesBeforeTheLogarithm()
{
    // The first and last bars lie one float step past the bounds 1000 and 1e5, too close for their
    // float logarithms to differ from those of the bounds.
    const auto belowMin = static_cast<double>(std::nextafter(1000.0f, 0.0f));
    const auto aboveMax = static_cast<double>(std::nextafter(1e5f, 1e6f));
    auto scene = ExtremesScene{{belowMin, 1000.0, 1e5, aboveMax}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->setRange(1000.0, 1e5);
    scene.colormap()->setLogScale(true);
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.colormap()->extremes()->setUnderColor(kUnder);
    scene.verifyBars({kUnder, Qt::blue, Qt::red, kOver});
}

void BarSeriesRenderingTest::doubleValuesPastTheBoundsInsideAWideSpread()
{
    // Bars spread over 0..1e6 + 1.25, under the range 1e6..1e6 + 1. The second and fourth bars lie
    // 0.25 past the bounds, a few float steps at 1e6: bars upload floats relative to the first bar.
    auto scene = ExtremesScene{{0.0, 1e6 - 0.25, 1e6 + 1.0, 1e6 + 1.25}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->setRange(1e6, 1e6 + 1.0);
    scene.colormap()->extremes()->setOverColor(kOver);
    scene.colormap()->extremes()->setUnderColor(kUnder);
    scene.verifyBars({kUnder, kUnder, Qt::red, kOver});
}

void BarSeriesRenderingTest::thresholdsInsideTheRangeTakeOverAndUnder()
{
    auto scene = ExtremesScene{{1.0, 2.0, 8.0, 9.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    auto* extremes = scene.colormap()->extremes();
    extremes->setUnderColor(kUnder);
    extremes->setUnderThreshold(2.0);
    extremes->setOverColor(kOver);
    extremes->setOverThreshold(8.0);
    // Inside the range 0..10, the bars at the thresholds keep the ramp.
    scene.verifyBars({kUnder, QColor{51, 0, 204}, QColor{204, 0, 51}, kOver});

    scene.setValues({1.0, 2.0, 8.0, 9.0}, true);
    scene.verifyBars({kUnder, QColor{51, 0, 204}, QColor{204, 0, 51}, kOver});
}

void BarSeriesRenderingTest::thresholdsStayPutWhenTheRangeMoves()
{
    auto scene = ExtremesScene{{1.0, 2.0, 8.0, 9.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    auto* extremes = scene.colormap()->extremes();
    extremes->setUnderColor(kUnder);
    extremes->setUnderThreshold(2.0);
    extremes->setOverColor(kOver);
    extremes->setOverThreshold(8.0);
    scene.colormap()->setRange(0.0, 20.0);
    scene.verifyBars({kUnder, QColor{25, 0, 230}, QColor{102, 0, 153}, kOver});
}

void BarSeriesRenderingTest::thresholdsIgnoreReversal()
{
    auto scene = ExtremesScene{{1.0, 5.0, 9.0}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->setRange(10.0, 0.0);
    scene.colormap()->setReversed(true);
    auto* extremes = scene.colormap()->extremes();
    extremes->setUnderColor(kUnder);
    extremes->setUnderThreshold(2.0);
    extremes->setOverColor(kOver);
    extremes->setOverThreshold(8.0);
    scene.verifyBars({kUnder, QColor{128, 0, 128}, kOver});
}

void BarSeriesRenderingTest::doubleValuesPastTheThresholdsInsideAWideSpread()
{
    // Bars spread over 0..1e6 + 1.25 with an unset range and the thresholds 1e6 and 1e6 + 1. The
    // second and fourth bars lie 0.25 past them, a few float steps at 1e6: bars upload floats
    // relative to the first bar.
    auto scene = ExtremesScene{{0.0, 1e6 - 0.25, 1e6, 1e6 + 1.25}};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.failure().isEmpty(), qPrintable(scene.failure()));
    scene.colormap()->resetMin();
    scene.colormap()->resetMax();
    auto* extremes = scene.colormap()->extremes();
    extremes->setUnderColor(kUnder);
    extremes->setUnderThreshold(1e6);
    extremes->setOverColor(kOver);
    extremes->setOverThreshold(1e6 + 1.0);
    scene.verifyBars({kUnder, kUnder, Qt::red, kOver});
}

void BarSeriesRenderingTest::edgesPickTheStrokedBarEdges_data()
{
    QTest::addColumn<bool>("horizontal");
    QTest::addColumn<BarSeries::Edges>("edges");
    QTest::addColumn<bool>("valueEnd");
    QTest::addColumn<bool>("baseEnd");
    QTest::addColumn<bool>("sides");

    for (const auto horizontal : {false, true}) {
        const auto* orientation = horizontal ? "horizontal" : "vertical";
        QTest::addRow("%s value", orientation) << horizontal << BarSeries::Edges{BarSeries::Edge::ValueEdge} << true << false << false;
        QTest::addRow("%s base", orientation) << horizontal << BarSeries::Edges{BarSeries::Edge::BaseEdge} << false << true << false;
        QTest::addRow("%s sides", orientation) << horizontal << BarSeries::Edges{BarSeries::Edge::Sides} << false << false << true;
        QTest::addRow("%s value and sides", orientation) << horizontal << (BarSeries::Edge::ValueEdge | BarSeries::Edge::Sides) << true << false << true;
        QTest::addRow("%s all", orientation) << horizontal << BarSeries::Edges{BarSeries::Edge::AllEdges} << true << true << true;
    }
}

void BarSeriesRenderingTest::edgesPickTheStrokedBarEdges()
{
    QFETCH(const bool, horizontal);
    QFETCH(const BarSeries::Edges, edges);
    QFETCH(const bool, valueEnd);
    QFETCH(const bool, baseEnd);
    QFETCH(const bool, sides);

    auto scene = SceneWindow{kEdgesScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<QQuickItem*>(QStringLiteral("edged"));
    QVERIFY(bars);
    QCOMPARE(bars->property("border").value<QObject*>()->property("edges").value<BarSeries::Edges>(), BarSeries::Edges{BarSeries::Edge::AllEdges});

    bars->setProperty("orientation", horizontal ? Qt::Horizontal : Qt::Vertical);
    setEdges(bars, edges);
    const auto image = scene.grab();
    const auto expected = [](const bool stroked) { return stroked ? QColor{Qt::white} : QColor{Qt::red}; };
    // The bar above the baseline and the bar below it.
    for (const auto& probes : {barProbes(scene, horizontal, 3.0, 1.0, 4.0, 8.0), barProbes(scene, horizontal, 7.0, 1.0, 4.0, 1.0)}) {
        QVERIFY(isColor(image.pixelColor(probes.middle), Qt::red));
        QVERIFY(isColor(image.pixelColor(probes.valueEnd), expected(valueEnd)));
        QVERIFY(isColor(image.pixelColor(probes.baseEnd), expected(baseEnd)));
        QVERIFY(isColor(image.pixelColor(probes.lowerSide), expected(sides)));
        QVERIFY(isColor(image.pixelColor(probes.upperSide), expected(sides)));
    }
}

void BarSeriesRenderingTest::oneStrokedEndKeepsItsWidthOnShortBars()
{
    auto scene = SceneWindow{kEdgesScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<BarSeries*>(QStringLiteral("edged"));
    QVERIFY(bars);

    // Bars 3 px long, thinner than the 4 px border, end on pixel boundaries: at x = 3 up from row
    // `base`, at x = 5 down from it, and at x = 7 a zero-length bar.
    const auto base = qRound(plot->dataToPixelY(4.0));
    bars->setBaselineValue(plot->pixelToDataY(base));
    static_cast<PlotSeries*>(bars)->setData(
        std::vector<double>{3.0, plot->pixelToDataY(base - 3), 5.0, plot->pixelToDataY(base + 3), 7.0, bars->baselineValue()}, 3);
    const auto rowColors = [&scene, base](const QImage& image, const qreal position, const int firstRow) {
        auto colors = QList<QColor>{};
        for (auto row = firstRow; row < firstRow + 3; ++row) {
            colors.append(image.pixelColor(scene.pixel(position, 0.0).x(), base + row));
        }
        return colors;
    };
    const auto allAre = [](const QList<QColor>& colors, const QColor& expected) {
        return std::all_of(colors.cbegin(), colors.cend(), [&expected](const QColor& color) { return isColor(color, expected); });
    };

    setEdges(bars, BarSeries::Edge::ValueEdge);
    auto image = scene.grab();
    QVERIFY(allAre(rowColors(image, 3.0, -3), Qt::white));
    QVERIFY(allAre(rowColors(image, 5.0, 0), Qt::white));
    QVERIFY(allAre(rowColors(image, 7.0, -2), Qt::black));

    setEdges(bars, BarSeries::Edge::BaseEdge);
    image = scene.grab();
    QVERIFY(allAre(rowColors(image, 3.0, -3), Qt::white));
    QVERIFY(allAre(rowColors(image, 7.0, -2), Qt::black));

    // The ends are fitted apart from the sides, so stroking the sides too keeps the full cap.
    setEdges(bars, BarSeries::Edge::ValueEdge | BarSeries::Edge::Sides);
    image = scene.grab();
    QVERIFY(allAre(rowColors(image, 3.0, -3), Qt::white));
    QVERIFY(allAre(rowColors(image, 5.0, 0), Qt::white));

    // Stroked at both ends, the outline narrows to keep a pixel of fill.
    setEdges(bars, BarSeries::Edge::ValueEdge | BarSeries::Edge::BaseEdge);
    image = scene.grab();
    const auto up = rowColors(image, 3.0, -3);
    QVERIFY(isColor(up[0], Qt::white));
    QVERIFY(isColor(up[1], Qt::red));
    QVERIFY(isColor(up[2], Qt::white));
}

void BarSeriesRenderingTest::rangedBarsCapTheirValueEnds()
{
    auto scene = SceneWindow{kRangedEdgesScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene.plot(), qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));

    const auto image = scene.grab();
    for (const auto& probes : {barProbes(scene, false, 3.0, 1.0, 4.0, 8.0), barProbes(scene, false, 7.0, 1.0, 4.0, 1.0)}) {
        QVERIFY(isColor(image.pixelColor(probes.valueEnd), Qt::white));
        QVERIFY(isColor(image.pixelColor(probes.baseEnd), Qt::red));
        QVERIFY(isColor(image.pixelColor(probes.lowerSide), Qt::red));
        QVERIFY(isColor(image.pixelColor(probes.upperSide), Qt::red));
    }
}

void BarSeriesRenderingTest::zeroBorderWidthStrokesNoEdge()
{
    auto scene = SceneWindow{kEdgesScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<BarSeries*>(QStringLiteral("edged"));
    QVERIFY(bars);

    setEdges(bars, BarSeries::Edge::ValueEdge);
    bars->border()->setWidth(0.0);
    const auto image = scene.grab();
    const auto probes = barProbes(scene, false, 3.0, 1.0, 4.0, 8.0);
    QVERIFY(isColor(image.pixelColor(probes.valueEnd), Qt::red));
    QVERIFY(isColor(image.pixelColor(probes.valueEnd.x(), probes.valueEnd.y() - kEdgeInset + 1), Qt::red));
}

void BarSeriesRenderingTest::hoverRecolorsTheFillAndKeepsTheCap()
{
    auto scene = SceneWindow{kEdgesScene};
    if (scene.isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    auto* plot = scene.plot();
    QVERIFY2(plot, qPrintable(scene.error()));
    QVERIFY(QTest::qWaitForWindowExposed(&scene.window()));
    auto* bars = plot->findChild<BarSeries*>(QStringLiteral("edged"));
    QVERIFY(bars);

    setEdges(bars, BarSeries::Edge::ValueEdge);
    const auto probes = barProbes(scene, false, 3.0, 1.0, 4.0, 8.0);
    // The cap is inside the bar's hover area.
    const auto position = bars->mapFromScene(probes.valueEnd);
    auto event = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, position, position);
    QCoreApplication::sendEvent(bars, &event);
    QCOMPARE(bars->hoveredIndex(), 0);

    const auto image = scene.grab();
    QVERIFY(isColor(image.pixelColor(probes.middle), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(probes.valueEnd), Qt::white));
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
