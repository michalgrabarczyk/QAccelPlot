//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/DataPointStore.hpp"

#include <QtTest/QtTest>

#include <array>
#include <limits>
#include <tuple>
#include <vector>

namespace QAccelPlot {

namespace {

using Dimension = DataPointStore::Dimension;
using RangeRule = DataPointStore::RangeRule;

constexpr auto kInf = std::numeric_limits<double>::infinity();
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr auto kEpochMs = 1.7e12;

DataPointStore xyStore(const RangeRule rule = RangeRule::EachCoordinate)
{
    return DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, rule, 0}};
}

DataPointStore::DimensionState linear(const double min, const double max)
{
    return DataPointStore::DimensionState{false, Range{min, max}};
}

DataPointStore::DimensionState logarithmic(const double min, const double max)
{
    return DataPointStore::DimensionState{true, Range{min, max}};
}

std::vector<float> renderValues(DataPointStore& store)
{
    const auto& data = store.renderData();
    return {data.data(), data.data() + data.size()};
}

} // namespace

class DataPointStoreTest : public QObject {
    Q_OBJECT

private slots:
    void movedFloatDataIsTheRenderData();
    void copiedFloatDataReusesItsAllocation();
    void doubleDataIsDrawnRelativeToTheFirstFiniteCoordinate();
    void renderOriginMovesToTheViewportWhenFarAway();
    void renderOriginMovesToAReversedViewportWhenFarAway();
    void logarithmicDimensionsAreNotShifted();
    void scaleChangeRebuildsTheRenderData();
    void eachCoordinateRuleJudgesCoordinatesAlone();
    void wholeDataPointRuleDropsInvalidDataPoints();
    void skipOnNaNRuleIgnoresInfiniteEdgesOnly();
    void rangesCoverASliceOfDataPoints();
    void columnsShareTheirDimensionsRange();
    void renderedRangesCoverTheDrawnDataPoints();
    void renderedRangesIndexTheRenderedDataPoints();
    void columnOfOnlyNaNHasNoRange();
    void appendPromotesFloatData();
    void appendedBatchKeepsTheStoredPrecision();
    void appendedFloatsExtendFloatRenderData();
    void appendExtendsTheRenderDataInPlace();
    void appendRebuildsWhenTheOriginIsUnsettled();
    void replaceUpdatesTheRenderDataInPlace();
    void replacePromotesFloatData();
    void replaceKeepsAttributesAndCategories();
    void replaceKeepsLogarithmicDimensionsUnshifted();
    void replaceLeavesAnInvalidDataPointOut();
    void replaceKeepsTheDrawnDataPoints();
    void replaceMovesInterleavedAttributesOutOfFloatData();
    void floatAttributesAreInterleaved();
    void attributesCanBeReplacedOnFloatData();
    void doubleAttributesFollowTheCoordinatesInRenderData();
    void drawnDataPointsReplaceTheRenderedOnes();
    void skipInvalidLeavesInvalidDataPointsOut();
    void skipInvalidFollowsTheScale();
    void categoriesFollowTheDataPoints();
    void clearEmptiesTheStore();
};

void DataPointStoreTest::movedFloatDataIsTheRenderData()
{
    auto store = xyStore();
    auto data = std::vector<float>{1.0F, 2.0F, 3.0F, 4.0F};
    const auto* buffer = data.data();

    store.setFloat(std::move(data), 2);

    QCOMPARE(store.count(), 2);
    QVERIFY(!store.isDouble());
    QCOMPARE(store.renderData().data(), buffer);
    QCOMPARE(store.renderStride(), 2);
    QCOMPARE(store.renderCount(), 2);
    QCOMPARE(store.renderOrigin(Dimension::X), 0.0);
    QCOMPARE(store.value(1, 1), 4.0);
}

void DataPointStoreTest::copiedFloatDataReusesItsAllocation()
{
    auto store = xyStore();
    const auto first = std::vector<float>{1.0F, 2.0F, 3.0F, 4.0F};
    store.assignFloat(first.data(), 2);
    const auto* buffer = store.renderData().data();
    const auto revision = store.renderRevision();

    const auto second = std::vector<float>{5.0F, 6.0F};
    store.assignFloat(second.data(), 1);

    QCOMPARE(store.renderData().data(), buffer);
    QCOMPARE(renderValues(store), second);
    QVERIFY(store.renderRevision() != revision);
}

void DataPointStoreTest::doubleDataIsDrawnRelativeToTheFirstFiniteCoordinate()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::X, linear(kEpochMs, kEpochMs + 10.0));
    store.setDimensionState(Dimension::Y, linear(0.0, 10.0));

    store.setDouble({kNaN, kInf, kEpochMs + 1.0, 5.0, kEpochMs + 2.0, 6.0}, 3);

    QVERIFY(store.isDouble());
    QCOMPARE(store.renderOrigin(Dimension::X), kEpochMs + 1.0);
    QCOMPARE(store.renderOrigin(Dimension::Y), 5.0);
    const auto render = renderValues(store);
    QVERIFY(std::isnan(render[0]));
    QCOMPARE(render[2], 0.0F);
    QCOMPARE(render[4], 1.0F);
    QCOMPARE(render[5], 1.0F);
}

void DataPointStoreTest::renderOriginMovesToTheViewportWhenFarAway()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::X, linear(0.0, 10.0));
    store.setDouble({0.0, 0.0, kEpochMs, 1.0}, 2);
    QCOMPARE(store.renderOrigin(Dimension::X), 0.0);
    const auto revision = store.renderRevision();

    store.setDimensionState(Dimension::X, linear(5.0, 15.0));
    QCOMPARE(store.renderRevision(), revision);

    store.setDimensionState(Dimension::X, linear(kEpochMs - 5.0, kEpochMs + 5.0));
    QVERIFY(store.renderRevision() != revision);
    QCOMPARE(renderValues(store)[2], 0.0F);
    QCOMPARE(store.renderOrigin(Dimension::X), kEpochMs);
}

void DataPointStoreTest::renderOriginMovesToAReversedViewportWhenFarAway()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::X, linear(10.0, 0.0));
    store.setDouble({0.0, 0.0, kEpochMs, 1.0}, 2);
    QCOMPARE(store.renderOrigin(Dimension::X), 0.0);
    const auto revision = store.renderRevision();

    store.setDimensionState(Dimension::X, linear(15.0, 5.0));
    QCOMPARE(store.renderRevision(), revision);

    store.setDimensionState(Dimension::X, linear(kEpochMs + 5.0, kEpochMs - 5.0));
    QVERIFY(store.renderRevision() != revision);
    QCOMPARE(renderValues(store)[2], 0.0F);
    QCOMPARE(store.renderOrigin(Dimension::X), kEpochMs);
}

void DataPointStoreTest::logarithmicDimensionsAreNotShifted()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::Y, logarithmic(1.0, 1000.0));
    store.setDouble({100.0, 10.0, 200.0, 100.0}, 2);

    const auto render = renderValues(store);

    QCOMPARE(store.renderOrigin(Dimension::X), 100.0);
    QCOMPARE(store.renderOrigin(Dimension::Y), 0.0);
    QCOMPARE(render[1], 10.0F);
    QCOMPARE(render[3], 100.0F);
}

void DataPointStoreTest::scaleChangeRebuildsTheRenderData()
{
    auto store = xyStore();
    store.setDouble({100.0, 10.0}, 1);
    QCOMPARE(renderValues(store)[1], 0.0F);
    const auto revision = store.renderRevision();

    store.setDimensionState(Dimension::Y, logarithmic(1.0, 1000.0));

    QVERIFY(store.renderRevision() != revision);
    QCOMPARE(renderValues(store)[1], 10.0F);
}

void DataPointStoreTest::eachCoordinateRuleJudgesCoordinatesAlone()
{
    auto store = xyStore(RangeRule::EachCoordinate);
    store.setDouble({1.0, kNaN, 2.0, -3.0, kInf, 4.0}, 3);

    const auto linearRanges = store.ranges(false, false);
    QCOMPARE(linearRanges.x->min, 1.0);
    QCOMPARE(linearRanges.x->max, 2.0);
    QCOMPARE(linearRanges.y->min, -3.0);
    QCOMPARE(linearRanges.y->max, 4.0);

    const auto logRanges = store.ranges(false, true);
    QCOMPARE(logRanges.y->min, 4.0);
    QCOMPARE(logRanges.y->max, 4.0);

    auto floats = xyStore(RangeRule::EachCoordinate);
    floats.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2);
    QCOMPARE(floats.ranges(false, false).y->max, 4.0);
}

void DataPointStoreTest::wholeDataPointRuleDropsInvalidDataPoints()
{
    auto store = xyStore(RangeRule::WholeDataPoint);
    store.setDouble({1.0, kNaN, 2.0, -3.0, 5.0, 4.0}, 3);

    const auto linearRanges = store.ranges(false, false);
    QCOMPARE(linearRanges.x->min, 2.0);
    QCOMPARE(linearRanges.x->max, 5.0);

    const auto logRanges = store.ranges(false, true);
    QCOMPARE(logRanges.x->min, 5.0);
    QCOMPARE(logRanges.y->min, 4.0);

    store.setDouble({1.0, kNaN}, 1);
    const auto none = store.ranges(false, false);
    QVERIFY(!none.x);
    QVERIFY(!none.y);
}

void DataPointStoreTest::skipOnNaNRuleIgnoresInfiniteEdgesOnly()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y, Dimension::X, Dimension::Y}, RangeRule::SkipOnNaN, 0}};
    store.setDouble({8.0, -kInf, 12.0, kInf, -50.0, -50.0, 50.0, kNaN, 0.0, 5.0, 1.0, 6.0}, 3);

    const auto linearRanges = store.ranges(false, false);
    QCOMPARE(linearRanges.x->min, 0.0);
    QCOMPARE(linearRanges.x->max, 12.0);
    QCOMPARE(linearRanges.y->min, 5.0);
    QCOMPARE(linearRanges.y->max, 6.0);

    const auto logRanges = store.ranges(true, false);
    QCOMPARE(logRanges.x->min, 1.0);
}

void DataPointStoreTest::rangesCoverASliceOfDataPoints()
{
    auto store = xyStore();
    store.setDouble({1.0, 10.0, 2.0, 20.0, 3.0, 30.0, 4.0, kInf}, 4);

    const auto middle = store.ranges(false, false, 1, 3);
    QCOMPARE(middle.x->min, 2.0);
    QCOMPARE(middle.x->max, 3.0);
    QCOMPARE(middle.y->max, 30.0);

    const auto tail = store.ranges(false, false, 3);
    QCOMPARE(tail.x->min, 4.0);
    QVERIFY(!tail.y);

    QVERIFY(!store.ranges(false, false, 2, 2).x);
}

void DataPointStoreTest::columnsShareTheirDimensionsRange()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y, Dimension::Y}, RangeRule::EachCoordinate, 0}};
    store.setDouble({1.0, -2.0, 3.0, 2.0, 0.5, 9.0}, 2);

    const auto ranges = store.ranges(false, false);

    QCOMPARE(ranges.y->min, -2.0);
    QCOMPARE(ranges.y->max, 9.0);
}

void DataPointStoreTest::renderedRangesCoverTheDrawnDataPoints()
{
    auto store = xyStore();
    store.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2);
    std::ignore = store.setDrawn({10.0, -kInf, 20.0, 0.5, 30.0, 40.0}, 3);

    const auto stored = store.ranges(false, false);
    QCOMPARE(stored.x->max, 3.0);

    const auto linear = store.renderedRanges(false, false);
    QCOMPARE(linear.x->min, 10.0);
    QCOMPARE(linear.x->max, 30.0);
    QCOMPARE(linear.y->min, 0.5);
    QCOMPARE(linear.y->max, 40.0);

    const auto log = store.renderedRanges(false, true, 0, 2);
    QCOMPARE(log.x->max, 20.0);
    QCOMPARE(log.y->min, 0.5);
    QCOMPARE(log.y->max, 0.5);

    store.clearDrawn();
    QCOMPARE(store.renderedRanges(false, false).x->max, 3.0);
}

void DataPointStoreTest::renderedRangesIndexTheRenderedDataPoints()
{
    auto store = xyStore();
    store.setDouble({1.0, 10.0, 2.0, kNaN, 3.0, 30.0, 4.0, 40.0}, 4);
    store.setSkipInvalid(true);

    const auto head = store.renderedRanges(false, false, 0, 2);
    QCOMPARE(head.x->min, 1.0);
    QCOMPARE(head.x->max, 3.0);
    QCOMPARE(head.y->max, 30.0);

    QVERIFY(!store.renderedRanges(false, false, 3).x);
}

void DataPointStoreTest::columnOfOnlyNaNHasNoRange()
{
    const auto nan = std::numeric_limits<float>::quiet_NaN();
    auto store = xyStore();
    store.setFloat({nan, 1.0F, nan, 2.0F}, 2);

    const auto ranges = store.ranges(false, false);

    QVERIFY(!ranges.x);
    QCOMPARE(ranges.y->min, 1.0);
    QCOMPARE(ranges.y->max, 2.0);
}

void DataPointStoreTest::appendPromotesFloatData()
{
    auto store = xyStore();
    store.setFloat({1.0F, 2.0F}, 1);
    const auto point = std::array<double, 2>{kEpochMs, 3.0};

    store.append(point.data());

    QVERIFY(store.isDouble());
    QCOMPARE(store.count(), 2);
    QCOMPARE(store.value(0, 0), 1.0);
    QCOMPARE(store.value(1, 0), kEpochMs);
}

void DataPointStoreTest::appendedBatchKeepsTheStoredPrecision()
{
    const auto doubles = std::vector<double>{kEpochMs, 0.1, kEpochMs + 1.0, 0.2};
    const auto floats = std::vector<float>{3.0F, 0.5F, 4.0F, 0.25F};
    auto store = xyStore();

    // An empty store takes the precision of the first batch, whatever it held before.
    store.setDouble({}, 0);
    store.appendFloats(floats.data(), 2);
    QVERIFY(!store.isDouble());
    QCOMPARE(store.count(), 2);

    store.append(doubles.data(), 2);
    QVERIFY(store.isDouble());
    store.appendFloats(floats.data(), 1);
    QVERIFY(store.isDouble());
    QCOMPARE(store.count(), 5);
    QCOMPARE(store.value(1, 0), 4.0);
    QCOMPARE(store.value(3, 0), kEpochMs + 1.0);
    QCOMPARE(store.value(3, 1), 0.2);
    QCOMPARE(store.value(4, 1), 0.5);

    store.clear();
    store.append(doubles.data(), 1);
    QVERIFY(store.isDouble());
    QCOMPARE(store.value(0, 1), 0.1);
}

void DataPointStoreTest::appendedFloatsExtendFloatRenderData()
{
    auto store = xyStore();
    store.setFloat({1.0F, 2.0F}, 1);
    std::ignore = store.renderData();
    const auto revision = store.renderRevision();

    const auto floats = std::vector<float>{3.0F, 4.0F, 5.0F, 6.0F};
    store.appendFloats(floats.data(), 2);

    QVERIFY(store.renderRevision() != revision);
    QVERIFY(store.onlyAppendedSince(revision));
    QCOMPARE(renderValues(store), (std::vector<float>{1.0F, 2.0F, 3.0F, 4.0F, 5.0F, 6.0F}));

    const auto point = std::array<double, 2>{7.0, 8.0};
    store.replace(0, point.data());
    QVERIFY(!store.onlyAppendedSince(revision));
}

void DataPointStoreTest::appendExtendsTheRenderDataInPlace()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::X, linear(kEpochMs, kEpochMs + 10.0));
    store.setDouble({kEpochMs, 1.0}, 1);
    std::ignore = store.renderData();
    const auto revision = store.renderRevision();

    const auto point = std::array<double, 2>{kEpochMs + 1.0, 2.0};
    store.append(point.data());

    QVERIFY(store.renderRevision() != revision);
    QVERIFY(store.onlyAppendedSince(revision));
    QCOMPARE(store.renderCount(), 2);
    const auto render = renderValues(store);
    QCOMPARE(render.size(), std::size_t{4});
    QCOMPARE(render[2], 1.0F);
    QCOMPARE(render[3], 1.0F);
}

void DataPointStoreTest::appendRebuildsWhenTheOriginIsUnsettled()
{
    auto store = xyStore();
    store.setDouble({kNaN, kNaN}, 1);
    std::ignore = store.renderData();

    const auto point = std::array<double, 2>{kEpochMs, 2.0};
    store.append(point.data());

    const auto render = renderValues(store);
    QCOMPARE(store.renderOrigin(Dimension::X), kEpochMs);
    QCOMPARE(render[2], 0.0F);
}

void DataPointStoreTest::replaceUpdatesTheRenderDataInPlace()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::X, linear(kEpochMs, kEpochMs + 10.0));
    store.setDouble({kEpochMs, 1.0, kEpochMs + 1.0, 2.0}, 2);
    const auto* renderBuffer = store.renderData().data();
    const auto revision = store.renderRevision();

    const auto point = std::array<double, 2>{kEpochMs + 3.0, 5.0};
    store.replace(1, point.data());

    QVERIFY(store.renderRevision() != revision);
    QCOMPARE(store.count(), 2);
    QCOMPARE(store.value(1, 0), kEpochMs + 3.0);
    QCOMPARE(store.renderData().data(), renderBuffer);
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 3.0F, 4.0F}));
}

void DataPointStoreTest::replacePromotesFloatData()
{
    auto store = xyStore();
    store.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2);
    const auto point = std::array<double, 2>{kEpochMs, 6.0};

    store.replace(0, point.data());

    QVERIFY(store.isDouble());
    QCOMPARE(store.value(0, 0), kEpochMs);
    QCOMPARE(store.value(1, 1), 4.0);
}

void DataPointStoreTest::replaceKeepsAttributesAndCategories()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, RangeRule::WholeDataPoint, 1}};
    store.setDouble({1.0, 2.0, 3.0, 4.0}, 2, {10.0F, 20.0F});
    store.setCategories({0, 1});
    std::ignore = store.renderData();

    const auto point = std::array<double, 2>{5.0, 6.0};
    store.replace(1, point.data());

    QCOMPARE(store.categories(), (std::vector<int>{0, 1}));
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 10.0F, 0.0F, 4.0F, 4.0F, 20.0F, 0.0F}));
}

void DataPointStoreTest::replaceKeepsLogarithmicDimensionsUnshifted()
{
    auto store = xyStore();
    store.setDimensionState(Dimension::Y, logarithmic(1.0, 1000.0));
    store.setDouble({100.0, 10.0, 200.0, 100.0}, 2);
    std::ignore = store.renderData();

    // Written in place, the X origin stays at the replaced coordinate; a rebuild would move it.
    const auto point = std::array<double, 2>{150.0, 1000.0};
    store.replace(0, point.data());

    QCOMPARE(store.renderOrigin(Dimension::X), 100.0);
    QCOMPARE(store.renderOrigin(Dimension::Y), 0.0);
    QCOMPARE(renderValues(store), (std::vector<float>{50.0F, 1000.0F, 100.0F, 100.0F}));
}

void DataPointStoreTest::replaceLeavesAnInvalidDataPointOut()
{
    auto store = xyStore();
    store.setDouble({1.0, 2.0, 3.0, 4.0, 5.0, 6.0}, 3);
    store.setSkipInvalid(true);
    QCOMPARE(store.renderCount(), 3);

    const auto point = std::array<double, 2>{3.0, kNaN};
    store.replace(1, point.data());

    QCOMPARE(store.renderCount(), 2);
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 4.0F, 4.0F}));
}

void DataPointStoreTest::replaceKeepsTheDrawnDataPoints()
{
    auto store = xyStore();
    store.setDouble({1.0, 2.0, 3.0, 4.0}, 2);
    std::ignore = store.setDrawn({1.0, 2.0, 3.0, 4.0}, 2);
    std::ignore = store.renderData();

    const auto point = std::array<double, 2>{3.0, 9.0};
    store.replace(1, point.data());

    QCOMPARE(store.value(1, 1), 9.0);
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 2.0F, 2.0F}));
    store.clearDrawn();
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 2.0F, 7.0F}));
}

void DataPointStoreTest::replaceMovesInterleavedAttributesOutOfFloatData()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, RangeRule::WholeDataPoint, 1}};
    store.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2, {10.0F, 20.0F});

    const auto point = std::array<double, 2>{5.0, 6.0};
    store.replace(0, point.data());

    QVERIFY(store.isDouble());
    QCOMPARE(store.attribute(0), 10.0F);
    QCOMPARE(store.attribute(1), 20.0F);
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 10.0F, 0.0F, -2.0F, -2.0F, 20.0F, 0.0F}));
}

void DataPointStoreTest::floatAttributesAreInterleaved()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, RangeRule::WholeDataPoint, 1}};

    store.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2, {10.0F, 20.0F});

    QVERIFY(store.hasAttributes());
    QVERIFY(!store.splitsAttributes());
    QCOMPARE(store.renderStride(), 3);
    QCOMPARE(renderValues(store), (std::vector<float>{1.0F, 2.0F, 10.0F, 3.0F, 4.0F, 20.0F}));
    QCOMPARE(store.attribute(1), 20.0F);
    QCOMPARE(store.view().value(1, 1), 4.0);
    QCOMPARE(store.attributes().stride, 3);
}

void DataPointStoreTest::attributesCanBeReplacedOnFloatData()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, RangeRule::WholeDataPoint, 1}};
    store.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2);
    QVERIFY(!store.hasAttributes());
    QVERIFY(std::isnan(store.attribute(0)));

    // Double attributes promote the data points, which then render relative to the first one.
    store.setAttributes({7.0, 8.0 + 1.0e-9});
    QVERIFY(store.isDouble());
    QCOMPARE(store.attribute(1), 8.0 + 1.0e-9);
    QCOMPARE(store.value(1, 0), 3.0);
    // Each double attribute renders as its float high part and the float remainder.
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 7.0F, 0.0F, 2.0F, 2.0F, 8.0F, static_cast<float>((8.0 + 1.0e-9) - 8.0)}));

    store.setFloat({1.0F, 2.0F, 3.0F, 4.0F}, 2, {7.0F, 8.0F});
    store.setAttributes({});
    QVERIFY(!store.isDouble());
    QCOMPARE(renderValues(store), (std::vector<float>{1.0F, 2.0F, 3.0F, 4.0F}));
}

void DataPointStoreTest::doubleAttributesFollowTheCoordinatesInRenderData()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, RangeRule::WholeDataPoint, 1}};
    store.setDouble({kEpochMs, 1.0, kEpochMs + 2.0, 3.0}, 2, {10.0F, 20.0F});

    QVERIFY(store.splitsAttributes());
    QCOMPARE(store.renderStride(), 4);
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 10.0F, 0.0F, 2.0F, 2.0F, 20.0F, 0.0F}));
    QCOMPARE(store.attributes().stride, 1);

    store.promoteToDouble();
    QCOMPARE(store.attribute(1), 20.0F);
}

void DataPointStoreTest::drawnDataPointsReplaceTheRenderedOnes()
{
    auto store = xyStore();
    store.setFloat({1.0F, 2.0F}, 1);

    store.setDrawn({kEpochMs, 5.0, kEpochMs + 1.0, 6.0}, 2);

    QVERIFY(store.hasDrawn());
    QCOMPARE(store.count(), 1);
    QCOMPARE(store.view().count, 1);
    QCOMPARE(store.drawnView().count, 2);
    QCOMPARE(store.renderCount(), 2);
    QCOMPARE(store.renderOrigin(Dimension::X), kEpochMs);
    QCOMPARE(renderValues(store), (std::vector<float>{0.0F, 0.0F, 1.0F, 1.0F}));
    QCOMPARE(store.ranges(false, false).x->max, 1.0);

    store.clearDrawn();
    QCOMPARE(renderValues(store), (std::vector<float>{1.0F, 2.0F}));
    QCOMPARE(store.renderOrigin(Dimension::X), 0.0);
}

void DataPointStoreTest::skipInvalidLeavesInvalidDataPointsOut()
{
    auto floats = xyStore();
    floats.setFloat({1.0F, 2.0F, std::numeric_limits<float>::quiet_NaN(), 3.0F, 4.0F, 5.0F}, 3);
    floats.setSkipInvalid(true);
    QCOMPARE(floats.renderCount(), 2);
    QCOMPARE(renderValues(floats), (std::vector<float>{1.0F, 2.0F, 4.0F, 5.0F}));
    QCOMPARE(floats.renderedView().value(1, 0), 4.0);
    QCOMPARE(floats.drawnView().count, 3);
    QCOMPARE(floats.view().count, 3);

    auto doubles = xyStore();
    doubles.setDouble({kEpochMs, 1.0, kEpochMs + 1.0, kInf, kEpochMs + 2.0, 3.0}, 3);
    doubles.setSkipInvalid(true);
    QCOMPARE(renderValues(doubles), (std::vector<float>{0.0F, 0.0F, 2.0F, 2.0F}));
    QCOMPARE(doubles.renderedView().value(1, 0), kEpochMs + 2.0);

    auto valid = xyStore();
    valid.setFloat({1.0F, 2.0F}, 1);
    const auto* buffer = valid.renderData().data();
    valid.setSkipInvalid(true);
    QCOMPARE(valid.renderData().data(), buffer);
}

void DataPointStoreTest::skipInvalidFollowsTheScale()
{
    auto store = xyStore();
    store.setFloat({1.0F, 0.0F, 2.0F, 3.0F}, 2);
    store.setSkipInvalid(true);
    QCOMPARE(store.renderCount(), 2);

    store.setDimensionState(Dimension::Y, logarithmic(1.0, 10.0));
    QCOMPARE(store.renderCount(), 1);
    QCOMPARE(renderValues(store), (std::vector<float>{2.0F, 3.0F}));

    store.setSkipInvalid(false);
    QCOMPARE(store.renderCount(), 2);
}

void DataPointStoreTest::categoriesFollowTheDataPoints()
{
    auto store = xyStore();
    store.setDouble({1.0, 2.0, 3.0, 4.0}, 2);
    store.setCategories({0, 1});
    QVERIFY(store.hasCategories());

    const auto point = std::array<double, 2>{5.0, 6.0};
    store.append(point.data());
    QCOMPARE(store.categories(), (std::vector<int>{0, 1, -1}));

    store.setDouble({5.0, 6.0, 7.0, 8.0}, 2);
    QVERIFY(!store.hasCategories());
}

void DataPointStoreTest::clearEmptiesTheStore()
{
    auto store = DataPointStore{DataPointStore::Layout{{Dimension::X, Dimension::Y}, RangeRule::WholeDataPoint, 1}};
    store.setDouble({1.0, 2.0}, 1, {3.0F});
    const auto revision = store.renderRevision();

    store.clear();

    QCOMPARE(store.count(), 0);
    QVERIFY(!store.isDouble());
    QVERIFY(!store.hasAttributes());
    QCOMPARE(store.renderCount(), 0);
    QVERIFY(store.renderData().empty());
    QVERIFY(store.renderRevision() != revision);
}

} // namespace QAccelPlot

QTEST_APPLESS_MAIN(QAccelPlot::DataPointStoreTest)
#include "tst_data_point_store.moc"
