//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Compares the image of a LineCurve built by appending batches with one given the same data at once,
// with and without a capacity.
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
#include <cstdlib>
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

// Largest difference of a color channel between two curves whose doubles are uploaded relative to different
// origins, and so are rounded differently.
constexpr auto kOriginTolerance = 2;
// Dashes end without antialiasing, so there the same rounding switches single pixels on or off.
constexpr auto kDashEndPixels = 8;

int differingPixels(const QImage& left, const QImage& right, const int tolerance = 0)
{
    const auto differs = [tolerance](const QRgb a, const QRgb b) {
        return std::abs(qRed(a) - qRed(b)) > tolerance || std::abs(qGreen(a) - qGreen(b)) > tolerance || std::abs(qBlue(a) - qBlue(b)) > tolerance;
    };
    auto count = 0;
    for (auto y = 0; y < left.height(); ++y) {
        for (auto x = 0; x < left.width(); ++x) {
            count += differs(left.pixel(x, y), right.pixel(x, y)) ? 1 : 0;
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
    void fullCurveLooksLikeReplacedCurve_data();
    void fullCurveLooksLikeReplacedCurve();
    void changesOfAWrappedCurveAreDrawn_data();
    void changesOfAWrappedCurveAreDrawn();
};

void LineCurveAppendTest::initTestCase()
{
    if (QQuickWindow{}.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom curve materials require a hardware scene graph backend");
    }
}

namespace {

void addSetupRows()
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

} // namespace

void LineCurveAppendTest::appendedCurveLooksLikeReplacedCurve_data()
{
    addSetupRows();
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

void LineCurveAppendTest::fullCurveLooksLikeReplacedCurve_data()
{
    addSetupRows();
}

void LineCurveAppendTest::fullCurveLooksLikeReplacedCurve()
{
    // Ends inside a texture row, which holds 4096 data points.
    constexpr auto kCapacity = 5000;
    QFETCH(const Setup, setup);
    QFETCH(const bool, gaps);
    QFETCH(const bool, logY);
    QFETCH(const bool, doubles);
    const auto xOffset = doubles ? kEpochMs : 0.0;
    auto streamed = CurveScene{setup, xOffset, logY};
    auto replaced = CurveScene{setup, xOffset, logY};
    QVERIFY(streamed.show());
    QVERIFY(replaced.show());
    streamed.curve().setCapacity(kCapacity);
    const auto dashed = qobject_cast<DashLine*>(streamed.curve().lineStyle()) != nullptr;
    const auto allowedPixels = doubles && dashed ? kDashEndPixels : 0;

    // Before the curve is full, when it is exactly full, and after wrapping several times. The last batch
    // is larger than the capacity.
    const auto checkpoints = std::vector<int>{3000, kCapacity, 5001, 9100, 10'000, 23'456, 30'000};
    const auto batchSizes = std::vector<int>{1, 90, 755, 1, 2039, 7, 900};
    auto count = 0;
    auto batch = std::size_t{0};
    for (const auto checkpoint : checkpoints) {
        while (count < checkpoint) {
            const auto size = checkpoint == checkpoints.back() ? checkpoint - count : batchSizes[batch % batchSizes.size()];
            const auto last = std::min(checkpoint, count + size);
            const auto data = dataPoints(count, last, xOffset, gaps);
            if (doubles) {
                streamed.curve().appendData(data, last - count);
            } else {
                streamed.curve().appendDataF(toFloats(data), last - count);
            }
            count = last;
            if (++batch % 5 != 0) {
                streamed.showDataPoints(std::max(0, count - kCapacity), count);
                (void)streamed.render();
            }
        }

        const auto oldest = std::max(0, count - kCapacity);
        const auto data = dataPoints(oldest, count, xOffset, gaps);
        if (doubles) {
            replaced.curve().setData(data.data(), count - oldest);
        } else {
            replaced.curve().setDataF(toFloats(data), count - oldest);
        }
        // All data points, the oldest and the newest ones, and those around the end of the ring.
        const auto ringEnd = count / kCapacity * kCapacity;
        const auto views
            = std::vector<std::pair<int, int>>{{oldest, count}, {oldest - 10, oldest + 50}, {count - 50, count + 10}, {ringEnd - 30, ringEnd + 30}};
        for (const auto& [first, last] : views) {
            streamed.showDataPoints(first, last);
            replaced.showDataPoints(first, last);
            const auto actual = streamed.render();
            const auto expected = replaced.render();
            // The other views may show nothing but a gap.
            QVERIFY(first != oldest || drawnPixels(expected) > 50);
            const auto differing = differingPixels(actual, expected, doubles ? kOriginTolerance : 0);
            QVERIFY2(differing <= allowedPixels, qPrintable(QString::number(differing)));
        }
    }
}

void LineCurveAppendTest::changesOfAWrappedCurveAreDrawn_data()
{
    QTest::addColumn<bool>("doubles");
    QTest::newRow("floats") << false;
    QTest::newRow("doubles") << true;
}

void LineCurveAppendTest::changesOfAWrappedCurveAreDrawn()
{
    QFETCH(const bool, doubles);
    const auto setup = Setup{[](LineCurve& curve) { curve.marker()->setShape(MarkerShape::Circle); }};
    auto streamed = CurveScene{setup, 0.0, false};
    auto replaced = CurveScene{setup, 0.0, false};
    QVERIFY(streamed.show());
    QVERIFY(replaced.show());

    auto all = std::vector<double>{};
    const auto count = [&all] { return static_cast<int>(all.size() / 2); };
    const auto append = [&](const int added) {
        const auto batch = dataPoints(count(), count() + added, 0.0, false);
        all.insert(all.end(), batch.cbegin(), batch.cend());
        if (doubles) {
            streamed.curve().appendData(batch, added);
        } else {
            streamed.curve().appendDataF(toFloats(batch), added);
        }
    };
    const auto check = [&](const int kept) {
        QCOMPARE(streamed.curve().count(), kept);
        const auto* first = all.data() + all.size() - static_cast<std::size_t>(kept) * 2;
        replaced.curve().setData(first, kept);
        streamed.showDataPoints(count() - 60, count());
        replaced.showDataPoints(count() - 60, count());
        const auto expected = replaced.render();
        QVERIFY(drawnPixels(expected) > 50);
        QCOMPARE(differingPixels(streamed.render(), expected, kOriginTolerance), 0);
    };

    streamed.curve().setCapacity(50);
    append(40);
    check(40);
    append(25);
    check(50);
    append(33);
    check(50);

    // A replaced data point, also together with an append.
    streamed.curve().replaceData(20, count() - 30, 1.2);
    all[all.size() - 59] = 1.2;
    check(50);
    append(3);
    streamed.curve().replaceData(1, count() - 49, -1.2);
    all[all.size() - 97] = -1.2;
    append(4);
    check(50);

    // The capacity in both directions, also together with an append.
    streamed.curve().setCapacity(30);
    check(30);
    append(17);
    check(30);
    streamed.curve().setCapacity(55);
    check(30);
    append(10);
    check(40);
    append(22);
    check(55);
    append(7);
    streamed.curve().setCapacity(45);
    append(7);
    check(45);
    streamed.curve().setCapacity(0);
    append(5);
    check(50);
    append(500);
    check(550);
    streamed.curve().setCapacity(50);
    append(20);
    check(50);

    // Changes of the scene graph nodes.
    append(7);
    streamed.curve().setLineStyle(new NoLine(&streamed.curve()));
    replaced.curve().setLineStyle(new NoLine(&replaced.curve()));
    append(7);
    check(50);
    append(7);
    streamed.curve().setLineStyle(new SolidLine(&streamed.curve()));
    replaced.curve().setLineStyle(new SolidLine(&replaced.curve()));
    check(50);
    streamed.curve().gaps()->setNanMode(NanGapMode::Connect);
    append(7);
    check(50);
    streamed.curve().gaps()->setNanMode(NanGapMode::Break);
    append(7);
    check(50);
    append(7);
    check(50);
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
