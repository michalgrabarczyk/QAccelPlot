//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/series/PointCloud.hpp"
#include "QAccelPlot/transitions/MorphTransition.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <atomic>
#include <cmath>
#include <cstdlib>
#include <initializer_list>
#include <limits>
#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

// 200 x 200 px plot showing data in [0, 10] x [0, 10].
constexpr auto kSize = 200;
constexpr auto kDataSpan = 10.0;

// Set as QACCELPLOT_MAX_TEXTURE_SIZE in main(): a 64 x 64 data texture holds 4096 floats, so
// 1365 float points with values (3 floats each) or 1024 double points with values (4 floats each).
constexpr auto kTextureLimit = 64;
constexpr auto kDoubleCapacity = 1024;
constexpr auto kOversizedPointCount = 1200;

// Distinguishes a black point from the window behind it.
const auto kBackground = QColor{0, 160, 0};

// Long enough that the tests always check the animation part way.
constexpr auto kLongDuration = 10'000;

// Eases every progress after the start to halfway, so a run shows the frame between the two data sets.
qreal halfway(const qreal progress)
{
    return progress > 0.0 ? 0.5 : 0.0;
}

bool isColor(const QColor& pixel, const QColor& expected, const int tolerance = 20)
{
    return std::abs(pixel.red() - expected.red()) < tolerance && std::abs(pixel.green() - expected.green()) < tolerance
        && std::abs(pixel.blue() - expected.blue()) < tolerance;
}

// Returns the color of the grayscale colormap at position t.
QColor grayAt(const double t)
{
    const auto level = static_cast<float>(t);
    return QColor::fromRgbF(level, level, level);
}

std::unique_ptr<Axis> makeAxis(const Qt::Orientation orientation)
{
    auto axis = std::make_unique<Axis>();
    axis->setOrientation(orientation);
    axis->setViewportMin(0.0);
    axis->setViewportMax(kDataSpan);
    return axis;
}

// Returns the XY pairs of points at x = 1, 2, ..., count on y = 5.
std::vector<double> pointRow(const int count)
{
    auto xy = std::vector<double>{};
    for (auto k = 1; k <= count; ++k) {
        xy.push_back(k);
        xy.push_back(5.0);
    }
    return xy;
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

} // namespace

class PointCloudRenderingTest : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    void floatValuesTakeTheirColormapColor();
    void doubleValuesResolveSmallStepsOnALargeOffset();
    void narrowColormapWindowInsideAWideDoubleSpread();
    void logColormapMapsFloatAndDoubleValues();
    void transitionFramesResolveSmallStepsOnALargeOffset();
    void doubleValuesTakeTwiceTheTextureOfFloatValues();
    void animatedFloatValuesKeepTheFloatTextureLimit();
    void hoverColorDrawsTheHoveredPoint();
    void invalidColorDrawsUnmappableFloatAndDoubleValues();
    void translucentInvalidColorBlends();
    void hoverColorWinsOverInvalidColor();
    void valuesPastTheBoundsTakeOverAndUnder();
    void reversedValueRangeKeepsOverPastMax();
    void reversedRampKeepsOverAndUnderOnTheSameValues();
    void logScaleTakesUnderBelowMinAndInvalidAtZero();
    void unsetUnderKeepsClampingBelowMin();
    void translucentOverColorBlends();
    void resetOverColorRestoresClamping();
    void hoverColorWinsOverOverColor();
    void doubleValuesJustPastTheBoundsInsideAWideSpread();
    void thresholdsInsideTheRangeTakeOverAndUnder();
    void thresholdsStayPutWhenTheRangeMoves();
    void thresholdsIgnoreReversal();
    void doubleValuesJustPastTheThresholdsInsideAWideSpread();

private:
    // Returns a description of the first point at x = 1, 2, ... not showing its expected color, or an empty string.
    QString rowMismatch(std::initializer_list<QColor> expected) const;
    // Checks that the points at x = 1, 2, ... show the expected colors.
    void verifyRow(std::initializer_list<QColor> expected) const;
    // The item position of the data point (\a x, \a y).
    QPoint pixelAt(qreal x, qreal y) const;

    std::unique_ptr<QQuickWindow> window_;
    std::unique_ptr<Axis> xAxis_;
    std::unique_ptr<Axis> yAxis_;
    std::unique_ptr<Colormap> grayscale_;
    std::unique_ptr<PointCloud> cloud_;
};

void PointCloudRenderingTest::init()
{
    window_ = std::make_unique<QQuickWindow>();
    if (window_->rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    window_->setColor(kBackground);
    window_->resize(kSize, kSize);
    xAxis_ = makeAxis(Qt::Horizontal);
    yAxis_ = makeAxis(Qt::Vertical);
    grayscale_ = std::make_unique<Colormap>();
    grayscale_->setPreset(Colormap::Preset::Grayscale);
    cloud_ = std::make_unique<PointCloud>();
    cloud_->setParentItem(window_->contentItem());
    cloud_->setSize({kSize, kSize});
    cloud_->setXAxis(xAxis_.get());
    cloud_->setYAxis(yAxis_.get());
    cloud_->setPlotRect({0, 0, kSize, kSize});
    cloud_->setColor(Qt::red);
    cloud_->setColormap(grayscale_.get());
    cloud_->marker()->setShape(MarkerShape::Square);
    cloud_->marker()->setSize(6.0);
    window_->show();
    QVERIFY(QTest::qWaitForWindowExposed(window_.get()));
}

void PointCloudRenderingTest::cleanup()
{
    cloud_.reset();
    window_.reset();
    grayscale_.reset();
    xAxis_.reset();
    yAxis_.reset();
}

void PointCloudRenderingTest::floatValuesTakeTheirColormapColor()
{
    grayscale_->setRange(0.0, 1.0);
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f}, {0.0f, 0.5f, 1.0f}, 3);
    verifyRow({Qt::black, grayAt(0.5), Qt::white});
}

void PointCloudRenderingTest::doubleValuesResolveSmallStepsOnALargeOffset()
{
    // Six points holding 1e6 + k * 1e-3, under a window from the first to the last value.
    constexpr auto kPoints = 6;
    auto values = std::vector<double>{};
    for (auto k = 0; k < kPoints; ++k) {
        values.push_back(1e6 + k * 1e-3);
    }
    grayscale_->setRange(1e6, 1e6 + (kPoints - 1) * 1e-3);
    cloud_->setData(pointRow(kPoints), std::move(values), kPoints);
    verifyRow({grayAt(0.0), grayAt(0.2), grayAt(0.4), grayAt(0.6), grayAt(0.8), grayAt(1.0)});
}

void PointCloudRenderingTest::narrowColormapWindowInsideAWideDoubleSpread()
{
    // Five points spread over 0..2e6, under a window of 4e-3 around 1e6.
    grayscale_->setRange(1e6 + 0.001, 1e6 + 0.005);
    cloud_->setData(pointRow(5), {0.0, 1e6 + 0.001, 1e6 + 0.003, 1e6 + 0.005, 2e6}, 5);
    verifyRow({Qt::black, Qt::black, grayAt(0.5), Qt::white, Qt::white});
}

void PointCloudRenderingTest::logColormapMapsFloatAndDoubleValues()
{
    grayscale_->setRange(1.0, 100.0);
    grayscale_->setLogScale(true);
    // A value at or below zero keeps the uniform color.
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f, 4.0f, 5.0f}, {0.0f, 1.0f, 10.0f, 100.0f}, 4);
    verifyRow({Qt::red, Qt::black, grayAt(0.5), Qt::white});
    if (QTest::currentTestFailed()) {
        return;
    }

    cloud_->setData(pointRow(4), {0.0, 1.0, 10.0, 100.0}, 4);
    verifyRow({Qt::red, Qt::black, grayAt(0.5), Qt::white});
}

void PointCloudRenderingTest::transitionFramesResolveSmallStepsOnALargeOffset()
{
    // Halfway from 1e6 to 1e6 + 2k * 1e-3, point k shows 1e6 + k * 1e-3.
    constexpr auto kPoints = 6;
    auto morph = MorphTransition{};
    morph.setDuration(kLongDuration);
    auto easing = QEasingCurve{};
    easing.setCustomType(halfway);
    morph.setEasing(easing);
    grayscale_->setRange(1e6, 1e6 + (kPoints - 1) * 1e-3);
    cloud_->setData(pointRow(kPoints), std::vector<double>(kPoints, 1e6), kPoints);
    cloud_->setUpdateTransition(&morph);

    auto values = std::vector<double>{};
    for (auto k = 0; k < kPoints; ++k) {
        values.push_back(1e6 + 2 * k * 1e-3);
    }
    cloud_->setData(pointRow(kPoints), std::move(values), kPoints);

    QVERIFY(morph.running());
    // The first frame shows the start values.
    QTRY_VERIFY(rowMismatch({grayAt(0.0), grayAt(0.2), grayAt(0.4), grayAt(0.6), grayAt(0.8), grayAt(1.0)}).isEmpty());
    verifyRow({grayAt(0.0), grayAt(0.2), grayAt(0.4), grayAt(0.6), grayAt(0.8), grayAt(1.0)});
    cloud_->setUpdateTransition(nullptr);
}

void PointCloudRenderingTest::doubleValuesTakeTwiceTheTextureOfFloatValues()
{
    // Points within the double capacity sit at the left, the ones beyond it at the right.
    auto xy = std::vector<float>{};
    for (auto index = 0; index < kOversizedPointCount; ++index) {
        xy.push_back(index < kDoubleCapacity ? 2.5f : 7.5f);
        xy.push_back(5.0f);
    }
    grayscale_->setRange(0.0, 1.0);
    const auto warnings = WarningCounter{QStringLiteral("PointCloud has 1200 points but draws at most 1024 ; the series is not drawn")};

    // As floats every point fits.
    cloud_->setDataF(std::vector<float>(xy), std::vector<float>(kOversizedPointCount, 1.0f), kOversizedPointCount);
    auto image = window_->grabWindow();
    QVERIFY(isColor(image.pixelColor(pixelAt(2.5, 5.0)), Qt::white));
    QVERIFY(isColor(image.pixelColor(pixelAt(7.5, 5.0)), Qt::white));
    QCOMPARE(warnings.count(), 0);

    // As doubles the points do not fit, and the cloud is not drawn rather than drawn in part.
    cloud_->setData(std::vector<double>(xy.cbegin(), xy.cend()), std::vector<double>(kOversizedPointCount, 1.0), kOversizedPointCount);
    image = window_->grabWindow();
    QVERIFY(isColor(image.pixelColor(pixelAt(2.5, 5.0)), kBackground));
    QVERIFY(isColor(image.pixelColor(pixelAt(7.5, 5.0)), kBackground));
    QCOMPARE(warnings.count(), 1);
    QCOMPARE(cloud_->pointIndexAt(pixelAt(2.5, 5.0)), -1);

    // A second frame does not warn again.
    cloud_->update();
    image = window_->grabWindow();
    QCOMPARE(warnings.count(), 1);
}

void PointCloudRenderingTest::animatedFloatValuesKeepTheFloatTextureLimit()
{
    // Points within the double capacity sit at the left, the ones beyond it at the right, all at y.
    const auto row = [](const float y) {
        auto xy = std::vector<float>{};
        for (auto index = 0; index < kOversizedPointCount; ++index) {
            xy.push_back(index < kDoubleCapacity ? 2.5f : 7.5f);
            xy.push_back(y);
        }
        return xy;
    };
    grayscale_->setRange(0.0, 1.0);
    const auto warnings = WarningCounter{QStringLiteral("PointCloud has 1200 points but draws at most")};
    auto held = MorphTransition{};
    held.setDuration(kLongDuration);
    auto easing = QEasingCurve{};
    easing.setCustomType(halfway);
    held.setEasing(easing);
    cloud_->setDataF(row(2.5f), std::vector<float>(kOversizedPointCount, 1.0f), kOversizedPointCount);
    cloud_->setUpdateTransition(&held);

    // Float data animated by a transition stays float, so every point fits while it moves.
    cloud_->setDataF(row(7.5f), std::vector<float>(kOversizedPointCount, 1.0f), kOversizedPointCount);
    QVERIFY(held.running());
    QTRY_VERIFY(isColor(window_->grabWindow().pixelColor(pixelAt(2.5, 5.0)), Qt::white));
    QVERIFY(isColor(window_->grabWindow().pixelColor(pixelAt(7.5, 5.0)), Qt::white));

    // And after the animation ends.
    auto quick = MorphTransition{};
    quick.setDuration(50);
    cloud_->setUpdateTransition(&quick);
    cloud_->setDataF(row(2.5f), std::vector<float>(kOversizedPointCount, 0.5f), kOversizedPointCount);
    QVERIFY(quick.running());
    QTRY_VERIFY_WITH_TIMEOUT(!quick.running(), 2000);
    QTRY_VERIFY(isColor(window_->grabWindow().pixelColor(pixelAt(2.5, 2.5)), grayAt(0.5)));
    QVERIFY(isColor(window_->grabWindow().pixelColor(pixelAt(7.5, 2.5)), grayAt(0.5)));
    QCOMPARE(cloud_->pointAt(kOversizedPointCount - 1), QPointF(7.5, 2.5));
    QCOMPARE(cloud_->valueAt(kOversizedPointCount - 1), 0.5);
    QCOMPARE(warnings.count(), 0);
    cloud_->setUpdateTransition(nullptr);
}

void PointCloudRenderingTest::hoverColorDrawsTheHoveredPoint()
{
    grayscale_->setRange(0.0, 1.0);
    // The middle point takes its colormap color, which the hover color overrides.
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f}, {0.0f, 1.0f, 1.0f}, 3);
    auto hover = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, pixelAt(2.0, 5.0), pixelAt(2.0, 5.0));
    QCoreApplication::sendEvent(cloud_.get(), &hover);
    QCOMPARE(cloud_->hoveredIndex(), 1);

    // An unset hover color draws no highlight.
    verifyRow({Qt::black, Qt::white, Qt::white});
    if (QTest::currentTestFailed()) {
        return;
    }

    cloud_->setHoverColor(Qt::blue);
    verifyRow({Qt::black, Qt::blue, Qt::white});
    if (QTest::currentTestFailed()) {
        return;
    }

    cloud_->resetHoverColor();
    QVERIFY(!cloud_->hoverColor().isValid());
    verifyRow({Qt::black, Qt::white, Qt::white});
}

void PointCloudRenderingTest::invalidColorDrawsUnmappableFloatAndDoubleValues()
{
    grayscale_->setRange(1.0, 100.0);
    grayscale_->setLogScale(true);
    grayscale_->extremes()->setInvalidColor(Qt::blue);
    // Non-finite values, and under a log scale values at or below zero, cannot be mapped.
    const auto nanF = std::numeric_limits<float>::quiet_NaN();
    const auto infF = std::numeric_limits<float>::infinity();
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f, 4.0f, 5.0f, 5.0f, 5.0f}, {nanF, infF, 0.0f, -1.0f, 10.0f}, 5);
    verifyRow({Qt::blue, Qt::blue, Qt::blue, Qt::blue, grayAt(0.5)});
    if (QTest::currentTestFailed()) {
        return;
    }

    const auto nan = std::numeric_limits<double>::quiet_NaN();
    const auto inf = std::numeric_limits<double>::infinity();
    cloud_->setData(pointRow(5), {nan, inf, 0.0, -1.0, 10.0}, 5);
    verifyRow({Qt::blue, Qt::blue, Qt::blue, Qt::blue, grayAt(0.5)});
    if (QTest::currentTestFailed()) {
        return;
    }

    // An unset invalid color leaves them in the uniform color.
    grayscale_->extremes()->resetInvalidColor();
    verifyRow({Qt::red, Qt::red, Qt::red, Qt::red, grayAt(0.5)});
}

void PointCloudRenderingTest::translucentInvalidColorBlends()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setInvalidColor(QColor{0, 0, 255, 128});
    cloud_->setData(pointRow(2), {std::numeric_limits<double>::quiet_NaN(), 1.0}, 2);
    // Half blue over the green background.
    verifyRow({QColor{0, 80, 128}, Qt::white});
}

void PointCloudRenderingTest::hoverColorWinsOverInvalidColor()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setInvalidColor(Qt::blue);
    const auto nan = std::numeric_limits<float>::quiet_NaN();
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f}, {nan, nan, 1.0f}, 3);
    cloud_->setHoverColor(Qt::yellow);
    auto hover = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, pixelAt(2.0, 5.0), pixelAt(2.0, 5.0));
    QCoreApplication::sendEvent(cloud_.get(), &hover);
    QCOMPARE(cloud_->hoveredIndex(), 1);
    verifyRow({Qt::blue, Qt::yellow, Qt::white});
}

void PointCloudRenderingTest::valuesPastTheBoundsTakeOverAndUnder()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f, 4.0f, 5.0f}, {-1.0f, 0.0f, 1.0f, 2.0f}, 4);
    verifyRow({Qt::magenta, Qt::black, Qt::white, Qt::blue});
    if (QTest::currentTestFailed()) {
        return;
    }

    cloud_->setData(pointRow(4), {-1.0, 0.0, 1.0, 2.0}, 4);
    verifyRow({Qt::magenta, Qt::black, Qt::white, Qt::blue});
}

void PointCloudRenderingTest::reversedValueRangeKeepsOverPastMax()
{
    // -1 lies past max (0) and 2 past min (1).
    grayscale_->setRange(1.0, 0.0);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    cloud_->setData(pointRow(4), {-1.0, 0.0, 1.0, 2.0}, 4);
    verifyRow({Qt::blue, Qt::white, Qt::black, Qt::magenta});
}

void PointCloudRenderingTest::reversedRampKeepsOverAndUnderOnTheSameValues()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->setReversed(true);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    cloud_->setData(pointRow(4), {-1.0, 0.0, 1.0, 2.0}, 4);
    verifyRow({Qt::magenta, Qt::white, Qt::black, Qt::blue});
}

void PointCloudRenderingTest::logScaleTakesUnderBelowMinAndInvalidAtZero()
{
    grayscale_->setRange(1.0, 100.0);
    grayscale_->setLogScale(true);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    grayscale_->extremes()->setInvalidColor(Qt::yellow);
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f, 4.0f, 5.0f}, {0.0f, 0.5f, 1000.0f, 10.0f}, 4);
    verifyRow({Qt::yellow, Qt::magenta, Qt::blue, grayAt(0.5)});
    if (QTest::currentTestFailed()) {
        return;
    }

    cloud_->setData(pointRow(4), {0.0, 0.5, 1000.0, 10.0}, 4);
    verifyRow({Qt::yellow, Qt::magenta, Qt::blue, grayAt(0.5)});
}

void PointCloudRenderingTest::unsetUnderKeepsClampingBelowMin()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setOverColor(Qt::blue);
    cloud_->setData(pointRow(2), {-1.0, 2.0}, 2);
    verifyRow({Qt::black, Qt::blue});
}

void PointCloudRenderingTest::translucentOverColorBlends()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setOverColor(QColor{0, 0, 255, 128});
    cloud_->setData(pointRow(2), {2.0, 1.0}, 2);
    // Half blue over the green background.
    verifyRow({QColor{0, 80, 128}, Qt::white});
}

void PointCloudRenderingTest::resetOverColorRestoresClamping()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setOverColor(Qt::blue);
    cloud_->setData(pointRow(2), {2.0, 0.0}, 2);
    verifyRow({Qt::blue, Qt::black});
    if (QTest::currentTestFailed()) {
        return;
    }

    grayscale_->extremes()->resetOverColor();
    verifyRow({Qt::white, Qt::black});
}

void PointCloudRenderingTest::hoverColorWinsOverOverColor()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setOverColor(Qt::blue);
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f}, {2.0f, 2.0f, 1.0f}, 3);
    cloud_->setHoverColor(Qt::yellow);
    auto hover = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, pixelAt(2.0, 5.0), pixelAt(2.0, 5.0));
    QCoreApplication::sendEvent(cloud_.get(), &hover);
    QCOMPARE(cloud_->hoveredIndex(), 1);
    verifyRow({Qt::blue, Qt::yellow, Qt::white});
}

void PointCloudRenderingTest::doubleValuesJustPastTheBoundsInsideAWideSpread()
{
    // Six points spread over 0..2e6, under a window of 4e-3 around 1e6. The second and fifth
    // points lie 1e-4 past the bounds, far below the float spacing of 1e6.
    grayscale_->setRange(1e6 + 0.001, 1e6 + 0.005);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    cloud_->setData(pointRow(6), {0.0, 1e6 + 0.0009, 1e6 + 0.001, 1e6 + 0.005, 1e6 + 0.0051, 2e6}, 6);
    verifyRow({Qt::magenta, Qt::magenta, Qt::black, Qt::white, Qt::blue, Qt::blue});
}

void PointCloudRenderingTest::thresholdsInsideTheRangeTakeOverAndUnder()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    grayscale_->extremes()->setUnderThreshold(0.25);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setOverThreshold(0.75);
    // The values at the thresholds keep the ramp.
    cloud_->setDataF({1.0f, 5.0f, 2.0f, 5.0f, 3.0f, 5.0f, 4.0f, 5.0f, 5.0f, 5.0f, 6.0f, 5.0f}, {-1.0f, 0.1f, 0.25f, 0.75f, 0.9f, 2.0f}, 6);
    verifyRow({Qt::magenta, Qt::magenta, grayAt(0.25), grayAt(0.75), Qt::blue, Qt::blue});
    if (QTest::currentTestFailed()) {
        return;
    }

    cloud_->setData(pointRow(6), {-1.0, 0.1, 0.25, 0.75, 0.9, 2.0}, 6);
    verifyRow({Qt::magenta, Qt::magenta, grayAt(0.25), grayAt(0.75), Qt::blue, Qt::blue});
}

void PointCloudRenderingTest::thresholdsStayPutWhenTheRangeMoves()
{
    grayscale_->setRange(0.0, 1.0);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    grayscale_->extremes()->setUnderThreshold(0.25);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setOverThreshold(0.75);
    cloud_->setData(pointRow(3), {0.1, 0.5, 0.9}, 3);
    verifyRow({Qt::magenta, grayAt(0.5), Qt::blue});
    if (QTest::currentTestFailed()) {
        return;
    }

    grayscale_->setRange(0.0, 2.0);
    verifyRow({Qt::magenta, grayAt(0.25), Qt::blue});
}

void PointCloudRenderingTest::thresholdsIgnoreReversal()
{
    grayscale_->setRange(1.0, 0.0);
    grayscale_->setReversed(true);
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    grayscale_->extremes()->setUnderThreshold(0.25);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setOverThreshold(0.75);
    cloud_->setData(pointRow(3), {0.1, 0.5, 0.9}, 3);
    verifyRow({Qt::magenta, grayAt(0.5), Qt::blue});
}

void PointCloudRenderingTest::doubleValuesJustPastTheThresholdsInsideAWideSpread()
{
    // Six points spread over 0..2e6, with an unset range and thresholds 4e-3 apart around 1e6. The
    // second and fifth points lie 1e-4 past them, far below the float spacing of 1e6.
    grayscale_->extremes()->setUnderColor(Qt::magenta);
    grayscale_->extremes()->setUnderThreshold(1e6 + 0.001);
    grayscale_->extremes()->setOverColor(Qt::blue);
    grayscale_->extremes()->setOverThreshold(1e6 + 0.005);
    cloud_->setData(pointRow(6), {0.0, 1e6 + 0.0009, 1e6 + 0.001, 1e6 + 0.005, 1e6 + 0.0051, 2e6}, 6);
    verifyRow({Qt::magenta, Qt::magenta, grayAt(0.5), grayAt(0.5), Qt::blue, Qt::blue});
}

QString PointCloudRenderingTest::rowMismatch(const std::initializer_list<QColor> expected) const
{
    const auto image = window_->grabWindow();
    auto x = 1;
    for (const auto& color : expected) {
        const auto pixel = image.pixelColor(pixelAt(x, 5.0));
        if (!isColor(pixel, color)) {
            return QStringLiteral("point at x = %1: %2, expected %3").arg(x).arg(pixel.name(), color.name());
        }
        ++x;
    }
    return {};
}

void PointCloudRenderingTest::verifyRow(const std::initializer_list<QColor> expected) const
{
    const auto mismatch = rowMismatch(expected);
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}

QPoint PointCloudRenderingTest::pixelAt(const qreal x, const qreal y) const
{
    return QPointF{x / kDataSpan * kSize, (1.0 - y / kDataSpan) * kSize}.toPoint();
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    qputenv("QACCELPLOT_MAX_TEXTURE_SIZE", QByteArray::number(QAccelPlot::kTextureLimit));
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::PointCloudRenderingTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_point_cloud_rendering.moc"
