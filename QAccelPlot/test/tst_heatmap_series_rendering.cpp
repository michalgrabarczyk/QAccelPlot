//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQmlExpression>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <atomic>
#include <initializer_list>
#include <limits>
#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

// A 2 × 2 grid over x 2..8 and y 2..8: row 0 (y 2..5) holds 0 and 2, row 1 (y 5..8) holds NaN
// and 2. The colormap runs from red at 0 to blue at 2.
constexpr auto kScene = R"(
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

    HeatmapSeries {
        objectName: "heatmap"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        xMin: 2
        xMax: 8
        yMin: 2
        yMax: 8
        colormap: Colormap {
            min: 0
            max: 2
            stops: [
                GradientStop { position: 0; color: "red" },
                GradientStop { position: 1; color: "blue" }
            ]
        }
        Component.onCompleted: setValues([0, 2, NaN, 2], 2)
    }
}
)";

// Shows the PlotView of kScene in a 400 × 300 window.
class SceneWindow {
public:
    SceneWindow()
    {
        window_.setColor(Qt::black);
        window_.resize(400, 300);
        component_.setData(kScene, QUrl{});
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

    HeatmapSeries* heatmap() const
    {
        return plot_->findChild<HeatmapSeries*>(QStringLiteral("heatmap"));
    }

    QImage grab()
    {
        return window_.grabWindow();
    }

    QPoint pixel(const qreal x, const qreal y) const
    {
        return {qRound(plot_->dataToPixelX(x)), qRound(plot_->dataToPixelY(y))};
    }

    // Returns the pixel whose center lies dx and dy pixels, give or take half a pixel, from the point at x and y.
    QPoint pixelNear(const qreal x, const qreal dx, const qreal y, const qreal dy) const
    {
        return {qFloor(plot_->dataToPixelX(x) + dx), qFloor(plot_->dataToPixelY(y) + dy)};
    }

private:
    QQuickWindow window_;
    QQmlEngine engine_;
    QQmlComponent component_{&engine_};
    std::unique_ptr<QObject> root_;
    PlotView* plot_{nullptr};
};

// Columns and visible cells of highCellIndicesStayExactInMixedMappings().
constexpr auto kPrecisionColumns = 1 << 20;
constexpr auto kPrecisionVisibleCells = 32;

// Set as QACCELPLOT_MAX_TEXTURE_SIZE in main(): a 2048 x 2048 data texture holds 2^22 floats.
constexpr auto kTextureLimit = 2048;
// Double values take two floats each, so these rows of kTextureLimit double cells do not fit.
constexpr auto kOversizedDoubleRows = kTextureLimit / 2 + 1;

bool isColor(const QColor& pixel, const QColor& expected, const int tolerance = 60)
{
    return std::abs(pixel.red() - expected.red()) < tolerance && std::abs(pixel.green() - expected.green()) < tolerance
        && std::abs(pixel.blue() - expected.blue()) < tolerance;
}

// Returns the color of the red-to-blue colormap of kScene at position t.
QColor rampColor(const double t)
{
    return QColor::fromRgbF(static_cast<float>(1.0 - t), 0.0f, static_cast<float>(t));
}

// Counts the warnings containing a fragment while it is alive and passes other messages on.
class WarningCounter {
public:
    explicit WarningCounter(const QString& fragment)
    {
        count_ = 0;
        fragment_ = fragment;
        previousHandler_ = qInstallMessageHandler(handle);
    }

    ~WarningCounter()
    {
        qInstallMessageHandler(previousHandler_);
    }

    WarningCounter(const WarningCounter&) = delete;
    WarningCounter& operator=(const WarningCounter&) = delete;

    int count() const
    {
        return count_;
    }

private:
    static void handle(const QtMsgType type, const QMessageLogContext& context, const QString& message)
    {
        if (type == QtWarningMsg && message.contains(fragment_)) {
            ++count_;
            return;
        }
        previousHandler_(type, context, message);
    }

    static inline std::atomic<int> count_{0};
    static inline QString fragment_;
    static inline QtMessageHandler previousHandler_{nullptr};
};

// Returns an empty string when the cells of a one-row grid over x 2..8 show the expected colors,
// otherwise the first mismatch.
QString cellRowMismatch(SceneWindow& scene, const std::initializer_list<QColor> expected, const int tolerance = 30)
{
    const auto image = scene.grab();
    auto cell = 0;
    const auto columns = static_cast<double>(expected.size());
    for (const auto& color : expected) {
        const auto pixel = image.pixelColor(scene.pixel(2.0 + 6.0 * (cell + 0.5) / columns, 5.0));
        if (!isColor(pixel, color, tolerance)) {
            return QStringLiteral("cell %1: %2, expected %3").arg(cell).arg(pixel.name(), color.name());
        }
        ++cell;
    }
    return {};
}

} // namespace

class HeatmapSeriesRenderingTest : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cellsTakeTheirColormapColor();
    void cellsFollowTheViewport();
    void colormapChangesRecolorTheCells();
    void logNormLeavesNonPositiveCellsTransparent();
    void logNormResolvesUnsetBoundsFromPositiveCells();
    void invalidColorDrawsNonFiniteCells_data();
    void invalidColorDrawsNonFiniteCells();
    void invalidColorDrawsNonPositiveCellsUnderLogScale_data();
    void invalidColorDrawsNonPositiveCellsUnderLogScale();
    void translucentInvalidColorBlends();
    void resetInvalidColorLeavesCellsTransparent();
    void invalidColorLeavesAreasOutsideTheGridTransparent();
    void valuesPastTheBoundsTakeOverAndUnder_data();
    void valuesPastTheBoundsTakeOverAndUnder();
    void reversedValueRangeKeepsOverPastMax_data();
    void reversedValueRangeKeepsOverPastMax();
    void reversedRampKeepsOverAndUnderOnTheSameValues();
    void logScaleTakesUnderBelowMinAndInvalidAtZero_data();
    void logScaleTakesUnderBelowMinAndInvalidAtZero();
    void unsetUnderKeepsClampingBelowMin();
    void translucentOverColorBlends();
    void resetOverColorRestoresClamping();
    void doubleValuesJustPastTheBoundsInsideAWideSpread();
    void logScaleDoubleValuesJustPastTheBoundsInsideAWideSpread();
    void thresholdsInsideTheRangeTakeOverAndUnder_data();
    void thresholdsInsideTheRangeTakeOverAndUnder();
    void thresholdsReplaceTheBounds();
    void thresholdsStayPutWhenTheRangeMoves();
    void thresholdsIgnoreReversal_data();
    void thresholdsIgnoreReversal();
    void thresholdWithoutItsColorKeepsTheRamp();
    void overlappingThresholdsTakeUnder();
    void logScaleThresholdsCompareValues();
    void logScaleThresholdsAtOrBelowZero();
    void doubleValuesJustPastTheThresholdsInsideAWideSpread();
    void newValuesAndEdgesRedrawTheGrid();
    void linearCellsOnLogAxes();
    void linearCellsClipAtZeroOnLogAxis();
    void logCellsOnLinearAndLogAxes();
    void logSpacingWithNonPositiveEdgeDrawsNothing();
    void highCellIndicesStayExactInMixedMappings();
    void infiniteEdgeDrawsNothing();
    void tooManyColumnsDrawNothing();
    void doubleValuesResolveSmallStepsOnALargeOffset();
    void narrowColormapWindowInsideAWideDoubleSpread();
    void logNormMapsDoubleValues();
    void oversizedDoubleGridDrawsNothing();
    void qmlReadsCellRecords();
    void selectedCellsTakeTheFillColor();
    void translucentFillBlendsOverTheCell();
    void fillCoversSelectedInvalidCells();
    void fillColorChangesRedraw();
    void emptyOrDetachedSelectionDrawsLikeNone();
    void outlineFollowsTheRegionBoundary();
    void outlineFillsInnerCorners();
    void outlineFollowsReversedEdges();
    void outlineFollowsLogMappings();
    void borderChangesRedraw();
    void unselectedFillCoversOtherCellsWhileSelected();
    void styleDefaultsComeFromTheTheme();

private:
    std::unique_ptr<SceneWindow> scene_;
};

void HeatmapSeriesRenderingTest::init()
{
    scene_ = std::make_unique<SceneWindow>();
    if (scene_->isSoftware()) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    QVERIFY2(scene_->plot(), qPrintable(scene_->error()));
    QVERIFY(scene_->heatmap());
    QVERIFY(QTest::qWaitForWindowExposed(&scene_->window()));
}

void HeatmapSeriesRenderingTest::cellsTakeTheirColormapColor()
{
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::blue));
    // The NaN cell is transparent, and nothing is drawn outside the grid.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(8.5, 6.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 1.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 8.5)), Qt::black));
    // Cell edges fall where the grid edges put them.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.9, 2.1)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.1, 2.1)), Qt::blue));
}

void HeatmapSeriesRenderingTest::cellsFollowTheViewport()
{
    auto* plot = scene_->plot();
    plot->xAxis()->setViewportMin(3.0);
    plot->xAxis()->setViewportMax(7.0);
    plot->yAxis()->setViewportMin(-2.0);
    plot->yAxis()->setViewportMax(4.0);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.5, 3.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.5, 3.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.5, 1.0)), Qt::black));
}

void HeatmapSeriesRenderingTest::colormapChangesRecolorTheCells()
{
    scene_->heatmap()->colormap()->setReversed(true);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::red));

    // A wider range moves the value 2 to the middle of the ramp.
    scene_->heatmap()->colormap()->setReversed(false);
    scene_->heatmap()->colormap()->setMax(4.0);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), QColor{128, 0, 128}));
}

void HeatmapSeriesRenderingTest::logNormLeavesNonPositiveCellsTransparent()
{
    auto* colormap = scene_->heatmap()->colormap();
    colormap->setRange(1.0, 2.0);
    colormap->setLogScale(true);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::logNormResolvesUnsetBoundsFromPositiveCells()
{
    auto* heatmap = scene_->heatmap();
    heatmap->colormap()->setRange(std::numeric_limits<qreal>::quiet_NaN(), std::numeric_limits<qreal>::quiet_NaN());
    heatmap->colormap()->setLogScale(true);
    // Row 0 (y 2..5) holds 0 and 1, row 1 (y 5..8) holds 10 and 100.
    heatmap->setValuesF({0.0f, 1.0f, 10.0f, 100.0f}, 2, 2);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), QColor{128, 0, 128}));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::invalidColorDrawsNonFiniteCells_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("float") << false;
    QTest::newRow("double") << true;
}

void HeatmapSeriesRenderingTest::invalidColorDrawsNonFiniteCells()
{
    QFETCH(const bool, doubles);
    auto* heatmap = scene_->heatmap();
    heatmap->colormap()->extremes()->setInvalidColor(Qt::green);
    // Row 0 (y 2..5) holds 0 and +Inf, row 1 (y 5..8) holds NaN and -Inf.
    const auto infinity = std::numeric_limits<double>::infinity();
    const auto nan = std::numeric_limits<double>::quiet_NaN();
    if (doubles) {
        heatmap->setValues({0.0, infinity, nan, -infinity}, 2, 2);
    } else {
        heatmap->setValuesF({0.0f, static_cast<float>(infinity), static_cast<float>(nan), static_cast<float>(-infinity)}, 2, 2);
    }
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::green));
}

void HeatmapSeriesRenderingTest::invalidColorDrawsNonPositiveCellsUnderLogScale_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("float") << false;
    QTest::newRow("double") << true;
}

void HeatmapSeriesRenderingTest::invalidColorDrawsNonPositiveCellsUnderLogScale()
{
    QFETCH(const bool, doubles);
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->setRange(1.0, 2.0);
    colormap->setLogScale(true);
    colormap->extremes()->setInvalidColor(Qt::green);
    // Row 0 (y 2..5) holds 0 and 2, row 1 (y 5..8) holds -1 and 0.5, below the range.
    if (doubles) {
        heatmap->setValues({0.0, 2.0, -1.0, 0.5}, 2, 2);
    } else {
        heatmap->setValuesF({0.0f, 2.0f, -1.0f, 0.5f}, 2, 2);
    }
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::green));
    // A positive value below the range takes the ramp end, not the invalid color.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::translucentInvalidColorBlends()
{
    scene_->heatmap()->colormap()->extremes()->setInvalidColor(QColor{0, 255, 0, 128});
    const auto image = scene_->grab();
    // Half green over the black plot area.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), QColor{0, 128, 0}, 30));
}

void HeatmapSeriesRenderingTest::resetInvalidColorLeavesCellsTransparent()
{
    auto* colormap = scene_->heatmap()->colormap();
    colormap->extremes()->setInvalidColor(Qt::green);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::green));

    colormap->extremes()->resetInvalidColor();
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::invalidColorLeavesAreasOutsideTheGridTransparent()
{
    auto* heatmap = scene_->heatmap();
    heatmap->colormap()->extremes()->setInvalidColor(Qt::green);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(8.5, 6.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 1.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 8.5)), Qt::black));

    // Log-spaced cells place nothing at or below zero.
    heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    heatmap->setXMin(1.0);
    heatmap->setXMax(100.0);
    auto* plot = scene_->plot();
    plot->xAxis()->setViewportMin(-50.0);
    plot->xAxis()->setViewportMax(200.0);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.0, 6.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(-20.0, 6.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(0.5, 6.5)), Qt::black));
}

void HeatmapSeriesRenderingTest::valuesPastTheBoundsTakeOverAndUnder_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("float") << false;
    QTest::newRow("double") << true;
}

void HeatmapSeriesRenderingTest::valuesPastTheBoundsTakeOverAndUnder()
{
    QFETCH(const bool, doubles);
    auto* heatmap = scene_->heatmap();
    auto* extremes = heatmap->colormap()->extremes();
    extremes->setOverColor(Qt::yellow);
    extremes->setUnderColor(Qt::green);
    // Row 0 (y 2..5) holds -1 and 3, past the range 0..2; row 1 (y 5..8) holds its bounds 0 and 2.
    if (doubles) {
        heatmap->setValues({-1.0, 3.0, 0.0, 2.0}, 2, 2);
    } else {
        heatmap->setValuesF({-1.0f, 3.0f, 0.0f, 2.0f}, 2, 2);
    }
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::reversedValueRangeKeepsOverPastMax_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("float") << false;
    QTest::newRow("double") << true;
}

void HeatmapSeriesRenderingTest::reversedValueRangeKeepsOverPastMax()
{
    QFETCH(const bool, doubles);
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->setRange(2.0, 0.0);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setUnderColor(Qt::green);
    // -1 lies past max (0), 3 past min (2); the bounds themselves take the ramp.
    if (doubles) {
        heatmap->setValues({-1.0, 3.0, 0.0, 2.0}, 2, 2);
    } else {
        heatmap->setValuesF({-1.0f, 3.0f, 0.0f, 2.0f}, 2, 2);
    }
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::reversedRampKeepsOverAndUnderOnTheSameValues()
{
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->setReversed(true);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setUnderColor(Qt::green);
    heatmap->setValuesF({-1.0f, 3.0f, 0.0f, 2.0f}, 2, 2);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::logScaleTakesUnderBelowMinAndInvalidAtZero_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("float") << false;
    QTest::newRow("double") << true;
}

void HeatmapSeriesRenderingTest::logScaleTakesUnderBelowMinAndInvalidAtZero()
{
    QFETCH(const bool, doubles);
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->setRange(1.0, 2.0);
    colormap->setLogScale(true);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setUnderColor(Qt::green);
    colormap->extremes()->setInvalidColor(Qt::magenta);
    // Row 0 (y 2..5) holds 0 and 0.5, row 1 (y 5..8) holds 4 and 1.
    if (doubles) {
        heatmap->setValues({0.0, 0.5, 4.0, 1.0}, 2, 2);
    } else {
        heatmap->setValuesF({0.0f, 0.5f, 4.0f, 1.0f}, 2, 2);
    }
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::magenta));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::yellow));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::unsetUnderKeepsClampingBelowMin()
{
    auto* heatmap = scene_->heatmap();
    heatmap->colormap()->extremes()->setOverColor(Qt::yellow);
    heatmap->setValuesF({-1.0f, 3.0f, 0.0f, 2.0f}, 2, 2);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::yellow));
}

void HeatmapSeriesRenderingTest::translucentOverColorBlends()
{
    auto* heatmap = scene_->heatmap();
    heatmap->colormap()->extremes()->setOverColor(QColor{255, 255, 0, 128});
    heatmap->setValuesF({-1.0f, 3.0f, 0.0f, 2.0f}, 2, 2);
    const auto image = scene_->grab();
    // Half yellow over the black plot area.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), QColor{128, 128, 0}, 30));
}

void HeatmapSeriesRenderingTest::resetOverColorRestoresClamping()
{
    auto* heatmap = scene_->heatmap();
    auto* extremes = heatmap->colormap()->extremes();
    extremes->setOverColor(Qt::yellow);
    heatmap->setValuesF({-1.0f, 3.0f, 0.0f, 2.0f}, 2, 2);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::yellow));

    extremes->resetOverColor();
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::doubleValuesJustPastTheBoundsInsideAWideSpread()
{
    // Six cells over x 2..8 spread over 0..2e6, under a window of 4e-3 around 1e6. The second and
    // fifth cells lie 1e-4 past the bounds, far below the float spacing of 1e6.
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setUnderColor(Qt::green);
    heatmap->setValues({0.0, 1e6 + 0.0009, 1e6 + 0.001, 1e6 + 0.005, 1e6 + 0.0051, 2e6}, 6, 1);
    colormap->setRange(1e6 + 0.001, 1e6 + 0.005);
    const auto image = scene_->grab();
    const auto expected = {QColor{Qt::green}, QColor{Qt::green}, QColor{Qt::red}, QColor{Qt::blue}, QColor{Qt::yellow}, QColor{Qt::yellow}};
    auto cell = 0;
    for (const auto& color : expected) {
        const auto pixel = image.pixelColor(scene_->pixel(2.5 + cell, 5.0));
        QVERIFY2(isColor(pixel, color, 20), qPrintable(QStringLiteral("cell %1: %2, expected %3").arg(cell).arg(pixel.name(), color.name())));
        ++cell;
    }
}

void HeatmapSeriesRenderingTest::logScaleDoubleValuesJustPastTheBoundsInsideAWideSpread()
{
    // Six cells over x 2..8 spread over 1..4e6, under the log range 1e6..2e6. The second and fifth
    // cells lie 0.01 past the bounds, within the float spacing of the bounds.
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setUnderColor(Qt::green);
    heatmap->setValues({1.0, 1e6 - 0.01, 1e6, 2e6, 2e6 + 0.01, 4e6}, 6, 1);
    colormap->setRange(1e6, 2e6);
    colormap->setLogScale(true);
    const auto image = scene_->grab();
    const auto expected = {QColor{Qt::green}, QColor{Qt::green}, QColor{Qt::red}, QColor{Qt::blue}, QColor{Qt::yellow}, QColor{Qt::yellow}};
    auto cell = 0;
    for (const auto& color : expected) {
        const auto pixel = image.pixelColor(scene_->pixel(2.5 + cell, 5.0));
        QVERIFY2(isColor(pixel, color, 20), qPrintable(QStringLiteral("cell %1: %2, expected %3").arg(cell).arg(pixel.name(), color.name())));
        ++cell;
    }
}

void HeatmapSeriesRenderingTest::thresholdsInsideTheRangeTakeOverAndUnder_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("float") << false;
    QTest::newRow("double") << true;
}

void HeatmapSeriesRenderingTest::thresholdsInsideTheRangeTakeOverAndUnder()
{
    QFETCH(const bool, doubles);
    auto* heatmap = scene_->heatmap();
    auto* extremes = heatmap->colormap()->extremes();
    extremes->setUnderColor(Qt::green);
    extremes->setUnderThreshold(0.5);
    extremes->setOverColor(Qt::yellow);
    extremes->setOverThreshold(1.5);
    // Inside the range 0..2, the values at the thresholds keep the ramp.
    if (doubles) {
        heatmap->setValues({-1.0, 0.25, 0.5, 1.5, 1.75, 3.0}, 6, 1);
    } else {
        heatmap->setValuesF({-1.0f, 0.25f, 0.5f, 1.5f, 1.75f, 3.0f}, 6, 1);
    }
    const auto mismatch = cellRowMismatch(*scene_, {Qt::green, Qt::green, rampColor(0.25), rampColor(0.75), Qt::yellow, Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::thresholdsReplaceTheBounds()
{
    // Past the bounds 0 and 2 but not past the thresholds, values clamp to the ramp ends.
    auto* heatmap = scene_->heatmap();
    auto* extremes = heatmap->colormap()->extremes();
    extremes->setUnderColor(Qt::green);
    extremes->setUnderThreshold(-1.0);
    extremes->setOverColor(Qt::yellow);
    extremes->setOverThreshold(3.0);
    heatmap->setValues({-2.0, -0.5, 0.0, 2.0, 2.5, 4.0}, 6, 1);
    const auto mismatch = cellRowMismatch(*scene_, {Qt::green, Qt::red, Qt::red, Qt::blue, Qt::blue, Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::thresholdsStayPutWhenTheRangeMoves()
{
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->extremes()->setUnderColor(Qt::green);
    colormap->extremes()->setUnderThreshold(0.5);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setOverThreshold(1.5);
    heatmap->setValues({0.25, 1.0, 1.75}, 3, 1);
    auto mismatch = cellRowMismatch(*scene_, {Qt::green, rampColor(0.5), Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));

    // As a color bar drag sets it: 1.75 now lies well inside the range but still past the threshold.
    colormap->setRange(0.0, 4.0);
    mismatch = cellRowMismatch(*scene_, {Qt::green, rampColor(0.25), Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::thresholdsIgnoreReversal_data()
{
    QTest::addColumn<bool>("reversedRange");
    QTest::addColumn<bool>("reversedRamp");
    QTest::newRow("reversed range") << true << false;
    QTest::newRow("reversed ramp") << false << true;
    QTest::newRow("both") << true << true;
}

void HeatmapSeriesRenderingTest::thresholdsIgnoreReversal()
{
    QFETCH(const bool, reversedRange);
    QFETCH(const bool, reversedRamp);
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    if (reversedRange) {
        colormap->setRange(2.0, 0.0);
    }
    colormap->setReversed(reversedRamp);
    colormap->extremes()->setUnderColor(Qt::green);
    colormap->extremes()->setUnderThreshold(0.5);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setOverThreshold(1.5);
    // Numerically below 0.5 takes under and above 1.5 over; 1 sits mid-ramp either way.
    heatmap->setValues({0.25, 1.0, 1.75}, 3, 1);
    const auto mismatch = cellRowMismatch(*scene_, {Qt::green, rampColor(0.5), Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::thresholdWithoutItsColorKeepsTheRamp()
{
    auto* heatmap = scene_->heatmap();
    auto* extremes = heatmap->colormap()->extremes();
    extremes->setOverThreshold(1.5);
    extremes->setUnderColor(Qt::green);
    extremes->setUnderThreshold(0.5);
    heatmap->setValues({0.25, 1.75, 3.0}, 3, 1);
    const auto mismatch = cellRowMismatch(*scene_, {Qt::green, rampColor(0.875), Qt::blue});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::overlappingThresholdsTakeUnder()
{
    // 1 lies both below the under threshold and above the over threshold.
    auto* heatmap = scene_->heatmap();
    auto* extremes = heatmap->colormap()->extremes();
    extremes->setUnderColor(Qt::green);
    extremes->setUnderThreshold(1.5);
    extremes->setOverColor(Qt::yellow);
    extremes->setOverThreshold(0.5);
    heatmap->setValues({0.25, 1.0, 1.75}, 3, 1);
    const auto mismatch = cellRowMismatch(*scene_, {Qt::green, Qt::green, Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::logScaleThresholdsCompareValues()
{
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->setRange(1.0, 100.0);
    colormap->setLogScale(true);
    colormap->extremes()->setInvalidColor(Qt::magenta);
    colormap->extremes()->setUnderColor(Qt::green);
    colormap->extremes()->setUnderThreshold(2.0);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setOverThreshold(50.0);
    // 0 stays unmappable; 2 sits at log10(2) / 2 on the ramp.
    heatmap->setValues({0.0, 0.5, 1.5, 2.0, 10.0, 60.0}, 6, 1);
    const auto mismatch = cellRowMismatch(*scene_, {Qt::magenta, Qt::green, Qt::green, rampColor(0.1505), rampColor(0.5), Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::logScaleThresholdsAtOrBelowZero()
{
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->setRange(1.0, 100.0);
    colormap->setLogScale(true);
    colormap->extremes()->setInvalidColor(Qt::magenta);
    colormap->extremes()->setUnderColor(Qt::green);
    colormap->extremes()->setOverColor(Qt::yellow);
    // No mappable value lies below -1, so 0.5 clamps to the ramp start.
    colormap->extremes()->setUnderThreshold(-1.0);
    heatmap->setValues({0.0, 0.5, 10.0, 1000.0}, 4, 1);
    auto mismatch = cellRowMismatch(*scene_, {Qt::magenta, Qt::red, rampColor(0.5), Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));

    // Every mappable value lies above 0.
    colormap->extremes()->setOverThreshold(0.0);
    mismatch = cellRowMismatch(*scene_, {Qt::magenta, Qt::yellow, Qt::yellow, Qt::yellow});
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::doubleValuesJustPastTheThresholdsInsideAWideSpread()
{
    // Six cells spread over 0..2e6, with an unset range and thresholds 4e-3 apart around 1e6. The
    // second and fifth cells lie 1e-4 past them, far below the float spacing of 1e6.
    auto* heatmap = scene_->heatmap();
    auto* colormap = heatmap->colormap();
    colormap->resetMin();
    colormap->resetMax();
    colormap->extremes()->setUnderColor(Qt::green);
    colormap->extremes()->setUnderThreshold(1e6 + 0.001);
    colormap->extremes()->setOverColor(Qt::yellow);
    colormap->extremes()->setOverThreshold(1e6 + 0.005);
    heatmap->setValues({0.0, 1e6 + 0.0009, 1e6 + 0.001, 1e6 + 0.005, 1e6 + 0.0051, 2e6}, 6, 1);
    const auto mismatch = cellRowMismatch(*scene_, {Qt::green, Qt::green, rampColor(0.5), rampColor(0.5), Qt::yellow, Qt::yellow}, 20);
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

void HeatmapSeriesRenderingTest::newValuesAndEdgesRedrawTheGrid()
{
    auto* heatmap = scene_->heatmap();
    // One row of three cells over x 1..4 and y 0..1.
    heatmap->setValuesF({2.0f, 0.0f, 2.0f}, 3, 1);
    heatmap->setXMin(1.0);
    heatmap->setXMax(4.0);
    heatmap->setYMin(0.0);
    heatmap->setYMax(1.0);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.5, 0.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(2.5, 0.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 0.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.5, 0.5)), Qt::black));
}

void HeatmapSeriesRenderingTest::linearCellsOnLogAxes()
{
    auto* plot = scene_->plot();
    for (auto* axis : {plot->xAxis(), plot->yAxis()}) {
        axis->setViewportMin(1.0);
        axis->setLogScale(true);
    }
    // Column and row edges 2, 5, 8.
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.9, 4.9)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.2, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(4.5, 5.2)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(7.5, 7.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(9.0, 3.5)), Qt::black));
}

void HeatmapSeriesRenderingTest::linearCellsClipAtZeroOnLogAxis()
{
    // Column edges -4, 2, 8: column 0 shows from the axis start up to 2.
    scene_->heatmap()->setXMin(-4.0);
    auto* axis = scene_->plot()->xAxis();
    axis->setViewportMin(0.1);
    axis->setLogScale(true);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(0.12, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.8, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(2.5, 3.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::logCellsOnLinearAndLogAxes()
{
    auto* heatmap = scene_->heatmap();
    heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    heatmap->setYSpacing(HeatmapSeries::Spacing::Log);
    // Column and row edges 1, 10, 100.
    heatmap->setXMin(1.0);
    heatmap->setXMax(100.0);
    heatmap->setYMin(1.0);
    heatmap->setYMax(100.0);
    auto* plot = scene_->plot();
    plot->xAxis()->setViewportMax(200.0);
    plot->yAxis()->setViewportMax(200.0);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.0, 5.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(13.0, 5.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.0, 13.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(50.0, 50.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(170.0, 5.0)), Qt::black));

    for (auto* axis : {plot->xAxis(), plot->yAxis()}) {
        axis->setViewportMin(0.5);
        axis->setLogScale(true);
    }
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(9.0, 5.0)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(11.0, 5.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(5.0, 11.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(50.0, 50.0)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(0.8, 5.0)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(170.0, 5.0)), Qt::black));
}

void HeatmapSeriesRenderingTest::logSpacingWithNonPositiveEdgeDrawsNothing()
{
    auto* heatmap = scene_->heatmap();
    heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));

    QTest::ignoreMessage(QtWarningMsg, "HeatmapSeries with Log spacing needs positive grid edges in that dimension; the heatmap is not drawn.");
    heatmap->setXMin(0.0);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::black));

    heatmap->setXMin(2.0);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::highCellIndicesStayExactInMixedMappings()
{
    auto values = std::vector<float>(kPrecisionColumns);
    for (auto i = 0; i < kPrecisionColumns; ++i) {
        values[static_cast<std::size_t>(i)] = i % 2 == 0 ? 0.0f : 2.0f;
    }
    auto* heatmap = scene_->heatmap();
    heatmap->setValuesF(std::move(values), kPrecisionColumns, 1);
    heatmap->setYMin(0.0);
    heatmap->setYMax(10.0);
    auto* axis = scene_->plot()->xAxis();
    const auto checkCells = [this](const int first, const auto& center) {
        const auto image = scene_->grab();
        for (auto cell = first; cell < first + kPrecisionVisibleCells; ++cell) {
            const auto expected = cell % 2 == 0 ? QColor{Qt::red} : QColor{Qt::blue};
            QVERIFY2(isColor(image.pixelColor(scene_->pixel(center(cell), 5.0)), expected), qPrintable(QStringLiteral("cell %1").arg(cell)));
        }
    };

    // Linear cells [i, i + 1] on a log axis.
    constexpr auto kLinearFirst = 1'000'000;
    heatmap->setXMin(0.0);
    heatmap->setXMax(kPrecisionColumns);
    axis->setViewportMin(kLinearFirst);
    axis->setViewportMax(kLinearFirst + kPrecisionVisibleCells);
    axis->setLogScale(true);
    checkCells(kLinearFirst, [](const int cell) { return cell + 0.5; });
    if (QTest::currentTestFailed()) {
        return;
    }

    // Log cells over six decades on a linear axis, near 900000.
    const auto edge = [](const double cell) { return std::pow(10.0, 6.0 * cell / kPrecisionColumns); };
    const auto logFirst = static_cast<int>(std::ceil(std::log10(900'000.0) / 6.0 * kPrecisionColumns));
    heatmap->setXMin(1.0);
    heatmap->setXMax(1'000'000.0);
    heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    axis->setLogScale(false);
    axis->setViewportMin(edge(logFirst));
    axis->setViewportMax(edge(logFirst + kPrecisionVisibleCells));
    checkCells(logFirst, [&edge](const int cell) { return edge(cell + 0.5); });
}

void HeatmapSeriesRenderingTest::infiniteEdgeDrawsNothing()
{
    auto* heatmap = scene_->heatmap();
    heatmap->setXMax(std::numeric_limits<qreal>::infinity());
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(9.5, 3.5)), Qt::black));

    heatmap->setXMax(8.0);
    heatmap->setXMin(-std::numeric_limits<qreal>::infinity());
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::black));

    heatmap->setXMin(2.0);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::tooManyColumnsDrawNothing()
{
    constexpr auto kColumns = (1 << 24) + 1;
    auto* heatmap = scene_->heatmap();
    const auto warnings = WarningCounter{QStringLiteral("columns or rows are not drawn")};

    heatmap->setValuesF(std::vector<float>(kColumns, 2.0f), kColumns, 1);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::black));
    QCOMPARE(warnings.count(), 1);
    // Further frames do not warn again.
    heatmap->setXMax(9.0);
    image = scene_->grab();
    QCOMPARE(warnings.count(), 1);

    heatmap->setValuesF({0.0f, 2.0f}, 2, 1);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));

    heatmap->setValuesF(std::vector<float>(kColumns, 2.0f), kColumns, 1);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QCOMPARE(warnings.count(), 2);
}

void HeatmapSeriesRenderingTest::doubleValuesResolveSmallStepsOnALargeOffset()
{
    // Six cells over x 2..8 holding 1e6 + k * 1e-3, under a window from the first to the last value.
    constexpr auto kCells = 6;
    auto values = std::vector<double>(kCells);
    for (auto k = 0; k < kCells; ++k) {
        values[static_cast<std::size_t>(k)] = 1e6 + k * 1e-3;
    }
    auto* heatmap = scene_->heatmap();
    heatmap->setValues(std::move(values), kCells, 1);
    heatmap->colormap()->setRange(1e6, 1e6 + (kCells - 1) * 1e-3);
    const auto image = scene_->grab();
    for (auto k = 0; k < kCells; ++k) {
        const auto pixel = image.pixelColor(scene_->pixel(2.5 + k, 5.0));
        const auto expected = rampColor(k / (kCells - 1.0));
        QVERIFY2(isColor(pixel, expected, 20), qPrintable(QStringLiteral("cell %1: %2, expected %3").arg(k).arg(pixel.name(), expected.name())));
    }
}

void HeatmapSeriesRenderingTest::narrowColormapWindowInsideAWideDoubleSpread()
{
    // Five cells over x 2..7 spread over 0..2e6, under a window of 4e-3 around 1e6.
    auto* heatmap = scene_->heatmap();
    heatmap->setXMax(7.0);
    heatmap->setValues({0.0, 1e6 + 0.001, 1e6 + 0.003, 1e6 + 0.005, 2e6}, 5, 1);
    heatmap->colormap()->setRange(1e6 + 0.001, 1e6 + 0.005);
    const auto image = scene_->grab();
    const auto expected = {QColor{Qt::red}, QColor{Qt::red}, rampColor(0.5), QColor{Qt::blue}, QColor{Qt::blue}};
    auto cell = 0;
    for (const auto& color : expected) {
        const auto pixel = image.pixelColor(scene_->pixel(2.5 + cell, 5.0));
        QVERIFY2(isColor(pixel, color, 20), qPrintable(QStringLiteral("cell %1: %2, expected %3").arg(cell).arg(pixel.name(), color.name())));
        ++cell;
    }
}

void HeatmapSeriesRenderingTest::logNormMapsDoubleValues()
{
    auto* heatmap = scene_->heatmap();
    heatmap->colormap()->setRange(std::numeric_limits<qreal>::quiet_NaN(), std::numeric_limits<qreal>::quiet_NaN());
    heatmap->colormap()->setLogScale(true);
    // Row 0 (y 2..5) holds 0 and 1, row 1 (y 5..8) holds 10 and 100.
    heatmap->setValues({0.0, 1.0, 10.0, 100.0}, 2, 2);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), QColor{128, 0, 128}));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::blue));
}

void HeatmapSeriesRenderingTest::oversizedDoubleGridDrawsNothing()
{
    constexpr auto kCells = static_cast<std::size_t>(kTextureLimit) * kOversizedDoubleRows;
    auto* heatmap = scene_->heatmap();
    const auto warnings = WarningCounter{QStringLiteral("the series is not drawn")};

    heatmap->setValues(std::vector<double>(kCells, 2.0), kTextureLimit, kOversizedDoubleRows);
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::black));
    QCOMPARE(warnings.count(), 1);

    // The same grid fits as floats.
    heatmap->setValuesF(std::vector<float>(kCells, 2.0f), kTextureLimit, kOversizedDoubleRows);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
    QCOMPARE(warnings.count(), 1);
}

void HeatmapSeriesRenderingTest::qmlReadsCellRecords()
{
    auto* heatmap = scene_->heatmap();
    // The series fills the plot area, so its local pixels are the plot's minus the plot area origin.
    const auto origin = scene_->plot()->plotRect().topLeft();
    const auto position = QPointF{scene_->pixel(6.5, 3.5)} - origin;
    auto expression = QQmlExpression{
        qmlContext(heatmap), heatmap, QStringLiteral("inspection.recordAtPosition(Qt.point(%1, %2)).fields.value").arg(position.x()).arg(position.y())};
    QCOMPARE(expression.evaluate().toDouble(), 2.0);
    QVERIFY(!expression.hasError());
}

void HeatmapSeriesRenderingTest::selectedCellsTakeTheFillColor()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::green);
    selection.setSeries(scene_->heatmap());
    selection.select(0, 0);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::black));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.0, 1.0)), Qt::black));
}

void HeatmapSeriesRenderingTest::translucentFillBlendsOverTheCell()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(QColor{255, 255, 255, 128});
    selection.setSeries(scene_->heatmap());
    selection.select(0, 1);
    const auto image = scene_->grab();
    // Half white over the blue cell.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), QColor{128, 128, 255}, 30));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
}

void HeatmapSeriesRenderingTest::fillCoversSelectedInvalidCells()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(QColor{0, 255, 0, 128});
    selection.setSeries(scene_->heatmap());
    selection.select(1, 0);
    const auto image = scene_->grab();
    // Half green over the black plot area behind the transparent NaN cell.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), QColor{0, 128, 0}, 30));
}

void HeatmapSeriesRenderingTest::fillColorChangesRedraw()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::green);
    selection.setSeries(scene_->heatmap());
    selection.select(0, 0);
    QVERIFY(isColor(scene_->grab().pixelColor(scene_->pixel(3.5, 3.5)), Qt::green));

    selection.setFillColor(Qt::yellow);
    QVERIFY(isColor(scene_->grab().pixelColor(scene_->pixel(3.5, 3.5)), Qt::yellow));

    selection.deselect(0, 0);
    selection.select(1, 1);
    const auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::yellow));
}

void HeatmapSeriesRenderingTest::emptyOrDetachedSelectionDrawsLikeNone()
{
    const auto reference = scene_->grab();
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::green);
    selection.setSeries(scene_->heatmap());
    QCOMPARE(scene_->grab(), reference);

    selection.selectBlock(0, 0, 1, 1);
    QVERIFY(scene_->grab() != reference);
    selection.clearSelection();
    QCOMPARE(scene_->grab(), reference);

    selection.selectBlock(0, 0, 1, 1);
    QVERIFY(scene_->grab() != reference);
    selection.setSeries(nullptr);
    QCOMPARE(scene_->grab(), reference);
}

void HeatmapSeriesRenderingTest::outlineFollowsTheRegionBoundary()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::transparent);
    selection.border()->setColor(Qt::green);
    selection.border()->setWidth(4.0);
    selection.setSeries(scene_->heatmap());
    // Row 0, y 2..5: the red and the blue cell.
    selection.selectBlock(0, 0, 0, 1);
    const auto image = scene_->grab();
    const auto colorNear = [&](const qreal x, const qreal dx, const qreal y, const qreal dy) { return image.pixelColor(scene_->pixelNear(x, dx, y, dy)); };
    // Inside the grid edges and the edge to row 1.
    QVERIFY(isColor(colorNear(2.0, 2.0, 3.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(8.0, -2.0, 3.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(3.5, 0.0, 2.0, -2.0), Qt::green));
    QVERIFY(isColor(colorNear(6.5, 0.0, 2.0, -2.0), Qt::green));
    QVERIFY(isColor(colorNear(3.5, 0.0, 5.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(6.5, 0.0, 5.0, 2.0), Qt::green));
    // No line between the two selected cells, none past the width, none outside the region.
    QVERIFY(isColor(colorNear(5.0, -2.0, 3.5, 0.0), Qt::red));
    QVERIFY(isColor(colorNear(5.0, 2.0, 3.5, 0.0), Qt::blue));
    QVERIFY(isColor(colorNear(2.0, 8.0, 3.5, 0.0), Qt::red));
    QVERIFY(isColor(colorNear(6.5, 0.0, 5.0, -2.0), Qt::blue));
    QVERIFY(isColor(colorNear(2.0, -2.0, 3.5, 0.0), Qt::black));
}

void HeatmapSeriesRenderingTest::outlineFillsInnerCorners()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::transparent);
    selection.border()->setColor(Qt::green);
    selection.border()->setWidth(4.0);
    selection.setSeries(scene_->heatmap());
    // An L around the unselected NaN cell at x 2..5, y 5..8.
    selection.selectBlock(0, 0, 0, 1);
    selection.select(1, 1);
    const auto image = scene_->grab();
    const auto colorNear = [&](const qreal x, const qreal dx, const qreal y, const qreal dy) { return image.pixelColor(scene_->pixelNear(x, dx, y, dy)); };
    // The blue cell at x 5..8, y 2..5 touches the NaN cell only at its corner.
    QVERIFY(isColor(colorNear(5.0, 2.0, 5.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(5.0, 6.0, 5.0, 6.0), Qt::blue));
    QVERIFY(isColor(colorNear(5.0, -2.0, 5.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(5.0, 2.0, 5.0, -2.0), Qt::green));
    QVERIFY(isColor(colorNear(6.5, 0.0, 5.0, 2.0), Qt::blue));
    QVERIFY(isColor(colorNear(6.5, 0.0, 5.0, -2.0), Qt::blue));
}

void HeatmapSeriesRenderingTest::outlineFollowsReversedEdges()
{
    auto* heatmap = scene_->heatmap();
    // Column 0 and row 0 now lie at x 5..8 and y 5..8.
    heatmap->setXMin(8.0);
    heatmap->setXMax(2.0);
    heatmap->setYMin(8.0);
    heatmap->setYMax(2.0);
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::transparent);
    selection.border()->setColor(Qt::green);
    selection.border()->setWidth(4.0);
    selection.setSeries(heatmap);
    selection.select(0, 0);
    const auto image = scene_->grab();
    const auto colorNear = [&](const qreal x, const qreal dx, const qreal y, const qreal dy) { return image.pixelColor(scene_->pixelNear(x, dx, y, dy)); };
    QVERIFY(isColor(colorNear(5.0, 2.0, 6.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(8.0, -2.0, 6.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(6.5, 0.0, 5.0, -2.0), Qt::green));
    QVERIFY(isColor(colorNear(6.5, 0.0, 8.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(6.5, 0.0, 6.5, 0.0), Qt::red));
    QVERIFY(isColor(colorNear(5.0, -2.0, 6.5, 0.0), Qt::blue));
}

void HeatmapSeriesRenderingTest::outlineFollowsLogMappings()
{
    auto* heatmap = scene_->heatmap();
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::transparent);
    selection.border()->setColor(Qt::green);
    selection.border()->setWidth(4.0);
    selection.setSeries(heatmap);
    selection.select(0, 0);

    // Linear cells on log axes: column and row edges 2, 5, 8.
    auto* plot = scene_->plot();
    for (auto* axis : {plot->xAxis(), plot->yAxis()}) {
        axis->setViewportMin(1.0);
        axis->setLogScale(true);
    }
    auto image = scene_->grab();
    const auto colorNear = [&](const qreal x, const qreal dx, const qreal y, const qreal dy) { return image.pixelColor(scene_->pixelNear(x, dx, y, dy)); };
    QVERIFY(isColor(colorNear(2.0, 2.0, 3.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(5.0, -2.0, 3.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(5.0, 2.0, 3.5, 0.0), Qt::blue));
    QVERIFY(isColor(colorNear(3.5, 0.0, 5.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(3.5, 0.0, 3.5, 0.0), Qt::red));

    // Log-spaced cells on linear axes: column and row edges 1, 10, 100.
    for (auto* axis : {plot->xAxis(), plot->yAxis()}) {
        axis->setLogScale(false);
        axis->setViewportMin(0.0);
        axis->setViewportMax(200.0);
    }
    heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    heatmap->setYSpacing(HeatmapSeries::Spacing::Log);
    heatmap->setXMin(1.0);
    heatmap->setXMax(100.0);
    heatmap->setYMin(1.0);
    heatmap->setYMax(100.0);
    image = scene_->grab();
    QVERIFY(isColor(colorNear(10.0, -2.0, 5.5, 0.0), Qt::green));
    QVERIFY(isColor(colorNear(10.0, 2.0, 5.5, 0.0), Qt::blue));
    QVERIFY(isColor(colorNear(10.0, 6.0, 5.5, 0.0), Qt::blue));
    QVERIFY(isColor(colorNear(5.5, 0.0, 10.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(5.5, 0.0, 5.5, 0.0), Qt::red));
}

void HeatmapSeriesRenderingTest::borderChangesRedraw()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::transparent);
    selection.border()->setColor(Qt::green);
    selection.border()->setWidth(0.0);
    selection.setSeries(scene_->heatmap());
    selection.select(0, 0);
    const auto colorNear = [&](const qreal x, const qreal dx) { return scene_->grab().pixelColor(scene_->pixelNear(x, dx, 3.5, 0.0)); };
    // Width 0 draws no outline.
    QVERIFY(isColor(colorNear(2.0, 2.0), Qt::red));

    selection.border()->setWidth(4.0);
    QVERIFY(isColor(colorNear(2.0, 2.0), Qt::green));
    QVERIFY(isColor(colorNear(2.0, 6.0), Qt::red));

    selection.border()->setWidth(8.0);
    QVERIFY(isColor(colorNear(2.0, 6.0), Qt::green));

    selection.border()->setColor(Qt::yellow);
    QVERIFY(isColor(colorNear(2.0, 2.0), Qt::yellow));
}

void HeatmapSeriesRenderingTest::unselectedFillCoversOtherCellsWhileSelected()
{
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(Qt::transparent);
    selection.border()->setWidth(0.0);
    selection.setUnselectedFillColor(Qt::green);
    selection.setSeries(scene_->heatmap());
    // No selection, no fill.
    auto image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::black));

    selection.select(0, 0);
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), Qt::red));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 6.5)), Qt::green));
    // The NaN cell is covered too, the area outside the grid is not.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::green));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(1.0, 1.0)), Qt::black));

    selection.setUnselectedFillColor(QColor{255, 255, 255, 128});
    // Half white over the blue cell.
    QVERIFY(isColor(scene_->grab().pixelColor(scene_->pixel(6.5, 3.5)), QColor{128, 128, 255}, 30));

    selection.clearSelection();
    image = scene_->grab();
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue));
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 6.5)), Qt::black));
}

void HeatmapSeriesRenderingTest::styleDefaultsComeFromTheTheme()
{
    auto selection = HeatmapCellSelection{};
    selection.setSeries(scene_->heatmap());
    selection.select(0, 0);
    const auto image = scene_->grab();
    // Colors.dark: selectionFill #3363aef7 over the red cell, an opaque #63aef7 outline 1 pixel wide.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(3.5, 3.5)), QColor{224, 35, 49}, 20));
    QVERIFY(isColor(image.pixelColor(scene_->pixelNear(2.0, 0.5, 3.5, 0.0)), QColor{0x63, 0xae, 0xf7}, 20));
    QVERIFY(isColor(image.pixelColor(scene_->pixelNear(2.0, 2.0, 3.5, 0.0)), QColor{224, 35, 49}, 20));
    // The unselected cells keep their colors.
    QVERIFY(isColor(image.pixelColor(scene_->pixel(6.5, 3.5)), Qt::blue, 20));
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    qputenv("QACCELPLOT_MAX_TEXTURE_SIZE", QByteArray::number(QAccelPlot::kTextureLimit));
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::HeatmapSeriesRenderingTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_heatmap_series_rendering.moc"
