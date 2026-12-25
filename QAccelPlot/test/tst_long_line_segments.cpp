//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "WindowPlacement.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <memory>

namespace QAccelPlot {

namespace {

constexpr auto kWidth = 300;
constexpr auto kHeight = 200;
constexpr auto kColorTolerance = 8;

// Two plots of the same series %1, whose points lie up to `reach` pixels outside the plot: %2 on the left and %3
// on the right. One data unit is one pixel, with Y growing upward.
constexpr auto kScene = R"(
import QtQuick
import QAccelPlot

Rectangle {
    id: root
    width: 600
    height: 200
    color: "black"

    component TestPlot: Item {
        id: plot
        required property real reach
        property Axis xAxis: Axis { orientation: Qt.Horizontal; viewportMin: 0; viewportMax: 300 }
        property Axis yAxis: Axis { orientation: Qt.Vertical; viewportMin: 0; viewportMax: 200 }
        // Spans 1e-30 to 1e30 at a reach of about 4 million pixels.
        property Axis logAxis: Axis { orientation: Qt.Horizontal; logScale: true; viewportMin: 1; viewportMax: 1.01 }
        width: 300
        height: 200

        %1
    }

    TestPlot { reach: %2 }
    TestPlot { x: 300; reach: %3 }
}
)";

QString curve(const QString& points, const QString& properties, const QString& xAxis = QStringLiteral("xAxis"))
{
    return QStringLiteral(R"(LineCurve {
            anchors.fill: parent
            xAxis: plot.%1
            yAxis: plot.yAxis
            color: "white"
            %2
            Component.onCompleted: {
                const r = plot.reach
                setData([%3])
            }
        })")
        .arg(xAxis, properties, points);
}

QString gradientStroke(const QString& properties)
{
    return QStringLiteral(R"(lineWidth: 10
            effects: GradientStroke {
                %1
                gradient: Gradient {
                    GradientStop { position: 0; color: "red" }
                    GradientStop { position: 1; color: "blue" }
                }
            })")
        .arg(properties);
}

// The largest difference of one color channel between the left and the right plot of an image.
int largestDifference(const QImage& image)
{
    auto largest = 0;
    for (auto y = 0; y < kHeight; ++y) {
        for (auto x = 0; x < kWidth; ++x) {
            const auto left = image.pixel(x, y);
            const auto right = image.pixel(x + kWidth, y);
            largest = std::max({largest, std::abs(qRed(left) - qRed(right)), std::abs(qGreen(left) - qGreen(right)), std::abs(qBlue(left) - qBlue(right))});
        }
    }
    return largest;
}

// The brightness summed over column x of an image, in fully lit pixels.
qreal litHeight(const QImage& image, const int x)
{
    auto sum = 0;
    for (auto y = 0; y < kHeight; ++y) {
        sum += qGray(image.pixel(x, y));
    }
    return sum / 255.0;
}

// Returns whether image shows both plots and the left one is not empty.
bool hasLitColumn(const QImage& image)
{
    if (image.size() != QSize{2 * kWidth, kHeight}) {
        return false;
    }
    for (auto x = 0; x < kWidth; ++x) {
        if (litHeight(image, x) > 0.0) {
            return true;
        }
    }
    return false;
}

} // namespace

class LongLineSegmentsTest : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    void longSegmentsLookLikeShortOnes_data();
    void longSegmentsLookLikeShortOnes();
    void longSlopedSegmentsKeepTheirWidth_data();
    void longSlopedSegmentsKeepTheirWidth();

private:
    // Renders series in kScene, reaching nearReach on the left and farReach on the right. Null when the scene is broken.
    QImage render(const QString& series, qreal nearReach, qreal farReach);

    std::unique_ptr<QQuickWindow> window_;
    QQmlEngine engine_;
};

void LongLineSegmentsTest::init()
{
    window_ = std::make_unique<QQuickWindow>();
    window_->setColor(Qt::black);
    window_->resize(2 * kWidth, kHeight);
    QAccelPlotTest::moveAwayFromCursor(*window_);
    window_->show();
    QVERIFY(QTest::qWaitForWindowExposed(window_.get()));
    if (window_->rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
}

void LongLineSegmentsTest::cleanup()
{
    window_.reset();
}

void LongLineSegmentsTest::longSegmentsLookLikeShortOnes_data()
{
    QTest::addColumn<QString>("series");
    QTest::addColumn<qreal>("nearReach");
    QTest::addColumn<qreal>("farReach");

    // Reaches at which float pixels are exact, and 64 px apart.
    constexpr auto kNear = 60000.0;
    constexpr auto kFar = 1e9;
    const auto across = QStringLiteral("Qt.point(-r, 100), Qt.point(2 * r, 100)");
    const auto thin = QStringLiteral("lineWidth: 2");
    const auto wide = QStringLiteral("lineWidth: 4");
    const auto glow = QStringLiteral("lineWidth: 2; effects: Glow { color: \"lime\"; radius: 12 }");
    const auto steps = QStringLiteral("Qt.point(-r, 60), Qt.point(-r / 2, 100), Qt.point(150, 100), Qt.point(150, 140), Qt.point(r, 60)");
    const auto trail = QStringLiteral("effects: FadeTrail { length: 1; minOpacity: 0 }");

    const auto add = [&](const char* name, const QString& series) { QTest::newRow(name) << series << kNear << kFar; };
    add("horizontal", curve(across, thin));
    add("horizontal default width", curve(across, {}));
    add("horizontal aliased", curve(across, QStringLiteral("lineWidth: 4; antialiasing: false")));
    add("vertical", curve(QStringLiteral("Qt.point(150, -r), Qt.point(150, r)"), thin));
    add("turns outside", curve(QStringLiteral("Qt.point(150, -r), Qt.point(150, r), Qt.point(r, 100), Qt.point(-r, 100)"), wide));
    add("step before", curve(steps, wide + QStringLiteral("; stepMode: StepMode.Before")));
    add("step after", curve(steps, wide + QStringLiteral("; stepMode: StepMode.After")));
    add("step center", curve(steps, wide + QStringLiteral("; stepMode: StepMode.Center")));
    add("horizontal gradient", curve(across, gradientStroke(QStringLiteral("direction: Qt.Horizontal; valueMin: 0; valueMax: 300"))));
    add("vertical gradient",
        curve(QStringLiteral("Qt.point(150, -r), Qt.point(150, r)"), gradientStroke(QStringLiteral("direction: Qt.Vertical; valueMin: 0; valueMax: 200"))));
    add("glow", curve(across, glow));
    add("glow at a turn", curve(QStringLiteral("Qt.point(-r, 100), Qt.point(150, 100), Qt.point(150, -r)"), glow));
    add("fade trail", curve(across, wide + QStringLiteral("; ") + trail));
    add("fade trail step", curve(across, wide + QStringLiteral("; stepMode: StepMode.Before; ") + trail));
    add("point after a gap", curve(QStringLiteral("Qt.point(-r, 100), Qt.point(-r / 2, NaN), Qt.point(200, 100), Qt.point(250, 150)"), wide));
    add("point before a gap", curve(QStringLiteral("Qt.point(50, 150), Qt.point(100, 100), Qt.point(r / 2, NaN), Qt.point(r, 100)"), wide));
    const auto band = [](const QString& edges) {
        return QStringLiteral(R"(BandSeries {
            anchors.fill: parent
            xAxis: plot.xAxis
            yAxis: plot.yAxis
            color: "transparent"
            edges.color: "yellow"
            %1
            Component.onCompleted: setData([-plot.reach, plot.reach], [60, 60], [140, 140])
        })")
            .arg(edges);
    };
    add("band edges", band(QStringLiteral("edges.width: 2")));

    // The reaches differ by whole 13 px periods, so the dashes land on the same pixels.
    constexpr auto kFarDashed = kNear + 100000 * 13.0;
    const auto dash = wide + QStringLiteral("; lineStyle: DashLine { pattern: [8, 5] }");
    QTest::newRow("dashes") << curve(across, dash) << kNear << kFarDashed;
    QTest::newRow("dashes band edges") << band(QStringLiteral("edges.width: 4; edges.lineStyle: DashLine { pattern: [8, 5] }")) << kNear << kFarDashed;
    QTest::newRow("dashes step") << curve(across, dash + QStringLiteral("\nstepMode: StepMode.After")) << kNear << kFarDashed;

    // Exponents: `reach` decades to either side of 1.
    QTest::newRow("gradient on a log axis") << curve(QStringLiteral("Qt.point(Math.pow(10, -r), 100), Qt.point(Math.pow(10, r), 100)"),
        gradientStroke(QStringLiteral("direction: Qt.Horizontal; valueMin: 1; valueMax: 1.01")), QStringLiteral("logAxis"))
                                            << 0.5 << 30.0;
}

void LongLineSegmentsTest::longSegmentsLookLikeShortOnes()
{
    QFETCH(const QString, series);
    QFETCH(const qreal, nearReach);
    QFETCH(const qreal, farReach);

    const auto image = render(series, nearReach, farReach);
    QVERIFY(!image.isNull());
    const auto difference = largestDifference(image);
    QVERIFY2(difference <= kColorTolerance, qPrintable(QStringLiteral("a color channel differs by %1").arg(difference)));
}

void LongLineSegmentsTest::longSlopedSegmentsKeepTheirWidth_data()
{
    QTest::addColumn<qreal>("slope");
    QTest::addColumn<qreal>("lineWidth");

    QTest::newRow("shallow thin") << 0.1 << 2.0;
    QTest::newRow("shallow wide") << 0.1 << 4.0;
    QTest::newRow("falling") << -0.3 << 4.0;
    QTest::newRow("half") << 0.5 << 4.0;
    QTest::newRow("steep") << 3.0 << 4.0;
}

void LongLineSegmentsTest::longSlopedSegmentsKeepTheirWidth()
{
    QFETCH(const qreal, slope);
    QFETCH(const qreal, lineWidth);

    constexpr auto kNear = 1000.0;
    constexpr auto kFar = 1.5e7;
    const auto points = QStringLiteral("Qt.point(150 - r, 100 - r * %1), Qt.point(150 + r, 100 + r * %1)").arg(slope);
    const auto image = render(curve(points, QStringLiteral("lineWidth: %1").arg(lineWidth)), kNear, kFar);
    QVERIFY(!image.isNull());
    // Single-precision data may shift such a line by a few pixels, so only its width is compared.
    const auto expected = lineWidth * std::hypot(1.0, slope);
    const auto tolerance = 0.05 * expected;
    // The columns around the plot center in which the line stays inside the plot.
    const auto columns = static_cast<int>(std::min(100.0, 60.0 / std::abs(slope)));
    for (auto x = kWidth / 2 - columns; x < kWidth / 2 + columns; ++x) {
        for (const auto column : {x, x + kWidth}) {
            const auto lit = litHeight(image, column);
            QVERIFY2(
                std::abs(lit - expected) < tolerance, qPrintable(QStringLiteral("column %1 is %2 px high, expected %3").arg(column).arg(lit).arg(expected)));
        }
    }
}

QImage LongLineSegmentsTest::render(const QString& series, const qreal nearReach, const qreal farReach)
{
    auto component = QQmlComponent{&engine_};
    component.setData(QString::fromUtf8(kScene).arg(series, QString::number(nearReach, 'g', 17), QString::number(farReach, 'g', 17)).toUtf8(), QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    auto* scene = qobject_cast<QQuickItem*>(root.get());
    if (!scene) {
        qWarning("%s", qPrintable(component.errorString()));
        return {};
    }
    scene->setParentItem(window_->contentItem());
    // Every series draws something in the left plot, so an empty one means the scene has not been rendered yet.
    auto image = QImage{};
    const auto rendered = QTest::qWaitFor([&] {
        image = window_->grabWindow();
        return hasLitColumn(image);
    });
    return rendered ? image : QImage{};
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::LongLineSegmentsTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_long_line_segments.moc"
