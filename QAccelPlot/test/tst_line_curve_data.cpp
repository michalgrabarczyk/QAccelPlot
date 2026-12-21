//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/effects/GradientFill.hpp"
#include "QAccelPlot/linestyles/NoLine.hpp"
#include "QAccelPlot/linestyles/SolidLine.hpp"
#include "QAccelPlot/series/LineCurve.hpp"
#include "QAccelPlot/series/LineCurveVertexCache.hpp"
#include "QAccelPlot/transitions/DrawTransition.hpp"
#include "QAccelPlot/transitions/MorphTransition.hpp"

#include <QHoverEvent>
#include <QPointer>
#include <QtTest/QtTest>

#include <algorithm>
#include <cstddef>
#include <limits>
#include <thread>
#include <vector>

namespace QAccelPlot {

class LineCurveDataTest : public QObject {
    Q_OBJECT

public:
    enum class TransitionStopMode { Detach, Cancel, Destroy };
    Q_ENUM(TransitionStopMode)

private slots:
    void hoverEnvironmentControlsAcceptance();
    void cacheUpdateWritesOnlyAddedPoints();
    void cacheUpdateRewritesChangedLayout();
    void cacheIsReusableOnlyForItsLayoutAndCount();
    void emptyCacheUpdateInvalidates();
    void rawUpdateHonorsTransition();
    void destroyedTransitionClearsReference();
    void replacedTransitionDestructionDoesNotNotify();
    void stoppedTransitionBeforeFirstFrame_data();
    void stoppedTransitionBeforeFirstFrame();
    void disablingTransitionMidRunCancelsIt();
    void appendDataCancelsRunningTransition();
    void replaceDataCancelsRunningTransition();
    void axisScaleChangeDuringTransitionReportsTargetRange();
    void axisAggregatesCurrentSeriesRanges();
    void pointListDataPreservesModernEpochPrecision();
    void separateDoubleDataPreservesModernEpochPrecision();
    void interleavedDoubleDataPreservesModernEpochPrecision();
    void postedDoubleDataPreservesModernEpochPrecision();
    void hoverEnterAndLeaveToggleHovered();
    void lineAndMarkerCurveContainsLineAndMarkers();
    void hoverRadiusCountsFromDrawnLine();
    void hoverRadiusCountsFromDrawnMarkers();
    void replacedDataPointMovesTheHitTest();
    void hitTestFollowsDataUpdates_data();
    void hitTestFollowsDataUpdates();
    void reassignedEffectsSurviveListClear();
    void destroyedEffectIsRemovedFromList();
    void defaultLineStyleIsDestroyedWithCurve();
    void replacedDefaultLineStyleIsDestroyedWithCurve();
    void assignedLineStyleOutlivesReplacement();
    void destroyedAssignedLineStyleClearsReference();
    void destroyedAssignedLineStyleNotifiesCurve();
    void destroyedReplacedLineStyleDoesNotNotifyCurve();
    void appendedPointsReportSameRangeAsBulkAssignment();
    void appendDataAfterClearRebuildsRangeFromScratch();
    void appendDataIgnoresNonFiniteCoordinates();
    void countTracksStoredPoints();
    void appendedBatchUpdatesOnce();
    void appendedBatchKeepsDoublePrecision();
    void appendedBatchOfWrongSizeIsRejected();
    void emptyBatchChangesNothing();
    void postedBatchesAreAppendedInOrder();
    void hitTestFollowsAppendedBatches();
};

namespace {

std::vector<float> makeData(const int pointCount, const float offset = 0.0f)
{
    auto data = std::vector<float>(static_cast<std::size_t>(pointCount) * 2);
    for (auto i = 0; i < pointCount; ++i) {
        data[static_cast<std::size_t>(i) * 2] = static_cast<float>(i);
        data[static_cast<std::size_t>(i) * 2 + 1] = static_cast<float>(i) + offset;
    }
    return data;
}

class HoverableCurve final : public LineCurve {
public:
    using LineCurve::hoverEnterEvent;
    using LineCurve::hoverLeaveEvent;
};

// Records the first point of every write and fills the written points with \a mark.
struct RecordingWriter {
    std::size_t bytesPerPoint;
    char mark;
    std::vector<int> firstPoints;

    LineCurveVertexCache::Writer writer()
    {
        return [this](std::vector<char>& bytes, const int firstPoint) {
            firstPoints.push_back(firstPoint);
            std::fill(bytes.begin() + static_cast<std::ptrdiff_t>(static_cast<std::size_t>(firstPoint) * bytesPerPoint), bytes.end(), mark);
        };
    }
};

} // namespace

void LineCurveDataTest::hoverEnvironmentControlsAcceptance()
{
    constexpr auto variableName = "QACCELPLOT_HOVER_ENABLED";
    const auto wasSet = qEnvironmentVariableIsSet(variableName);
    const auto previousValue = qgetenv(variableName);

    qunsetenv(variableName);
    const auto defaultCurve = LineCurve{};
    qputenv(variableName, "0");
    const auto hoverDisabledCurve = LineCurve{};

    if (wasSet) {
        qputenv(variableName, previousValue);
    } else {
        qunsetenv(variableName);
    }

    QVERIFY(defaultCurve.acceptHoverEvents());
    QVERIFY(!hoverDisabledCurve.acceptHoverEvents());
}

void LineCurveDataTest::cacheUpdateWritesOnlyAddedPoints()
{
    constexpr auto kBytesPerPoint = std::size_t{4};
    auto cache = LineCurveVertexCache{};
    auto first = RecordingWriter{kBytesPerPoint, 'a', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 3, kBytesPerPoint, first.writer());
    QCOMPARE(first.firstPoints, std::vector<int>{0});
    QVERIFY(cache.bytes() == std::vector<char>(12, 'a'));

    auto grown = RecordingWriter{kBytesPerPoint, 'b', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 5, kBytesPerPoint, grown.writer());
    QCOMPARE(grown.firstPoints, std::vector<int>{3});
    auto expected = std::vector<char>(12, 'a');
    expected.resize(20, 'b');
    QVERIFY(cache.bytes() == expected);

    auto same = RecordingWriter{kBytesPerPoint, 'c', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 5, kBytesPerPoint, same.writer());
    QVERIFY(same.firstPoints.empty());

    auto shrunk = RecordingWriter{kBytesPerPoint, 'd', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 2, kBytesPerPoint, shrunk.writer());
    QVERIFY(shrunk.firstPoints.empty());
    QVERIFY(cache.bytes() == std::vector<char>(8, 'a'));
    QVERIFY(cache.valid());
    QCOMPARE(cache.pointCount(), 2);
}

void LineCurveDataTest::cacheUpdateRewritesChangedLayout()
{
    auto cache = LineCurveVertexCache{};
    auto line = RecordingWriter{4, 'a', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 3, 4, line.writer());

    // A different vertex size, such as another step corner count, rewrites every point.
    auto steps = RecordingWriter{8, 'b', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 4, 8, steps.writer());
    QCOMPARE(steps.firstPoints, std::vector<int>{0});
    QVERIFY(cache.bytes() == std::vector<char>(32, 'b'));

    auto points = RecordingWriter{8, 'c', {}};
    cache.update(LineCurveVertexCache::Layout::Points, 4, 8, points.writer());
    QCOMPARE(points.firstPoints, std::vector<int>{0});
    QVERIFY(cache.layout() == LineCurveVertexCache::Layout::Points);

    cache.invalidate();
    auto afterInvalidate = RecordingWriter{8, 'd', {}};
    cache.update(LineCurveVertexCache::Layout::Points, 5, 8, afterInvalidate.writer());
    QCOMPARE(afterInvalidate.firstPoints, std::vector<int>{0});
}

void LineCurveDataTest::cacheIsReusableOnlyForItsLayoutAndCount()
{
    auto cache = LineCurveVertexCache{};
    auto writer = RecordingWriter{4, 'a', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 6, 4, writer.writer());

    QVERIFY(cache.isReusableForDataChange(LineCurveVertexCache::Layout::Line, 6));
    QVERIFY(!cache.isReusableForDataChange(LineCurveVertexCache::Layout::Line, 3));
    QVERIFY(!cache.isReusableForDataChange(LineCurveVertexCache::Layout::Points, 6));
    QVERIFY(!cache.isReusableForDataChange(LineCurveVertexCache::Layout::None, 6));
}

void LineCurveDataTest::emptyCacheUpdateInvalidates()
{
    auto cache = LineCurveVertexCache{};
    auto writer = RecordingWriter{4, 'a', {}};
    cache.update(LineCurveVertexCache::Layout::Line, 4, 4, writer.writer());
    QVERIFY(cache.valid());

    cache.update(LineCurveVertexCache::Layout::Line, 0, 4, writer.writer());
    QVERIFY(!cache.valid());
    QVERIFY(!cache.data());
    QVERIFY(cache.layout() == LineCurveVertexCache::Layout::None);
    QCOMPARE(cache.pointCount(), 0);
    QCOMPARE(writer.firstPoints, std::vector<int>{0});

    cache.update(LineCurveVertexCache::Layout::None, 4, 4, writer.writer());
    QVERIFY(!cache.valid());
    cache.update(LineCurveVertexCache::Layout::Line, 4, 0, writer.writer());
    QVERIFY(!cache.valid());

    cache.clear();
    QVERIFY(cache.bytes().empty());
}

void LineCurveDataTest::rawUpdateHonorsTransition()
{
    auto curve = LineCurve{};
    auto transition = MorphTransition{&curve};
    transition.setEnabled(false);
    curve.setUpdateTransition(&transition);

    auto first = makeData(2);
    curve.setDataF(first.data(), 2);
    transition.setEnabled(true);

    auto second = makeData(3, 8.0f);
    curve.setDataF(second.data(), 3);

    QVERIFY(transition.running());
}

void LineCurveDataTest::destroyedTransitionClearsReference()
{
    auto curve = LineCurve{};
    auto* transition = new MorphTransition;
    curve.setUpdateTransition(transition);
    auto changed = QSignalSpy{&curve, &LineCurve::updateTransitionChanged};

    delete transition;

    QCOMPARE(curve.updateTransition(), nullptr);
    QCOMPARE(changed.count(), 1);
    curve.setDataF(makeData(2), 2);
    curve.clearData();
}

void LineCurveDataTest::replacedTransitionDestructionDoesNotNotify()
{
    auto curve = LineCurve{};
    auto* first = new MorphTransition;
    auto second = MorphTransition{};
    curve.setUpdateTransition(first);
    curve.setUpdateTransition(&second);
    auto changed = QSignalSpy{&curve, &LineCurve::updateTransitionChanged};

    delete first;

    QCOMPARE(curve.updateTransition(), &second);
    QCOMPARE(changed.count(), 0);
}

void LineCurveDataTest::stoppedTransitionBeforeFirstFrame_data()
{
    QTest::addColumn<TransitionStopMode>("stopMode");
    QTest::newRow("detach") << TransitionStopMode::Detach;
    QTest::newRow("cancel") << TransitionStopMode::Cancel;
    QTest::newRow("destroy") << TransitionStopMode::Destroy;
}

void LineCurveDataTest::stoppedTransitionBeforeFirstFrame()
{
    QFETCH(const TransitionStopMode, stopMode);
    auto curve = LineCurve{};
    curve.setLineStyle(nullptr);
    curve.marker()->setShape(MarkerShape::Circle);
    auto transition = std::make_unique<MorphTransition>();
    curve.setUpdateTransition(transition.get());
    curve.setDataF(makeData(2), 2);

    switch (stopMode) {
    case TransitionStopMode::Detach:
        curve.setUpdateTransition(nullptr);
        break;
    case TransitionStopMode::Cancel:
        transition->cancel();
        break;
    case TransitionStopMode::Destroy:
        transition.reset();
        break;
    }

    // Rebuilding marker geometry must never read a pending animation's absent buffer.
    curve.gaps()->setNanMode(NanGapMode::Connect);
    curve.appendData(5.0, 6.0);
    curve.clearData();
}

void LineCurveDataTest::disablingTransitionMidRunCancelsIt()
{
    auto curve = LineCurve{};
    auto transition = DrawTransition{&curve};
    curve.setEnterTransition(&transition);

    auto first = makeData(2);
    curve.setDataF(first.data(), 2);
    QVERIFY(transition.running());

    transition.setEnabled(false);
    auto second = makeData(3, 8.0f);
    curve.setDataF(second.data(), 3);

    QVERIFY(!transition.running());
}

void LineCurveDataTest::appendDataCancelsRunningTransition()
{
    auto curve = LineCurve{};
    auto transition = DrawTransition{&curve};
    curve.setEnterTransition(&transition);

    auto first = makeData(2);
    curve.setDataF(first.data(), 2);
    QVERIFY(transition.running());

    curve.appendData(5.0, 6.0);

    QVERIFY(!transition.running());
}

void LineCurveDataTest::replaceDataCancelsRunningTransition()
{
    auto curve = LineCurve{};
    auto transition = DrawTransition{&curve};
    curve.setEnterTransition(&transition);

    auto first = makeData(2);
    curve.setDataF(first.data(), 2);
    QVERIFY(transition.running());

    curve.replaceData(1, 5.0, 6.0);

    QVERIFY(!transition.running());
    QCOMPARE(curve.count(), 2);
    QCOMPARE(curve.xDataRange()->max, 5.0);
}

void LineCurveDataTest::axisScaleChangeDuringTransitionReportsTargetRange()
{
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    auto transition = DrawTransition{};
    curve.setEnterTransition(&transition);

    // Without a window no frame advances the transition, so the curve still shows its start data.
    curve.setData(QList<QPointF>{{10.0, 0.0}, {20.0, 1.0}});
    QVERIFY(transition.running());
    xAxis.setLogScale(true);

    QCOMPARE(xAxis.dataMin(), 10.0);
    QCOMPARE(xAxis.dataMax(), 20.0);
    curve.setEnterTransition(nullptr);
}

void LineCurveDataTest::axisAggregatesCurrentSeriesRanges()
{
    auto axis = Axis{};
    auto first = LineCurve{};
    auto second = LineCurve{};
    first.setXAxis(&axis);
    second.setXAxis(&axis);

    first.setDataF(std::vector<float>{0.0f, 0.0f, 10.0f, 1.0f}, 2);
    second.setDataF(std::vector<float>{20.0f, 0.0f, 30.0f, 1.0f}, 2);
    QCOMPARE(axis.dataMin(), 0.0);
    QCOMPARE(axis.dataMax(), 30.0);

    first.setDataF(std::vector<float>{5.0f, 0.0f, 8.0f, 1.0f}, 2);
    QCOMPARE(axis.dataMin(), 5.0);
    QCOMPARE(axis.dataMax(), 30.0);

    second.clearData();
    QCOMPARE(axis.dataMin(), 5.0);
    QCOMPARE(axis.dataMax(), 8.0);

    second.setDataF(std::vector<float>{20.0f, 0.0f, 30.0f, 1.0f}, 2);
    QCOMPARE(axis.dataMin(), 5.0);
    QCOMPARE(axis.dataMax(), 30.0);
    second.setXAxis(nullptr);
    QCOMPARE(axis.dataMin(), 5.0);
    QCOMPARE(axis.dataMax(), 8.0);

    {
        auto temporary = LineCurve{};
        temporary.setXAxis(&axis);
        temporary.setDataF(std::vector<float>{-10.0f, 0.0f, -5.0f, 1.0f}, 2);
        QCOMPARE(axis.dataMin(), -10.0);
        QCOMPARE(axis.dataMax(), 8.0);
    }
    QCOMPARE(axis.dataMin(), 5.0);
    QCOMPARE(axis.dataMax(), 8.0);

    first.clearData();
    QCOMPARE(axis.dataMin(), 0.0);
    QCOMPARE(axis.dataMax(), 1.0);
}

void LineCurveDataTest::pointListDataPreservesModernEpochPrecision()
{
    constexpr auto epochMilliseconds = qreal{1'789'032'600'000.0};
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);

    curve.setData(QList<QPointF>{
        {epochMilliseconds, 1.0},
        {epochMilliseconds + 1.0, 2.0},
        {epochMilliseconds + 2.0, 3.0},
    });

    QCOMPARE(xAxis.dataMin(), epochMilliseconds);
    QCOMPARE(xAxis.dataMax(), epochMilliseconds + 2.0);
}

void LineCurveDataTest::separateDoubleDataPreservesModernEpochPrecision()
{
    constexpr auto epochMilliseconds = double{1'789'032'600'000.0};
    const auto xs = std::vector<double>{epochMilliseconds, epochMilliseconds + 0.5, epochMilliseconds + 1.0};
    const auto ys = std::vector<double>{10.0, 20.0, 30.0};
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);

    curve.setData(xs, ys);

    QCOMPARE(xAxis.dataMin(), epochMilliseconds);
    QCOMPARE(xAxis.dataMax(), epochMilliseconds + 1.0);
}

void LineCurveDataTest::interleavedDoubleDataPreservesModernEpochPrecision()
{
    constexpr auto epochMilliseconds = double{1'789'032'600'000.0};
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);

    curve.setData(std::vector<double>{epochMilliseconds, 10.0, epochMilliseconds + 0.5, 20.0, epochMilliseconds + 1.0, 30.0}, 3);

    QCOMPARE(xAxis.dataMin(), epochMilliseconds);
    QCOMPARE(xAxis.dataMax(), epochMilliseconds + 1.0);
}

void LineCurveDataTest::postedDoubleDataPreservesModernEpochPrecision()
{
    constexpr auto epochMilliseconds = double{1'789'032'600'000.0};
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    auto dataSpy = QSignalSpy{&curve, &PlotSeries::dataRevisionChanged};

    curve.postData(std::vector<double>{epochMilliseconds, 10.0, epochMilliseconds + 0.5, 20.0, epochMilliseconds + 1.0, 30.0}, 3);
    QCOMPARE(dataSpy.count(), 0);

    QTRY_COMPARE(dataSpy.count(), 1);
    QCOMPARE(xAxis.dataMin(), epochMilliseconds);
    QCOMPARE(xAxis.dataMax(), epochMilliseconds + 1.0);
}

void LineCurveDataTest::hoverEnterAndLeaveToggleHovered()
{
    auto curve = HoverableCurve{};
    auto hoveredSpy = QSignalSpy{&curve, &LineCurve::hoveredChanged};
    const auto position = QPointF{5.0, 5.0};

    auto enter = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, position, position);
    curve.hoverEnterEvent(&enter);
    QVERIFY(curve.hovered());

    auto leave = QAccelPlotTest::hoverEvent(QEvent::HoverLeave, position, position);
    curve.hoverLeaveEvent(&leave);
    QVERIFY(!curve.hovered());
    QCOMPARE(hoveredSpy.count(), 2);
}

void LineCurveDataTest::lineAndMarkerCurveContainsLineAndMarkers()
{
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setPlotRect({0, 0, 100, 100});
    curve.marker()->setShape(MarkerShape::Circle);
    curve.setData(QList<QPointF>{{0.1, 0.5}, {0.9, 0.5}});

    const auto& item = static_cast<const QQuickItem&>(curve);
    QVERIFY(item.contains({10, 50}));
    QVERIFY(item.contains({50, 50}));
    QVERIFY(!item.contains({50, 20}));
}

void LineCurveDataTest::hoverRadiusCountsFromDrawnLine()
{
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setPlotRect({0, 0, 100, 100});
    curve.setData(QList<QPointF>{{0.1, 0.5}, {0.9, 0.5}});
    const auto& item = static_cast<const QQuickItem&>(curve);

    // The default reaches 6 pixels beyond the half line width.
    QCOMPARE(curve.hoverRadius(), 6.0);
    QVERIFY(item.contains({50, 44}));
    QVERIFY(!item.contains({50, 43}));

    curve.setLineWidth(5.0);
    QVERIFY(item.contains({50, 42}));
    QVERIFY(!item.contains({50, 41}));
    curve.setLineWidth(1.0);

    curve.setHoverRadius(4.0);
    for (const auto radius : {std::numeric_limits<qreal>::quiet_NaN(), std::numeric_limits<qreal>::infinity()}) {
        curve.setHoverRadius(radius);
        QCOMPARE(curve.hoverRadius(), 4.0);
    }
    QVERIFY(item.contains({50, 46}));
    QVERIFY(!item.contains({50, 45}));

    // 0 still hovers the drawn line itself.
    curve.setHoverRadius(-1.0);
    QCOMPARE(curve.hoverRadius(), 0.0);
    QVERIFY(item.contains({50, 50}));
    QVERIFY(!item.contains({50, 49}));
}

void LineCurveDataTest::hoverRadiusCountsFromDrawnMarkers()
{
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setPlotRect({0, 0, 100, 100});
    curve.setData(QList<QPointF>{{0.1, 0.5}, {0.9, 0.5}});
    curve.setLineStyle(new NoLine{&curve});
    curve.marker()->setShape(MarkerShape::Circle);
    curve.marker()->setSize(4.0);
    const auto& item = static_cast<const QQuickItem&>(curve);

    // Markers reach hoverRadius beyond their size.
    QVERIFY(item.contains({10, 41}));
    QVERIFY(!item.contains({10, 39}));
    QVERIFY(!item.contains({50, 50}));

    curve.setHoverRadius(0.0);
    QVERIFY(item.contains({10, 47}));
    QVERIFY(!item.contains({10, 45}));

    // A pixel marker counts as half a pixel wide.
    curve.marker()->setShape(MarkerShape::Pixel);
    curve.setHoverRadius(2.0);
    QVERIFY(item.contains({10, 48}));
    QVERIFY(!item.contains({10, 47}));
}

void LineCurveDataTest::replacedDataPointMovesTheHitTest()
{
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setPlotRect({0, 0, 100, 100});
    curve.setData(QList<QPointF>{{0.1, 0.5}, {0.9, 0.5}});
    const auto& item = static_cast<const QQuickItem&>(curve);
    QVERIFY(item.contains({50, 50}));

    curve.replaceData(1, 0.9, 0.1);

    QVERIFY(item.contains({50, 70}));
    QVERIFY(!item.contains({50, 50}));
}

void LineCurveDataTest::hitTestFollowsDataUpdates_data()
{
    QTest::addColumn<bool>("hoverEnabled");
    QTest::newRow("hover enabled") << true;
    QTest::newRow("hover disabled") << false;
}

void LineCurveDataTest::hitTestFollowsDataUpdates()
{
    QFETCH(const bool, hoverEnabled);
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setPlotRect({0, 0, 100, 100});
    curve.setHoverEnabled(hoverEnabled);
    const auto& item = static_cast<const QQuickItem&>(curve);

    curve.setDataF(std::vector<float>{0.1f, 0.5f, 0.9f, 0.5f}, 2);
    QVERIFY(item.contains({50, 50}));
    QVERIFY(!item.contains({50, 80}));

    curve.setDataF(std::vector<float>{0.1f, 0.2f, 0.9f, 0.2f}, 2);
    QVERIFY(item.contains({50, 80}));
    QVERIFY(!item.contains({50, 50}));

    curve.setHoverEnabled(!hoverEnabled);
    curve.setDataF(std::vector<float>{0.1f, 0.5f, 0.9f, 0.5f}, 2);
    QVERIFY(item.contains({50, 50}));
    QVERIFY(!item.contains({50, 80}));
}

void LineCurveDataTest::reassignedEffectsSurviveListClear()
{
    auto owner = QObject{};
    auto curve = LineCurve{};
    auto effect = QPointer<GradientFill>{new GradientFill{&owner}};
    auto effects = curve.effects();

    // QML assigns a list property by clearing it and appending each element again.
    effects.append(&effects, effect.data());
    effects.clear(&effects);
    effects.append(&effects, effect.data());
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);

    QVERIFY(!effect.isNull());
    QCOMPARE(effect->parent(), &owner);
    QCOMPARE(effects.count(&effects), 1);
    QCOMPARE(effects.at(&effects, 0), effect.data());
}

void LineCurveDataTest::destroyedEffectIsRemovedFromList()
{
    auto curve = LineCurve{};
    auto* effect = new GradientFill{};
    auto effects = curve.effects();
    effects.append(&effects, effect);
    QCOMPARE(effects.count(&effects), 1);

    delete effect;

    QCOMPARE(effects.count(&effects), 0);
}

void LineCurveDataTest::defaultLineStyleIsDestroyedWithCurve()
{
    auto* curve = new LineCurve{};
    auto defaultStyle = QPointer<LineStyle>{curve->lineStyle()};
    QVERIFY(!defaultStyle.isNull());

    delete curve;

    QVERIFY(defaultStyle.isNull());
}

void LineCurveDataTest::replacedDefaultLineStyleIsDestroyedWithCurve()
{
    auto replacement = SolidLine{};
    auto* curve = new LineCurve{};
    auto defaultStyle = QPointer<LineStyle>{curve->lineStyle()};

    curve->setLineStyle(&replacement);
    QVERIFY(!defaultStyle.isNull());
    QCOMPARE(defaultStyle->parent(), curve);

    delete curve;

    QVERIFY(defaultStyle.isNull());
}

void LineCurveDataTest::assignedLineStyleOutlivesReplacement()
{
    auto curve = LineCurve{};
    auto owner = QObject{};
    auto assigned = QPointer<SolidLine>{new SolidLine{&owner}};
    curve.setLineStyle(assigned.data());

    auto other = SolidLine{};
    curve.setLineStyle(&other);

    QVERIFY(!assigned.isNull());
    QCOMPARE(assigned->parent(), &owner);
}

void LineCurveDataTest::destroyedAssignedLineStyleClearsReference()
{
    auto curve = LineCurve{};
    auto* style = new SolidLine{};
    curve.setLineStyle(style);
    QCOMPARE(curve.lineStyle(), style);

    delete style;

    QCOMPARE(curve.lineStyle(), nullptr);
}

void LineCurveDataTest::destroyedAssignedLineStyleNotifiesCurve()
{
    auto curve = LineCurve{};
    auto* style = new SolidLine{};
    curve.setLineStyle(style);
    auto spy = QSignalSpy{&curve, &LineCurve::lineStyleChanged};

    delete style;

    QCOMPARE(spy.count(), 1);
}

void LineCurveDataTest::destroyedReplacedLineStyleDoesNotNotifyCurve()
{
    auto curve = LineCurve{};
    auto* style = new SolidLine{};
    curve.setLineStyle(style);
    auto current = SolidLine{};
    curve.setLineStyle(&current);
    auto spy = QSignalSpy{&curve, &LineCurve::lineStyleChanged};

    delete style;

    QCOMPARE(spy.count(), 0);
    QCOMPARE(curve.lineStyle(), &current);
}

void LineCurveDataTest::appendedPointsReportSameRangeAsBulkAssignment()
{
    // Points deliberately arrive out of order so the appends have to widen the range in
    // both directions, and include an interior point that widens nothing.
    const auto points = QList<QPointF>{{5.0, -1.0}, {2.0, 7.0}, {9.0, 3.0}, {4.0, 0.5}, {-3.0, 11.0}};

    auto bulkXAxis = Axis{};
    auto bulkYAxis = Axis{};
    auto bulkCurve = LineCurve{};
    bulkCurve.setXAxis(&bulkXAxis);
    bulkCurve.setYAxis(&bulkYAxis);
    bulkCurve.setData(points);

    auto appendedXAxis = Axis{};
    auto appendedYAxis = Axis{};
    auto appendedCurve = LineCurve{};
    appendedCurve.setXAxis(&appendedXAxis);
    appendedCurve.setYAxis(&appendedYAxis);
    for (const auto& point : points) {
        appendedCurve.appendData(point.x(), point.y());
    }

    QCOMPARE(appendedXAxis.dataMin(), bulkXAxis.dataMin());
    QCOMPARE(appendedXAxis.dataMax(), bulkXAxis.dataMax());
    QCOMPARE(appendedYAxis.dataMin(), bulkYAxis.dataMin());
    QCOMPARE(appendedYAxis.dataMax(), bulkYAxis.dataMax());
}

void LineCurveDataTest::appendDataAfterClearRebuildsRangeFromScratch()
{
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);

    curve.appendData(100.0, 1.0);
    curve.appendData(200.0, 2.0);
    QCOMPARE(xAxis.dataMin(), 100.0);
    QCOMPARE(xAxis.dataMax(), 200.0);

    curve.clearData();
    curve.appendData(5.0, 1.0);
    curve.appendData(6.0, 2.0);

    QCOMPARE(xAxis.dataMin(), 5.0);
    QCOMPARE(xAxis.dataMax(), 6.0);
}

void LineCurveDataTest::appendDataIgnoresNonFiniteCoordinates()
{
    auto xAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);

    curve.appendData(1.0, 1.0);
    curve.appendData(3.0, 2.0);
    curve.appendData(std::numeric_limits<qreal>::quiet_NaN(), 4.0);

    QCOMPARE(xAxis.dataMin(), 1.0);
    QCOMPARE(xAxis.dataMax(), 3.0);
}

void LineCurveDataTest::countTracksStoredPoints()
{
    auto curve = LineCurve{};
    auto countSpy = QSignalSpy{&curve, &PlotSeries::countChanged};

    curve.setDataF(makeData(3), 3);
    QCOMPARE(curve.count(), 3);
    QCOMPARE(curve.property("count").toInt(), 3);
    QCOMPARE(countSpy.count(), 1);

    curve.setDataF(makeData(3, 1.0f), 3);
    QCOMPARE(countSpy.count(), 1);

    curve.appendData(std::numeric_limits<qreal>::quiet_NaN(), 1.0);
    QCOMPARE(curve.count(), 4);
    QCOMPARE(countSpy.count(), 2);

    curve.clearData();
    curve.clearData();
    QCOMPARE(curve.count(), 0);
    QCOMPARE(countSpy.count(), 3);
}

void LineCurveDataTest::appendedBatchUpdatesOnce()
{
    auto xAxis = Axis{};
    auto yAxis = Axis{};
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setDataF(std::vector<float>{0.0F, 1.0F}, 1);
    QCOMPARE(xAxis.dataMax(), 0.0);
    auto dataSpy = QSignalSpy{&curve, &PlotSeries::dataRevisionChanged};
    auto countSpy = QSignalSpy{&curve, &PlotSeries::countChanged};

    // The extremes lie inside the batch, not at its last data point.
    curve.appendDataF({1.0F, -4.0F, 9.0F, std::numeric_limits<float>::quiet_NaN(), 2.0F, 7.0F, 3.0F, 5.0F}, 4);

    QCOMPARE(curve.count(), 5);
    QCOMPARE(dataSpy.count(), 1);
    QCOMPARE(countSpy.count(), 1);
    QCOMPARE(xAxis.dataMin(), 0.0);
    QCOMPARE(xAxis.dataMax(), 9.0);
    QCOMPARE(yAxis.dataMin(), -4.0);
    QCOMPARE(yAxis.dataMax(), 7.0);
}

void LineCurveDataTest::appendedBatchKeepsDoublePrecision()
{
    constexpr auto kEpochMs = 1'789'032'600'000.0;
    auto curve = LineCurve{};

    curve.appendDataF({1.0F, 0.5F}, 1);
    curve.appendData(std::vector<double>{kEpochMs, 0.1, kEpochMs + 0.5, 0.7}, 2);
    curve.appendDataF({2.0F, 0.25F}, 1);

    QCOMPARE(curve.count(), 4);
    QCOMPARE(curve.xDataRange()->min, 1.0);
    QCOMPARE(curve.xDataRange()->max, kEpochMs + 0.5);
    QCOMPARE(curve.yDataRange()->min, 0.1);
    QCOMPARE(curve.yDataRange()->max, 0.7);
}

void LineCurveDataTest::appendedBatchOfWrongSizeIsRejected()
{
    auto curve = LineCurve{};
    curve.setDataF(std::vector<float>{0.0F, 1.0F}, 1);
    auto dataSpy = QSignalSpy{&curve, &PlotSeries::dataRevisionChanged};

    QTest::ignoreMessage(QtWarningMsg, "LineCurve received 3 doubles for 2 points; expected 4");
    curve.appendData(std::vector<double>{1.0, 2.0, 3.0}, 2);
    QTest::ignoreMessage(QtWarningMsg, "LineCurve received 4 floats for 1 points; expected 2");
    curve.appendDataF({1.0F, 2.0F, 3.0F, 4.0F}, 1);
    QTest::ignoreMessage(QtWarningMsg, "LineCurve data point count cannot be negative: -1");
    curve.appendDataF({}, -1);

    QCOMPARE(curve.count(), 1);
    QCOMPARE(dataSpy.count(), 0);
}

void LineCurveDataTest::emptyBatchChangesNothing()
{
    auto curve = LineCurve{};
    curve.setDataF(std::vector<float>{0.0F, 1.0F}, 1);
    auto dataSpy = QSignalSpy{&curve, &PlotSeries::dataRevisionChanged};

    curve.appendData(std::vector<double>{}, 0);
    curve.appendDataF({}, 0);

    QCOMPARE(curve.count(), 1);
    QCOMPARE(dataSpy.count(), 0);
}

void LineCurveDataTest::postedBatchesAreAppendedInOrder()
{
    auto curve = LineCurve{};
    auto dataSpy = QSignalSpy{&curve, &PlotSeries::dataRevisionChanged};

    auto worker = std::thread{[&curve] {
        curve.postAppendDataF({0.0F, 1.0F, 1.0F, 2.0F}, 2);
        curve.postAppendData({2.0, 0.1, 3.0, 4.0}, 2);
    }};
    worker.join();
    QCOMPARE(curve.count(), 0);

    QTRY_COMPARE(dataSpy.count(), 2);
    QCOMPARE(curve.count(), 4);
    QCOMPARE(curve.inspection()->dataPointAt(1).y, 2.0);
    QCOMPARE(curve.inspection()->dataPointAt(2).y, 0.1);
    QCOMPARE(curve.xDataRange()->max, 3.0);
}

void LineCurveDataTest::hitTestFollowsAppendedBatches()
{
    // Longer than several hit-test chunks. The curve is flat at 0.5 except for a peak at the end of each batch.
    constexpr auto kCount = 3000;
    const auto batch = [](const int first, const int last) {
        auto data = std::vector<float>{};
        for (auto i = first; i < last; ++i) {
            data.insert(data.end(), {static_cast<float>(i) / kCount, i == last - 1 ? 0.9F : 0.5F});
        }
        return data;
    };
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    auto curve = LineCurve{};
    curve.setXAxis(&xAxis);
    curve.setYAxis(&yAxis);
    curve.setPlotRect({0, 0, kCount, 100});
    curve.setHoverRadius(1.0);
    const auto& item = static_cast<const QQuickItem&>(curve);

    // Batch ends on both sides of a chunk border, with a hit test after each, which refreshes the chunks.
    auto previous = 0;
    for (const auto last : {511, 512, 513, 1024, 1700, kCount}) {
        curve.appendDataF(batch(previous, last), last - previous);
        QVERIFY(item.contains({last - 1.0, 10.0}));
        QVERIFY(item.contains({100.0, 50.0}));
        QVERIFY(!item.contains({last + 20.0, 50.0}));
        previous = last;
    }
    // The data points joining two batches, and the first peak.
    for (const auto x : {510.0, 510.5, 511.5, 512.0, 1023.0, 1023.5}) {
        QVERIFY(item.contains({x, 10.0}) || item.contains({x, 30.0}));
    }

    // Replaced data leaves nothing of the appended data behind.
    curve.setDataF(std::vector<float>{0.5F, 0.5F, 1.0F, 0.5F}, 2);
    QVERIFY(!item.contains({100.0, 50.0}));
    QVERIFY(item.contains({2000.0, 50.0}));
}

} // namespace QAccelPlot

using QAccelPlot::LineCurveDataTest;
QTEST_MAIN(LineCurveDataTest)
#include "tst_line_curve_data.moc"
