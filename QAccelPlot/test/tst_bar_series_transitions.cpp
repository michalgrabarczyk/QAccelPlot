//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "OpacityAnimations.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/series/BarBorder.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/transitions/DrawTransition.hpp"
#include "QAccelPlot/transitions/GrowTransition.hpp"
#include "QAccelPlot/transitions/MorphTransition.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

#include <algorithm>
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

// Long enough that the tests always interrupt the animation part way.
constexpr auto kLongDuration = 10'000;

// Eases every progress after the start to halfway, so a run starts from the data drawn.
qreal halfway(const qreal progress)
{
    return progress > 0.0 ? 0.5 : 0.0;
}

// Eases every progress after the start to just past it, so a frame shows items that barely moved.
qreal barelyStarted(const qreal progress)
{
    return progress > 0.0 ? 0.005 : 0.0;
}

// A transition held halfway, so the tests can check a frame of the animation.
template <typename Transition> class HeldHalfway : public Transition {
public:
    HeldHalfway()
    {
        this->setDuration(kLongDuration);
        auto easing = QEasingCurve{};
        easing.setCustomType(halfway);
        this->setEasing(easing);
    }
};

struct Scene {
    std::unique_ptr<QQuickWindow> window;
    std::unique_ptr<Axis> xAxis;
    std::unique_ptr<Axis> yAxis;
    std::unique_ptr<BarSeries> bars;
};

// A pixel of the plot, given in data coordinates, and the color expected there.
struct Probe {
    qreal x;
    qreal y;
    QColor color;
};

std::unique_ptr<Axis> makeAxis(const Qt::Orientation orientation)
{
    auto axis = std::make_unique<Axis>();
    axis->setOrientation(orientation);
    axis->setViewportMin(0.0);
    axis->setViewportMax(kDataSpan);
    return axis;
}

bool isColor(const QColor& pixel, const QColor& expected)
{
    constexpr auto kTolerance = 60;
    return std::abs(pixel.red() - expected.red()) < kTolerance && std::abs(pixel.green() - expected.green()) < kTolerance
        && std::abs(pixel.blue() - expected.blue()) < kTolerance;
}

} // namespace

class BarSeriesTransitionsTest : public QObject {
    Q_OBJECT

public:
    enum class Interruption { Detach, Replace, Cancel, Destroy };
    Q_ENUM(Interruption)

private slots:
    void init();
    void cleanup();
    void morphMovesBarsToTheirNewValues();
    void newBarsGrowFromTheBaseline();
    void barsHangingFromTheTopGrowDownFromIt();
    void barsOnALogAxisGrowFromItsEdge();
    void newBarsWithoutEnterTransitionAppearAtOnce();
    void removedBarsShrinkToTheBaseline();
    void removedBarsKeepTheirCategoryColor();
    void categoriesSetDuringAnAnimationApply();
    void categoriesSetAsATransitionStartsApply();
    void drawShowsBarsInOrder();
    void fadedEnterStartsTransparent();
    void fadeAtFullStaggerStartsTransparent();
    void addingBarsLeavesUnchangedBarsAlone();
    void rangedBarsMorphTheirRange();
    void changedLayoutGrowsTheNewBarsIn();
    void floatDataAnimates();
    void newDataContinuesFromTheDrawnBars();
    void transitionReachesTargetData();
    void interruptedTransitionShowsTargetData_data();
    void interruptedTransitionShowsTargetData();
    void clearDataRunsTheExitTransition();
    void clearDataSkipsTheAnimation();
    void sharedTransitionAnimatesSeriesIndependently();
    void transitionPropertyNotifies();
    void valueCapFollowsTheAnimatedValue();

private:
    std::unique_ptr<BarSeries> addBars(const QColor& color) const;
    // True when the window shows every probe's color at its pixel.
    bool shows(std::initializer_list<Probe> probes) const;

    Scene scene_;
};

void BarSeriesTransitionsTest::init()
{
    scene_.window = std::make_unique<QQuickWindow>();
    if (scene_.window->rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    scene_.window->setColor(Qt::black);
    scene_.window->resize(kSize, kSize);
    scene_.xAxis = makeAxis(Qt::Horizontal);
    scene_.yAxis = makeAxis(Qt::Vertical);
    scene_.bars = addBars(Qt::red);
    scene_.window->show();
    QVERIFY(QTest::qWaitForWindowExposed(scene_.window.get()));
}

void BarSeriesTransitionsTest::cleanup()
{
    scene_.bars.reset();
    scene_.window.reset();
    scene_.xAxis.reset();
    scene_.yAxis.reset();
}

void BarSeriesTransitionsTest::morphMovesBarsToTheirNewValues()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->setData(std::vector<double>{5.0, 2.0}, 1);
    scene_.bars->setUpdateTransition(&morph);

    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);

    // The data is the new one at once, while the bar is drawn half way from 2 to 8.
    QCOMPARE(scene_.bars->barAt(0).value(QStringLiteral("value")).toDouble(), 8.0);
    QVERIFY(morph.running());
    QTRY_VERIFY(shows({{5.0, 4.5, Qt::red}, {5.0, 5.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::newBarsGrowFromTheBaseline()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setEnterTransition(&grow);

    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 4.0}, 2);

    QCOMPARE(scene_.bars->count(), 2);
    QTRY_VERIFY(shows({{2.0, 3.5, Qt::red}, {2.0, 4.5, Qt::black}, {7.0, 1.5, Qt::red}, {7.0, 2.5, Qt::black}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::barsHangingFromTheTopGrowDownFromIt()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setBaselineValue(std::numeric_limits<double>::infinity());
    scene_.bars->setEnterTransition(&grow);

    scene_.bars->setData(std::vector<double>{2.0, 4.0}, 1);

    // Halfway from the top edge at 10 down to 4.
    QTRY_VERIFY(shows({{2.0, 7.5, Qt::red}, {2.0, 6.5, Qt::black}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::barsOnALogAxisGrowFromItsEdge()
{
    auto grow = HeldHalfway<GrowTransition>{};
    auto easing = QEasingCurve{};
    easing.setCustomType(barelyStarted);
    grow.setEasing(easing);
    scene_.yAxis->setLogScale(true);
    scene_.yAxis->setViewportMin(1.0);
    scene_.yAxis->setViewportMax(100.0);
    scene_.bars->setEnterTransition(&grow);

    scene_.bars->setData(std::vector<double>{2.0, 100.0}, 1);

    // The baseline 0 lies below the log axis, so the bar grows from its bottom edge at 1 and
    // shows from the first frames. A probe y of 10 is the top of the plot.
    QTRY_VERIFY(shows({{2.0, 0.4, Qt::red}, {2.0, 5.0, Qt::black}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::newBarsWithoutEnterTransitionAppearAtOnce()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->setData(std::vector<double>{2.0, 4.0}, 1);
    scene_.bars->setUpdateTransition(&morph);

    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 4.0}, 2);

    QTRY_VERIFY(shows({{2.0, 5.5, Qt::red}, {2.0, 6.5, Qt::black}, {7.0, 3.5, Qt::red}, {7.0, 4.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::removedBarsShrinkToTheBaseline()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 4.0}, 2);
    scene_.bars->setExitTransition(&grow);

    scene_.bars->setData(std::vector<double>{2.0, 8.0}, 1);

    QCOMPARE(scene_.bars->count(), 1);
    QTRY_VERIFY(shows({{2.0, 7.5, Qt::red}, {7.0, 1.5, Qt::red}, {7.0, 2.5, Qt::black}}));

    grow.cancel();
    QTRY_VERIFY(shows({{2.0, 7.5, Qt::red}, {7.0, 1.5, Qt::black}}));
    scene_.bars->setExitTransition(nullptr);
}

void BarSeriesTransitionsTest::removedBarsKeepTheirCategoryColor()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setCategories({new Category{0, QString{}, Qt::blue, scene_.bars.get()}});
    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 8.0}, std::vector<int>{-1, 0}, 2);
    scene_.bars->setExitTransition(&grow);

    scene_.bars->setData(std::vector<double>{2.0, 8.0}, 1);

    QTRY_VERIFY(shows({{2.0, 7.5, Qt::red}, {7.0, 3.5, Qt::blue}, {7.0, 4.5, Qt::black}}));
    scene_.bars->setExitTransition(nullptr);
}

void BarSeriesTransitionsTest::categoriesSetDuringAnAnimationApply()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setCategories({new Category{0, QString{}, Qt::blue, scene_.bars.get()}});
    scene_.bars->setEnterTransition(&grow);
    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 8.0}, 2);
    QTRY_VERIFY(shows({{2.0, 3.5, Qt::red}, {7.0, 3.5, Qt::red}}));

    scene_.bars->setDataPointCategories({-1, 0});

    QTRY_VERIFY(shows({{2.0, 3.5, Qt::red}, {7.0, 3.5, Qt::blue}, {7.0, 4.5, Qt::black}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::categoriesSetAsATransitionStartsApply()
{
    static constexpr auto kNewBarCount = 10;
    auto morph = HeldHalfway<MorphTransition>{};
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setCategories({new Category{0, QString{}, Qt::blue, scene_.bars.get()}});
    scene_.bars->setData(std::vector<double>{0.5, 8.0, 1.5, 8.0, 2.5, 8.0}, 3);
    scene_.bars->setUpdateTransition(&morph);
    scene_.bars->setEnterTransition(&grow);
    scene_.bars->setData(std::vector<double>{0.5, 6.0, 1.5, 6.0, 2.5, 6.0}, 3);
    QVERIFY(morph.running());
    QObject::connect(&grow, &DataTransition::runningChanged, scene_.bars.get(), [this, &grow] {
        if (grow.running()) {
            scene_.bars->setDataPointCategories(QVariantList(kNewBarCount, QVariant{0}));
        }
    });

    auto newBars = std::vector<double>{};
    for (auto i = 0; i < kNewBarCount; ++i) {
        newBars.insert(newBars.end(), {i + 0.5, 8.0});
    }
    scene_.bars->setData(std::move(newBars), kNewBarCount);

    QVERIFY(grow.running());
    QCOMPARE(scene_.bars->barAt(kNewBarCount - 1).value(QStringLiteral("category")).toInt(), 0);
    QTRY_VERIFY(shows({{0.5, 1.0, Qt::blue}, {9.5, 3.5, Qt::blue}, {9.5, 4.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::drawShowsBarsInOrder()
{
    auto draw = HeldHalfway<DrawTransition>{};
    scene_.bars->setEnterTransition(&draw);

    scene_.bars->setData(std::vector<double>{1.0, 8.0, 3.0, 8.0, 5.0, 8.0, 7.0, 8.0}, 4);

    QTRY_VERIFY(shows({{1.0, 5.0, Qt::red}, {3.0, 5.0, Qt::red}, {5.0, 5.0, Qt::black}, {7.0, 5.0, Qt::black}}));

    draw.cancel();
    QTRY_VERIFY(shows({{5.0, 5.0, Qt::red}, {7.0, 5.0, Qt::red}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::rangedBarsMorphTheirRange()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->setRangedData(std::vector<double>{1.0, 2.0, 4.0}, 1);
    scene_.bars->setUpdateTransition(&morph);

    scene_.bars->setRangedData(std::vector<double>{3.0, 5.0, 8.0}, 1);

    // Half way, the bar spans 2..3.5 and reaches 6.
    QTRY_VERIFY(shows({{2.75, 5.5, Qt::red}, {2.75, 6.5, Qt::black}, {1.5, 2.0, Qt::black}, {4.25, 2.0, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::changedLayoutGrowsTheNewBarsIn()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setData(std::vector<double>{2.0, 8.0}, 1);
    scene_.bars->setEnterTransition(&grow);

    scene_.bars->setRangedData(std::vector<double>{6.0, 8.0, 8.0}, 1);

    QTRY_VERIFY(shows({{2.0, 2.0, Qt::black}, {7.0, 3.5, Qt::red}, {7.0, 4.5, Qt::black}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::floatDataAnimates()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->setDataF(std::vector<float>{5.0f, 2.0f}, 1);
    scene_.bars->setUpdateTransition(&morph);

    const auto next = std::vector<float>{5.0f, 8.0f};
    scene_.bars->setDataF(next.data(), 1);

    QCOMPARE(scene_.bars->barAt(0).value(QStringLiteral("value")).toDouble(), 8.0);
    QTRY_VERIFY(shows({{5.0, 4.5, Qt::red}, {5.0, 5.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::newDataContinuesFromTheDrawnBars()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->setData(std::vector<double>{5.0, 0.0}, 1);
    scene_.bars->setUpdateTransition(&morph);
    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);
    QTRY_VERIFY(shows({{5.0, 3.5, Qt::red}, {5.0, 4.5, Qt::black}}));

    // Half way from the drawn 4, not from the data value 8, back to 0.
    scene_.bars->setData(std::vector<double>{5.0, 0.0}, 1);

    QTRY_VERIFY(shows({{5.0, 1.5, Qt::red}, {5.0, 2.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::transitionReachesTargetData()
{
    auto morph = MorphTransition{};
    morph.setDuration(50);
    scene_.bars->setData(std::vector<double>{5.0, 2.0}, 1);
    scene_.bars->setUpdateTransition(&morph);

    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);
    QTRY_VERIFY_WITH_TIMEOUT(!morph.running(), 2000);

    QTRY_VERIFY(shows({{5.0, 7.5, Qt::red}, {5.0, 8.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::interruptedTransitionShowsTargetData_data()
{
    QTest::addColumn<Interruption>("interruption");
    QTest::newRow("detach") << Interruption::Detach;
    QTest::newRow("replace") << Interruption::Replace;
    QTest::newRow("cancel") << Interruption::Cancel;
    QTest::newRow("destroy") << Interruption::Destroy;
}

void BarSeriesTransitionsTest::interruptedTransitionShowsTargetData()
{
    QFETCH(const Interruption, interruption);
    auto transition = std::make_unique<HeldHalfway<MorphTransition>>();
    auto replacement = MorphTransition{};
    scene_.bars->setData(std::vector<double>{5.0, 2.0}, 1);
    scene_.bars->setUpdateTransition(transition.get());
    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);
    QTRY_VERIFY(shows({{5.0, 4.5, Qt::red}, {5.0, 5.5, Qt::black}}));

    switch (interruption) {
    case Interruption::Detach:
        scene_.bars->setUpdateTransition(nullptr);
        break;
    case Interruption::Replace:
        scene_.bars->setUpdateTransition(&replacement);
        break;
    case Interruption::Cancel:
        transition->cancel();
        break;
    case Interruption::Destroy:
        transition.reset();
        break;
    }

    QTRY_VERIFY(shows({{5.0, 7.5, Qt::red}}));
    QVERIFY(!transition || !transition->running());
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::clearDataRunsTheExitTransition()
{
    auto grow = HeldHalfway<GrowTransition>{};
    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);
    scene_.bars->setExitTransition(&grow);

    scene_.bars->clearData();

    QCOMPARE(scene_.bars->count(), 0);
    QVERIFY(grow.running());
    QTRY_VERIFY(shows({{5.0, 3.5, Qt::red}, {5.0, 4.5, Qt::black}}));
    QVERIFY(scene_.bars->animating());
    scene_.bars->setExitTransition(nullptr);
    QVERIFY(!scene_.bars->animating());
}

void BarSeriesTransitionsTest::clearDataSkipsTheAnimation()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);
    scene_.bars->setUpdateTransition(&morph);
    scene_.bars->setData(std::vector<double>{5.0, 4.0}, 1);
    QVERIFY(morph.running());

    scene_.bars->clearData();

    QCOMPARE(scene_.bars->count(), 0);
    QVERIFY(!morph.running());
    QTRY_VERIFY(shows({{5.0, 1.0, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::sharedTransitionAnimatesSeriesIndependently()
{
    const auto other = addBars(Qt::blue);
    auto morph = MorphTransition{};
    morph.setDuration(100);
    scene_.bars->setUpdateTransition(&morph);
    other->setUpdateTransition(&morph);

    scene_.bars->setData(std::vector<double>{2.0, 8.0}, 1);
    other->setData(std::vector<double>{7.0, 4.0}, 1);
    QTRY_VERIFY_WITH_TIMEOUT(!morph.running(), 2000);

    QTRY_VERIFY(shows({{2.0, 7.5, Qt::red}, {7.0, 3.5, Qt::blue}, {7.0, 4.5, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
    other->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::transitionPropertyNotifies()
{
    auto changes = QSignalSpy{scene_.bars.get(), &BarSeries::updateTransitionChanged};
    auto morph = std::make_unique<MorphTransition>();

    scene_.bars->setUpdateTransition(morph.get());
    scene_.bars->setUpdateTransition(morph.get());
    QCOMPARE(changes.count(), 1);
    QCOMPARE(scene_.bars->updateTransition(), static_cast<DataTransition*>(morph.get()));

    morph.reset();
    QCOMPARE(changes.count(), 2);
    QVERIFY(!scene_.bars->updateTransition());
}

std::unique_ptr<BarSeries> BarSeriesTransitionsTest::addBars(const QColor& color) const
{
    auto bars = std::make_unique<BarSeries>();
    bars->setParentItem(scene_.window->contentItem());
    bars->setXAxis(scene_.xAxis.get());
    bars->setYAxis(scene_.yAxis.get());
    bars->setPlotRect({0, 0, kSize, kSize});
    bars->setColor(color);
    bars->setBarWidth(1.0);
    return bars;
}

void BarSeriesTransitionsTest::valueCapFollowsTheAnimatedValue()
{
    auto morph = HeldHalfway<MorphTransition>{};
    scene_.bars->border()->setWidth(4.0);
    scene_.bars->border()->setColor(Qt::white);
    scene_.bars->border()->setEdges(BarSeries::Edge::ValueEdge);
    scene_.bars->setData(std::vector<double>{5.0, 2.0}, 1);
    scene_.bars->setUpdateTransition(&morph);

    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);

    // Halfway from 2 to 8, the 4 px cap (0.2 data units) ends the bar at 5, not at 8.
    QTRY_VERIFY(shows({{5.0, 4.9, Qt::white}, {5.0, 4.5, Qt::red}, {5.0, 0.1, Qt::red}, {5.0, 5.1, Qt::black}, {5.0, 7.9, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
}

void BarSeriesTransitionsTest::fadedEnterStartsTransparent()
{
    auto draw = DrawTransition{};
    draw.setDuration(kLongDuration);
    draw.setStagger(0.0);
    Test::addAnimation(draw, R"(NumberAnimation { property: "opacity"; from: 0; duration: 10000 })");
    scene_.bars->setEnterTransition(&draw);

    scene_.bars->setData(std::vector<double>{5.0, 8.0}, 1);

    // Shown from the start, but still transparent.
    QTRY_VERIFY(shows({{5.0, 4.0, Qt::black}}));
    draw.setDuration(0);
    QTRY_VERIFY(shows({{5.0, 4.0, Qt::red}}));
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::addingBarsLeavesUnchangedBarsAlone()
{
    scene_.bars->setData(std::vector<double>{2.0, 8.0}, 1);
    auto morph = MorphTransition{};
    morph.setDuration(kLongDuration);
    Test::addAnimation(morph, R"(NumberAnimation { property: "opacity"; to: 0; duration: 10000 })");
    auto draw = DrawTransition{};
    draw.setDuration(kLongDuration);
    draw.setStagger(0.0);
    Test::addAnimation(draw, R"(NumberAnimation { property: "opacity"; from: 0; duration: 10000 })");
    scene_.bars->setUpdateTransition(&morph);
    scene_.bars->setEnterTransition(&draw);

    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 8.0}, 2);

    // Only the added bar fades in; the kept one did not change, so its update transition does not run.
    QTRY_VERIFY(shows({{2.0, 4.0, Qt::red}, {7.0, 4.0, Qt::black}}));
    scene_.bars->setUpdateTransition(nullptr);
    scene_.bars->setEnterTransition(nullptr);
}

void BarSeriesTransitionsTest::fadeAtFullStaggerStartsTransparent()
{
    // The reveal moves over the first half; the fade of each bar fills the rest.
    auto draw = DrawTransition{};
    draw.setDuration(kLongDuration);
    Test::addAnimation(draw, R"(NumberAnimation { property: "opacity"; from: 0; duration: 5000 })");
    scene_.bars->setEnterTransition(&draw);

    scene_.bars->setData(std::vector<double>{2.0, 8.0, 7.0, 8.0}, 2);

    // The first bar is revealed at once, but still transparent; the second one waits for the front.
    QTRY_VERIFY(shows({{2.0, 4.0, Qt::black}, {7.0, 4.0, Qt::black}}));
    draw.setDuration(0);
    QTRY_VERIFY(shows({{2.0, 4.0, Qt::red}, {7.0, 4.0, Qt::red}}));
    scene_.bars->setEnterTransition(nullptr);
}

bool BarSeriesTransitionsTest::shows(const std::initializer_list<Probe> probes) const
{
    const auto image = scene_.window->grabWindow();
    return std::all_of(probes.begin(), probes.end(), [&image](const Probe& probe) {
        const auto pixel = QPoint{qRound(probe.x / kDataSpan * kSize), qRound((1.0 - probe.y / kDataSpan) * kSize)};
        return isColor(image.pixelColor(pixel), probe.color);
    });
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::BarSeriesTransitionsTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_bar_series_transitions.moc"
