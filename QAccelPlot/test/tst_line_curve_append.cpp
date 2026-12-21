//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Compares the image of a LineCurve built by appending batches with one given the same data at once.
//
#include "WindowPlacement.hpp"

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/effects/FadeTrail.hpp"
#include "QAccelPlot/effects/Glow.hpp"
#include "QAccelPlot/effects/GradientFill.hpp"
#include "QAccelPlot/effects/GradientStroke.hpp"
#include "QAccelPlot/linestyles/DashLine.hpp"
#include "QAccelPlot/linestyles/NoLine.hpp"
#include "QAccelPlot/linestyles/SolidLine.hpp"
#include "QAccelPlot/series/LineCurve.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kWidth = 320;
constexpr auto kHeight = 200;
// Crosses two borders of texture rows, which hold 4096 data points, and several vertex reservations.
constexpr auto kCount = 9000;
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr auto kEpochMs = 1'789'032'600'000.0;

void addEffect(LineCurve& curve, SeriesEffect* effect)
{
    auto effects = curve.effects();
    effects.append(&effects, effect);
}

template <typename Effect> void addGradient(LineCurve& curve)
{
    auto* effect = new Effect(&curve);
    auto* colormap = new Colormap(effect);
    colormap->setPreset(Colormap::Preset::Viridis);
    effect->setDirection(Qt::Vertical);
    effect->setColormap(colormap);
    addEffect(curve, effect);
}

using Setup = std::function<void(LineCurve&)>;

// A shown window with one curve, whose scene graph lives from frame to frame.
class CurveScene {
public:
    CurveScene(const Setup& setup, const double xOffset, const bool logY)
        : xOffset_(xOffset)
    {
        window_.setColor(Qt::black);
        window_.resize(kWidth, kHeight);
        QAccelPlotTest::moveAwayFromCursor(window_);
        xAxis_.setOrientation(Qt::Horizontal);
        yAxis_.setOrientation(Qt::Vertical);
        yAxis_.setLogScale(logY);
        yAxis_.setViewportMin(logY ? 0.1 : -1.5);
        yAxis_.setViewportMax(logY ? 10.0 : 1.5);
        curve_.setParentItem(window_.contentItem());
        curve_.setHoverEnabled(false);
        curve_.setXAxis(&xAxis_);
        curve_.setYAxis(&yAxis_);
        curve_.setPlotRect({0, 0, kWidth, kHeight});
        curve_.setColor(Qt::red);
        curve_.setLineWidth(2.0);
        setup(curve_);
        showDataPoints(0, kCount);
    }

    ~CurveScene()
    {
        curve_.setParentItem(nullptr);
    }

    CurveScene(const CurveScene&) = delete;
    CurveScene& operator=(const CurveScene&) = delete;

    bool show()
    {
        window_.show();
        return QTest::qWaitForWindowExposed(&window_);
    }

    // Moves the viewport to data points [first, last).
    void showDataPoints(const int first, const int last)
    {
        xAxis_.setViewportMin(xOffset_ + first);
        xAxis_.setViewportMax(xOffset_ + last);
    }

    LineCurve& curve()
    {
        return curve_;
    }

    QImage render()
    {
        return window_.grabWindow();
    }

private:
    double xOffset_;
    QQuickWindow window_;
    Axis xAxis_;
    Axis yAxis_;
    LineCurve curve_;
};

// Data points [first, last) of the test curve, one unit of X apart, with gaps of different lengths.
std::vector<double> dataPoints(const int first, const int last, const double xOffset, const bool gaps)
{
    auto data = std::vector<double>{};
    for (auto i = first; i < last; ++i) {
        const auto gap = gaps && (i % 97 == 0 || i % 1000 > 950 || i == 4095 || i == 4097);
        data.insert(data.end(), {xOffset + i, gap ? kNaN : std::sin(i * 0.05) + 0.2 * std::sin(i * 1.3)});
    }
    return data;
}

std::vector<float> toFloats(const std::vector<double>& data)
{
    return {data.cbegin(), data.cend()};
}

int differingPixels(const QImage& left, const QImage& right)
{
    auto count = 0;
    for (auto y = 0; y < left.height(); ++y) {
        for (auto x = 0; x < left.width(); ++x) {
            count += left.pixel(x, y) != right.pixel(x, y) ? 1 : 0;
        }
    }
    return count;
}

int drawnPixels(const QImage& image)
{
    auto black = QImage{image.size(), image.format()};
    black.fill(Qt::black);
    return differingPixels(image, black);
}

} // namespace

} // namespace QAccelPlot

Q_DECLARE_METATYPE(QAccelPlot::Setup)

namespace QAccelPlot {

class LineCurveAppendTest : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void appendedCurveLooksLikeReplacedCurve_data();
    void appendedCurveLooksLikeReplacedCurve();
    void curveAppendedBeforeItsFirstFrameIsDrawn();
    void mixedChangesBetweenFramesAreDrawn();
};

void LineCurveAppendTest::initTestCase()
{
    if (QQuickWindow{}.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom curve materials require a hardware scene graph backend");
    }
}

void LineCurveAppendTest::appendedCurveLooksLikeReplacedCurve_data()
{
    QTest::addColumn<Setup>("setup");
    QTest::addColumn<bool>("gaps");
    QTest::addColumn<bool>("logY");
    QTest::addColumn<bool>("doubles");

    const auto rows = [](const char* name, const Setup& setup, const bool gaps = false, const bool logY = false) {
        QTest::addRow("%s, floats", name) << setup << gaps << logY << false;
        QTest::addRow("%s, doubles", name) << setup << gaps << logY << true;
    };
    const auto stepped = [](const StepMode mode) { return Setup{[mode](LineCurve& curve) { curve.setStepMode(mode); }}; };
    const auto marked = [](const MarkerShape shape, const bool line) {
        return Setup{[shape, line](LineCurve& curve) {
            curve.marker()->setShape(shape);
            curve.marker()->setSize(2.0);
            if (!line) {
                curve.setLineStyle(new NoLine(&curve));
            }
        }};
    };
    rows("solid", [](LineCurve&) { });
    rows("step before", stepped(StepMode::Before));
    rows("step after", stepped(StepMode::After));
    rows("step center", stepped(StepMode::Center));
    rows("line and markers", marked(MarkerShape::Circle, true));
    rows("markers", marked(MarkerShape::Square, false));
    rows("pixel markers", marked(MarkerShape::Pixel, false));
    rows("gaps", [](LineCurve&) { }, true);
    rows("gaps with steps", stepped(StepMode::Center), true);
    rows("gaps with markers", marked(MarkerShape::Circle, false), true);
    rows("connected gaps", [](LineCurve& curve) { curve.gaps()->setNanMode(NanGapMode::Connect); }, true);
    rows("log scale", [](LineCurve&) { }, false, true);
    rows("dashed", [](LineCurve& curve) {
        auto* dash = new DashLine(&curve);
        dash->setPattern({6.0, 4.0});
        curve.setLineStyle(dash);
    });
    rows("gradient stroke", addGradient<GradientStroke>);
    rows("gradient fill", addGradient<GradientFill>, true);
    rows("glow", [](LineCurve& curve) { addEffect(curve, new Glow(&curve)); });
    rows("fade trail", [](LineCurve& curve) {
        curve.marker()->setShape(MarkerShape::Circle);
        addEffect(curve, new FadeTrail(&curve));
    });
}

void LineCurveAppendTest::appendedCurveLooksLikeReplacedCurve()
{
    QFETCH(const Setup, setup);
    QFETCH(const bool, gaps);
    QFETCH(const bool, logY);
    QFETCH(const bool, doubles);
    const auto xOffset = doubles ? kEpochMs : 0.0;

    auto appended = CurveScene{setup, xOffset, logY};
    QVERIFY(appended.show());
    // Longer data than the first batches leaves its data points behind them in the texture.
    const auto unrelated = std::vector<float>(static_cast<std::size_t>(kCount) * 4, 0.9F);
    appended.curve().setDataF(unrelated.data(), kCount * 2);
    (void)appended.render();
    appended.curve().clearData();

    // A frame follows most batches, but not all: batches also add up between two frames.
    const auto batchSizes = std::vector<int>{1, 2, 7, 90, 200, 1, 755, 1000, 2039, 1, 1, 900};
    auto count = 0;
    for (auto batch = std::size_t{0}; count < kCount; ++batch) {
        const auto last = std::min(kCount, count + batchSizes[batch % batchSizes.size()]);
        const auto data = dataPoints(count, last, xOffset, gaps);
        if (doubles) {
            appended.curve().appendData(data, last - count);
        } else {
            appended.curve().appendDataF(toFloats(data), last - count);
        }
        count = last;
        if (batch % 5 != 4) {
            (void)appended.render();
        }
    }

    auto replaced = CurveScene{setup, xOffset, logY};
    QVERIFY(replaced.show());
    const auto data = dataPoints(0, kCount, xOffset, gaps);
    if (doubles) {
        replaced.curve().setData(data.data(), kCount);
    } else {
        replaced.curve().setDataF(toFloats(data), kCount);
    }

    // The whole curve, the border of the first two texture rows, and the newest data points.
    const auto views = std::vector<std::pair<int, int>>{{0, kCount}, {4060, 4130}, {8155, 8230}, {kCount - 60, kCount + 20}};
    for (const auto& [first, last] : views) {
        appended.showDataPoints(first, last);
        replaced.showDataPoints(first, last);
        const auto actual = appended.render();
        const auto expected = replaced.render();
        QVERIFY(drawnPixels(expected) > 50);
        QCOMPARE(differingPixels(actual, expected), 0);
    }
}

void LineCurveAppendTest::curveAppendedBeforeItsFirstFrameIsDrawn()
{
    const auto setup = Setup{[](LineCurve&) { }};
    auto appended = CurveScene{setup, 0.0, false};
    auto replaced = CurveScene{setup, 0.0, false};
    for (auto i = 0; i < 500; ++i) {
        const auto point = dataPoints(i, i + 1, 0.0, false);
        appended.curve().appendData(point[0], point[1]);
    }
    replaced.curve().setData(dataPoints(0, 500, 0.0, false).data(), 500);
    appended.showDataPoints(0, 500);
    replaced.showDataPoints(0, 500);
    QVERIFY(appended.show());
    QVERIFY(replaced.show());

    const auto expected = replaced.render();
    QVERIFY(drawnPixels(expected) > 50);
    QCOMPARE(differingPixels(appended.render(), expected), 0);
}

void LineCurveAppendTest::mixedChangesBetweenFramesAreDrawn()
{
    const auto setup = Setup{[](LineCurve& curve) { curve.marker()->setShape(MarkerShape::Circle); }};
    auto changed = CurveScene{setup, 0.0, false};
    auto replaced = CurveScene{setup, 0.0, false};
    QVERIFY(changed.show());
    QVERIFY(replaced.show());
    changed.showDataPoints(0, 60);
    replaced.showDataPoints(0, 60);

    // Every change also appends, so that nothing but the change tells that older data points moved.
    changed.curve().appendDataF(toFloats(dataPoints(0, 20, 0.0, false)), 20);
    (void)changed.render();
    changed.curve().replaceData(3, 3.0, 1.2);
    changed.curve().appendDataF(toFloats(dataPoints(20, 30, 0.0, false)), 10);
    (void)changed.render();
    changed.curve().setLineStyle(new NoLine(&changed.curve()));
    changed.curve().appendDataF(toFloats(dataPoints(30, 40, 0.0, false)), 10);
    (void)changed.render();
    changed.curve().setLineStyle(new SolidLine(&changed.curve()));
    addGradient<GradientStroke>(changed.curve());
    changed.curve().appendDataF(toFloats(dataPoints(40, 50, 0.0, false)), 10);

    auto data = dataPoints(0, 50, 0.0, false);
    data[7] = 1.2;
    addGradient<GradientStroke>(replaced.curve());
    replaced.curve().setData(data.data(), 50);

    const auto expected = replaced.render();
    QVERIFY(drawnPixels(expected) > 50);
    QCOMPARE(differingPixels(changed.render(), expected), 0);
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::LineCurveAppendTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_line_curve_append.moc"
