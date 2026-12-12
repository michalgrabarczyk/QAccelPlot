//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "WindowPlacement.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QtTest/QtTest>

#include <cstdlib>
#include <memory>

namespace QAccelPlot {

namespace {

// A horizontal 3 px line from data (1, 5) to (9, 5) with the dash pattern %1. %2 holds extra curve properties.
constexpr auto kScene = R"(
import QtQuick
import QAccelPlot

PlotView {
    id: plot
    width: 400
    height: 200
    plotAreaColor: "black"
    axesAreaColor: "#202020"
    grid.gridVisible: false
    grid.subGridVisible: false
    xAxis: Axis { viewportMin: 0; viewportMax: 10 }
    yAxis: Axis { viewportMin: 0; viewportMax: 10 }

    LineCurve {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "red"
        lineWidth: 3
        hoverRadius: 0
        lineStyle: DashLine { pattern: [%1] }
        %2
        Component.onCompleted: setData([Qt.point(1, 5), Qt.point(9, 5)])
    }
}
)";

constexpr auto kGradientStroke = R"(effects: GradientStroke {
            gradient: Gradient {
                GradientStop { position: 0; color: "red" }
                GradientStop { position: 1; color: "red" }
            }
        })";

// Lengths of the alternating drawn and blank runs along row \a y of \a image from \a left to \a right, starting with
// a drawn run.
QList<int> runLengths(const QImage& image, const int left, const int right, const int y)
{
    auto runs = QList<int>{};
    auto drawn = true;
    for (auto x = left; x < right; ++x) {
        const auto pixel = image.pixelColor(x, y);
        const auto isDrawn = pixel.red() > 128 && pixel.green() < 100 && pixel.blue() < 100;
        if (runs.isEmpty() || isDrawn != drawn) {
            if (runs.isEmpty() && !isDrawn) {
                continue;
            }
            runs.append(0);
            drawn = isDrawn;
        }
        ++runs.last();
    }
    return runs;
}

} // namespace

class DashLineRenderingTest : public QObject {
    Q_OBJECT

private slots:
    void oddPatternsRepeatToEvenLength_data();
    void oddPatternsRepeatToEvenLength();
};

void DashLineRenderingTest::oddPatternsRepeatToEvenLength_data()
{
    QTest::addColumn<QString>("pattern");
    QTest::addColumn<QString>("effects");
    QTest::addColumn<QList<int>>("expectedRuns");

    // Per SVG stroke-dasharray, an odd-length pattern is repeated to make it even.
    const auto single = QList<int>{5, 5, 5, 5, 5, 5, 5, 5};
    const auto triple = QList<int>{10, 5, 2, 10, 5, 2, 10, 5, 2, 10, 5, 2};
    const auto even = QList<int>{10, 5, 10, 5, 10, 5};
    // Doubled, five segments would not fit the eight the renderer carries, so the repeat cannot be done up front.
    const auto five = QList<int>{4, 2, 6, 3, 8, 4, 2, 6, 3, 8, 4, 2};
    QTest::newRow("[5]") << QStringLiteral("5") << QString{} << single;
    QTest::newRow("[10, 5, 2]") << QStringLiteral("10, 5, 2") << QString{} << triple;
    QTest::newRow("[10, 5]") << QStringLiteral("10, 5") << QString{} << even;
    QTest::newRow("[4, 2, 6, 3, 8]") << QStringLiteral("4, 2, 6, 3, 8") << QString{} << five;
    QTest::newRow("[5] gradient") << QStringLiteral("5") << QString::fromUtf8(kGradientStroke) << single;
    QTest::newRow("[10, 5, 2] gradient") << QStringLiteral("10, 5, 2") << QString::fromUtf8(kGradientStroke) << triple;
}

void DashLineRenderingTest::oddPatternsRepeatToEvenLength()
{
    QFETCH(const QString, pattern);
    QFETCH(const QString, effects);
    QFETCH(const QList<int>, expectedRuns);

    auto window = QQuickWindow{};
    window.setColor(Qt::black);
    window.resize(400, 200);
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(QString::fromUtf8(kScene).arg(pattern, effects).toUtf8(), QUrl{});
    auto root = std::unique_ptr<QObject>{component.create()};
    auto* plot = qobject_cast<PlotView*>(root.get());
    QVERIFY2(plot, qPrintable(component.errorString()));
    plot->setParentItem(window.contentItem());
    QAccelPlotTest::moveAwayFromCursor(window);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }

    const auto left = qRound(plot->dataToPixelX(1.0));
    const auto right = qRound(plot->dataToPixelX(9.0));
    const auto y = qRound(plot->dataToPixelY(5.0));
    const auto grabRuns = [&] { return runLengths(window.grabWindow(), left, right, y); };
    QTRY_VERIFY(grabRuns().size() > expectedRuns.size());
    const auto runs = grabRuns();

    // The first run may lose a pixel to the line start; compare the runs after it with a pixel of tolerance.
    auto runTexts = QStringList{};
    for (const auto run : runs) {
        runTexts.append(QString::number(run));
    }
    const auto message = QStringLiteral("runs: %1").arg(runTexts.join(QStringLiteral(", ")));
    for (auto i = 1; i < expectedRuns.size(); ++i) {
        QVERIFY2(std::abs(runs[i] - expectedRuns[i]) <= 1, qPrintable(message));
    }
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Dash lengths are logical pixels, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::DashLineRenderingTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_dash_line_rendering.moc"
