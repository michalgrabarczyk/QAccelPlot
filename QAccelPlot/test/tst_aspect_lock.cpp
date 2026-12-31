//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotRectangleZoom.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"

#include <QMouseEvent>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

constexpr auto kTolerance = 1e-9;
constexpr auto kWheelStep = 120;

class TestablePlot final : public QAccelPlot::PlotView {
public:
    using QAccelPlot::PlotView::mouseDoubleClickEvent;
    using QAccelPlot::PlotView::mouseMoveEvent;
    using QAccelPlot::PlotView::mousePressEvent;
    using QAccelPlot::PlotView::mouseReleaseEvent;
    using QAccelPlot::PlotView::wheelEvent;
};

// Sends a wheel event and returns whether the plot accepted it.
bool wheel(TestablePlot& plot, const QPointF& pos, const int deltaY)
{
    auto event = QWheelEvent{pos, pos, QPoint{}, QPoint{0, deltaY}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
    plot.wheelEvent(&event);
    return event.isAccepted();
}

void drag(TestablePlot& plot, const QPointF& from, const QPointF& to)
{
    auto press = QMouseEvent{QEvent::MouseButtonPress, from, from, from, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mousePressEvent(&press);
    auto move = QMouseEvent{QEvent::MouseMove, to, to, to, Qt::NoButton, Qt::LeftButton, Qt::NoModifier};
    plot.mouseMoveEvent(&move);
    auto release = QMouseEvent{QEvent::MouseButtonRelease, to, to, to, Qt::LeftButton, Qt::NoButton, Qt::NoModifier};
    plot.mouseReleaseEvent(&release);
}

// Returns a point over axis, at the fraction along of its length.
QPointF overAxis(const QAccelPlot::Axis* axis, const qreal along)
{
    if (axis->orientation() == Qt::Horizontal) {
        return {axis->x() + axis->width() * along, axis->y() + axis->height() / 2.0};
    }
    return {axis->x() + axis->width() / 2.0, axis->y() + axis->height() * along};
}

bool fuzzyEqual(const qreal actual, const qreal expected)
{
    return std::abs(actual - expected) <= kTolerance * std::max(1.0, std::abs(expected));
}

qreal span(const QAccelPlot::Axis* axis)
{
    return std::abs(axis->viewportMax() - axis->viewportMin());
}

qreal center(const QAccelPlot::Axis* axis)
{
    return (axis->viewportMin() + axis->viewportMax()) / 2.0;
}

qreal pixelsPerUnit(const QAccelPlot::PlotView& plot, const QAccelPlot::Axis* axis)
{
    const auto rect = plot.plotRect();
    const auto length = axis->orientation() == Qt::Horizontal ? rect.width() : rect.height();
    return length / span(axis);
}

// Pixels per data unit on locked divided by pixels per data unit on anchor.
qreal lockRatio(const QAccelPlot::PlotView& plot, const QAccelPlot::Axis* locked, const QAccelPlot::Axis* anchor)
{
    return pixelsPerUnit(plot, locked) / pixelsPerUnit(plot, anchor);
}

bool covers(const QAccelPlot::Axis* axis, const qreal min, const qreal max)
{
    const auto low = std::min(axis->viewportMin(), axis->viewportMax());
    const auto high = std::max(axis->viewportMin(), axis->viewportMax());
    const auto slack = kTolerance * std::max({1.0, std::abs(min), std::abs(max)});
    return low <= std::min(min, max) + slack && high >= std::max(min, max) - slack;
}

// A plot with a plot area of 400 x 200 pixels, x horizontal and y vertical.
struct LockRig {
    LockRig()
    {
        plot.setPadding(0.0);
        xAxis->setLayoutSize(0.0);
        yAxis->setLayoutSize(0.0);
        plot.setXAxis(xAxis);
        plot.setYAxis(yAxis);
        plot.setSize({400.0, 200.0});
    }

    QAccelPlot::Axis* addAxis(void (QAccelPlot::PlotView::*setter)(QAccelPlot::Axis*))
    {
        auto* axis = new QAccelPlot::Axis{&plot};
        axis->setLayoutSize(0.0);
        (plot.*setter)(axis);
        return axis;
    }

    TestablePlot plot;
    QAccelPlot::Axis* xAxis{new QAccelPlot::Axis{&plot}};
    QAccelPlot::Axis* yAxis{new QAccelPlot::Axis{&plot}};
};

// A LockRig whose x and y axes take up layout space, so that the wheel can reach them, with yAxis locked to xAxis
// and viewport ranges that already match a ratio of 1: ten pixels per data unit on both axes.
struct WheelRig : LockRig {
    WheelRig()
    {
        xAxis->setLayoutSize(40.0);
        yAxis->setLayoutSize(40.0);
        yAxis->setAspectAxis(xAxis);
        xAxis->setViewportRange(0.0, plot.plotRect().width() / 10.0);
        yAxis->setViewportRange(0.0, plot.plotRect().height() / 10.0);
    }
};

// A WheelRig on a page, such as one of a StackLayout, whose visibility the plot follows.
struct PageRig : WheelRig {
    PageRig()
    {
        plot.setParentItem(&page);
    }

    // Qt shows an item again only inside a visible parent.
    QQuickItem root;
    QQuickItem page{&root};
};

// Counts the warnings about log-scale axes logged while it is in scope.
class LogScaleWarnings {
public:
    LogScaleWarnings()
        : previous_{qInstallMessageHandler(&LogScaleWarnings::handle)}
    {
        counter() = 0;
    }

    ~LogScaleWarnings()
    {
        qInstallMessageHandler(previous_);
    }
    Q_DISABLE_COPY_MOVE(LogScaleWarnings)

    [[nodiscard]] int count() const
    {
        return counter();
    }

private:
    static int& counter()
    {
        static auto count = 0;
        return count;
    }

    static void handle(const QtMsgType type, [[maybe_unused]] const QMessageLogContext& context, const QString& message)
    {
        if (type == QtWarningMsg && message.contains(QStringLiteral("log scale"))) {
            ++counter();
        }
    }

    QtMessageHandler previous_;
};

// Toggles the log scale of axis, with the L key when keyL is true.
void toggleLogScale(QAccelPlot::Axis* axis, const bool keyL)
{
    if (keyL) {
        auto event = QKeyEvent{QEvent::KeyPress, Qt::Key_L, Qt::NoModifier, QStringLiteral("l")};
        QCoreApplication::sendEvent(axis, &event);
    } else {
        axis->setLogScale(!axis->logScale());
    }
}

} // namespace

#define QCOMPARE_NEAR(actual, expected)                                                                                                                        \
    QVERIFY2(fuzzyEqual((actual), (expected)), qPrintable(QStringLiteral("actual %1, expected %2").arg(actual, 0, 'g', 17).arg(expected, 0, 'g', 17)))

#define COMPARE_VIEWPORT(axis, expectedMin, expectedMax)                                                                                                       \
    do {                                                                                                                                                       \
        QCOMPARE_NEAR((axis)->viewportMin(), (expectedMin));                                                                                                   \
        QCOMPARE_NEAR((axis)->viewportMax(), (expectedMax));                                                                                                   \
    } while (false)

class TestAspectLock : public QObject {
    Q_OBJECT

private slots:
    void defaults_noLock();
    void aspectRatio_rejectsNonPositiveAndNonFinite_data();
    void aspectRatio_rejectsNonPositiveAndNonFinite();
    void properties_notifyChanges();
    void lockingWidensTheShorterRange();
    void lockingToTheVerticalAxis_widensTheShorterRange();
    void aspectRatio_setsPixelsPerUnitRatio();
    void resize_keepsRatioAndVisibleRanges_data();
    void resize_keepsRatioAndVisibleRanges();
    void sidePaddingChange_keepsRatioAndVisibleRanges();
    void viewportRanges_sameResultInEitherOrder();
    void widerRangeFromCode_widensTheOtherAxis();
    void narrowingOneAxisFromCode_isWidenedBack();
    void separateMinAndMax_sameResultInEitherOrder_data();
    void separateMinAndMax_sameResultInEitherOrder();
    void movingMinAndMaxTogether_keepsTheOtherAxis();
    void reversedRanges_keepTheirDirection();
    void starGroup_locksEveryMemberToTheAnchor();
    void invalidLinks_areIgnoredWithAWarning_data();
    void invalidLinks_areIgnoredWithAWarning();
    void invalidLink_takesEffectOnceValid();
    void linkToAxisOfPlotDeclaredLater_warnsOnAttach();
    void rejectedLinkToAnAnchor_leavesItsLockActive();
    void lockDeclaredBeforeAttaching_takesEffectOnAttach();
    void emptyPlotArea_leavesRangesAlone();
    void clearingAspectAxis_leavesRangesAsTheyAre();
    void contain_updatesEachViewportOnce();
    void wheelOverAnchorAxis_zoomsTheGroupAroundItsCenters();
    void wheelOverLockedAxis_zoomsTheAnchorAroundItsCenter();
    void wheelOverAxis_usesThatAxisZoomScaleFactor();
    void wheelInPlotArea_zoomsEachAxisAroundTheCursor();
    void wheelInPlotArea_usesTheAnchorZoomScaleFactor();
    void wheelInPlotArea_zoomsAxesOutsideTheGroupByTheirOwnFactor();
    void wheelOverStarGroup_keepsEveryRatio();
    void wheel_updatesEachViewportOnce();
    void pan_staysIndependent();
    void zoomToRect_containsTheMismatchedRectangle();
    void rescaleAllAxes_fitsTheDataAndKeepsTheRatio();
    void doubleClick_fitsTheDataAndKeepsTheRatio();
    void rescaleAllAxes_keepsReversedDirection();
    void rescaleToData_ofOneLockedAxis_updatesEachViewportOnce();
    void autoRescale_onOneLockedAxis_zoomsTheOtherAsDataGrows();
    void autoRescale_withNarrowerData_keepsTheView();
    void logScale_suspendsTheLockWithOneWarning_data();
    void logScale_suspendsTheLockWithOneWarning();
    void linearAgain_appliesContain_data();
    void linearAgain_appliesContain();
    void wheelOverLockedAxis_withoutZoomOnPartner_changesNeither();
    void wheelInPlotArea_withoutZoomOnPartner_zoomsOnlyOtherAxes();
    void wheel_withZoomOnEveryMember_zoomsTheGroupAndKeepsTheRatio();
    void rectangleZoom_skipsGroupWithoutZoomOnAMember();
    void doubleClick_rescalesAllowedAxisAndWidensItsPartner();
    void pan_withoutPanOnPartner_movesOnlyTheAllowedAxis();
    void hidingAndShowing_keepsTheViewportRanges_data();
    void hidingAndShowing_keepsTheViewportRanges();
    void firstShow_matchesAPlotVisibleFromTheStart_data();
    void firstShow_matchesAPlotVisibleFromTheStart();
    void viewportRangesSetWhileHidden_areWidenedOnShow();
    void viewportRangesSetWhileHidden_stayInsideTheLimits();
    void resizeWhileHidden_isContainedOnShow();
    void hidingAnAxis_keepsRatioOnTheLargerPlotArea_data();
    void hidingAnAxis_keepsRatioOnTheLargerPlotArea();
    void resizingBack_restoresTheView_data();
    void resizingBack_restoresTheView();
    void changingTheRatioBack_restoresTheView();
    void togglingAnAxisBack_restoresTheView();
    void panBetweenResizes_movesTheRestoredView();
    void wheelZoomBetweenResizes_scalesTheRestoredView();
    void wheelZoomOfAWidenedView_isKeptByResizes();
    void rectangleZoom_isTheRequestOfLaterResizes();
    void autoRescaleBetweenResizes_restoresTheView();
    void narrowerDataAfterASpike_restoresTheOtherAxis();
    void oneBoundFromCode_keepsTheOtherRequestedBound();
    void oneBoundFromCode_keepsTheDirection_data();
    void oneBoundFromCode_keepsTheDirection();
    void linkedPlots_restoreTheirViews();
    void viewportRangesSetWhileHidden_areWidenedForTheFinalSize();
    void lockingAgain_startsFromTheVisibleRanges();
    void rangeCorrectedForLogScale_isKeptByResizes();
    void wheelZoomFarFromZero_widensAroundTheCenter();
    void attachingAnAxisAgain_startsFromTheVisibleRange();
    void rangeWrittenByAHandlerDuringAResize_isNotShownLater();
    void paddedScrollingAxis_keepsTheNewestValueInPlace();
    void wheelOnAPaddedScrollingAxis_scalesTheGroupAndBack_data();
    void wheelOnAPaddedScrollingAxis_scalesTheGroupAndBack();
    void boundSetOnAPaddedScrollingAxis_dropsTheGap();
    void wideningAfterAWheelZoom_keepsTheNewestValueInPlace_data();
    void wideningAfterAWheelZoom_keepsTheNewestValueInPlace();
};

void TestAspectLock::defaults_noLock()
{
    auto axis = QAccelPlot::Axis{};
    QCOMPARE(axis.aspectAxis(), nullptr);
    QCOMPARE(axis.aspectRatio(), 1.0);
}

void TestAspectLock::aspectRatio_rejectsNonPositiveAndNonFinite_data()
{
    QTest::addColumn<qreal>("ratio");
    QTest::newRow("zero") << 0.0;
    QTest::newRow("negative") << -2.0;
    QTest::newRow("nan") << std::numeric_limits<qreal>::quiet_NaN();
    QTest::newRow("infinity") << std::numeric_limits<qreal>::infinity();
}

void TestAspectLock::aspectRatio_rejectsNonPositiveAndNonFinite()
{
    QFETCH(const qreal, ratio);
    auto axis = QAccelPlot::Axis{};
    axis.setAspectRatio(3.0);
    const QSignalSpy spy{&axis, &QAccelPlot::Axis::aspectRatioChanged};

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("aspectRatio must be positive and finite")});
    axis.setAspectRatio(ratio);

    QCOMPARE(axis.aspectRatio(), 3.0);
    QCOMPARE(spy.count(), 0);
}

void TestAspectLock::properties_notifyChanges()
{
    auto rig = LockRig{};
    const QSignalSpy axisSpy{rig.yAxis, &QAccelPlot::Axis::aspectAxisChanged};
    const QSignalSpy ratioSpy{rig.yAxis, &QAccelPlot::Axis::aspectRatioChanged};

    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setAspectRatio(2.0);
    rig.yAxis->setAspectRatio(2.0);

    QCOMPARE(rig.yAxis->aspectAxis(), rig.xAxis);
    QCOMPARE(axisSpy.count(), 1);
    QCOMPARE(ratioSpy.count(), 1);
}

void TestAspectLock::lockingWidensTheShorterRange()
{
    auto rig = LockRig{};
    QCOMPARE(rig.plot.plotRect().size(), QSizeF(400.0, 200.0));
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);

    rig.yAxis->setAspectAxis(rig.xAxis);

    // 40 px per unit on x, 20 on y: x is the one that has to widen, to 20 units around its center.
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 15.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::lockingToTheVerticalAxis_widensTheShorterRange()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 100.0);
    rig.yAxis->setViewportRange(0.0, 10.0);

    rig.xAxis->setAspectAxis(rig.yAxis);

    // 4 px per unit on x, 20 on y: y widens to 50 units around its center.
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 100.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), -20.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 30.0);
}

void TestAspectLock::aspectRatio_setsPixelsPerUnitRatio()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    rig.yAxis->setAspectRatio(2.0);

    // y keeps 20 px per unit, so x drops to 10 px per unit: 40 units around its center 5.
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 2.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -15.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 25.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::resize_keepsRatioAndVisibleRanges_data()
{
    QTest::addColumn<QSizeF>("size");
    QTest::newRow("wider") << QSizeF{800.0, 200.0};
    QTest::newRow("taller") << QSizeF{400.0, 600.0};
    QTest::newRow("smaller") << QSizeF{100.0, 150.0};
}

void TestAspectLock::resize_keepsRatioAndVisibleRanges()
{
    QFETCH(const QSizeF, size);
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    rig.plot.setSize(size);

    QCOMPARE(rig.plot.plotRect().size(), size);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QVERIFY(covers(rig.xAxis, 0.0, 20.0));
    QVERIFY(covers(rig.yAxis, 0.0, 10.0));
    QCOMPARE_NEAR(center(rig.xAxis), 10.0);
    QCOMPARE_NEAR(center(rig.yAxis), 5.0);
}

void TestAspectLock::sidePaddingChange_keepsRatioAndVisibleRanges()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    rig.plot.setRightPadding(150.0);

    QCOMPARE(rig.plot.plotRect(), QRectF(0.0, 0.0, 250.0, 200.0));
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QVERIFY(covers(rig.xAxis, 0.0, 20.0));
    QVERIFY(covers(rig.yAxis, 0.0, 10.0));
}

void TestAspectLock::viewportRanges_sameResultInEitherOrder()
{
    auto xFirst = LockRig{};
    xFirst.yAxis->setAspectAxis(xFirst.xAxis);
    xFirst.xAxis->setViewportRange(0.0, 10.0);
    xFirst.yAxis->setViewportRange(-50.0, 50.0);

    auto yFirst = LockRig{};
    yFirst.yAxis->setAspectAxis(yFirst.xAxis);
    yFirst.yAxis->setViewportRange(-50.0, 50.0);
    yFirst.xAxis->setViewportRange(0.0, 10.0);
    // A range set from code is widened once control returns to the event loop.
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(xFirst.xAxis->viewportMin(), yFirst.xAxis->viewportMin());
    QCOMPARE_NEAR(xFirst.xAxis->viewportMax(), yFirst.xAxis->viewportMax());
    QCOMPARE_NEAR(xFirst.yAxis->viewportMin(), yFirst.yAxis->viewportMin());
    QCOMPARE_NEAR(xFirst.yAxis->viewportMax(), yFirst.yAxis->viewportMax());
    // y needs 2 px per unit, so x shows 200 units around its center 5.
    QCOMPARE_NEAR(xFirst.xAxis->viewportMin(), -95.0);
    QCOMPARE_NEAR(xFirst.xAxis->viewportMax(), 105.0);
    QCOMPARE_NEAR(xFirst.yAxis->viewportMin(), -50.0);
    QCOMPARE_NEAR(xFirst.yAxis->viewportMax(), 50.0);
}

void TestAspectLock::widerRangeFromCode_widensTheOtherAxis()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    rig.yAxis->setViewportRange(0.0, 20.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -10.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 30.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 20.0);
}

void TestAspectLock::narrowingOneAxisFromCode_isWidenedBack()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    rig.xAxis->setViewportMax(10.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 15.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);

    rig.yAxis->setViewportMin(5.0);
    QCoreApplication::processEvents();

    // Now y needs only 5 units, so x returns to its own request, which y covers exactly.
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 5.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::separateMinAndMax_sameResultInEitherOrder_data()
{
    QTest::addColumn<bool>("minFirst");
    QTest::newRow("min first") << true;
    QTest::newRow("max first") << false;
}

void TestAspectLock::separateMinAndMax_sameResultInEitherOrder()
{
    QFETCH(const bool, minFirst);
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    // Either order passes through a range longer than the final one: [25, 10] or [0, 35].
    if (minFirst) {
        rig.yAxis->setViewportMin(25.0);
        rig.yAxis->setViewportMax(35.0);
    } else {
        rig.yAxis->setViewportMax(35.0);
        rig.yAxis->setViewportMin(25.0);
    }
    QCoreApplication::processEvents();

    // [25, 35] is as long as [0, 10], so x keeps its range.
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 25.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 35.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 20.0);
}

void TestAspectLock::movingMinAndMaxTogether_keepsTheOtherAxis()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};

    // Like the bindings viewportMin: c - 5 and viewportMax: c + 5 while c moves up and down.
    for (const auto c : {30.0, 55.0, 20.0, -10.0}) {
        rig.yAxis->setViewportMin(c - 5.0);
        rig.yAxis->setViewportMax(c + 5.0);
        QCoreApplication::processEvents();
    }

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 20.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), -15.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), -5.0);
}

void TestAspectLock::reversedRanges_keepTheirDirection()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(10.0, 0.0);
    rig.yAxis->setViewportRange(10.0, 0.0);

    rig.yAxis->setAspectAxis(rig.xAxis);

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 15.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), -5.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 10.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 0.0);

    rig.yAxis->setViewportRange(0.0, 20.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QVERIFY(rig.xAxis->viewportMin() > rig.xAxis->viewportMax());
    QVERIFY(rig.yAxis->viewportMin() < rig.yAxis->viewportMax());
}

void TestAspectLock::starGroup_locksEveryMemberToTheAnchor()
{
    auto rig = LockRig{};
    auto* y2Axis = rig.addAxis(&QAccelPlot::PlotView::setY2Axis);
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    y2Axis->setViewportRange(0.0, 40.0);

    rig.yAxis->setAspectAxis(rig.xAxis);
    y2Axis->setAspectAxis(rig.xAxis);
    y2Axis->setAspectRatio(0.5);

    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, y2Axis, rig.xAxis), 0.5);
    QVERIFY(covers(rig.xAxis, 0.0, 20.0));
    QVERIFY(covers(rig.yAxis, 0.0, 10.0));
    QVERIFY(covers(y2Axis, 0.0, 40.0));

    rig.yAxis->setViewportRange(-100.0, 100.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, y2Axis, rig.xAxis), 0.5);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), -100.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 100.0);
}

void TestAspectLock::invalidLinks_areIgnoredWithAWarning_data()
{
    QTest::addColumn<QString>("link");
    QTest::addColumn<QString>("warning");
    QTest::newRow("same orientation") << QStringLiteral("x2->x") << QStringLiteral("must be perpendicular");
    QTest::newRow("chain") << QStringLiteral("x2->y") << QStringLiteral("chains and cycles");
    QTest::newRow("cycle") << QStringLiteral("x->y") << QStringLiteral("chains and cycles");
    QTest::newRow("other plot") << QStringLiteral("other") << QStringLiteral("same PlotView");
}

void TestAspectLock::invalidLinks_areIgnoredWithAWarning()
{
    QFETCH(const QString, link);
    QFETCH(const QString, warning);
    auto rig = LockRig{};
    auto* x2Axis = rig.addAxis(&QAccelPlot::PlotView::setX2Axis);
    auto otherPlot = QAccelPlot::PlotView{};
    auto* otherX = new QAccelPlot::Axis{&otherPlot};
    otherPlot.setXAxis(otherX);
    otherPlot.setSize({400.0, 200.0});
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    x2Axis->setViewportRange(0.0, 10.0);
    otherX->setViewportRange(0.0, 10.0);
    if (link != QStringLiteral("other")) {
        rig.yAxis->setAspectAxis(rig.xAxis);
    }

    // Each axis of a rejected chain or cycle warns about its own link.
    const auto warnings = link == QStringLiteral("x2->x") || link == QStringLiteral("other") ? 1 : 2;
    for (auto i = 0; i < warnings; ++i) {
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression{warning});
    }
    if (link == QStringLiteral("x2->x")) {
        x2Axis->setAspectAxis(rig.xAxis);
    } else if (link == QStringLiteral("x2->y")) {
        x2Axis->setAspectAxis(rig.yAxis);
    } else if (link == QStringLiteral("x->y")) {
        rig.xAxis->setAspectAxis(rig.yAxis);
    } else {
        rig.yAxis->setAspectAxis(otherX);
    }
    rig.xAxis->setViewportRange(0.0, 40.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 40.0);
    if (link == QStringLiteral("x2->x")) {
        // The valid lock of y to x stays in effect.
        QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    } else {
        // A chain or cycle switches off every link in it.
        QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
        QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
    }
    QCOMPARE_NEAR(x2Axis->viewportMin(), 0.0);
    QCOMPARE_NEAR(x2Axis->viewportMax(), 10.0);
    QCOMPARE_NEAR(otherX->viewportMax(), 10.0);
}

void TestAspectLock::invalidLink_takesEffectOnceValid()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("chains and cycles")});
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("chains and cycles")});
    rig.xAxis->setAspectAxis(rig.yAxis);
    rig.yAxis->setViewportRange(0.0, 20.0);
    QCoreApplication::processEvents();
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 20.0);

    rig.xAxis->setAspectAxis(nullptr);

    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QVERIFY(covers(rig.xAxis, 0.0, 20.0));
    QVERIFY(covers(rig.yAxis, 0.0, 20.0));
}

void TestAspectLock::linkToAxisOfPlotDeclaredLater_warnsOnAttach()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    auto otherPlot = QAccelPlot::PlotView{};
    auto* otherX = new QAccelPlot::Axis{};
    otherX->setParent(&otherPlot);
    otherX->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(otherX);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("same PlotView")});
    otherPlot.setXAxis(otherX);
    otherPlot.setSize({400.0, 200.0});

    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(otherX->viewportMin(), 0.0);
    QCOMPARE_NEAR(otherX->viewportMax(), 10.0);
}

void TestAspectLock::rejectedLinkToAnAnchor_leavesItsLockActive()
{
    auto rig = LockRig{};
    auto* x2Axis = rig.addAxis(&QAccelPlot::PlotView::setX2Axis);
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.xAxis->setAspectAxis(rig.yAxis);

    // Only x2's own link warns; x is not an anchor of a chain, because the link to it is rejected.
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{QStringLiteral("must be perpendicular")});
    x2Axis->setAspectAxis(rig.xAxis);
    rig.yAxis->setViewportRange(0.0, 20.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(lockRatio(rig.plot, rig.xAxis, rig.yAxis), 1.0);
    QCOMPARE_NEAR(span(rig.xAxis), 40.0);
}

void TestAspectLock::lockDeclaredBeforeAttaching_takesEffectOnAttach()
{
    auto plot = QAccelPlot::PlotView{};
    plot.setPadding(0.0);
    plot.setSize({400.0, 200.0});
    auto* xAxis = new QAccelPlot::Axis{};
    auto* yAxis = new QAccelPlot::Axis{};
    xAxis->setParent(&plot);
    yAxis->setParent(&plot);
    xAxis->setLayoutSize(0.0);
    yAxis->setLayoutSize(0.0);
    xAxis->setViewportRange(0.0, 10.0);
    yAxis->setViewportRange(0.0, 10.0);
    yAxis->setAspectAxis(xAxis);

    // y only becomes vertical once attached, and x is attached after it.
    plot.setYAxis(yAxis);
    plot.setXAxis(xAxis);

    QCOMPARE_NEAR(lockRatio(plot, yAxis, xAxis), 1.0);
    QCOMPARE_NEAR(xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 15.0);
}

void TestAspectLock::emptyPlotArea_leavesRangesAlone()
{
    auto plot = QAccelPlot::PlotView{};
    plot.setPadding(0.0);
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    xAxis->setLayoutSize(0.0);
    yAxis->setLayoutSize(0.0);
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    xAxis->setViewportRange(0.0, 10.0);
    yAxis->setViewportRange(0.0, 20.0);

    yAxis->setAspectAxis(xAxis);
    yAxis->setViewportRange(0.0, 10.0);
    plot.setSize({400.0, 0.0});

    QCOMPARE_NEAR(xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(yAxis->viewportMax(), 10.0);

    plot.setSize({400.0, 200.0});

    QCOMPARE_NEAR(xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(xAxis->viewportMax(), 15.0);
}

void TestAspectLock::clearingAspectAxis_leavesRangesAsTheyAre()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    const auto xRange = QPointF{rig.xAxis->viewportMin(), rig.xAxis->viewportMax()};
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    rig.yAxis->setAspectAxis(nullptr);

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), xRange.x());
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), xRange.y());

    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.plot.setSize({200.0, 400.0});

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::contain_updatesEachViewportOnce()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    rig.plot.setSize({400.0, 400.0});

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 15.0);
}

void TestAspectLock::wheelOverAnchorAxis_zoomsTheGroupAroundItsCenters()
{
    auto rig = WheelRig{};
    rig.xAxis->setViewportRange(10.0, 10.0 + span(rig.xAxis));
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);
    const auto yCenter = center(rig.yAxis);

    wheel(rig.plot, overAxis(rig.xAxis, 0.0), kWheelStep);

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 10.0);
    QCOMPARE_NEAR(span(rig.xAxis), 0.9 * xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), 0.9 * ySpan);
    QCOMPARE_NEAR(center(rig.yAxis), yCenter);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::wheelOverLockedAxis_zoomsTheAnchorAroundItsCenter()
{
    auto rig = WheelRig{};
    const auto yMax = rig.yAxis->viewportMax();
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);
    const auto xCenter = center(rig.xAxis);

    wheel(rig.plot, overAxis(rig.yAxis, 0.0), -kWheelStep);

    QCOMPARE_NEAR(rig.yAxis->viewportMax(), yMax);
    QCOMPARE_NEAR(span(rig.yAxis), ySpan / 0.9);
    QCOMPARE_NEAR(span(rig.xAxis), xSpan / 0.9);
    QCOMPARE_NEAR(center(rig.xAxis), xCenter);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::wheelOverAxis_usesThatAxisZoomScaleFactor()
{
    auto rig = WheelRig{};
    rig.xAxis->setZoomScaleFactor(0.9);
    rig.yAxis->setZoomScaleFactor(0.5);
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);

    wheel(rig.plot, overAxis(rig.yAxis, 0.5), kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), 0.5 * xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), 0.5 * ySpan);

    wheel(rig.plot, overAxis(rig.xAxis, 0.5), kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), 0.45 * xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), 0.45 * ySpan);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::wheelInPlotArea_zoomsEachAxisAroundTheCursor()
{
    auto rig = WheelRig{};
    const auto rect = rig.plot.plotRect();
    const auto cursor = QPointF{rect.x() + rect.width() * 0.25, rect.y() + rect.height() * 0.75};
    const auto xUnderCursor = rig.plot.pixelToDataX(cursor.x());
    const auto yUnderCursor = rig.plot.pixelToDataY(cursor.y());
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);

    wheel(rig.plot, cursor, kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), 0.9 * xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), 0.9 * ySpan);
    QCOMPARE_NEAR(rig.plot.pixelToDataX(cursor.x()), xUnderCursor);
    QCOMPARE_NEAR(rig.plot.pixelToDataY(cursor.y()), yUnderCursor);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::wheelInPlotArea_usesTheAnchorZoomScaleFactor()
{
    auto rig = WheelRig{};
    rig.xAxis->setZoomScaleFactor(0.8);
    rig.yAxis->setZoomScaleFactor(0.5);
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);

    for (auto step = 0; step < 3; ++step) {
        wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);
    }

    QCOMPARE_NEAR(span(rig.xAxis), 0.512 * xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), 0.512 * ySpan);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::wheelInPlotArea_zoomsAxesOutsideTheGroupByTheirOwnFactor()
{
    auto rig = WheelRig{};
    auto* x2Axis = rig.addAxis(&QAccelPlot::PlotView::setX2Axis);
    x2Axis->setViewportRange(0.0, 100.0);
    x2Axis->setZoomScaleFactor(0.5);
    rig.xAxis->setZoomScaleFactor(0.8);
    const auto xSpan = span(rig.xAxis);

    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), 0.8 * xSpan);
    QCOMPARE_NEAR(span(x2Axis), 50.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::wheelOverStarGroup_keepsEveryRatio()
{
    auto rig = WheelRig{};
    auto* y2Axis = rig.addAxis(&QAccelPlot::PlotView::setY2Axis);
    y2Axis->setLayoutSize(40.0);
    y2Axis->setAspectRatio(0.5);
    y2Axis->setAspectAxis(rig.xAxis);
    rig.xAxis->setViewportRange(0.0, rig.plot.plotRect().width() / 10.0);
    rig.yAxis->setViewportRange(0.0, rig.plot.plotRect().height() / 10.0);
    y2Axis->setViewportRange(0.0, rig.plot.plotRect().height() / 5.0);
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);
    const auto y2Span = span(y2Axis);
    const auto yCenter = center(rig.yAxis);

    wheel(rig.plot, overAxis(y2Axis, 0.25), kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), 0.9 * xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), 0.9 * ySpan);
    QCOMPARE_NEAR(span(y2Axis), 0.9 * y2Span);
    QCOMPARE_NEAR(center(rig.yAxis), yCenter);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, y2Axis, rig.xAxis), 0.5);
}

void TestAspectLock::wheel_updatesEachViewportOnce()
{
    auto rig = WheelRig{};
    auto* y2Axis = rig.addAxis(&QAccelPlot::PlotView::setY2Axis);
    y2Axis->setAspectAxis(rig.xAxis);
    y2Axis->setViewportRange(0.0, rig.plot.plotRect().height() / 10.0);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy y2Spy{y2Axis, &QAccelPlot::Axis::rangeChanged};

    wheel(rig.plot, overAxis(rig.yAxis, 0.25), kWheelStep);

    QCOMPARE(xSpy.count(), 1);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE(y2Spy.count(), 1);

    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);

    QCOMPARE(xSpy.count(), 2);
    QCOMPARE(ySpy.count(), 2);
    QCOMPARE(y2Spy.count(), 2);
}

void TestAspectLock::pan_staysIndependent()
{
    auto rig = WheelRig{};
    const auto rect = rig.plot.plotRect();
    const auto yMin = rig.yAxis->viewportMin();
    const auto yMax = rig.yAxis->viewportMax();
    const auto xSpan = span(rig.xAxis);

    drag(rig.plot, rect.center(), rect.center() + QPointF{50.0, 0.0});

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(span(rig.xAxis), xSpan);
    QCOMPARE(rig.yAxis->viewportMin(), yMin);
    QCOMPARE(rig.yAxis->viewportMax(), yMax);
}

void TestAspectLock::zoomToRect_containsTheMismatchedRectangle()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    // The top-left 100 x 100 px square selects x 0..5 and y 5..10; at 400 x 200 px the x range has to double.
    QVERIFY(rig.plot.zoomToRect(QRectF{0.0, 0.0, 100.0, 100.0}));

    QCOMPARE(xSpy.count(), 1);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -2.5);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 7.5);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 5.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::rescaleAllAxes_fitsTheDataAndKeepsTheRatio()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(100.0, 140.0);
    rig.yAxis->setViewportRange(100.0, 120.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setDataRange(0.0, 10.0);
    rig.yAxis->setDataRange(0.0, 10.0);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    rig.plot.rescaleAllAxes();

    QCOMPARE(xSpy.count(), 1);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 15.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::doubleClick_fitsTheDataAndKeepsTheRatio()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(100.0, 140.0);
    rig.yAxis->setViewportRange(100.0, 120.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setDataRange(0.0, 10.0);
    rig.yAxis->setDataRange(0.0, 10.0);

    const auto pos = rig.plot.plotRect().center();
    auto doubleClick = QMouseEvent{QEvent::MouseButtonDblClick, pos, pos, pos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    rig.plot.mouseDoubleClickEvent(&doubleClick);

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -5.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 15.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::rescaleAllAxes_keepsReversedDirection()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(140.0, 100.0);
    rig.yAxis->setViewportRange(120.0, 100.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setDataRange(0.0, 10.0);
    rig.yAxis->setDataRange(0.0, 10.0);

    rig.plot.rescaleAllAxes();

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 15.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), -5.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 10.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 0.0);
}

void TestAspectLock::rescaleToData_ofOneLockedAxis_updatesEachViewportOnce()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setDataRange(4.0, 6.0);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    // The data fits in y 4..6, but x keeps 20 units, so contain widens y back to 10 units around 5.
    rig.yAxis->rescaleToData();

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);

    rig.yAxis->setDataRange(-10.0, 30.0);
    rig.yAxis->rescaleToData();

    QCOMPARE(xSpy.count(), 1);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), -10.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 30.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -30.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 50.0);
}

void TestAspectLock::autoRescale_onOneLockedAxis_zoomsTheOtherAsDataGrows()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setDataRange(0.0, 10.0);
    rig.yAxis->setAutoRescale(true);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    rig.yAxis->setDataRange(0.0, 40.0);

    QCOMPARE(xSpy.count(), 1);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 40.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -30.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 50.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::autoRescale_withNarrowerData_keepsTheView()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setDataRange(0.0, 10.0);
    rig.yAxis->setAutoRescale(true);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    // The data fits in y 4..6, but contain widens it to the 10 units x needs, around 5: the view does not change.
    rig.yAxis->setDataRange(4.0, 6.0);

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
}

void TestAspectLock::logScale_suspendsTheLockWithOneWarning_data()
{
    QTest::addColumn<bool>("anchor");
    QTest::addColumn<bool>("keyL");
    QTest::newRow("anchor") << true << false;
    QTest::newRow("locked") << false << false;
    QTest::newRow("anchor, L key") << true << true;
    QTest::newRow("locked, L key") << false << true;
}

void TestAspectLock::logScale_suspendsTheLockWithOneWarning()
{
    QFETCH(const bool, anchor);
    QFETCH(const bool, keyL);
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(1.0, 21.0);
    rig.yAxis->setViewportRange(1.0, 11.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    auto* logAxis = anchor ? rig.xAxis : rig.yAxis;
    auto* otherAxis = anchor ? rig.yAxis : rig.xAxis;
    const auto warnings = LogScaleWarnings{};

    toggleLogScale(logAxis, keyL);

    QVERIFY(logAxis->logScale());
    QCOMPARE(warnings.count(), 1);

    // Neither a range set from code nor a resize is contained, and staying suspended warns no more.
    rig.xAxis->setViewportRange(1.0, 100.0);
    rig.plot.setSize({400.0, 400.0});
    toggleLogScale(otherAxis, keyL);
    toggleLogScale(logAxis, keyL);

    QVERIFY(otherAxis->logScale());
    QCOMPARE(warnings.count(), 1);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 1.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 100.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 1.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 11.0);
}

void TestAspectLock::linearAgain_appliesContain_data()
{
    logScale_suspendsTheLockWithOneWarning_data();
}

void TestAspectLock::linearAgain_appliesContain()
{
    QFETCH(const bool, anchor);
    QFETCH(const bool, keyL);
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(1.0, 21.0);
    rig.yAxis->setViewportRange(1.0, 11.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    auto* logAxis = anchor ? rig.xAxis : rig.yAxis;
    const auto warnings = LogScaleWarnings{};
    toggleLogScale(logAxis, keyL);
    rig.xAxis->setViewportRange(1.0, 100.0);

    toggleLogScale(logAxis, keyL);

    QVERIFY(!logAxis->logScale());
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    QVERIFY(covers(rig.xAxis, 1.0, 100.0));
    QVERIFY(covers(rig.yAxis, 1.0, 11.0));

    // The ratio holds again, and the next change into log scale warns again.
    rig.plot.setSize({400.0, 400.0});
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
    toggleLogScale(logAxis, keyL);
    QCOMPARE(warnings.count(), 2);
}

void TestAspectLock::wheelOverLockedAxis_withoutZoomOnPartner_changesNeither()
{
    auto rig = WheelRig{};
    rig.xAxis->setInteractions(QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Rescale);
    const auto xMin = rig.xAxis->viewportMin();
    const auto xMax = rig.xAxis->viewportMax();
    const auto yMin = rig.yAxis->viewportMin();
    const auto yMax = rig.yAxis->viewportMax();

    QVERIFY(!wheel(rig.plot, overAxis(rig.yAxis, 0.5), -kWheelStep));
    QVERIFY(!wheel(rig.plot, overAxis(rig.xAxis, 0.5), -kWheelStep));

    QCOMPARE(rig.xAxis->viewportMin(), xMin);
    QCOMPARE(rig.xAxis->viewportMax(), xMax);
    QCOMPARE(rig.yAxis->viewportMin(), yMin);
    QCOMPARE(rig.yAxis->viewportMax(), yMax);
}

void TestAspectLock::wheelInPlotArea_withoutZoomOnPartner_zoomsOnlyOtherAxes()
{
    auto rig = WheelRig{};
    auto* x2Axis = rig.addAxis(&QAccelPlot::PlotView::setX2Axis);
    x2Axis->setViewportRange(0.0, 10.0);
    rig.xAxis->setInteractions(QAccelPlot::Interaction::Pan);
    const auto xMin = rig.xAxis->viewportMin();
    const auto xMax = rig.xAxis->viewportMax();
    const auto yMin = rig.yAxis->viewportMin();
    const auto yMax = rig.yAxis->viewportMax();

    wheel(rig.plot, rig.plot.plotRect().center(), -kWheelStep);

    QCOMPARE(rig.xAxis->viewportMin(), xMin);
    QCOMPARE(rig.xAxis->viewportMax(), xMax);
    QCOMPARE(rig.yAxis->viewportMin(), yMin);
    QCOMPARE(rig.yAxis->viewportMax(), yMax);
    QCOMPARE_NEAR(span(x2Axis), 10.0 / 0.9);
}

void TestAspectLock::wheel_withZoomOnEveryMember_zoomsTheGroupAndKeepsTheRatio()
{
    auto rig = WheelRig{};
    rig.xAxis->setInteractions(QAccelPlot::Interaction::Zoom);
    rig.yAxis->setInteractions(QAccelPlot::Interaction::Zoom);
    const auto xSpan = span(rig.xAxis);
    const auto ySpan = span(rig.yAxis);

    wheel(rig.plot, overAxis(rig.yAxis, 0.5), -kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), xSpan / 0.9);
    QCOMPARE_NEAR(span(rig.yAxis), ySpan / 0.9);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);

    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);

    QCOMPARE_NEAR(span(rig.xAxis), xSpan);
    QCOMPARE_NEAR(span(rig.yAxis), ySpan);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::rectangleZoom_skipsGroupWithoutZoomOnAMember()
{
    auto rig = LockRig{};
    rig.plot.rectangleZoom()->setEnabled(true);
    rig.xAxis->setViewportRange(0.0, 40.0);
    rig.yAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setInteractions(QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Rescale);
    // With no other axis that may zoom, nothing zooms.
    QVERIFY(!rig.plot.zoomToRect(QRectF{0.0, 0.0, 100.0, 100.0}));

    auto* x2Axis = rig.addAxis(&QAccelPlot::PlotView::setX2Axis);
    x2Axis->setViewportRange(0.0, 40.0);

    // Only x2Axis zooms, so a selection 2 px high meets the minimum size: no vertical axis zooms.
    QVERIFY(rig.plot.zoomToRect(QRectF{100.0, 50.0, 100.0, 2.0}));
    QCOMPARE_NEAR(x2Axis->viewportMin(), 10.0);
    QCOMPARE_NEAR(x2Axis->viewportMax(), 20.0);

    // The selection spans the full plot area height, which no axis zooms.
    const auto from = QPointF{200.0, 50.0};
    const auto to = QPointF{300.0, 52.0};
    auto press = QMouseEvent{QEvent::MouseButtonPress, from, from, from, Qt::LeftButton, Qt::LeftButton, Qt::ControlModifier};
    rig.plot.mousePressEvent(&press);
    auto move = QMouseEvent{QEvent::MouseMove, to, to, to, Qt::NoButton, Qt::LeftButton, Qt::ControlModifier};
    rig.plot.mouseMoveEvent(&move);
    QCOMPARE(rig.plot.rectangleZoom()->selectionRect(), QRectF(200.0, 0.0, 100.0, 200.0));
    auto release = QMouseEvent{QEvent::MouseButtonRelease, to, to, to, Qt::LeftButton, Qt::NoButton, Qt::ControlModifier};
    rig.plot.mouseReleaseEvent(&release);

    QCOMPARE_NEAR(x2Axis->viewportMin(), 15.0);
    QCOMPARE_NEAR(x2Axis->viewportMax(), 17.5);
    QCOMPARE(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE(rig.xAxis->viewportMax(), 40.0);
    QCOMPARE(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE(rig.yAxis->viewportMax(), 20.0);
}

void TestAspectLock::doubleClick_rescalesAllowedAxisAndWidensItsPartner()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(100.0, 104.0);
    rig.yAxis->setViewportRange(100.0, 102.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setDataRange(0.0, 10.0);
    rig.yAxis->setDataRange(0.0, 10.0);
    rig.xAxis->setInteractions(QAccelPlot::Interaction::Pan | QAccelPlot::Interaction::Zoom);
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};

    const auto pos = rig.plot.plotRect().center();
    auto doubleClick = QMouseEvent{QEvent::MouseButtonDblClick, pos, pos, pos, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    rig.plot.mouseDoubleClickEvent(&doubleClick);

    // y fits its data; x keeps its center 102 and widens to the 20 units the ratio needs at 400 x 200 px.
    QCOMPARE(xSpy.count(), 1);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 10.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 92.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 112.0);
}

void TestAspectLock::pan_withoutPanOnPartner_movesOnlyTheAllowedAxis()
{
    auto rig = WheelRig{};
    rig.xAxis->setInteractions(QAccelPlot::Interaction::Zoom | QAccelPlot::Interaction::Rescale);
    const auto rect = rig.plot.plotRect();
    const auto xMin = rig.xAxis->viewportMin();
    const auto xMax = rig.xAxis->viewportMax();
    const auto ySpan = span(rig.yAxis);

    drag(rig.plot, rect.center(), rect.center() + QPointF{50.0, 50.0});

    QCOMPARE(rig.xAxis->viewportMin(), xMin);
    QCOMPARE(rig.xAxis->viewportMax(), xMax);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 5.0);
    QCOMPARE_NEAR(span(rig.yAxis), ySpan);
}

void TestAspectLock::hidingAndShowing_keepsTheViewportRanges_data()
{
    QTest::addColumn<bool>("hidePage");
    QTest::addColumn<bool>("hideYAxis");
    QTest::newRow("plot") << false << false;
    QTest::newRow("page") << true << false;
    QTest::newRow("page of a plot with a hidden axis") << true << true;
}

void TestAspectLock::hidingAndShowing_keepsTheViewportRanges()
{
    QFETCH(const bool, hidePage);
    QFETCH(const bool, hideYAxis);
    auto rig = PageRig{};
    rig.yAxis->setVisible(!hideYAxis);
    QCoreApplication::processEvents();
    const auto plotRect = rig.plot.plotRect();
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};
    auto& hidden = hidePage ? rig.page : rig.plot;

    for (auto i = 0; i < 3; ++i) {
        hidden.setVisible(false);
        QCoreApplication::processEvents();
        hidden.setVisible(true);
        QCoreApplication::processEvents();
    }

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 0);
    QCOMPARE(rig.plot.plotRect(), plotRect);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::firstShow_matchesAPlotVisibleFromTheStart_data()
{
    QTest::addColumn<bool>("xAxisVisible");
    QTest::addColumn<bool>("yAxisVisible");
    QTest::newRow("both axes") << true << true;
    QTest::newRow("hidden x axis") << false << true;
    QTest::newRow("hidden y axis") << true << false;
}

void TestAspectLock::firstShow_matchesAPlotVisibleFromTheStart()
{
    QFETCH(const bool, xAxisVisible);
    QFETCH(const bool, yAxisVisible);
    const auto fill = [xAxisVisible, yAxisVisible](QAccelPlot::PlotView& plot) {
        auto* xAxis = new QAccelPlot::Axis{&plot};
        auto* yAxis = new QAccelPlot::Axis{&plot};
        xAxis->setVisible(xAxisVisible);
        yAxis->setVisible(yAxisVisible);
        xAxis->setViewportRange(0.0, 10.0);
        yAxis->setViewportRange(0.0, 10.0);
        yAxis->setAspectAxis(xAxis);
        plot.setXAxis(xAxis);
        plot.setYAxis(yAxis);
        plot.setSize({600.0, 400.0});
        QCoreApplication::processEvents();
    };
    auto expected = QAccelPlot::PlotView{};
    fill(expected);
    auto root = QQuickItem{};
    auto page = QQuickItem{&root};
    page.setVisible(false);
    auto plot = QAccelPlot::PlotView{&page};
    fill(plot);

    page.setVisible(true);

    QCOMPARE(plot.plotRect(), expected.plotRect());
    QCOMPARE_NEAR(lockRatio(plot, plot.yAxis(), plot.xAxis()), 1.0);
    QCOMPARE_NEAR(plot.xAxis()->viewportMin(), expected.xAxis()->viewportMin());
    QCOMPARE_NEAR(plot.xAxis()->viewportMax(), expected.xAxis()->viewportMax());
    QCOMPARE_NEAR(plot.yAxis()->viewportMin(), expected.yAxis()->viewportMin());
    QCOMPARE_NEAR(plot.yAxis()->viewportMax(), expected.yAxis()->viewportMax());
}

void TestAspectLock::viewportRangesSetWhileHidden_areWidenedOnShow()
{
    auto rig = PageRig{};
    rig.page.setVisible(false);

    rig.xAxis->setViewportRange(2.0, 4.0);
    rig.yAxis->setViewportRange(2.0, 4.0);
    QCoreApplication::processEvents();

    QCOMPARE(rig.xAxis->viewportMin(), 2.0);
    QCOMPARE(rig.xAxis->viewportMax(), 4.0);
    QCOMPARE(rig.yAxis->viewportMin(), 2.0);
    QCOMPARE(rig.yAxis->viewportMax(), 4.0);

    rig.page.setVisible(true);

    // The plot area is 360 x 160 pixels.
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.75);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 5.25);
    QCOMPARE(rig.yAxis->viewportMin(), 2.0);
    QCOMPARE(rig.yAxis->viewportMax(), 4.0);
}

void TestAspectLock::viewportRangesSetWhileHidden_stayInsideTheLimits()
{
    auto rig = PageRig{};
    rig.xAxis->limits()->setLowerBound(0.0);
    rig.xAxis->limits()->setUpperBound(36.0);
    rig.page.setVisible(false);

    rig.xAxis->setViewportRange(-100.0, 100.0);
    QCoreApplication::processEvents();

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 36.0);

    rig.page.setVisible(true);

    QCOMPARE_NEAR(rig.xAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 36.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
}

void TestAspectLock::resizeWhileHidden_isContainedOnShow()
{
    auto rig = PageRig{};
    QCoreApplication::processEvents();
    const QSignalSpy xSpy{rig.xAxis, &QAccelPlot::Axis::rangeChanged};
    const QSignalSpy ySpy{rig.yAxis, &QAccelPlot::Axis::rangeChanged};
    rig.page.setVisible(false);

    rig.plot.setSize({200.0, 200.0});
    rig.plot.setSize({400.0, 360.0});
    QCoreApplication::processEvents();

    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 0);

    rig.page.setVisible(true);

    // Only the last size counts: the plot area is 360 x 320 pixels.
    QCOMPARE(xSpy.count(), 0);
    QCOMPARE(ySpy.count(), 1);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), -8.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 24.0);
}

void TestAspectLock::hidingAnAxis_keepsRatioOnTheLargerPlotArea_data()
{
    QTest::addColumn<bool>("pageHidden");
    QTest::newRow("visible plot") << false;
    QTest::newRow("hidden plot, shown afterwards") << true;
}

void TestAspectLock::hidingAnAxis_keepsRatioOnTheLargerPlotArea()
{
    QFETCH(const bool, pageHidden);
    auto rig = PageRig{};
    QCOMPARE(rig.plot.plotRect().size(), QSizeF(360.0, 160.0));
    rig.page.setVisible(!pageHidden);

    rig.yAxis->setVisible(false);
    rig.page.setVisible(true);

    QCOMPARE(rig.plot.plotRect().size(), QSizeF(400.0, 160.0));
    QCOMPARE_NEAR(rig.xAxis->viewportMin(), -2.0);
    QCOMPARE_NEAR(rig.xAxis->viewportMax(), 38.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMin(), 0.0);
    QCOMPARE_NEAR(rig.yAxis->viewportMax(), 16.0);
}

void TestAspectLock::resizingBack_restoresTheView_data()
{
    QTest::addColumn<QSizeF>("size");
    QTest::addColumn<bool>("reversed");
    QTest::newRow("narrower") << QSizeF{200.0, 200.0} << false;
    QTest::newRow("collapsed") << QSizeF{20.0, 200.0} << false;
    QTest::newRow("empty") << QSizeF{0.0, 200.0} << false;
    QTest::newRow("taller") << QSizeF{400.0, 600.0} << false;
    QTest::newRow("narrower, reversed x axis") << QSizeF{200.0, 200.0} << true;
}

void TestAspectLock::resizingBack_restoresTheView()
{
    QFETCH(const QSizeF, size);
    QFETCH(const bool, reversed);
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(reversed ? 10.0 : 0.0, reversed ? 0.0 : 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    for (auto i = 0; i < 4; ++i) {
        rig.plot.setSize(size);
        QCoreApplication::processEvents();
        rig.plot.setSize({400.0, 200.0});
        QCoreApplication::processEvents();
    }

    COMPARE_VIEWPORT(rig.xAxis, reversed ? 15.0 : -5.0, reversed ? -5.0 : 15.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);

    // A square plot area needs no widening.
    rig.plot.setSize({200.0, 200.0});

    COMPARE_VIEWPORT(rig.xAxis, reversed ? 10.0 : 0.0, reversed ? 0.0 : 10.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::changingTheRatioBack_restoresTheView()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    for (const auto ratio : {3.0, 0.25, 1.0}) {
        rig.yAxis->setAspectRatio(ratio);
        QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), ratio);
    }

    COMPARE_VIEWPORT(rig.xAxis, -5.0, 15.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::togglingAnAxisBack_restoresTheView()
{
    auto rig = WheelRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    QCoreApplication::processEvents();
    QCOMPARE(rig.plot.plotRect().size(), QSizeF(360.0, 160.0));

    for (auto i = 0; i < 3; ++i) {
        for (auto* axis : {rig.xAxis, rig.yAxis}) {
            axis->setVisible(false);
            axis->setVisible(true);
        }
    }

    COMPARE_VIEWPORT(rig.xAxis, -6.25, 16.25);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::panBetweenResizes_movesTheRestoredView()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    // Each drag moves x down by 1 unit while the plot area is 200 x 200 pixels.
    for (const auto xMin : {-1.0, -2.0, -3.0}) {
        rig.plot.setSize({200.0, 200.0});
        drag(rig.plot, {100.0, 100.0}, {120.0, 100.0});
        COMPARE_VIEWPORT(rig.xAxis, xMin, xMin + 10.0);

        rig.plot.setSize({400.0, 200.0});

        COMPARE_VIEWPORT(rig.xAxis, xMin - 5.0, xMin + 15.0);
        COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
    }
}

void TestAspectLock::wheelZoomBetweenResizes_scalesTheRestoredView()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    // y now covers 20 units, of which it requested the middle 10.
    rig.plot.setSize({100.0, 200.0});
    COMPARE_VIEWPORT(rig.yAxis, -5.0, 15.0);

    wheel(rig.plot, {25.0, 100.0}, kWheelStep);

    // The data point (2.5, 5) under the cursor stays put.
    COMPARE_VIEWPORT(rig.xAxis, 0.25, 9.25);
    COMPARE_VIEWPORT(rig.yAxis, -4.0, 14.0);

    rig.plot.setSize({200.0, 200.0});

    COMPARE_VIEWPORT(rig.xAxis, 0.25, 9.25);
    COMPARE_VIEWPORT(rig.yAxis, 0.5, 9.5);
}

void TestAspectLock::wheelZoomOfAWidenedView_isKeptByResizes()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    wheel(rig.plot, {100.0, 100.0}, kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, -4.5, 13.5);
    COMPARE_VIEWPORT(rig.yAxis, 0.5, 9.5);
    rig.plot.setSize({200.0, 200.0});
    rig.plot.setSize({400.0, 200.0});

    COMPARE_VIEWPORT(rig.xAxis, -4.5, 13.5);
    COMPARE_VIEWPORT(rig.yAxis, 0.5, 9.5);
}

void TestAspectLock::rectangleZoom_isTheRequestOfLaterResizes()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    // The top-left 100 x 100 px square selects x 0..5 and y 5..10.
    QVERIFY(rig.plot.zoomToRect(QRectF{0.0, 0.0, 100.0, 100.0}));
    COMPARE_VIEWPORT(rig.xAxis, -2.5, 7.5);
    rig.plot.setSize({200.0, 200.0});

    COMPARE_VIEWPORT(rig.xAxis, 0.0, 5.0);
    COMPARE_VIEWPORT(rig.yAxis, 5.0, 10.0);
}

void TestAspectLock::autoRescaleBetweenResizes_restoresTheView()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.xAxis->setAutoRescale(true);

    for (const auto newest : {11.0, 12.0, 13.0}) {
        rig.plot.setSize({100.0, 200.0});
        rig.xAxis->setDataRange(0.0, newest);
        rig.plot.setSize({400.0, 200.0});
    }

    // x fits its data in 0..13 and widens to twice the 10 units that y requests.
    COMPARE_VIEWPORT(rig.xAxis, -3.5, 16.5);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::narrowerDataAfterASpike_restoresTheOtherAxis()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 20.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setAutoRescale(true);

    rig.yAxis->setDataRange(0.0, 40.0);
    COMPARE_VIEWPORT(rig.xAxis, -30.0, 50.0);
    rig.yAxis->setDataRange(0.0, 10.0);

    COMPARE_VIEWPORT(rig.xAxis, 0.0, 20.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::oneBoundFromCode_keepsTheOtherRequestedBound()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    COMPARE_VIEWPORT(rig.xAxis, -5.0, 15.0);

    // Like viewportMin: 0 with viewportMax bound to the newest value.
    for (const auto newest : {12.0, 14.0, 16.0}) {
        rig.xAxis->setViewportMax(newest);
        QCoreApplication::processEvents();
    }

    // The request is 0..16, widened around its center 8.
    COMPARE_VIEWPORT(rig.xAxis, -2.0, 18.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::oneBoundFromCode_keepsTheDirection_data()
{
    QTest::addColumn<bool>("maxBound");
    QTest::addColumn<bool>("reversed");
    QTest::newRow("max") << true << false;
    QTest::newRow("min") << false << false;
    QTest::newRow("max, reversed") << true << true;
    QTest::newRow("min, reversed") << false << true;
}

void TestAspectLock::oneBoundFromCode_keepsTheDirection()
{
    QFETCH(const bool, maxBound);
    QFETCH(const bool, reversed);
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(reversed ? 10.0 : 0.0, reversed ? 0.0 : 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    // x shows 5 units past each requested bound; the new bound lies there, 2 units from the visible one.
    if (maxBound) {
        rig.xAxis->setViewportMax(rig.xAxis->viewportMin() + (reversed ? -2.0 : 2.0));
    } else {
        rig.xAxis->setViewportMin(rig.xAxis->viewportMax() + (reversed ? 2.0 : -2.0));
    }
    const auto requestedCenter = center(rig.xAxis);
    QCoreApplication::processEvents();

    QCOMPARE(rig.xAxis->viewportMin() > rig.xAxis->viewportMax(), reversed);
    QCOMPARE_NEAR(center(rig.xAxis), requestedCenter);
    QCOMPARE_NEAR(span(rig.xAxis), 20.0);
}

void TestAspectLock::linkedPlots_restoreTheirViews()
{
    auto first = LockRig{};
    auto second = LockRig{};
    for (auto* rig : {&first, &second}) {
        rig->xAxis->setViewportRange(0.0, 10.0);
        rig->yAxis->setViewportRange(0.0, 10.0);
        rig->yAxis->setAspectAxis(rig->xAxis);
        QCoreApplication::processEvents();
    }
    const auto follow = [](const QAccelPlot::Axis* source, QAccelPlot::Axis* target) {
        connect(
            source, &QAccelPlot::Axis::rangeChanged, target, [source, target]() { target->setViewportRange(source->viewportMin(), source->viewportMax()); });
    };
    follow(first.xAxis, second.xAxis);
    follow(second.xAxis, first.xAxis);

    for (auto i = 0; i < 3; ++i) {
        for (const auto& size : {QSizeF{200.0, 200.0}, QSizeF{400.0, 200.0}}) {
            first.plot.setSize(size);
            second.plot.setSize(size);
            QCoreApplication::processEvents();
        }
    }

    for (const auto* rig : {&first, &second}) {
        COMPARE_VIEWPORT(rig->xAxis, -5.0, 15.0);
        COMPARE_VIEWPORT(rig->yAxis, 0.0, 10.0);
    }
}

void TestAspectLock::viewportRangesSetWhileHidden_areWidenedForTheFinalSize()
{
    auto rig = PageRig{};
    QCoreApplication::processEvents();
    rig.page.setVisible(false);
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    QCoreApplication::processEvents();

    // A StackLayout gives a page its size only after showing it: here a plot area of 160 x 160 pixels.
    rig.page.setVisible(true);
    rig.plot.setSize({200.0, 200.0});

    COMPARE_VIEWPORT(rig.xAxis, 0.0, 10.0);
    COMPARE_VIEWPORT(rig.yAxis, 0.0, 10.0);
}

void TestAspectLock::lockingAgain_startsFromTheVisibleRanges()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    COMPARE_VIEWPORT(rig.xAxis, -5.0, 15.0);

    rig.yAxis->setAspectAxis(nullptr);
    rig.plot.setSize({200.0, 200.0});
    rig.yAxis->setAspectAxis(rig.xAxis);

    COMPARE_VIEWPORT(rig.xAxis, -5.0, 15.0);
    COMPARE_VIEWPORT(rig.yAxis, -5.0, 15.0);
}

void TestAspectLock::rangeCorrectedForLogScale_isKeptByResizes()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(1.0, 21.0);
    rig.yAxis->setViewportRange(-5.0, 5.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    rig.yAxis->setLogScale(true);
    QCoreApplication::processEvents();
    QVERIFY(rig.yAxis->viewportMin() > 0.0);
    const auto correctedCenter = center(rig.yAxis);

    rig.plot.setSize({200.0, 200.0});
    rig.yAxis->setLogScale(false);
    rig.plot.setSize({400.0, 200.0});
    rig.plot.setSize({200.0, 100.0});
    QCoreApplication::processEvents();

    // x requests 20 units, so y widens to 10 around the center of its corrected range.
    QCOMPARE_NEAR(center(rig.yAxis), correctedCenter);
    QCOMPARE_NEAR(span(rig.yAxis), 10.0);
    COMPARE_VIEWPORT(rig.xAxis, 1.0, 21.0);
}

void TestAspectLock::wheelZoomFarFromZero_widensAroundTheCenter()
{
    // Coordinates in meters, as of a map projection: rounding is large next to the span.
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(500000.0, 500020.0);
    rig.yAxis->setViewportRange(5000000.0, 5000010.0);
    rig.yAxis->setAspectAxis(rig.xAxis);

    for (auto i = 1; i <= 20; ++i) {
        // Not round, so that both the zoom and contain round.
        wheel(rig.plot, {400.0 * std::fmod(0.618 * i, 1.0), 200.0 * std::fmod(0.377 * i, 1.0)}, kWheelStep);
        const auto yCenter = center(rig.yAxis);
        const auto ySpan = span(rig.yAxis);

        rig.plot.setSize({200.0, 200.0});
        QVERIFY(std::abs(center(rig.yAxis) - yCenter) < 1e-3 * ySpan);
        QVERIFY(std::abs(span(rig.yAxis) - 2.0 * ySpan) < 1e-3 * ySpan);

        rig.plot.setSize({300.0, 200.0});
        rig.plot.setSize({400.0, 200.0});
    }
}

void TestAspectLock::attachingAnAxisAgain_startsFromTheVisibleRange()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    COMPARE_VIEWPORT(rig.xAxis, -5.0, 15.0);

    rig.plot.setXAxis(nullptr);
    rig.xAxis->setViewportMax(13.0);
    rig.plot.setXAxis(rig.xAxis);
    QCoreApplication::processEvents();

    // x showed -5..13 while detached and widens to 20 units around its center 4.
    COMPARE_VIEWPORT(rig.xAxis, -6.0, 14.0);
}

void TestAspectLock::rangeWrittenByAHandlerDuringAResize_isNotShownLater()
{
    auto rig = LockRig{};
    rig.xAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setViewportRange(0.0, 10.0);
    rig.yAxis->setAspectAxis(rig.xAxis);
    QCoreApplication::processEvents();
    // The resize sets both ranges at once: y first, then x.
    const auto connection = connect(rig.yAxis, &QAccelPlot::Axis::rangeChanged, rig.xAxis, [&rig]() { rig.xAxis->setViewportRange(100.0, 200.0); });

    rig.plot.setSize({200.0, 400.0});
    COMPARE_VIEWPORT(rig.yAxis, -5.0, 15.0);
    COMPARE_VIEWPORT(rig.xAxis, 0.0, 10.0);
    disconnect(connection);
    rig.plot.setSize({400.0, 200.0});

    COMPARE_VIEWPORT(rig.xAxis, -5.0, 15.0);
}

void TestAspectLock::paddedScrollingAxis_keepsTheNewestValueInPlace()
{
    auto rig = WheelRig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    const auto aspect = rig.plot.plotRect().width() / rig.plot.plotRect().height();
    rig.xAxis->setDataRange(0.0, 60.0);

    // y asks for 44 units on x, twice the 22 that x asks for.
    rig.yAxis->setViewportRange(0.0, 44.0 / aspect);
    QCoreApplication::processEvents();
    COMPARE_VIEWPORT(rig.xAxis, 20.0, 64.0);
    QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);

    rig.xAxis->setDataRange(0.0, 70.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 74.0);

    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, 34.0, 73.6);
    // Once y needs less, x shows the span and the gap scaled by the zoom.
    rig.yAxis->setViewportRange(0.0, 1.0);
    QCoreApplication::processEvents();
    COMPARE_VIEWPORT(rig.xAxis, 52.0, 71.8);
    rig.xAxis->setDataRange(0.0, 80.0);
    COMPARE_VIEWPORT(rig.xAxis, 62.0, 81.8);
}

void TestAspectLock::wheelOnAPaddedScrollingAxis_scalesTheGroupAndBack_data()
{
    QTest::addColumn<double>("upperBound");
    QTest::newRow("no bound") << std::numeric_limits<double>::quiet_NaN();
    QTest::newRow("bound at the newest value") << 60.0;
    QTest::newRow("bound inside the gap") << 61.0;
    QTest::newRow("bound past the gap") << 62.1;
}

void TestAspectLock::wheelOnAPaddedScrollingAxis_scalesTheGroupAndBack()
{
    QFETCH(const double, upperBound);
    auto rig = WheelRig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.xAxis->limits()->setUpperBound(upperBound);
    rig.yAxis->setViewportRange(0.0, 1.0);
    rig.xAxis->setDataRange(0.0, 60.0);
    QCoreApplication::processEvents();
    const auto end = std::isnan(upperBound) ? 62.0 : std::min(62.0, upperBound);
    COMPARE_VIEWPORT(rig.xAxis, 40.0, end);
    const auto ySpan = span(rig.yAxis);

    for (const auto first : {kWheelStep, -kWheelStep}) {
        for (auto i = 0; i < 10; ++i) {
            wheel(rig.plot, rig.plot.plotRect().center(), first);
            QCOMPARE_NEAR(lockRatio(rig.plot, rig.yAxis, rig.xAxis), 1.0);
            wheel(rig.plot, rig.plot.plotRect().center(), -first);
        }
        COMPARE_VIEWPORT(rig.xAxis, 40.0, end);
        QCOMPARE_NEAR(span(rig.yAxis), ySpan);
    }
    rig.xAxis->setDataRange(0.0, 50.0);
    COMPARE_VIEWPORT(rig.xAxis, 30.0, 52.0);
}

void TestAspectLock::boundSetOnAPaddedScrollingAxis_dropsTheGap()
{
    auto rig = WheelRig{};
    rig.xAxis->setRangePadding(0.1);
    rig.xAxis->autoScroll()->setSpan(20.0);
    rig.yAxis->setViewportRange(0.0, 1.0);
    rig.xAxis->setDataRange(0.0, 60.0);
    QCoreApplication::processEvents();
    COMPARE_VIEWPORT(rig.xAxis, 40.0, 62.0);

    rig.xAxis->limits()->setUpperBound(61.0);
    QCoreApplication::processEvents();

    COMPARE_VIEWPORT(rig.xAxis, 40.0, 61.0);
}

void TestAspectLock::wideningAfterAWheelZoom_keepsTheNewestValueInPlace_data()
{
    QTest::addColumn<double>("padding");
    QTest::addColumn<double>("zoomedMax");
    QTest::addColumn<double>("widenedMin");
    QTest::addColumn<double>("widenedMax");
    QTest::newRow("no padding") << 0.0 << 60.0 << 16.0 << 60.0;
    QTest::newRow("padding") << 0.1 << 61.8 << 20.0 << 64.0;
}

void TestAspectLock::wideningAfterAWheelZoom_keepsTheNewestValueInPlace()
{
    QFETCH(const double, padding);
    QFETCH(const double, zoomedMax);
    QFETCH(const double, widenedMin);
    QFETCH(const double, widenedMax);
    auto rig = WheelRig{};
    rig.xAxis->setRangePadding(padding);
    rig.xAxis->autoScroll()->setSpan(20.0);
    const auto aspect = rig.plot.plotRect().width() / rig.plot.plotRect().height();
    rig.yAxis->setViewportRange(0.0, 1.0);
    rig.xAxis->setDataRange(0.0, 60.0);
    QCoreApplication::processEvents();
    wheel(rig.plot, rig.plot.plotRect().center(), kWheelStep);
    COMPARE_VIEWPORT(rig.xAxis, 42.0, zoomedMax);

    // y asks for 44 units on x.
    rig.yAxis->setViewportRange(0.0, 44.0 / aspect);
    QCoreApplication::processEvents();

    COMPARE_VIEWPORT(rig.xAxis, widenedMin, widenedMax);
}

QTEST_MAIN(TestAspectLock)
#include "tst_aspect_lock.moc"
