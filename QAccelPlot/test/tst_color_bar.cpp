//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/Interaction.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLabel.hpp"
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/axis/ColorBar.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"
#include "QAccelPlot/formatters/TickLabelFormatter.hpp"
#include "QAccelPlot/formatters/UnitTickLabelFormatter.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"
#include "QAccelPlot/series/PointCloud.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QDateTime>
#include <QFontMetricsF>
#include <QGuiApplication>
#include <QHoverEvent>
#include <QImage>
#include <QMouseEvent>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <initializer_list>
#include <limits>
#include <memory>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

// Column (vertical bar) or row (horizontal bar) through the middle of the default 12 px strip.
constexpr auto kStripCenter = 6;
// Column right of a vertical strip that major ticks (4 px) cross and subticks (2 px) do not.
constexpr auto kMajorTickColumn = 15;
constexpr auto kGrayTolerance = 8;
// Pixels between the edge of a title's text box and its outermost ink.
constexpr auto kInkTolerance = 3;

constexpr auto kWheelStep = 120;
constexpr auto kTolerance = 1e-9;

// Counts the scene graph syncs that rebuild the bar's painted content.
class RepaintCountingColorBar final : public ColorBar {
public:
    using ColorBar::ColorBar;
    std::atomic_int paintNodeUpdates{0};

protected:
    QSGNode* updatePaintNode(QSGNode* node, UpdatePaintNodeData* data) override
    {
        ++paintNodeUpdates;
        return ColorBar::updatePaintNode(node, data);
    }
};

class TestableColorBar final : public ColorBar {
public:
    using ColorBar::ColorBar;
    using ColorBar::hoverEnterEvent;
    using ColorBar::hoverLeaveEvent;
    using ColorBar::mouseDoubleClickEvent;
    using ColorBar::mouseMoveEvent;
    using ColorBar::mousePressEvent;
    using ColorBar::mouseReleaseEvent;
    using ColorBar::wheelEvent;
};

// Labels each tick with its value multiplied by a scale, without a unit.
class ScaledFormatter final : public TickLabelFormatter {
public:
    explicit ScaledFormatter(const qreal scale)
        : scale_{scale}
    {
    }

protected:
    QString doFormat(const qreal value, [[maybe_unused]] qreal tickStep) const override
    {
        return QString::number(value * scale_);
    }

private:
    qreal scale_;
};

// Labels every tick set with the unit text "u".
class UnitTextFormatter final : public TickLabelFormatter {
protected:
    QString doFormat([[maybe_unused]] qreal value, [[maybe_unused]] qreal tickStep) const override
    {
        return {};
    }

    TickSetLabels doFormatTicks(const TickSet& tickSet) const override
    {
        return {QStringList(tickSet.values.size(), QString{}), QStringLiteral("u"), {}};
    }
};

class TickValueRecordingFormatter final : public TickLabelFormatter {
public:
    mutable QList<qreal> values;

protected:
    QString doFormat(const qreal value, [[maybe_unused]] qreal tickStep) const override
    {
        return QString::number(value);
    }

    TickSetLabels doFormatTicks(const TickSet& tickSet) const override
    {
        values = tickSet.values;
        return TickLabelFormatter::doFormatTicks(tickSet);
    }
};

QMouseEvent mouseEvent(const QEvent::Type type, const QPointF& pos, const Qt::MouseButton button, const Qt::MouseButtons buttons)
{
    return QMouseEvent{type, pos, pos, pos, button, buttons, Qt::NoModifier};
}

void drag(TestableColorBar& bar, const QPointF& from, const QPointF& to, const Qt::MouseButton button = Qt::LeftButton)
{
    auto press = mouseEvent(QEvent::MouseButtonPress, from, button, button);
    bar.mousePressEvent(&press);
    auto move = mouseEvent(QEvent::MouseMove, to, Qt::NoButton, button);
    bar.mouseMoveEvent(&move);
    auto release = mouseEvent(QEvent::MouseButtonRelease, to, button, Qt::NoButton);
    bar.mouseReleaseEvent(&release);
}

void doubleClick(TestableColorBar& bar, const QPointF& pos)
{
    auto event = mouseEvent(QEvent::MouseButtonDblClick, pos, Qt::LeftButton, Qt::LeftButton);
    bar.mouseDoubleClickEvent(&event);
}

/// Sends one wheel event turned by \a angleDelta to \a bar and returns whether the bar accepted it.
bool wheel(TestableColorBar& bar, const QPointF& pos, const QPoint& angleDelta)
{
    auto event = QWheelEvent{pos, pos, QPoint{}, angleDelta, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
    bar.wheelEvent(&event);
    return event.isAccepted();
}

/// Sends one vertical wheel step to \a bar and returns whether the bar accepted it.
bool wheel(TestableColorBar& bar, const QPointF& pos, const int deltaY)
{
    return wheel(bar, pos, QPoint{0, deltaY});
}

bool fuzzyEqual(const qreal actual, const qreal expected)
{
    return std::abs(actual - expected) <= kTolerance * std::max(1.0, std::abs(expected));
}

/// How much redder than green and blue a pixel must be to count as title ink: red at half coverage or more over
/// any gray, which excludes the colored fringes of antialiased black text.
constexpr auto kMinRedTint = 128;

/// Returns the bounding box of the red-tinted pixels in \a image, the ink of a red title over the black background
/// or the gray strip.
QRect redInk(const QImage& image)
{
    auto bounds = QRect{};
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = 0; x < image.width(); ++x) {
            const auto color = image.pixelColor(x, y);
            if (color.red() - std::max(color.green(), color.blue()) >= kMinRedTint) {
                bounds |= QRect{x, y, 1, 1};
            }
        }
    }
    return bounds;
}

/// A value-colored point cloud keyed by a color bar that fills a black window.
struct Scene {
    QQuickWindow window;
    Colormap colormap;
    PointCloud cloud;
    TestableColorBar bar{window.contentItem()};

    Scene(const Qt::Orientation orientation, const QSize& size)
    {
        window.setColor(Qt::black);
        window.resize(size);
        colormap.setPreset(Colormap::Preset::Grayscale);
        colormap.setMin(0.0);
        colormap.setMax(1.0);
        cloud.setColormap(&colormap);
        cloud.setDataF(std::vector<float>{0.0f, 0.0f, 1.0f, 1.0f}, std::vector<float>{0.0f, 1.0f}, 2);
        bar.setSeries(&cloud);
        bar.setOrientation(orientation);
        bar.setSize(QSizeF{size});
    }

    /// Shows the window on first use, then polishes and renders it.
    QImage render()
    {
        if (!window.isVisible()) {
            window.show();
            if (!QTest::qWaitForWindowExposed(&window)) {
                return {};
            }
        }
        return window.grabWindow();
    }

    /// Length in pixels of the strip along the ramp, which is centered in the bar.
    qreal stripLength() const
    {
        if (bar.orientation() == Qt::Horizontal) {
            return bar.width() - 1.0;
        }
        // Half a tick label is kept free at each end.
        return bar.height() - AxisTickPainter::tickLabelSize(QFontMetricsF{bar.ticker()->tickLabelFont()}, QStringLiteral("0")).height();
    }
};

/// A scene whose only red-tinted pixels are the title's, so its ink can be found.
struct TitleScene : Scene {
    TitleScene(const Qt::Orientation orientation, const QSize& size)
        : Scene{orientation, size}
    {
        bar.border()->setWidth(0.0);
        bar.ticker()->setTickColor(Qt::black);
        bar.ticker()->setTickLabelColor(Qt::black);
        bar.label()->setColor(Qt::red);
        bar.label()->setText(QStringLiteral("Value"));
    }

    /// Renders the scene and returns the bounding box of the title's ink, which is empty without a title.
    QRect titleInk()
    {
        return redInk(render());
    }

    /// Distance in pixels from the item's edge to each end of the strip along the ramp.
    qreal stripInset() const
    {
        const auto length = bar.orientation() == Qt::Vertical ? bar.height() : bar.width();
        return (length - stripLength()) / 2.0;
    }
};

/// A scene with every interaction on that has been rendered once, so the bar is laid out.
struct InteractiveScene : Scene {
    explicit InteractiveScene(const Qt::Orientation orientation)
        : Scene{orientation, orientation == Qt::Vertical ? QSize{100, 200} : QSize{201, 60}}
    {
        bar.setInteractions(Interaction::All);
        render();
    }

    QPointF center() const
    {
        return {bar.width() / 2.0, bar.height() / 2.0};
    }
};

/// Returns the number of separate runs of \a color pixels in column \a x of \a image.
int runsInColumn(const QImage& image, const int x, const QColor& color)
{
    auto runs = 0;
    auto inRun = false;
    for (auto y = 0; y < image.height(); ++y) {
        const auto matches = image.pixelColor(x, y) == color;
        if (matches && !inRun) {
            ++runs;
        }
        inRun = matches;
    }
    return runs;
}

/// Returns \c true when any pixel with x at or beyond \a firstColumn is not black.
bool hasContentFrom(const QImage& image, const int firstColumn)
{
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = firstColumn; x < image.width(); ++x) {
            if (image.pixelColor(x, y) != QColor{Qt::black}) {
                return true;
            }
        }
    }
    return false;
}

bool isUniform(const QImage& image, const QColor& color)
{
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = 0; x < image.width(); ++x) {
            if (image.pixelColor(x, y) != color) {
                return false;
            }
        }
    }
    return true;
}

/// A plot with a horizontal color bar over its plot area, shown in a window. The bar keys a point cloud with
/// data at x in [2, 3], and the colormap's range is [0, 5].
struct PlotWithBar {
    QQmlEngine engine;
    QQuickWindow window;
    std::unique_ptr<QQuickItem> root;
    ColorBar* bar{nullptr};
    const Colormap* colormap{nullptr};
    const Axis* xAxis{nullptr};
    // Window position of the gestures, over the middle of the strip.
    QPoint press;
    // Empty unless creating or showing the plot failed.
    QString error;

    PlotWithBar()
        : error{show()}
    {
    }

    /// Creates and shows the plot, and returns an error message on failure.
    QString show()
    {
        auto component = QQmlComponent{&engine};
        component.setData(R"(
            import QtQuick
            import QAccelPlot as QAccelPlot

            QAccelPlot.Plot {
                id: plot
                width: 400
                height: 300
                legendVisible: false
                xAxis: QAccelPlot.Axis { objectName: "xAxis"; viewportMin: 0; viewportMax: 10 }
                yAxis: QAccelPlot.Axis { viewportMin: 0; viewportMax: 10 }
                QAccelPlot.PointCloud {
                    id: cloud
                    objectName: "cloud"
                    xAxis: plot.xAxis
                    yAxis: plot.yAxis
                    colormap: QAccelPlot.Colormap { objectName: "colormap"; min: 0; max: 5 }
                }
                QAccelPlot.ColorBar {
                    objectName: "bar"
                    series: cloud
                    orientation: Qt.Horizontal
                    x: plot.plotRect.x + 20
                    y: plot.plotRect.y + 20
                }
            }
        )",
            QUrl{});
        root.reset(qobject_cast<QQuickItem*>(component.create()));
        if (!root) {
            return component.errorString();
        }
        bar = root->findChild<ColorBar*>(QStringLiteral("bar"));
        colormap = root->findChild<Colormap*>(QStringLiteral("colormap"));
        xAxis = root->findChild<Axis*>(QStringLiteral("xAxis"));
        auto* const cloud = root->findChild<PointCloud*>(QStringLiteral("cloud"));
        if (!bar || !colormap || !xAxis || !cloud) {
            return QStringLiteral("missing object");
        }
        cloud->setDataF(std::vector<float>{2.0f, 2.0f, 3.0f, 3.0f}, std::vector<float>{1.0f, 2.0f}, 2);

        window.resize(400, 300);
        root->setParentItem(window.contentItem());
        window.show();
        if (!QTest::qWaitForWindowExposed(&window) || window.grabWindow().isNull()) {
            return QStringLiteral("window not exposed");
        }
        press = bar->mapToScene(QPointF{bar->width() / 2.0, 6.0}).toPoint();
        return {};
    }

    void dragOnBar()
    {
        QTest::mousePress(&window, Qt::LeftButton, Qt::NoModifier, press);
        QTest::mouseMove(&window, press + QPoint{40, 0});
        QTest::mouseRelease(&window, Qt::LeftButton, Qt::NoModifier, press + QPoint{40, 0});
    }

    void wheelOnBar()
    {
        auto event = QWheelEvent{
            QPointF{press}, window.mapToGlobal(QPointF{press}), QPoint{}, QPoint{0, kWheelStep}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
        QCoreApplication::sendEvent(&window, &event);
    }

    void doubleClickOnBar()
    {
        QTest::mouseDClick(&window, Qt::LeftButton, Qt::NoModifier, press);
    }
};

} // namespace

#define QCOMPARE_NEAR(actual, expected)                                                                                                                        \
    QVERIFY2(fuzzyEqual((actual), (expected)), qPrintable(QStringLiteral("actual %1, expected %2").arg(actual, 0, 'g', 17).arg(expected, 0, 'g', 17)))

class ColorBarTest : public QObject {
    Q_OBJECT

private slots:
    void defaults();
    void negativeSizesAreClamped();
    void clearsSeriesWhenDestroyed();
    void verticalStripRunsFromMinimumAtBottom();
    void horizontalStripRunsFromMinimumOnLeft();
    void reversedColormapFlipsStrip();
    void stopsSharingTheLastPositionKeepTheRampBelowThem_data();
    void stopsSharingTheLastPositionKeepTheRampBelowThem();
    void drawsNothingWithoutColormap();
    void drawsLinearTicks();
    void drawsLogTicks();
    void boundPlacementLabelsTheValueRangeEnds();
    void explicitTicksReplaceTheCalculatedOnes();
    void dateTimeTicksFollowTheClock();
    void followsColormapChanges();
    void followsReplacedColormap();
    void layoutSizeSetsImplicitThickness();
    void explicitSizeOverridesLayoutSize();
    void implicitSizeIgnoresLabelAndTickSettings();
    void tickLabelsAreClippedToTickLabelWidth();
    void drawsTitleBesideTickLabels();
    void alignmentMovesTheTitleAlongTheStrip();
    void labelRotationFollowsOrientationUntilSet();
    void rotationTurnsThePaintedTitle();
    void offsetMovesTheTitleWithoutResizing();
    void paddingIsMeasuredFromTheStripEdge();
    void negativePaddingMovesAHorizontalTitleOntoTheStrip();
    void labelChangesRepaintTheBar();
    void placedLabelKeepsThePrefixedUnit();
    void titleKeepsItsColorWhileHovered();
    void qmlLabelTakesAxisLabelPlacement();
    void delegateReplacesThePaintedTitle();
    void delegateWarnsWithoutContextOrItem();
    void delegateBindsToTheUnitText();
    void keepsUnitTextOfLatestTicks();
    void labelUnitTextFollowsTheValueRange();
    void tickLabelsFollowTheSharedPrefix();
    void paintedLabelShowsThePrefixedUnit();
    void paintedLabelFollowsTheUnitFormat();
    void emptyLabelTextPaintsTheUnitAlone();
    void qmlColorBarLabelExposesUnitText();
    void qmlColorBarInsidePlot();
    void pixelToValueInvertsValueToPixel();
    void gesturesAreIgnoredByDefault();
    void eachInteractionEnablesOnlyItsGesture_data();
    void eachInteractionEnablesOnlyItsGesture();
    void clearingPanEndsDrag();
    void hoverIsReportedWithoutInteractions();
    void gesturesWorkOverTheTitle();
    void qmlBorderColorFollowsHovered();
    void horizontalDragPansRange();
    void verticalDragIsInverted();
    void dragPinsDataResolvedRange();
    void dragOnLogColormapPansInLogSpace();
    void dragOnReversedRangePansAndKeepsItReversed();
    void rightButtonDoesNotPan();
    void wheelMagnitudeIsIndependentOfEventCount_data();
    void wheelMagnitudeIsIndependentOfEventCount();
    void wheelZoomsAroundCursor();
    void nanZoomScaleFactorIsIgnored();
    void wheelOutUndoesWheelIn();
    void wheelOnLogColormapZoomsInLogSpace();
    void wheelOnReversedRangeZoomsAndKeepsItReversed();
    void wheelOnReversedLogRangeZoomsInLogSpace();
    void zoomStopsAtSinglePrecision();
    void horizontalWheelIsIgnored();
    void handlerMayClearSeriesDuringWheel();
    void doubleClickRescalesToData();
    void gesturesAreIgnoredWithoutColormap();
    void sharedColormapMovesEverySeries();
    void keysHeatmapSeries();
    void keysLogHeatmapWithZeroCell();
    void keysBarSeries();
    void qmlColorBarSetsInteractions();
    void onlyBarWithInteractionsKeepsEventsFromPlot();
    void barConsumesDragsAndDoubleClicksItDoesNotAllow_data();
    void barConsumesDragsAndDoubleClicksItDoesNotAllow();
    void wheelReachesPlotBelowBarWithoutZoom();
    void hoverDisabledBarLetsHoverThrough();
};

void ColorBarTest::defaults()
{
    const auto bar = ColorBar{};

    QCOMPARE(bar.series(), nullptr);
    QCOMPARE(bar.orientation(), Qt::Vertical);
    QCOMPARE(bar.barThickness(), 12.0);
    QCOMPARE(bar.border()->width(), 1.0);
    QCOMPARE(bar.label()->padding(), 30.0);
    QCOMPARE(bar.label()->alignment(), Axis::Center);
    QCOMPARE(bar.label()->rotation(), 90.0);
    QCOMPARE(bar.label()->offset(), QPointF{});
    QCOMPARE(bar.tickLabelWidth(), 16.0);
    QCOMPARE(bar.label()->color(), ColorPalette::dark().axisLine);
    QCOMPARE(bar.border()->color(), ColorPalette::dark().axisLine);
    QCOMPARE(bar.ticker()->tickLengthIn(), 0.0);
    QCOMPARE(bar.ticker()->tickLengthOut(), 4.0);
    QCOMPARE(bar.ticker()->subtickLengthIn(), 0.0);
    QCOMPARE(bar.ticker()->subtickLengthOut(), 2.0);
    QCOMPARE(bar.ticker()->subtickCount(), 0);
    QCOMPARE(bar.ticker()->tickWidth(), 1.0);
    QCOMPARE(bar.interactions(), Interactions{Interaction::None});
    QCOMPARE(bar.zoomScaleFactor(), 0.9);
    QCOMPARE(bar.acceptedMouseButtons(), Qt::MouseButtons{Qt::NoButton});
    QCOMPARE(bar.hovered(), false);
    QCOMPARE(bar.acceptHoverEvents(), true);
    QCOMPARE(bar.hoverEnabled(), true);
}

void ColorBarTest::negativeSizesAreClamped()
{
    auto bar = ColorBar{};
    bar.setBarThickness(-3.0);
    bar.border()->setWidth(-1.0);
    bar.setTickLabelWidth(-5.0);
    bar.setLayoutSize(-4.0);

    QCOMPARE(bar.layoutSize(), 0.0);
    QCOMPARE(bar.implicitWidth(), 0.0);
    QCOMPARE(bar.barThickness(), 0.0);
    QCOMPARE(bar.border()->width(), 0.0);
    QCOMPARE(bar.tickLabelWidth(), 0.0);
}

void ColorBarTest::clearsSeriesWhenDestroyed()
{
    auto bar = ColorBar{};
    auto* cloud = new PointCloud{};
    bar.setSeries(cloud);
    QCOMPARE(bar.series(), cloud);

    auto spy = QSignalSpy{&bar, &ColorBar::seriesChanged};
    delete cloud;
    QCOMPARE(bar.series(), nullptr);
    QCOMPARE(spy.count(), 1);
}

void ColorBarTest::verticalStripRunsFromMinimumAtBottom()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    const auto top = qGray(image.pixel(kStripCenter, 20));
    const auto middle = qGray(image.pixel(kStripCenter, 100));
    const auto bottom = qGray(image.pixel(kStripCenter, 180));
    QVERIFY2(top > 220, qPrintable(QString::number(top)));
    QVERIFY2(std::abs(middle - 128) <= kGrayTolerance, qPrintable(QString::number(middle)));
    QVERIFY2(bottom < 35, qPrintable(QString::number(bottom)));
}

void ColorBarTest::horizontalStripRunsFromMinimumOnLeft()
{
    auto scene = Scene{Qt::Horizontal, QSize{200, 60}};
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    const auto left = qGray(image.pixel(10, kStripCenter));
    const auto middle = qGray(image.pixel(100, kStripCenter));
    const auto right = qGray(image.pixel(190, kStripCenter));
    QVERIFY2(left < 35, qPrintable(QString::number(left)));
    QVERIFY2(std::abs(middle - 128) <= kGrayTolerance, qPrintable(QString::number(middle)));
    QVERIFY2(right > 220, qPrintable(QString::number(right)));
}

void ColorBarTest::reversedColormapFlipsStrip()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.colormap.setReversed(true);
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    QVERIFY(qGray(image.pixel(kStripCenter, 20)) < 35);
    QVERIFY(qGray(image.pixel(kStripCenter, 180)) > 220);
}

void ColorBarTest::stopsSharingTheLastPositionKeepTheRampBelowThem_data()
{
    QTest::addColumn<QByteArray>("ramp");

    QTest::newRow("last stops") << QByteArrayLiteral("stops: [ GradientStop { position: 0; color: \"black\" },\n"
                                                     "         GradientStop { position: 1; color: \"white\" },\n"
                                                     "         GradientStop { position: 1; color: \"red\" } ]\n");
    QTest::newRow("first stops, reversed") << QByteArrayLiteral("reversed: true\n"
                                                                "stops: [ GradientStop { position: 0; color: \"red\" },\n"
                                                                "         GradientStop { position: 0; color: \"white\" },\n"
                                                                "         GradientStop { position: 1; color: \"black\" } ]\n");
}

void ColorBarTest::stopsSharingTheLastPositionKeepTheRampBelowThem()
{
    QFETCH(const QByteArray, ramp);

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData("import QtQuick\nimport QAccelPlot\nColormap {\n" + ramp + "}\n", QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    auto* colormap = qobject_cast<Colormap*>(root.get());
    QVERIFY2(colormap, qPrintable(component.errorString()));

    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.cloud.setColormap(colormap);
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    // Red is the color of the last position only. Below it, the ramp runs from black to white.
    const auto nearTop = image.pixelColor(kStripCenter, 20);
    const auto middle = image.pixelColor(kStripCenter, 100);
    QVERIFY2(nearTop.green() > 220, qPrintable(nearTop.name()));
    QVERIFY2(std::abs(middle.green() - 128) <= kGrayTolerance, qPrintable(middle.name()));
}

void ColorBarTest::drawsNothingWithoutColormap()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.bar.label()->setText(QStringLiteral("Value"));
    scene.cloud.setColormap(nullptr);
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    QVERIFY(isUniform(image, Qt::black));
}

void ColorBarTest::drawsLinearTicks()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.bar.ticker()->setTickColor(Qt::green);
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    // [0, 1] with the default target of 5 ticks steps by 0.2.
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 6);
}

void ColorBarTest::drawsLogTicks()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.bar.ticker()->setTickColor(Qt::green);
    scene.colormap.setLogScale(true);
    scene.colormap.setMin(1.0);
    scene.colormap.setMax(1000.0);
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    // One major tick per decade: 1, 10, 100, 1000.
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 4);
}

void ColorBarTest::boundPlacementLabelsTheValueRangeEnds()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    auto formatter = TickValueRecordingFormatter{};
    scene.bar.ticker()->setTickColor(Qt::green);
    scene.bar.ticker()->setTickLabelFormatter(&formatter);
    scene.bar.ticker()->setTickPlacement(TickPlacement::Bounds);
    scene.colormap.setRange(0.13, 0.87);
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    QCOMPARE(formatter.values, (QList<qreal>{0.13, 0.87}));
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 2);
}

void ColorBarTest::explicitTicksReplaceTheCalculatedOnes()
{
    // Inside the subtick marks, which are shorter than the major ones.
    constexpr auto kSubtickColumn = 13;
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    auto formatter = TickValueRecordingFormatter{};
    scene.bar.ticker()->setTickColor(Qt::green);
    scene.bar.ticker()->setSubtickColor(Qt::blue);
    scene.bar.ticker()->setTickLabelFormatter(&formatter);
    auto image = scene.render();
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 6);
    QCOMPARE(runsInColumn(image, kSubtickColumn, Qt::blue), 0);

    scene.bar.ticker()->setTickValues({0.75, 0.33, 1.2});
    image = scene.render();
    QCOMPARE(formatter.values, (QList<qreal>{0.33, 0.75}));
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 2);
    QCOMPARE(runsInColumn(image, kSubtickColumn, Qt::blue), 0);

    scene.bar.ticker()->setSubtickValues({0.1, 0.5, 0.9});
    image = scene.render();
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 2);
    QCOMPARE(runsInColumn(image, kSubtickColumn, Qt::blue), 3);
}

void ColorBarTest::dateTimeTicksFollowTheClock()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    auto formatter = DateTimeTickLabelFormatter{};
    scene.bar.ticker()->setTickColor(Qt::green);
    scene.bar.ticker()->setTickLabelFormatter(&formatter);
    const auto midnight = QDateTime{QDate{2026, 6, 1}, QTime{0, 0}};
    scene.colormap.setRange(static_cast<qreal>(midnight.toMSecsSinceEpoch()), static_cast<qreal>(midnight.addDays(1).toMSecsSinceEpoch()));
    const auto image = scene.render();
    QVERIFY(!image.isNull());

    // 00:00, 06:00, 12:00, 18:00, and 00:00 the next day.
    QCOMPARE(runsInColumn(image, kMajorTickColumn, Qt::green), 5);
}

void ColorBarTest::followsColormapChanges()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    QVERIFY(!scene.render().isNull());
    QCOMPARE(scene.bar.valueToPixel(1.0, 100.0), 0.0);

    scene.colormap.setMax(2.0);
    scene.render();
    QCOMPARE(scene.bar.valueToPixel(1.0, 100.0), 50.0);

    scene.colormap.setLogScale(true);
    scene.colormap.setMin(1.0);
    scene.colormap.setMax(100.0);
    scene.render();
    QCOMPARE(scene.bar.valueToPixel(10.0, 100.0), 50.0);
}

void ColorBarTest::followsReplacedColormap()
{
    auto scene = Scene{Qt::Horizontal, QSize{200, 60}};
    QVERIFY(!scene.render().isNull());

    auto replacement = Colormap{};
    replacement.setMin(10.0);
    replacement.setMax(20.0);
    scene.cloud.setColormap(&replacement);
    scene.render();
    QCOMPARE(scene.bar.valueToPixel(15.0, 100.0), 50.0);

    // Only the assigned colormap is followed.
    replacement.setMax(30.0);
    scene.colormap.setMax(5.0);
    scene.render();
    QCOMPARE(scene.bar.valueToPixel(20.0, 100.0), 50.0);
}

void ColorBarTest::layoutSizeSetsImplicitThickness()
{
    auto vertical = ColorBar{};
    QCOMPARE(vertical.layoutSize(), 64.0);
    QCOMPARE(vertical.implicitWidth(), 64.0);
    QCOMPARE(vertical.implicitHeight(), 160.0);

    vertical.setLayoutSize(80.0);
    QCOMPARE(vertical.implicitWidth(), 80.0);
    QCOMPARE(vertical.implicitHeight(), 160.0);

    auto horizontal = ColorBar{};
    horizontal.setOrientation(Qt::Horizontal);
    QCOMPARE(horizontal.implicitWidth(), 160.0);
    QCOMPARE(horizontal.implicitHeight(), 64.0);
    horizontal.setLayoutSize(30.0);
    QCOMPARE(horizontal.implicitHeight(), 30.0);
}

void ColorBarTest::explicitSizeOverridesLayoutSize()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.bar.setLayoutSize(40.0);
    QVERIFY(!scene.render().isNull());

    QCOMPARE(scene.bar.width(), 100.0);
    QCOMPARE(scene.bar.height(), 200.0);
}

void ColorBarTest::implicitSizeIgnoresLabelAndTickSettings()
{
    for (const auto orientation : {Qt::Vertical, Qt::Horizontal}) {
        auto scene = Scene{orientation, QSize{100, 200}};
        QVERIFY(!scene.render().isNull());
        const auto expected = orientation == Qt::Vertical ? QSizeF{64.0, 160.0} : QSizeF{160.0, 64.0};
        QCOMPARE((QSizeF{scene.bar.implicitWidth(), scene.bar.implicitHeight()}), expected);

        scene.bar.label()->setText(QStringLiteral("Value"));
        scene.bar.label()->setFont(QFont{QStringLiteral("Arial"), 30});
        scene.bar.label()->setPadding(20.0);
        scene.bar.ticker()->setTickLabelFont(QFont{QStringLiteral("Arial"), 25});
        scene.bar.ticker()->setTickLengthOut(15.0);
        scene.bar.ticker()->setTickLabelPadding(12.0);
        scene.bar.setBarThickness(30.0);
        scene.bar.setTickLabelWidth(50.0);
        scene.colormap.setRange(-1000.5, 1000.5);
        QVERIFY(!scene.render().isNull());

        QCOMPARE((QSizeF{scene.bar.implicitWidth(), scene.bar.implicitHeight()}), expected);
    }
}

void ColorBarTest::tickLabelsAreClippedToTickLabelWidth()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.bar.ticker()->setTickLabelColor(Qt::white);
    scene.colormap.setRange(-1000.5, 1000.5);
    // Strip, outward tick, and label padding.
    const auto firstLabelColumn = static_cast<int>(12.0 + 4.0 + scene.bar.ticker()->tickLabelPadding());
    QVERIFY(hasContentFrom(scene.render(), firstLabelColumn + 6));

    scene.bar.setTickLabelWidth(6.0);
    QVERIFY(hasContentFrom(scene.render(), firstLabelColumn));
    QVERIFY(!hasContentFrom(scene.render(), firstLabelColumn + 6));

    scene.bar.setTickLabelWidth(0.0);
    QVERIFY(!hasContentFrom(scene.render(), firstLabelColumn));
}

void ColorBarTest::drawsTitleBesideTickLabels()
{
    // The title column starts the default padding of 30 beyond the strip and holds one line of the title font.
    const auto titleThickness = static_cast<int>(std::ceil(QFontMetricsF{QFont{}}.height()));

    auto vertical = TitleScene{Qt::Vertical, QSize{100, 200}};
    const auto verticalColumn = 12 + 30;
    const auto verticalInk = vertical.titleInk();
    QVERIFY(!verticalInk.isEmpty());
    QVERIFY(verticalInk.left() >= verticalColumn - 1);
    QVERIFY(verticalInk.right() < verticalColumn + titleThickness);
    QVERIFY(std::abs(verticalInk.center().y() - 100) <= kInkTolerance);

    auto horizontal = TitleScene{Qt::Horizontal, QSize{201, 80}};
    const auto horizontalRow = 12 + 30;
    const auto horizontalInk = horizontal.titleInk();
    QVERIFY(!horizontalInk.isEmpty());
    QVERIFY(horizontalInk.top() >= horizontalRow - 1);
    QVERIFY(horizontalInk.bottom() < horizontalRow + titleThickness);
    QVERIFY(std::abs(horizontalInk.center().x() - 100) <= kInkTolerance);
}

void ColorBarTest::alignmentMovesTheTitleAlongTheStrip()
{
    auto vertical = TitleScene{Qt::Vertical, QSize{100, 200}};
    const auto centered = vertical.titleInk();
    QVERIFY(!centered.isEmpty());
    const auto verticalInset = vertical.stripInset();

    vertical.bar.label()->setAlignment(Axis::Start);
    const auto atBottom = vertical.titleInk();
    QCOMPARE(atBottom.left(), centered.left());
    QVERIFY(std::abs(atBottom.bottom() + 1 - (200.0 - verticalInset)) <= kInkTolerance);

    vertical.bar.label()->setAlignment(Axis::End);
    const auto atTop = vertical.titleInk();
    QCOMPARE(atTop.left(), centered.left());
    QVERIFY(std::abs(atTop.top() - verticalInset) <= kInkTolerance);

    auto horizontal = TitleScene{Qt::Horizontal, QSize{201, 80}};
    const auto horizontalCentered = horizontal.titleInk();
    QVERIFY(!horizontalCentered.isEmpty());
    const auto horizontalInset = horizontal.stripInset();

    horizontal.bar.label()->setAlignment(Axis::Start);
    const auto atLeft = horizontal.titleInk();
    QCOMPARE(atLeft.top(), horizontalCentered.top());
    QVERIFY(std::abs(atLeft.left() - horizontalInset) <= kInkTolerance);

    horizontal.bar.label()->setAlignment(Axis::End);
    const auto atRight = horizontal.titleInk();
    QCOMPARE(atRight.top(), horizontalCentered.top());
    QVERIFY(std::abs(atRight.right() + 1 - (201.0 - horizontalInset)) <= kInkTolerance);
}

void ColorBarTest::labelRotationFollowsOrientationUntilSet()
{
    auto bar = ColorBar{};
    auto spy = QSignalSpy{bar.label(), &AxisLabel::rotationChanged};
    QCOMPARE(bar.label()->rotation(), 90.0);

    bar.setOrientation(Qt::Horizontal);
    QCOMPARE(bar.label()->rotation(), 0.0);
    QCOMPARE(spy.count(), 1);

    bar.label()->setRotation(45.0);
    bar.setOrientation(Qt::Vertical);
    QCOMPARE(bar.label()->rotation(), 45.0);

    bar.label()->resetRotation();
    QCOMPARE(bar.label()->rotation(), 90.0);
    QCOMPARE(spy.count(), 3);
}

void ColorBarTest::rotationTurnsThePaintedTitle()
{
    auto scene = TitleScene{Qt::Vertical, QSize{100, 200}};
    const auto upright = scene.titleInk();
    QVERIFY(upright.height() > upright.width());

    scene.bar.label()->setRotation(0.0);
    const auto level = scene.titleInk();
    QVERIFY(level.width() > level.height());
    QVERIFY(std::abs(level.center().y() - 100) <= kInkTolerance);

    scene.bar.label()->setRotation(std::numeric_limits<qreal>::quiet_NaN());
    QCOMPARE(scene.titleInk(), upright);
}

void ColorBarTest::offsetMovesTheTitleWithoutResizing()
{
    for (const auto orientation : {Qt::Vertical, Qt::Horizontal}) {
        auto scene = TitleScene{orientation, orientation == Qt::Vertical ? QSize{100, 200} : QSize{201, 80}};
        const auto placed = scene.titleInk();
        const auto implicitSize = QSizeF{scene.bar.implicitWidth(), scene.bar.implicitHeight()};

        scene.bar.label()->setOffset(QPointF{5.0, -7.0});

        QCOMPARE(scene.titleInk(), placed.translated(5, -7));
        QCOMPARE((QSizeF{scene.bar.implicitWidth(), scene.bar.implicitHeight()}), implicitSize);
    }
}

void ColorBarTest::paddingIsMeasuredFromTheStripEdge()
{
    auto scene = TitleScene{Qt::Vertical, QSize{100, 200}};
    scene.bar.label()->setRotation(0.0);
    scene.bar.label()->setPadding(10.0);
    const auto padded = scene.titleInk();
    QVERIFY(padded.left() >= 12 + 10);
    QVERIFY(padded.left() <= 12 + 10 + kInkTolerance);

    scene.bar.label()->setPadding(-8.0);
    const auto overlapping = scene.titleInk();
    QVERIFY(overlapping.left() < 12);
    QCOMPARE(overlapping.top(), padded.top());
}

void ColorBarTest::negativePaddingMovesAHorizontalTitleOntoTheStrip()
{
    auto scene = TitleScene{Qt::Horizontal, QSize{201, 80}};
    scene.bar.label()->setPadding(10.0);
    const auto padded = scene.titleInk();
    QVERIFY(padded.top() >= 12 + 10);

    scene.bar.label()->setPadding(-8.0);
    const auto overlapping = scene.titleInk();
    QCOMPARE(overlapping.top(), padded.top() - 18);
    QVERIFY(overlapping.top() < 12);
}

void ColorBarTest::labelChangesRepaintTheBar()
{
    auto window = QQuickWindow{};
    window.resize(100, 200);
    auto bar = RepaintCountingColorBar{window.contentItem()};
    bar.setSize(QSizeF{100.0, 200.0});
    bar.label()->setText(QStringLiteral("Value"));
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QVERIFY(!window.grabWindow().isNull());

    auto* const label = bar.label();
    const auto changes = std::initializer_list<std::pair<const char*, std::function<void()>>>{
        {"text", [label]() { label->setText(QStringLiteral("Other")); }},
        {"font", [label]() { label->setFont(QFont{QStringLiteral("Arial"), 20}); }},
        {"color", [label]() { label->setColor(Qt::red); }},
        {"unitFormat", [label]() { label->setUnitFormat(QStringLiteral("[%1]")); }},
        {"alignment", [label]() { label->setAlignment(Axis::End); }},
        {"rotation", [label]() { label->setRotation(45.0); }},
        {"offset", [label]() { label->setOffset(QPointF{3.0, 4.0}); }},
        {"padding", [label]() { label->setPadding(12.0); }},
    };
    for (const auto& [property, change] : changes) {
        const auto before = bar.paintNodeUpdates.load();
        change();
        // Grabbing syncs only the items that scheduled a repaint.
        QVERIFY(!window.grabWindow().isNull());
        QVERIFY2(bar.paintNodeUpdates.load() > before, property);
    }
}

void ColorBarTest::placedLabelKeepsThePrefixedUnit()
{
    auto formatter = UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("m"));
    auto withUnit = TitleScene{Qt::Vertical, QSize{100, 200}};
    withUnit.bar.ticker()->setTickLabelFormatter(&formatter);
    auto toMillimeters = ScaledFormatter{1e3};
    auto reference = TitleScene{Qt::Vertical, QSize{100, 200}};
    reference.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    reference.bar.label()->setText(QStringLiteral("Value (mm)"));
    for (auto* const scene : {&withUnit, &reference}) {
        scene->bar.label()->setAlignment(Axis::End);
        scene->bar.label()->setRotation(0.0);
        scene->bar.label()->setOffset(QPointF{-20.0, 0.0});
        scene->colormap.setRange(0.0, 0.004);
    }

    const auto painted = withUnit.render();
    QVERIFY(!painted.isNull());
    QCOMPARE(painted, reference.render());
}

void ColorBarTest::titleKeepsItsColorWhileHovered()
{
    auto scene = TitleScene{Qt::Vertical, QSize{100, 200}};
    const auto idle = scene.render();
    QVERIFY(!idle.isNull());

    auto event = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, QPointF{50.0, 100.0}, QPointF{});
    scene.bar.hoverEnterEvent(&event);
    QVERIFY(scene.bar.hovered());

    QCOMPARE(scene.render(), idle);
}

void ColorBarTest::qmlLabelTakesAxisLabelPlacement()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.ColorBar {
            label.text: "Value"
            label.alignment: QAccelPlot.Axis.End
            label.rotation: 0
            label.offset: Qt.point(3, -4)
            label.padding: -2
        }
    )",
        QUrl{});
    const auto bar = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(bar, qPrintable(component.errorString()));
    AxisLabel* const label = qobject_cast<ColorBar*>(bar.get())->label();
    QCOMPARE(label->text(), QStringLiteral("Value"));
    QCOMPARE(label->alignment(), Axis::End);
    QCOMPARE(label->rotation(), 0.0);
    QCOMPARE(label->offset(), (QPointF{3.0, -4.0}));
    QCOMPARE(label->padding(), -2.0);
}

void ColorBarTest::delegateReplacesThePaintedTitle()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.ColorBar {
            id: bar
            width: 100; height: 200
            series: QAccelPlot.PointCloud {
                colormap: QAccelPlot.Colormap { preset: QAccelPlot.Colormap.Grayscale; min: 0; max: 1 }
            }
            border.width: 0
            ticker.tickColor: "black"
            ticker.tickLabelColor: "black"
            label.text: "Value"
            label.color: "red"
            label.delegate: first
            property Component first: Text { objectName: "first"; text: bar.label.text; anchors.top: parent.top }
            property Component second: Rectangle { objectName: "second"; x: 4; y: 8; width: 500; height: 500 }
        }
    )",
        QUrl{});
    auto object = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(object, qPrintable(component.errorString()));
    auto* const bar = qobject_cast<ColorBar*>(object.get());
    QVERIFY(bar);
    auto window = QQuickWindow{};
    window.setColor(Qt::black);
    window.resize(100, 200);
    bar->setParentItem(window.contentItem());
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    const auto delegateItem = [bar](const char* name) { return bar->findChild<QQuickItem*>(QString::fromLatin1(name)); };
    const auto first = QPointer<QQuickItem>{delegateItem("first")};
    QVERIFY(first);
    QCOMPARE(first->parentItem(), bar);
    QCOMPARE(bar->childItems().size(), 1);
    QCOMPARE(first->property("text").toString(), QStringLiteral("Value"));
    QCOMPARE(first->y(), 0.0);
    QVERIFY(redInk(window.grabWindow()).isEmpty());

    QVERIFY(bar->label()->setProperty("delegate", bar->property("second")));
    QVERIFY(!first->isVisible());
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(first.isNull());
    const auto second = QPointer<QQuickItem>{delegateItem("second")};
    QVERIFY(second);
    QCOMPARE(second->parentItem(), bar);
    QCOMPARE(second->position(), QPointF(4.0, 8.0));
    QCOMPARE(bar->implicitWidth(), 64.0);
    QCOMPARE(bar->implicitHeight(), 160.0);
    QVERIFY(redInk(window.grabWindow()).isEmpty());

    QVERIFY(bar->label()->setProperty("delegate", QVariant::fromValue<QQmlComponent*>(nullptr)));
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(second.isNull());
    QVERIFY(!redInk(window.grabWindow()).isEmpty());
}

void ColorBarTest::delegateWarnsWithoutContextOrItem()
{
    auto engine = QQmlEngine{};
    auto delegate = QQmlComponent{&engine};
    delegate.setData("import QtQuick\nItem {}", QUrl{});
    auto contextless = ColorBar{};
    QTest::ignoreMessage(QtWarningMsg, "ColorBar label.delegate needs a QML context");
    contextless.label()->setDelegate(&delegate);
    QVERIFY(contextless.childItems().isEmpty());

    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.ColorBar { label.delegate: QtObject {} }
    )",
        QUrl{});
    // Newer Qt versions also warn separately that a QtObject has no parent property to initialize; Qt 6.2 only
    // reports it in the component's error string, so the warnings are collected instead of expected one by one.
    static auto warnings = QStringList{};
    warnings.clear();
    const auto previousHandler = qInstallMessageHandler([](QtMsgType, const QMessageLogContext&, const QString& message) { warnings.append(message); });
    const auto bar = std::unique_ptr<QObject>{component.create()};
    qInstallMessageHandler(previousHandler);
    QVERIFY2(bar, qPrintable(component.errorString()));
    QVERIFY(qobject_cast<QQuickItem*>(bar.get())->childItems().isEmpty());
    QVERIFY2(std::any_of(warnings.cbegin(), warnings.cend(),
                 [](const QString& warning) { return warning.contains(QStringLiteral("ColorBar label.delegate must create an Item")); }),
        qPrintable(warnings.join(QLatin1Char('\n'))));
}

void ColorBarTest::delegateBindsToTheUnitText()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.ColorBar {
            width: 64; height: 200
            series: QAccelPlot.PointCloud {
                colormap: QAccelPlot.Colormap { objectName: "colormap"; min: 0; max: 0.004 }
            }
            ticker.tickLabelFormatter: QAccelPlot.UnitTickLabelFormatter { unit: "m" }
            label.delegate: Text { objectName: "title"; text: "Distance in " + parent.label.unitText }
        }
    )",
        QUrl{});
    auto object = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(object, qPrintable(component.errorString()));
    auto* const bar = qobject_cast<ColorBar*>(object.get());
    auto window = QQuickWindow{};
    bar->setParentItem(window.contentItem());
    window.resize(64, 200);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto* title = bar->findChild<QQuickItem*>(QStringLiteral("title"));
    QVERIFY(title);
    QTRY_COMPARE(title->property("text").toString(), QStringLiteral("Distance in mm"));

    auto* const colormap = bar->findChild<Colormap*>(QStringLiteral("colormap"));
    QVERIFY(colormap);
    colormap->setMax(4e-6);

    QTRY_COMPARE(title->property("text").toString(), QStringLiteral("Distance in \u00B5m"));
}

void ColorBarTest::keepsUnitTextOfLatestTicks()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    auto formatter = UnitTextFormatter{};
    QVERIFY(!scene.render().isNull());
    QVERIFY(scene.bar.unitText().isEmpty());

    scene.bar.ticker()->setTickLabelFormatter(&formatter);
    QVERIFY(!scene.render().isNull());
    QCOMPARE(scene.bar.unitText(), QStringLiteral("u"));

    scene.bar.setSeries(nullptr);
    QVERIFY(!scene.render().isNull());
    QVERIFY(scene.bar.unitText().isEmpty());
}

void ColorBarTest::labelUnitTextFollowsTheValueRange()
{
    auto scene = Scene{Qt::Horizontal, QSize{200, 60}};
    auto formatter = UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("m"));
    scene.bar.ticker()->setTickLabelFormatter(&formatter);
    auto spy = QSignalSpy{scene.bar.label(), &TextLabel::unitTextChanged};

    scene.colormap.setRange(0.0, 0.004);
    QVERIFY(!scene.render().isNull());
    QCOMPARE(scene.bar.label()->unitText(), QStringLiteral("mm"));
    QCOMPARE(scene.bar.label()->property("unitText").toString(), QStringLiteral("mm"));
    QCOMPARE(spy.count(), 1);

    scene.colormap.setRange(0.0, 4000.0);
    scene.render();
    QCOMPARE(scene.bar.label()->unitText(), QStringLiteral("km"));
    QCOMPARE(spy.count(), 2);

    scene.bar.ticker()->resetTickLabelFormatter();
    scene.render();
    QVERIFY(scene.bar.label()->unitText().isEmpty());
    QCOMPARE(spy.count(), 3);
}

void ColorBarTest::tickLabelsFollowTheSharedPrefix()
{
    auto formatter = UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("m"));
    auto withUnit = Scene{Qt::Horizontal, QSize{200, 60}};
    withUnit.bar.ticker()->setTickLabelFormatter(&formatter);
    auto toMillimeters = ScaledFormatter{1e3};
    auto reference = Scene{Qt::Horizontal, QSize{200, 60}};
    reference.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    auto unscaled = Scene{Qt::Horizontal, QSize{200, 60}};
    for (auto* const scene : {&withUnit, &reference, &unscaled}) {
        scene->bar.ticker()->setTickLabelColor(Qt::white);
        // Hides the unit the axis label shows without text.
        scene->bar.label()->setColor(Qt::black);
        scene->colormap.setRange(0.0, 0.004);
    }

    const auto painted = withUnit.render();
    QVERIFY(!painted.isNull());
    QCOMPARE(painted, reference.render());
    QVERIFY(painted != unscaled.render());

    auto toKilometers = ScaledFormatter{1e-3};
    reference.bar.ticker()->setTickLabelFormatter(&toKilometers);
    withUnit.colormap.setRange(0.0, 4000.0);
    reference.colormap.setRange(0.0, 4000.0);
    QCOMPARE(withUnit.render(), reference.render());
}

void ColorBarTest::paintedLabelShowsThePrefixedUnit()
{
    auto formatter = UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("m"));
    auto withUnit = Scene{Qt::Vertical, QSize{100, 200}};
    withUnit.bar.ticker()->setTickLabelFormatter(&formatter);
    withUnit.bar.label()->setText(QStringLiteral("Value"));
    auto toMillimeters = ScaledFormatter{1e3};
    auto reference = Scene{Qt::Vertical, QSize{100, 200}};
    reference.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    reference.bar.label()->setText(QStringLiteral("Value (mm)"));
    auto textOnly = Scene{Qt::Vertical, QSize{100, 200}};
    textOnly.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    textOnly.bar.label()->setText(QStringLiteral("Value"));
    for (auto* const scene : {&withUnit, &reference, &textOnly}) {
        scene->bar.label()->setColor(Qt::white);
        scene->colormap.setRange(0.0, 0.004);
    }

    const auto painted = withUnit.render();
    QVERIFY(!painted.isNull());
    QCOMPARE(painted, reference.render());
    QVERIFY(painted != textOnly.render());
}

void ColorBarTest::paintedLabelFollowsTheUnitFormat()
{
    auto formatter = UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("m"));
    auto withUnit = Scene{Qt::Vertical, QSize{100, 200}};
    withUnit.bar.ticker()->setTickLabelFormatter(&formatter);
    withUnit.bar.label()->setText(QStringLiteral("Value"));
    auto toMillimeters = ScaledFormatter{1e3};
    auto reference = Scene{Qt::Vertical, QSize{100, 200}};
    reference.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    reference.bar.label()->setText(QStringLiteral("Value [mm]"));
    for (auto* const scene : {&withUnit, &reference}) {
        scene->bar.label()->setColor(Qt::white);
        scene->colormap.setRange(0.0, 0.004);
    }
    QVERIFY(!withUnit.render().isNull());

    withUnit.bar.label()->setUnitFormat(QStringLiteral("%1 [%2]"));

    QCOMPARE(withUnit.render(), reference.render());
}

void ColorBarTest::emptyLabelTextPaintsTheUnitAlone()
{
    auto formatter = UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("m"));
    auto unitOnly = Scene{Qt::Vertical, QSize{100, 200}};
    unitOnly.bar.ticker()->setTickLabelFormatter(&formatter);
    auto toMillimeters = ScaledFormatter{1e3};
    auto reference = Scene{Qt::Vertical, QSize{100, 200}};
    reference.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    reference.bar.label()->setText(QStringLiteral("mm"));
    auto noTitle = Scene{Qt::Vertical, QSize{100, 200}};
    noTitle.bar.ticker()->setTickLabelFormatter(&toMillimeters);
    for (auto* const scene : {&unitOnly, &reference, &noTitle}) {
        scene->bar.label()->setColor(Qt::white);
        scene->colormap.setRange(0.0, 0.004);
    }

    const auto painted = unitOnly.render();

    QVERIFY(!painted.isNull());
    QCOMPARE(painted, reference.render());
    QCOMPARE(unitOnly.bar.implicitWidth(), reference.bar.implicitWidth());
    QVERIFY(painted != noTitle.render());
}

void ColorBarTest::qmlColorBarLabelExposesUnitText()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.Plot {
            width: 300
            height: 200
            property string barUnit: bar.label.unitText
            QAccelPlot.PointCloud {
                id: cloud
                colormap: QAccelPlot.Colormap { min: 0; max: 0.004 }
            }
            QAccelPlot.ColorBar {
                id: bar
                series: cloud
                label.text: "Value"
                ticker.tickLabelFormatter: QAccelPlot.UnitTickLabelFormatter { unit: "m" }
            }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto window = QQuickWindow{};
    qobject_cast<QQuickItem*>(root.get())->setParentItem(window.contentItem());
    window.resize(300, 200);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QTRY_COMPARE(root->property("barUnit").toString(), QStringLiteral("mm"));
}

void ColorBarTest::qmlColorBarInsidePlot()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.Plot {
            width: 300
            height: 200
            QAccelPlot.PointCloud {
                id: cloud
                objectName: "cloud"
                colormap: QAccelPlot.Colormap { preset: QAccelPlot.Colormap.Plasma; min: 0; max: 5 }
            }
            QAccelPlot.ColorBar {
                objectName: "bar"
                series: cloud
                orientation: Qt.Horizontal
                label.text: "Jump length"
            }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));

    auto* const bar = root->findChild<ColorBar*>(QStringLiteral("bar"));
    auto* const cloud = root->findChild<PointCloud*>(QStringLiteral("cloud"));
    QVERIFY(bar);
    QVERIFY(cloud);
    QCOMPARE(bar->series(), cloud);
    QCOMPARE(bar->orientation(), Qt::Horizontal);
    QCOMPARE(bar->label()->text(), QStringLiteral("Jump length"));
    QCOMPARE(root->property("series").value<QList<PlotSeries*>>().size(), 1);
}

void ColorBarTest::pixelToValueInvertsValueToPixel()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    scene.colormap.setRange(2.0, 6.0);
    QVERIFY(!scene.render().isNull());

    // A vertical bar has its maximum at the top.
    QCOMPARE_NEAR(scene.bar.pixelToValue(0.0, 100.0), 6.0);
    QCOMPARE_NEAR(scene.bar.pixelToValue(25.0, 100.0), 5.0);
    QCOMPARE_NEAR(scene.bar.pixelToValue(scene.bar.valueToPixel(3.5, 100.0), 100.0), 3.5);
    QCOMPARE(scene.bar.pixelToValue(10.0, 0.0), 2.0);

    scene.bar.setOrientation(Qt::Horizontal);
    scene.colormap.setLogScale(true);
    scene.colormap.setRange(1.0, 100.0);
    scene.render();
    QCOMPARE_NEAR(scene.bar.pixelToValue(50.0, 100.0), 10.0);
}

void ColorBarTest::gesturesAreIgnoredByDefault()
{
    auto scene = Scene{Qt::Horizontal, QSize{201, 60}};
    QVERIFY(!scene.render().isNull());
    const auto center = QPointF{100.5, 30.0};

    drag(scene.bar, center, center + QPointF{50.0, 0.0});
    QVERIFY(!wheel(scene.bar, center, kWheelStep));
    doubleClick(scene.bar, center);
    QCOMPARE(scene.colormap.min(), 0.0);
    QCOMPARE(scene.colormap.max(), 1.0);

    scene.bar.setInteractions(Interaction::All);
    QCOMPARE(scene.bar.acceptedMouseButtons(), Qt::MouseButtons{Qt::LeftButton});
    scene.bar.setInteractions(Interaction::None);
    QCOMPARE(scene.bar.acceptedMouseButtons(), Qt::MouseButtons{Qt::NoButton});
}

void ColorBarTest::eachInteractionEnablesOnlyItsGesture_data()
{
    QTest::addColumn<int>("interaction");
    QTest::newRow("pan") << static_cast<int>(Interaction::Pan);
    QTest::newRow("zoom") << static_cast<int>(Interaction::Zoom);
    QTest::newRow("rescale") << static_cast<int>(Interaction::Rescale);
    QTest::newRow("pan and rescale") << static_cast<int>(Interaction::Pan) + static_cast<int>(Interaction::Rescale);
}

void ColorBarTest::eachInteractionEnablesOnlyItsGesture()
{
    QFETCH(const int, interaction);
    const auto allowed = Interactions{static_cast<Interaction>(interaction)};
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.bar.setInteractions(allowed);
    // Every press is consumed, so the bar takes the left button even when only Zoom is allowed.
    QCOMPARE(scene.bar.acceptedMouseButtons(), Qt::MouseButtons{Qt::LeftButton});

    scene.colormap.setRange(10.0, 30.0);
    drag(scene.bar, scene.center(), scene.center() + QPointF{scene.stripLength() / 4.0, 0.0});
    QCOMPARE(scene.colormap.min() != 10.0, allowed.testFlag(Interaction::Pan));

    scene.colormap.setRange(10.0, 30.0);
    QCOMPARE(wheel(scene.bar, scene.center(), kWheelStep), allowed.testFlag(Interaction::Zoom));
    QCOMPARE(scene.colormap.max() - scene.colormap.min() < 20.0, allowed.testFlag(Interaction::Zoom));

    scene.colormap.setRange(10.0, 30.0);
    doubleClick(scene.bar, scene.center());
    QCOMPARE(std::isnan(scene.colormap.min()), allowed.testFlag(Interaction::Rescale));
}

void ColorBarTest::clearingPanEndsDrag()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setRange(10.0, 30.0);
    auto press = mouseEvent(QEvent::MouseButtonPress, scene.center(), Qt::LeftButton, Qt::LeftButton);
    scene.bar.mousePressEvent(&press);

    scene.bar.setInteractions(Interaction::All & ~Interactions{Interaction::Pan});
    scene.bar.setInteractions(Interaction::All);
    auto move = mouseEvent(QEvent::MouseMove, scene.center() + QPointF{scene.stripLength() / 4.0, 0.0}, Qt::NoButton, Qt::LeftButton);
    scene.bar.mouseMoveEvent(&move);
    // The press is still consumed, so the move does not reach the items beneath.
    QVERIFY(move.isAccepted());
    QCOMPARE(scene.colormap.min(), 10.0);
    QCOMPARE(scene.colormap.max(), 30.0);
}

void ColorBarTest::hoverIsReportedWithoutInteractions()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    QCOMPARE(scene.bar.interactions(), Interactions{Interaction::None});
    QVERIFY(scene.bar.acceptHoverEvents());

    auto spy = QSignalSpy{&scene.bar, &ColorBar::hoveredChanged};
    auto enter = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, QPointF{6.0, 100.0}, QPointF{6.0, 100.0});
    scene.bar.hoverEnterEvent(&enter);
    QVERIFY(scene.bar.hovered());
    QCOMPARE(spy.count(), 1);

    auto leave = QAccelPlotTest::hoverEvent(QEvent::HoverLeave, {}, {});
    scene.bar.hoverLeaveEvent(&leave);
    QVERIFY(!scene.bar.hovered());
    QCOMPARE(spy.count(), 2);
}

void ColorBarTest::gesturesWorkOverTheTitle()
{
    auto scene = TitleScene{Qt::Vertical, QSize{100, 200}};
    scene.bar.setInteractions(Interaction::All);
    const auto title = scene.titleInk();
    QVERIFY(!title.isEmpty());
    const auto overTitle = QPointF{title.center()};

    scene.colormap.setRange(10.0, 30.0);
    drag(scene.bar, overTitle, overTitle + QPointF{0.0, scene.stripLength() / 4.0});
    QVERIFY(scene.colormap.min() != 10.0);

    scene.colormap.setRange(10.0, 30.0);
    QVERIFY(wheel(scene.bar, overTitle, kWheelStep));
    QVERIFY(scene.colormap.max() - scene.colormap.min() < 20.0);

    auto enter = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, overTitle, overTitle);
    scene.bar.hoverEnterEvent(&enter);
    QVERIFY(scene.bar.hovered());
}

void ColorBarTest::qmlBorderColorFollowsHovered()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        QAccelPlot.ColorBar {
            border.color: hovered ? "#00ff00" : "#ff0000"
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* const bar = qobject_cast<ColorBar*>(root.get());
    QVERIFY(bar);
    QCOMPARE(bar->border()->color(), QColor{"#ff0000"});

    auto enter = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, QPointF{6.0, 100.0}, QPointF{6.0, 100.0});
    QCoreApplication::sendEvent(bar, &enter);
    QCOMPARE(bar->border()->color(), QColor{"#00ff00"});

    auto leave = QAccelPlotTest::hoverEvent(QEvent::HoverLeave, {}, {});
    QCoreApplication::sendEvent(bar, &leave);
    QCOMPARE(bar->border()->color(), QColor{"#ff0000"});
}

void ColorBarTest::horizontalDragPansRange()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setRange(10.0, 30.0);

    // The colors follow the cursor: dragging right by a quarter of the strip shows lower values.
    drag(scene.bar, scene.center(), scene.center() + QPointF{scene.stripLength() / 4.0, 20.0});
    QCOMPARE_NEAR(scene.colormap.min(), 5.0);
    QCOMPARE_NEAR(scene.colormap.max(), 25.0);
}

void ColorBarTest::verticalDragIsInverted()
{
    auto scene = InteractiveScene{Qt::Vertical};
    scene.colormap.setRange(10.0, 30.0);

    // The minimum is at the bottom, so dragging down shows higher values.
    drag(scene.bar, scene.center(), scene.center() + QPointF{20.0, scene.stripLength() / 4.0});
    QCOMPARE_NEAR(scene.colormap.min(), 15.0);
    QCOMPARE_NEAR(scene.colormap.max(), 35.0);
}

void ColorBarTest::dragPinsDataResolvedRange()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.cloud.setDataF(std::vector<float>{0.0f, 0.0f, 1.0f, 1.0f}, std::vector<float>{2.0f, 6.0f}, 2);
    scene.colormap.setRange(qQNaN(), qQNaN());
    QCOMPARE(scene.cloud.dataValueMin(), 2.0);
    QCOMPARE(scene.cloud.dataValueMax(), 6.0);

    drag(scene.bar, scene.center(), scene.center() - QPointF{scene.stripLength() / 2.0, 0.0});
    QCOMPARE_NEAR(scene.colormap.min(), 4.0);
    QCOMPARE_NEAR(scene.colormap.max(), 8.0);
    QCOMPARE_NEAR(scene.cloud.dataValueMin(), 4.0);
    QCOMPARE_NEAR(scene.cloud.dataValueMax(), 8.0);
}

void ColorBarTest::dragOnLogColormapPansInLogSpace()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setLogScale(true);
    scene.colormap.setRange(1.0, 100.0);

    // Half of two decades is one decade.
    drag(scene.bar, scene.center(), scene.center() - QPointF{scene.stripLength() / 2.0, 0.0});
    QCOMPARE_NEAR(scene.colormap.min(), 10.0);
    QCOMPARE_NEAR(scene.colormap.max(), 1000.0);
}

void ColorBarTest::dragOnReversedRangePansAndKeepsItReversed()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setRange(30.0, 10.0);

    // The minimum bound, 30, is on the left. The colors follow the cursor: dragging right by a
    // quarter of the strip brings the values from the left into view.
    drag(scene.bar, scene.center(), scene.center() + QPointF{scene.stripLength() / 4.0, 0.0});
    QCOMPARE_NEAR(scene.colormap.min(), 35.0);
    QCOMPARE_NEAR(scene.colormap.max(), 15.0);
}

void ColorBarTest::rightButtonDoesNotPan()
{
    auto scene = InteractiveScene{Qt::Horizontal};

    drag(scene.bar, scene.center(), scene.center() + QPointF{50.0, 0.0}, Qt::RightButton);
    QCOMPARE(scene.colormap.min(), 0.0);
    QCOMPARE(scene.colormap.max(), 1.0);
}

void ColorBarTest::wheelMagnitudeIsIndependentOfEventCount_data()
{
    QTest::addColumn<int>("delta");
    QTest::addColumn<bool>("logarithmic");
    for (const auto delta : {120, -120, 480, -480}) {
        for (const auto logarithmic : {false, true}) {
            QTest::newRow(qPrintable(QStringLiteral("%1-log%2").arg(delta).arg(logarithmic))) << delta << logarithmic;
        }
    }
}

void ColorBarTest::wheelMagnitudeIsIndependentOfEventCount()
{
    QFETCH(const int, delta);
    QFETCH(const bool, logarithmic);
    auto scene = InteractiveScene{Qt::Horizontal};
    if (logarithmic) {
        scene.colormap.setLogScale(true);
    }
    scene.colormap.setRange(1.0, 1000.0);
    QVERIFY(wheel(scene.bar, scene.center(), delta));
    const auto minimum = scene.colormap.min();
    const auto maximum = scene.colormap.max();
    scene.colormap.setRange(1.0, 1000.0);
    for (auto event = 0; event < 4; ++event) {
        QVERIFY(wheel(scene.bar, scene.center(), delta / 4));
    }
    QCOMPARE_NEAR(scene.colormap.min(), minimum);
    QCOMPARE_NEAR(scene.colormap.max(), maximum);
}

void ColorBarTest::wheelZoomsAroundCursor()
{
    auto scene = InteractiveScene{Qt::Vertical};
    scene.colormap.setRange(0.0, 80.0);
    scene.bar.setZoomScaleFactor(0.5);

    // A quarter of the strip above its bottom end, where the value is 20.
    const auto cursor = scene.center() + QPointF{0.0, scene.stripLength() / 4.0};
    QVERIFY(wheel(scene.bar, cursor, kWheelStep));
    QCOMPARE_NEAR(scene.colormap.min(), 10.0);
    QCOMPARE_NEAR(scene.colormap.max(), 50.0);
}

void ColorBarTest::nanZoomScaleFactorIsIgnored()
{
    auto scene = InteractiveScene{Qt::Vertical};
    scene.colormap.setRange(0.0, 80.0);
    auto spy = QSignalSpy{&scene.bar, &ColorBar::zoomScaleFactorChanged};

    scene.bar.setZoomScaleFactor(std::numeric_limits<double>::quiet_NaN());

    QCOMPARE(scene.bar.zoomScaleFactor(), 0.9);
    QCOMPARE(spy.count(), 0);
    // The default factor of 0.9 still shrinks the range from 80 to 72 around the center value 40.
    QVERIFY(wheel(scene.bar, scene.center(), kWheelStep));
    QCOMPARE_NEAR(scene.colormap.min(), 4.0);
    QCOMPARE_NEAR(scene.colormap.max(), 76.0);
}

void ColorBarTest::wheelOutUndoesWheelIn()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setRange(-4.0, 12.0);
    const auto cursor = scene.center() + QPointF{30.0, 0.0};

    wheel(scene.bar, cursor, kWheelStep);
    QVERIFY(scene.colormap.max() - scene.colormap.min() < 16.0);
    wheel(scene.bar, cursor, -kWheelStep);
    QCOMPARE_NEAR(scene.colormap.min(), -4.0);
    QCOMPARE_NEAR(scene.colormap.max(), 12.0);
}

void ColorBarTest::wheelOnLogColormapZoomsInLogSpace()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setLogScale(true);
    scene.colormap.setRange(1.0, 10000.0);
    scene.bar.setZoomScaleFactor(0.5);

    // The center of four decades is 100.
    wheel(scene.bar, scene.center(), kWheelStep);
    QCOMPARE_NEAR(scene.colormap.min(), 10.0);
    QCOMPARE_NEAR(scene.colormap.max(), 1000.0);
}

void ColorBarTest::wheelOnReversedRangeZoomsAndKeepsItReversed()
{
    auto scene = InteractiveScene{Qt::Vertical};
    scene.colormap.setRange(80.0, 0.0);
    scene.bar.setZoomScaleFactor(0.5);

    // A quarter of the strip above its bottom end, where the value is 60.
    const auto cursor = scene.center() + QPointF{0.0, scene.stripLength() / 4.0};
    QVERIFY(wheel(scene.bar, cursor, kWheelStep));
    QCOMPARE_NEAR(scene.colormap.min(), 70.0);
    QCOMPARE_NEAR(scene.colormap.max(), 30.0);
}

void ColorBarTest::wheelOnReversedLogRangeZoomsInLogSpace()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setLogScale(true);
    scene.colormap.setRange(10000.0, 1.0);
    scene.bar.setZoomScaleFactor(0.5);

    // The center of four decades is 100.
    QVERIFY(wheel(scene.bar, scene.center(), kWheelStep));
    QCOMPARE_NEAR(scene.colormap.min(), 1000.0);
    QCOMPARE_NEAR(scene.colormap.max(), 10.0);
}

void ColorBarTest::zoomStopsAtSinglePrecision()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.colormap.setRange(1000.0, 1001.0);
    scene.bar.setZoomScaleFactor(0.5);

    for (auto step = 0; step < 100; ++step) {
        wheel(scene.bar, scene.center(), kWheelStep);
    }
    // Single precision resolves about seven digits, and the series draws with that.
    const auto span = scene.colormap.max() - scene.colormap.min();
    QVERIFY2(span > 1000.0 * 1e-6, qPrintable(QString::number(span, 'g', 17)));
    QVERIFY2(span < 1000.0 * 1e-5, qPrintable(QString::number(span, 'g', 17)));

    // A step that can't zoom in further is left to the items below. Zooming out still works.
    QVERIFY(!wheel(scene.bar, scene.center(), kWheelStep));
    QCOMPARE(scene.colormap.max() - scene.colormap.min(), span);
    QVERIFY(wheel(scene.bar, scene.center(), -kWheelStep));
}

void ColorBarTest::horizontalWheelIsIgnored()
{
    auto scene = InteractiveScene{Qt::Horizontal};

    QVERIFY(!wheel(scene.bar, scene.center(), QPoint{kWheelStep, 0}));
    QCOMPARE(scene.colormap.min(), 0.0);
    QCOMPARE(scene.colormap.max(), 1.0);
}

void ColorBarTest::handlerMayClearSeriesDuringWheel()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    connect(&scene.colormap, &Colormap::colormapChanged, &scene.bar, [&scene]() { scene.bar.setSeries(nullptr); });

    QVERIFY(wheel(scene.bar, scene.center(), kWheelStep));
    QCOMPARE(scene.bar.series(), nullptr);
}

void ColorBarTest::doubleClickRescalesToData()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.cloud.setDataF(std::vector<float>{0.0f, 0.0f, 1.0f, 1.0f}, std::vector<float>{2.0f, 6.0f}, 2);
    scene.colormap.setRange(3.0, 4.0);

    doubleClick(scene.bar, scene.center());
    QVERIFY(std::isnan(scene.colormap.min()));
    QVERIFY(std::isnan(scene.colormap.max()));
    QCOMPARE(scene.cloud.dataValueMin(), 2.0);
    QCOMPARE(scene.cloud.dataValueMax(), 6.0);
}

void ColorBarTest::gesturesAreIgnoredWithoutColormap()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    scene.cloud.setColormap(nullptr);
    scene.render();

    drag(scene.bar, scene.center(), scene.center() + QPointF{50.0, 0.0});
    QVERIFY(!wheel(scene.bar, scene.center(), kWheelStep));
    doubleClick(scene.bar, scene.center());
    QCOMPARE(scene.colormap.min(), 0.0);
    QCOMPARE(scene.colormap.max(), 1.0);

    scene.bar.setSeries(nullptr);
    QVERIFY(!wheel(scene.bar, scene.center(), kWheelStep));
    scene.bar.rescaleToData();
}

void ColorBarTest::sharedColormapMovesEverySeries()
{
    auto scene = InteractiveScene{Qt::Horizontal};
    auto other = PointCloud{};
    other.setColormap(&scene.colormap);
    scene.colormap.setRange(10.0, 30.0);

    drag(scene.bar, scene.center(), scene.center() + QPointF{scene.stripLength() / 4.0, 0.0});
    QCOMPARE_NEAR(other.dataValueMin(), 5.0);
    QCOMPARE_NEAR(other.dataValueMax(), 25.0);
}

void ColorBarTest::keysHeatmapSeries()
{
    auto heatmap = HeatmapSeries{};
    heatmap.setValuesF(std::vector<float>{2.0f, 6.0f}, 2, 1);
    auto bar = ColorBar{};
    bar.setSeries(&heatmap);
    QCOMPARE(bar.series(), &heatmap);

    // The bar acts on the colormap the heatmap owns.
    heatmap.colormap()->setRange(3.0, 4.0);
    QCOMPARE(heatmap.dataValueMin(), 3.0);
    bar.rescaleToData();
    QVERIFY(std::isnan(heatmap.colormap()->min()));
    QCOMPARE(heatmap.dataValueMin(), 2.0);
    QCOMPARE(heatmap.dataValueMax(), 6.0);
}

void ColorBarTest::keysLogHeatmapWithZeroCell()
{
    auto scene = Scene{Qt::Vertical, QSize{100, 200}};
    auto heatmap = HeatmapSeries{};
    heatmap.colormap()->setLogScale(true);
    heatmap.setValuesF(std::vector<float>{0.0f, 1.0f, 10.0f, 100.0f}, 2, 2);
    scene.bar.setSeries(&heatmap);
    QVERIFY(!scene.render().isNull());

    // Log placement over 1..100 puts 10 at the middle of the bar.
    QCOMPARE(scene.bar.valueToPixel(10.0, 100.0), 50.0);
}

void ColorBarTest::keysBarSeries()
{
    auto colormap = Colormap{};
    auto bars = BarSeries{};
    bars.setColormap(&colormap);
    bars.setColorSource(BarSeries::ColorSource::Position);
    bars.setRangedData(std::vector<double>{-2.0, 0.0, 4.0, 0.0, 3.0, 9.0}, 2);
    auto bar = ColorBar{};
    bar.setSeries(&bars);
    QCOMPARE(bar.series(), &bars);

    // The key spans the bin edges, so it lines up with the position axis.
    colormap.setRange(-1.0, 1.0);
    bar.rescaleToData();
    QCOMPARE(bars.dataValueMin(), -2.0);
    QCOMPARE(bars.dataValueMax(), 3.0);
}

void ColorBarTest::qmlColorBarSetsInteractions()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        Item {
            QAccelPlot.Colormap { id: ramp; objectName: "colormap"; min: 3; max: 4 }
            QAccelPlot.PointCloud { id: cloud; colormap: ramp }
            QAccelPlot.ColorBar {
                objectName: "bar"
                series: cloud
                interactions: QAccelPlot.Interaction.All
                zoomScaleFactor: 0.8
                Component.onCompleted: {
                    ramp.setRange(1, 2);
                    rescaleToData();
                }
            }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));

    const auto* const bar = root->findChild<ColorBar*>(QStringLiteral("bar"));
    const auto* const colormap = root->findChild<Colormap*>(QStringLiteral("colormap"));
    QVERIFY(bar);
    QVERIFY(colormap);
    QCOMPARE(bar->interactions(), Interactions{Interaction::All});
    QCOMPARE(bar->zoomScaleFactor(), 0.8);
    QVERIFY(std::isnan(colormap->min()));
    QVERIFY(std::isnan(colormap->max()));
}

void ColorBarTest::onlyBarWithInteractionsKeepsEventsFromPlot()
{
    auto scene = PlotWithBar{};
    QVERIFY2(scene.error.isEmpty(), qPrintable(scene.error));

    scene.dragOnBar();
    QVERIFY(scene.xAxis->viewportMin() < 0.0);
    scene.wheelOnBar();
    QVERIFY(scene.xAxis->viewportMax() - scene.xAxis->viewportMin() < 10.0);
    QCOMPARE(scene.colormap->min(), 0.0);
    QCOMPARE(scene.colormap->max(), 5.0);

    scene.bar->setInteractions(Interaction::All);
    const auto viewportMin = scene.xAxis->viewportMin();
    const auto viewportMax = scene.xAxis->viewportMax();
    scene.dragOnBar();
    QVERIFY(scene.colormap->min() < 0.0);
    QCOMPARE_NEAR(scene.colormap->max() - scene.colormap->min(), 5.0);
    scene.wheelOnBar();
    QVERIFY(scene.colormap->max() - scene.colormap->min() < 5.0);
    QCOMPARE(scene.xAxis->viewportMin(), viewportMin);
    QCOMPARE(scene.xAxis->viewportMax(), viewportMax);
}

void ColorBarTest::barConsumesDragsAndDoubleClicksItDoesNotAllow_data()
{
    QTest::addColumn<int>("interaction");
    QTest::newRow("pan") << static_cast<int>(Interaction::Pan);
    QTest::newRow("zoom") << static_cast<int>(Interaction::Zoom);
    QTest::newRow("rescale") << static_cast<int>(Interaction::Rescale);
}

void ColorBarTest::barConsumesDragsAndDoubleClicksItDoesNotAllow()
{
    QFETCH(const int, interaction);
    const auto allowed = Interactions{static_cast<Interaction>(interaction)};
    auto scene = PlotWithBar{};
    QVERIFY2(scene.error.isEmpty(), qPrintable(scene.error));
    scene.bar->setInteractions(allowed);
    const auto viewportMin = scene.xAxis->viewportMin();
    const auto viewportMax = scene.xAxis->viewportMax();

    if (!allowed.testFlag(Interaction::Pan)) {
        scene.dragOnBar();
    }
    if (!allowed.testFlag(Interaction::Rescale)) {
        scene.doubleClickOnBar();
    }
    QCOMPARE(scene.xAxis->viewportMin(), viewportMin);
    QCOMPARE(scene.xAxis->viewportMax(), viewportMax);
    QCOMPARE(scene.colormap->min(), 0.0);
    QCOMPARE(scene.colormap->max(), 5.0);
}

void ColorBarTest::wheelReachesPlotBelowBarWithoutZoom()
{
    auto scene = PlotWithBar{};
    QVERIFY2(scene.error.isEmpty(), qPrintable(scene.error));
    scene.bar->setInteractions(Interactions{Interaction::Pan} | Interaction::Rescale);

    scene.wheelOnBar();
    QVERIFY(scene.xAxis->viewportMax() - scene.xAxis->viewportMin() < 10.0);
    QCOMPARE(scene.colormap->min(), 0.0);
    QCOMPARE(scene.colormap->max(), 5.0);
}

void ColorBarTest::hoverDisabledBarLetsHoverThrough()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot

        Item {
            width: 200
            height: 200
            MouseArea {
                objectName: "beneath"
                anchors.fill: parent
                hoverEnabled: true
            }
            QAccelPlot.ColorBar {
                objectName: "bar"
                width: 100
                height: 100
            }
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QQuickItem>{qobject_cast<QQuickItem*>(component.create())};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* const bar = root->findChild<ColorBar*>(QStringLiteral("bar"));
    const auto* const beneath = root->findChild<QQuickItem*>(QStringLiteral("beneath"));
    QVERIFY(bar && beneath);

    auto window = QQuickWindow{};
    window.resize(200, 200);
    root->setParentItem(window.contentItem());
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto moveTo = [&window](const QPointF& pos) {
        auto event = QMouseEvent{QEvent::MouseMove, pos, pos, window.mapToGlobal(pos), Qt::NoButton, Qt::NoButton, Qt::NoModifier};
        QCoreApplication::sendEvent(&window, &event);
    };

    moveTo(QPointF{50.0, 50.0});
    QVERIFY(bar->hovered());
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
    // A hovered bar hides hover from the item beneath it. Older Qt passes the
    // ignored hover event on to siblings, so the item beneath sees it too.
    QVERIFY(!beneath->property("containsMouse").toBool());
#endif

    auto spy = QSignalSpy{bar, &ColorBar::hoveredChanged};
    bar->setHoverEnabled(false);
    QVERIFY(!bar->hovered());
    QCOMPARE(spy.count(), 1);

    moveTo(QPointF{51.0, 51.0});
    QVERIFY(!bar->hovered());
    QVERIFY(beneath->property("containsMouse").toBool());
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel positions are logical, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::ColorBarTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_color_bar.moc"
