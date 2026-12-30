//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"
#include "QAccelPlot/series/PointCloud.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQmlError>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <algorithm>
#include <limits>
#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kWindowWidth = 400;
constexpr auto kWindowHeight = 300;

// A plot with 0 in the middle, a green horizontal and a magenta vertical zero line, and a blue rectangle over the
// right half of the line at Y = 0.
constexpr auto kZeroLineScene = R"(
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.PlotView {
    id: plot
    width: 400
    height: 300
    plotAreaColor: "black"
    grid.gridVisible: false
    grid.subGridVisible: false
    grid.horizontalZeroLine.visible: true
    grid.horizontalZeroLine.color: "#00ff00"
    grid.horizontalZeroLine.width: 10
    grid.verticalZeroLine.visible: true
    grid.verticalZeroLine.color: "#ff00ff"
    grid.verticalZeroLine.width: 10

    xAxis: QAccelPlot.Axis { viewportMin: -1; viewportMax: 1 }
    yAxis: QAccelPlot.Axis { viewportMin: -1; viewportMax: 1 }

    // Covers the right half of the line at Y = 0.
    QAccelPlot.RectangleSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "blue"
        Component.onCompleted: setData([{ x1: 0.2, y1: -0.5, x2: 1, y2: 0.5 }])
    }
}
)";

// Renders every GPU material: a gradient-stroked curve with a gradient fill and a NaN gap,
// a dashed curve, rectangles, and a point cloud, on primary and secondary axes with titles.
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

    property alias fillStop: fillStop

    xAxis: Axis { label.text: "X"; viewportMin: 0; viewportMax: 10 }
    yAxis: Axis { label.text: "Y"; viewportMin: 0; viewportMax: 10 }
    x2Axis: Axis { label.text: "X2"; viewportMin: 0; viewportMax: 10 }
    y2Axis: Axis { label.text: "Y2"; viewportMin: 0; viewportMax: 10 }

    LineCurve {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        lineWidth: 2
        effects: [
            GradientStroke {
                gradient: Gradient {
                    GradientStop { position: 0; color: "red" }
                    GradientStop { position: 1; color: "yellow" }
                }
            },
            GradientFill {
                direction: Qt.Vertical
                valueMin: 0
                valueMax: 10
                opacity: 1
                gradient: Gradient {
                    GradientStop { id: fillStop; position: 0; color: "lime" }
                    GradientStop { position: 1; color: "lime" }
                }
            }
        ]
        Component.onCompleted: setData([Qt.point(0, 5), Qt.point(2, 5), Qt.point(4, 5), Qt.point(5, NaN), Qt.point(6, 5), Qt.point(7, 5)])
    }

    LineCurve {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "white"
        lineStyle: DashLine { pattern: [6, 4] }
        Component.onCompleted: setData([Qt.point(0, 9), Qt.point(10, 9)])
    }

    RectangleSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "blue"
        Component.onCompleted: setData([{ x1: 8, y1: 1, x2: 10, y2: 3 }])
    }

    PointCloud {
        xAxis: plot.x2Axis
        yAxis: plot.y2Axis
        marker.shape: MarkerShape.Circle
        marker.size: 12
        colormap: Colormap {}
        Component.onCompleted: {
            setData([Qt.point(9, 7), Qt.point(8, 7)]);
            setValues([0, 1]);
        }
    }
}
)";

// Two point clouds, one with per-point values (stride 3) and one without, each drawn in a separate
// draw call from its own vertex buffer.
constexpr auto kPointCloudScene = R"(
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

    property alias redCloud: redCloud
    property alias cyanCloud: cyanCloud

    xAxis: Axis { viewportMin: 0; viewportMax: 10 }
    yAxis: Axis { viewportMin: 0; viewportMax: 10 }

    PointCloud {
        id: redCloud
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        marker.shape: MarkerShape.Square
        marker.size: 6
        antialiasing: false
        Component.onCompleted: setData([Qt.point(1, 2), Qt.point(3, 2), Qt.point(5, 2), Qt.point(7, 2)])
    }

    PointCloud {
        id: cyanCloud
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "cyan"
        marker.shape: MarkerShape.Square
        marker.size: 6
        antialiasing: false
        Component.onCompleted: {
            setData([Qt.point(2, 8), Qt.point(4, 8), Qt.point(6, 8), Qt.point(8, 8)]);
            setValues([1, 2, 3, 4]);
        }
    }
}
)";

// While fixedGrid is set, major grid lines at the viewport bounds and subgrid lines at every fifth between them.
constexpr auto kFixedGridScene = R"(
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.PlotView {
    id: plot
    width: 400
    height: 300
    property bool fixedGrid: true
    plotAreaColor: "red"
    grid.gridColor: "lime"
    grid.gridLineWidth: 6
    grid.subGridColor: "blue"
    grid.subGridLineWidth: 4
    yAxis: QAccelPlot.Axis {
        id: yAxis
        readonly property real span: viewportMax - viewportMin
        viewportMin: -0.5
        viewportMax: 6.5
        ticker.tickCount: 4
        ticker.subtickCount: 0
        ticker.tickValues: plot.fixedGrid ? [viewportMin, viewportMax] : undefined
        ticker.subtickValues: plot.fixedGrid ? [1, 2, 3, 4].map(i => viewportMin + span * i / 5) : undefined
    }
}
)";

// Blue tick marks and green grid lines on red, wide enough to sample, and no calculated ticks.
constexpr auto kTickMarkScene = R"(
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.PlotView {
    width: 400
    height: 300
    plotAreaColor: "red"
    grid { gridColor: "lime"; gridLineWidth: 4; subGridColor: "lime"; subGridLineWidth: 4 }
    yAxis: QAccelPlot.Axis {
        viewportMin: 0
        viewportMax: 10
        ticker { tickColor: "blue"; tickWidth: 4; subtickColor: "blue"; subtickWidth: 4; tickCount: 0 }
    }
}
)";

bool isColor(const QColor& pixel, const QColor& expected)
{
    constexpr auto kTolerance = 60;
    return std::abs(pixel.red() - expected.red()) < kTolerance && std::abs(pixel.green() - expected.green()) < kTolerance
        && std::abs(pixel.blue() - expected.blue()) < kTolerance;
}

// A window that shows the PlotView of a QML document.
struct PlotScene {
    PlotScene()
    {
        window.setColor(Qt::black);
        window.resize(kWindowWidth, kWindowHeight);
    }

    // Creates the plot from qml and waits for the window. Sets plot on success, and error otherwise.
    void show(const char* const qml)
    {
        auto component = QQmlComponent{&engine};
        component.setData(qml, QUrl{});
        root.reset(component.create());
        auto* const item = qobject_cast<PlotView*>(root.get());
        if (item == nullptr) {
            error = QStringLiteral("No PlotView: ") + component.errorString();
            return;
        }
        item->setParentItem(window.contentItem());
        window.show();
        if (!QTest::qWaitForWindowExposed(&window)) {
            error = QStringLiteral("The window was not exposed");
            return;
        }
        plot = item;
    }

    QQuickWindow window;
    QQmlEngine engine;
    std::unique_ptr<QObject> root;
    PlotView* plot{nullptr};
    QString error;
};

} // namespace

class PlotRenderingTest : public QObject {
    Q_OBJECT

private slots:
    void replacingLegendDetachesPreviousItem();
    void rendersFillStrokeRectanglesAndPoints();
    void rendersEveryPointOfSeveralPointClouds();
    void rendersPointsBeyondFirstTextureRows();
    void plotWithoutLegendLogsNoWarnings();
    void plotAreaFollowsLayoutChanges_data();
    void plotAreaFollowsLayoutChanges();
    void gridFollowsReplacedAxis();
    void zeroLineFollowsChangesBelowSeries_data();
    void zeroLineFollowsChangesBelowSeries();
    void gridFollowsTickPlacement();
    void explicitTicksKeepTheGridStill();
    void axisAndGridFollowExplicitTicksInTheSameFrame();
    void gridFollowsTickLabelFormatter_data();
    void gridFollowsTickLabelFormatter();
};

void PlotRenderingTest::replacingLegendDetachesPreviousItem()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.Plot {
            width: 400; height: 300
            property Item firstLegend: Rectangle { width: 40; height: 20; color: "red" }
            property Item secondLegend: Rectangle { width: 40; height: 20; color: "blue" }
            legend: firstLegend
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<QQuickItem*>(root.get());
    auto* first = root->property("firstLegend").value<QQuickItem*>();
    auto* second = root->property("secondLegend").value<QQuickItem*>();
    QVERIFY(plot && first && second);
    QCOMPARE(first->parentItem(), plot);
    QVERIFY(root->setProperty("legend", QVariant::fromValue(second)));
    QCOMPARE(second->parentItem(), plot);
    QVERIFY(first->parentItem() == nullptr);
    QVERIFY(root->setProperty("legend", QVariant::fromValue(first)));
    QCOMPARE(first->parentItem(), plot);
    QVERIFY(second->parentItem() == nullptr);
}

void PlotRenderingTest::rendersFillStrokeRectanglesAndPoints()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom curve materials require a hardware scene graph backend");
    }
    window.setColor(Qt::black);
    window.resize(kWindowWidth, kWindowHeight);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(kScene, QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    plot->setParentItem(window.contentItem());

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    const auto pixelAt
        = [plot](const QImage& image, const qreal x, const qreal y) { return image.pixelColor(qRound(plot->dataToPixelX(x)), qRound(plot->dataToPixelY(y))); };
    auto image = window.grabWindow();
    QVERIFY(isColor(pixelAt(image, 2.0, 2.5), Qt::green));
    QVERIFY(isColor(pixelAt(image, 5.0, 2.5), Qt::black));
    QVERIFY(isColor(pixelAt(image, 2.0, 7.0), Qt::black));
    QVERIFY(isColor(pixelAt(image, 9.0, 2.0), Qt::blue));

    // Editing a gradient stop in place must re-render the fill.
    auto* fillStop = root->property("fillStop").value<QObject*>();
    QVERIFY(fillStop);
    fillStop->setProperty("color", QColor{Qt::magenta});
    image = window.grabWindow();
    QVERIFY(!isColor(pixelAt(image, 2.0, 2.5), Qt::green));
    QVERIFY(isColor(pixelAt(image, 5.0, 2.5), Qt::black));
}

void PlotRenderingTest::rendersEveryPointOfSeveralPointClouds()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom curve materials require a hardware scene graph backend");
    }
    window.setColor(Qt::black);
    window.resize(kWindowWidth, kWindowHeight);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(kPointCloudScene, QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    plot->setParentItem(window.contentItem());

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    const auto pixelAt
        = [plot](const QImage& image, const qreal x, const qreal y) { return image.pixelColor(qRound(plot->dataToPixelX(x)), qRound(plot->dataToPixelY(y))); };
    auto image = window.grabWindow();
    for (const auto x : {1.0, 3.0, 5.0, 7.0}) {
        QVERIFY2(isColor(pixelAt(image, x, 2.0), Qt::red), qPrintable(QStringLiteral("red point at x=%1").arg(x)));
        QVERIFY(isColor(pixelAt(image, x + 1.0, 2.0), Qt::black));
    }
    for (const auto x : {2.0, 4.0, 6.0, 8.0}) {
        QVERIFY2(isColor(pixelAt(image, x, 8.0), Qt::cyan), qPrintable(QStringLiteral("cyan point at x=%1").arg(x)));
        QVERIFY(isColor(pixelAt(image, x - 1.0, 8.0), Qt::black));
    }

    // New point counts reallocate the vertex buffers. Float data is not origin-shifted, so a
    // point index offset would leave the first point undrawn instead of hiding it at the origin.
    auto* redCloud = root->property("redCloud").value<PointCloud*>();
    auto* cyanCloud = root->property("cyanCloud").value<PointCloud*>();
    QVERIFY(redCloud);
    QVERIFY(cyanCloud);
    constexpr auto kRedCount = 9;
    constexpr auto kCyanCount = 3;
    auto redXy = std::vector<float>{};
    for (auto i = 0; i < kRedCount; ++i) {
        redXy.insert(redXy.end(), {static_cast<float>(i + 1), 5.0f});
    }
    redCloud->setDataF(std::move(redXy), kRedCount);
    cyanCloud->setDataF(std::vector<float>{3.0f, 8.0f, 5.0f, 8.0f, 7.0f, 8.0f}, std::vector<float>{1.0f, 2.0f, 3.0f}, kCyanCount);
    image = window.grabWindow();
    for (auto i = 0; i < kRedCount; ++i) {
        QVERIFY2(isColor(pixelAt(image, i + 1.0, 5.0), Qt::red), qPrintable(QStringLiteral("red point at x=%1").arg(i + 1)));
    }
    for (const auto x : {3.0, 5.0, 7.0}) {
        QVERIFY2(isColor(pixelAt(image, x, 8.0), Qt::cyan), qPrintable(QStringLiteral("cyan point at x=%1").arg(x)));
    }
    QVERIFY(isColor(pixelAt(image, 1.0, 2.0), Qt::black));
    QVERIFY(isColor(pixelAt(image, 8.0, 8.0), Qt::black));
}

void PlotRenderingTest::rendersPointsBeyondFirstTextureRows()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom curve materials require a hardware scene graph backend");
    }
    window.setColor(Qt::black);
    window.resize(kWindowWidth, kWindowHeight);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(kPointCloudScene, QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    plot->setParentItem(window.contentItem());
    auto* redCloud = root->property("redCloud").value<PointCloud*>();
    auto* cyanCloud = root->property("cyanCloud").value<PointCloud*>();
    QVERIFY(redCloud);
    QVERIFY(cyanCloud);

    // NaN points are not drawn. With values, points 700 and 2800 start at data texture floats
    // 2100 and 8400: rows 0 and 1 of the 8192-wide texture, but rows 1 and 4 of a 2048-wide one,
    // so a width mismatch between C++ and the shader loses them.
    constexpr auto kCount = 3000;
    constexpr auto kNaN = std::numeric_limits<float>::quiet_NaN();
    auto xy = std::vector<float>(2 * kCount, kNaN);
    xy[2 * 700] = 3.0f;
    xy[2 * 700 + 1] = 5.0f;
    xy[2 * 2800] = 7.0f;
    xy[2 * 2800 + 1] = 5.0f;
    cyanCloud->setDataF(std::move(xy), std::vector<float>(kCount, 1.0f), kCount);
    redCloud->clearData();

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    const auto pixelAt
        = [plot](const QImage& image, const qreal x, const qreal y) { return image.pixelColor(qRound(plot->dataToPixelX(x)), qRound(plot->dataToPixelY(y))); };
    const auto image = window.grabWindow();
    QVERIFY(isColor(pixelAt(image, 3.0, 5.0), Qt::cyan));
    QVERIFY(isColor(pixelAt(image, 7.0, 5.0), Qt::cyan));
    QVERIFY(isColor(pixelAt(image, 5.0, 5.0), Qt::black));
}

void PlotRenderingTest::plotWithoutLegendLogsNoWarnings()
{
    auto engine = QQmlEngine{};
    auto warnings = QStringList{};
    connect(&engine, &QQmlEngine::warnings, this, [&warnings](const QList<QQmlError>& errors) {
        for (const auto& error : errors) {
            warnings.append(error.toString());
        }
    });
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot

        Plot {
            width: 400
            height: 300
            legend: null
            xAxis: Axis {}
            yAxis: Axis {}
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));

    // A new size moves the plot area, which the legend position follows.
    root->setProperty("width", 500);
    QVERIFY2(warnings.isEmpty(), qPrintable(warnings.join(QLatin1Char('|'))));
}

void PlotRenderingTest::plotAreaFollowsLayoutChanges_data()
{
    QTest::addColumn<bool>("setOnAxis");
    QTest::addColumn<QByteArray>("property");
    QTest::addColumn<QVariant>("value");
    QTest::addColumn<QPoint>("probe");
    QTest::addColumn<QColor>("before");
    QTest::addColumn<QColor>("after");

    // The plot area (red) starts at x = 60: 10 padding plus a 50 pixel y axis over the axes area (blue).
    // The probes at x = 200 are midway between two subgrid lines.
    QTest::newRow("padding grows") << false << QByteArray{"padding"} << QVariant{70} << QPoint{65, 150} << QColor{Qt::red} << QColor{Qt::blue};
    QTest::newRow("left padding grows") << false << QByteArray{"leftPadding"} << QVariant{70} << QPoint{65, 150} << QColor{Qt::red} << QColor{Qt::blue};
    QTest::newRow("top padding grows") << false << QByteArray{"topPadding"} << QVariant{70} << QPoint{200, 43} << QColor{Qt::red} << QColor{Qt::blue};
    QTest::newRow("right padding grows") << false << QByteArray{"rightPadding"} << QVariant{70} << QPoint{360, 150} << QColor{Qt::red} << QColor{Qt::blue};
    QTest::newRow("bottom padding grows") << false << QByteArray{"bottomPadding"} << QVariant{70} << QPoint{200, 257} << QColor{Qt::red} << QColor{Qt::blue};
    QTest::newRow("axis hidden") << true << QByteArray{"visible"} << QVariant{false} << QPoint{35, 150} << QColor{Qt::blue} << QColor{Qt::red};
    QTest::newRow("axis shrinks") << true << QByteArray{"layoutSize"} << QVariant{20} << QPoint{40, 150} << QColor{Qt::blue} << QColor{Qt::red};
}

void PlotRenderingTest::plotAreaFollowsLayoutChanges()
{
    QFETCH(const bool, setOnAxis);
    QFETCH(const QByteArray, property);
    QFETCH(const QVariant, value);
    QFETCH(const QPoint, probe);
    QFETCH(const QColor, before);
    QFETCH(const QColor, after);

    auto window = QQuickWindow{};
    window.setColor(Qt::black);
    window.resize(kWindowWidth, kWindowHeight);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.PlotView {
            width: 400
            height: 300
            padding: 10
            plotAreaColor: "red"
            axesAreaColor: "blue"
            yAxis: QAccelPlot.Axis { layoutSize: 50 }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    plot->setParentItem(window.contentItem());

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QVERIFY(isColor(window.grabWindow().pixelColor(probe), before));

    // A layout change must redraw the plot background, grid, and border at the new plot area.
    QObject* changed = setOnAxis ? static_cast<QObject*>(plot->yAxis()) : plot;
    QVERIFY(changed->setProperty(property.constData(), value));
    QVERIFY(isColor(window.grabWindow().pixelColor(probe), after));
}

void PlotRenderingTest::gridFollowsReplacedAxis()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Grid lines require a hardware scene graph backend");
    }
    window.setColor(Qt::black);
    window.resize(kWindowWidth, kWindowHeight);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.PlotView {
            width: 400
            height: 300
            plotAreaColor: "red"
            grid.gridColor: "#00ff00"
            grid.gridLineWidth: 3
            grid.subGridVisible: false
            grid.gridVerticalLinesVisible: false

            property QAccelPlot.Axis shiftedAxis: QAccelPlot.Axis { layoutSize: 50; viewportMin: 0.5; viewportMax: 10.5 }

            yAxis: QAccelPlot.Axis { layoutSize: 50; viewportMin: 0; viewportMax: 10 }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    plot->setParentItem(window.contentItem());

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    // Find a horizontal grid line of the first axis in the middle of the plot area.
    const auto x = qRound(plot->plotRect().center().x());
    const auto image = window.grabWindow();
    auto lineY = -1;
    for (auto y = qRound(plot->plotRect().top()) + 5; y < qRound(plot->plotRect().bottom()) - 5 && lineY < 0; ++y) {
        if (isColor(image.pixelColor(x, y), Qt::green)) {
            lineY = y;
        }
    }
    QVERIFY(lineY >= 0);

    // An axis with the same layout size leaves the plot area as is, but its ticks move the grid lines.
    auto* shiftedAxis = root->property("shiftedAxis").value<Axis*>();
    QVERIFY(shiftedAxis);
    plot->setYAxis(shiftedAxis);
    QCOMPARE(plot->yAxis(), shiftedAxis);
    QVERIFY(isColor(window.grabWindow().pixelColor(x, lineY), Qt::red));
}

void PlotRenderingTest::zeroLineFollowsChangesBelowSeries_data()
{
    QTest::addColumn<bool>("horizontal");
    QTest::addColumn<QByteArray>("property");
    QTest::addColumn<QVariant>("value");
    QTest::addColumn<QPointF>("offset");
    QTest::addColumn<QColor>("before");
    QTest::addColumn<QColor>("after");

    // Offsets are in pixels from the data origin, where the lines at X = 0 and Y = 0 cross. The zero lines are 10 pixels wide.
    QTest::newRow("horizontal-visible") << true << QByteArray{"visible"} << QVariant{false} << QPointF{-60, 0} << QColor{Qt::green} << QColor{Qt::black};
    QTest::newRow("horizontal-color") << true << QByteArray{"color"} << QVariant{QColor{Qt::red}} << QPointF{-60, 0} << QColor{Qt::green} << QColor{Qt::red};
    QTest::newRow("horizontal-width") << true << QByteArray{"width"} << QVariant{20.0} << QPointF{-60, 8} << QColor{Qt::black} << QColor{Qt::green};
    QTest::newRow("vertical-visible") << false << QByteArray{"visible"} << QVariant{false} << QPointF{0, -60} << QColor{Qt::magenta} << QColor{Qt::black};
    QTest::newRow("vertical-color") << false << QByteArray{"color"} << QVariant{QColor{Qt::red}} << QPointF{0, -60} << QColor{Qt::magenta} << QColor{Qt::red};
    QTest::newRow("vertical-width") << false << QByteArray{"width"} << QVariant{20.0} << QPointF{8, -60} << QColor{Qt::black} << QColor{Qt::magenta};
    QTest::newRow("crossing") << true << QByteArray{"visible"} << QVariant{false} << QPointF{0, 0} << QColor{Qt::green} << QColor{Qt::magenta};
}

void PlotRenderingTest::zeroLineFollowsChangesBelowSeries()
{
    QFETCH(const bool, horizontal);
    QFETCH(const QByteArray, property);
    QFETCH(const QVariant, value);
    QFETCH(const QPointF, offset);
    QFETCH(const QColor, before);
    QFETCH(const QColor, after);

    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Grid lines require a hardware scene graph backend");
    }
    window.setColor(Qt::black);
    window.resize(kWindowWidth, kWindowHeight);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(kZeroLineScene, QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY(plot);
    plot->setParentItem(window.contentItem());

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    const auto probe = (QPointF{plot->dataToPixelX(0.0), plot->dataToPixelY(0.0)} + offset).toPoint();
    const auto onSeries = QPointF{plot->dataToPixelX(0.6), plot->dataToPixelY(0.0)}.toPoint();
    auto image = window.grabWindow();
    QVERIFY(isColor(image.pixelColor(probe), before));
    QVERIFY(isColor(image.pixelColor(onSeries), Qt::blue));

    auto* zeroLine = horizontal ? plot->grid()->horizontalZeroLine() : plot->grid()->verticalZeroLine();
    QVERIFY(zeroLine->setProperty(property.constData(), value));
    image = window.grabWindow();
    QVERIFY(isColor(image.pixelColor(probe), after));
    QVERIFY(isColor(image.pixelColor(onSeries), Qt::blue));
}

void PlotRenderingTest::gridFollowsTickPlacement()
{
    auto scene = PlotScene{};
    scene.show(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.PlotView {
            width: 400
            height: 300
            plotAreaColor: "red"
            grid.gridColor: "lime"
            grid.gridLineWidth: 4
            grid.subGridVisible: false
            yAxis: QAccelPlot.Axis { viewportMin: -0.5; viewportMax: 6.5; ticker.tickCount: 4 }
        }
    )");
    QVERIFY2(scene.plot, qPrintable(scene.error));
    auto* plot = scene.plot;

    const auto x = qRound(plot->plotRect().center().x());
    const auto y = qRound(plot->dataToPixelY(4.0));
    QVERIFY(isColor(scene.window.grabWindow().pixelColor(x, y), Qt::green));

    plot->yAxis()->ticker()->setTickPlacement(TickPlacement::Bounds);
    QVERIFY(isColor(scene.window.grabWindow().pixelColor(x, y), Qt::red));
}

void PlotRenderingTest::explicitTicksKeepTheGridStill()
{
    auto scene = PlotScene{};
    auto warnings = QStringList{};
    connect(&scene.engine, &QQmlEngine::warnings, this, [&warnings](const QList<QQmlError>& errors) {
        for (const auto& error : errors) {
            warnings.append(error.toString());
        }
    });
    scene.show(kFixedGridScene);
    QVERIFY2(scene.plot, qPrintable(scene.error));
    auto* plot = scene.plot;

    // Colors at every tenth of the plot height, on the lines and halfway between them. The outer lines are half inside.
    const auto colors = [&]() {
        const auto image = scene.window.grabWindow();
        const auto rect = plot->plotRect();
        auto result = QStringList{};
        for (auto tenth = 0; tenth <= 10; ++tenth) {
            const auto y = std::clamp(rect.top() + rect.height() * tenth / 10.0, rect.top() + 1.0, rect.bottom() - 2.0);
            const auto pixel = image.pixelColor(qRound(rect.center().x()), qRound(y));
            result.append(isColor(pixel, Qt::green) ? "major" : isColor(pixel, Qt::blue) ? "sub" : isColor(pixel, Qt::red) ? "none" : pixel.name());
        }
        return result;
    };
    const auto fixedGrid = QStringList{"major", "none", "sub", "none", "sub", "none", "sub", "none", "sub", "none", "major"};
    QCOMPARE(colors(), fixedGrid);

    plot->yAxis()->setViewportRange(-37.21, 12.5);
    QCOMPARE(colors(), fixedGrid);
    plot->yAxis()->setViewportRange(1000.0, 1000.7);
    QCOMPARE(colors(), fixedGrid);

    plot->setProperty("fixedGrid", false);
    plot->yAxis()->setViewportRange(-0.5, 6.5);
    QVERIFY(colors() != fixedGrid);
    QVERIFY(!plot->yAxis()->ticker()->hasTickValues());
    QVERIFY(isColor(scene.window.grabWindow().pixelColor(qRound(plot->plotRect().center().x()), qRound(plot->dataToPixelY(4.0))), Qt::green));
    // CTest fails on a binding loop message, which this signal misses for a grouped property.
    QVERIFY2(warnings.isEmpty(), qPrintable(warnings.join(QLatin1Char('|'))));
}

void PlotRenderingTest::axisAndGridFollowExplicitTicksInTheSameFrame()
{
    auto scene = PlotScene{};
    scene.show(kTickMarkScene);
    QVERIFY2(scene.plot, qPrintable(scene.error));

    // Whether one frame shows an axis mark and a grid line at value.
    const auto shown = [&](const qreal value) {
        const auto image = scene.window.grabWindow();
        const auto y = qRound(scene.plot->dataToPixelY(value));
        const auto gridLine = isColor(image.pixelColor(qRound(scene.plot->plotRect().center().x()), y), Qt::green);
        const auto mark = isColor(image.pixelColor(qRound(scene.plot->plotRect().left()) - 3, y), Qt::blue);
        return QPair<bool, bool>{mark, gridLine};
    };
    const auto both = QPair<bool, bool>{true, true};
    const auto neither = QPair<bool, bool>{false, false};
    auto* ticker = scene.plot->yAxis()->ticker();
    QCOMPARE(shown(3.0), neither);

    ticker->setTickValues({3.0});
    QCOMPARE(shown(3.0), both);
    ticker->setTickValues({7.0});
    QCOMPARE(shown(3.0), neither);
    ticker->setTickValues({});
    QCOMPARE(shown(7.0), neither);

    ticker->setSubtickValues({3.0});
    QCOMPARE(shown(3.0), both);
    ticker->setSubtickValues({});
    QCOMPARE(shown(3.0), neither);

    // Unset and empty read the same but draw differently.
    ticker->setTickCount(5);
    QCOMPARE(shown(4.0), neither);
    ticker->resetTickValues();
    QCOMPARE(shown(4.0), both);
    ticker->setTickValues({});
    QCOMPARE(shown(4.0), neither);
    ticker->setSubtickCount(1);
    ticker->resetTickValues();
    QCOMPARE(shown(3.0), neither);
    ticker->resetSubtickValues();
    QCOMPARE(shown(3.0), both);
}

void PlotRenderingTest::gridFollowsTickLabelFormatter_data()
{
    QTest::addColumn<bool>("replaceFormatter");
    QTest::addColumn<qreal>("expectedLine");
    QTest::newRow("format-changed") << false << 60000.0;
    QTest::newRow("formatter-replaced") << true << 50000.0;
}

void PlotRenderingTest::gridFollowsTickLabelFormatter()
{
    QFETCH(const bool, replaceFormatter);
    QFETCH(const qreal, expectedLine);
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Grid lines require a hardware scene graph backend");
    }
    window.resize(kWindowWidth, kWindowHeight);

    auto formatter = DateTimeTickLabelFormatter{};
    formatter.setDateTimeFormat(QStringLiteral("mm:ss"));
    auto plot = PlotView{};
    plot.setParentItem(window.contentItem());
    plot.setSize(QSizeF{kWindowWidth, kWindowHeight});
    plot.setPlotAreaColor(Qt::red);
    plot.grid()->setGridColor(Qt::green);
    plot.grid()->setGridLineWidth(3.0);
    plot.grid()->setSubGridVisible(false);
    auto* axis = new Axis{&plot};
    axis->setViewportRange(0.0, 120000.0);
    axis->ticker()->setTickLabelFormatter(&formatter);
    plot.setXAxis(axis);

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto colorAt = [&plot, axis](const QImage& image, const qreal value) {
        const auto& plotRect = plot.plotRect();
        return image.pixelColor(qRound(plotRect.x() + axis->coordToPixel(value, plotRect.width())), qRound(plotRect.center().y()));
    };
    // Every 30 s at first; then every 60 s, or every 50 s for numbers.
    constexpr auto kFirstLine = qreal{30000.0};
    QVERIFY(isColor(colorAt(window.grabWindow(), kFirstLine), Qt::green));

    if (replaceFormatter) {
        axis->ticker()->resetTickLabelFormatter();
    } else {
        formatter.setDateTimeFormat(QStringLiteral("HH:mm"));
    }

    const auto image = window.grabWindow();
    QVERIFY(isColor(colorAt(image, kFirstLine), Qt::red));
    QVERIFY(isColor(colorAt(image, expectedLine), Qt::green));
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::PlotRenderingTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_plot_rendering.moc"
