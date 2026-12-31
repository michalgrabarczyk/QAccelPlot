//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/axis/AxisLabel.hpp"
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/axis/internal/AxisLabelLayout.hpp"
#include "QAccelPlot/axis/internal/AxisLabelPainter.hpp"
#include "QAccelPlot/axis/internal/RangeGesture.hpp"
#include "QAccelPlot/internal/AspectLock.hpp"
#include "QAccelPlot/internal/DataFitRange.hpp"
#include "QAccelPlot/internal/EffectiveLimits.hpp"
#include "QAccelPlot/internal/Hover.hpp"
#include "QAccelPlot/internal/QueuedOnce.hpp"
#include "QAccelPlot/series/PlotSeries.hpp"

#include <algorithm>
#include <limits>
#include <utility>

#include <QFontMetricsF>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>

#include <cmath>

namespace QAccelPlot {

namespace {

constexpr auto kMinZoomScaleFactor = 0.0;
constexpr auto kMaxZoomScaleFactor = 1.0;
// Data range of an axis whose series have no data.
constexpr auto kFallbackDataMin = 0.0;
constexpr auto kFallbackDataMax = 1.0;
// Upper end of a log scale's viewport range when neither its bounds nor the data are positive.
constexpr auto kLogFallbackMaximum = 1.0;
// Upper end divided by lower end of a log scale's viewport range when the data gives no lower end.
constexpr auto kLogFallbackRatio = 1000.0;
constexpr auto kHorizontalLabelOverflow = 25.0;
constexpr auto kVerticalLabelOverflow = 10.0;

}

Axis::Axis(QQuickItem* parent, Side side)
    : QQuickPaintedItem(parent)
    , label_(new AxisLabel(this))
    , limits_(new AxisLimits(this))
    , autoScroll_(new AxisAutoScroll(this))
    , ticker_(new AxisTicker(this))
{
    label_->setDefaultColor(baselineColor_);
    setAcceptHoverEvents(Internal::hoverAllowedByEnvironment());
    setAcceptedMouseButtons(Qt::LeftButton);
    connect(ticker_, &AxisTicker::tickColorChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLabelColorChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickCountChanged, this, &Axis::invalidateTicks);
    connect(ticker_, &AxisTicker::subtickCountChanged, this, &Axis::invalidateTicks);
    connect(ticker_, &AxisTicker::tickPlacementChanged, this, &Axis::invalidateTicks);
    connect(ticker_, &AxisTicker::tickValuesChanged, this, &Axis::invalidateTicks);
    connect(ticker_, &AxisTicker::subtickValuesChanged, this, &Axis::invalidateTicks);
    connect(ticker_, &AxisTicker::tickLengthChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::subtickLengthChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLengthInChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLengthOutChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::subtickLengthInChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::subtickLengthOutChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::subtickColorChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickWidthChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::subtickWidthChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLabelPaddingChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLabelRotationChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLabelFontChanged, this, [this]() { update(); });
    connect(ticker_, &AxisTicker::tickLabelFormatterChanged, this, &Axis::invalidateTicks);
    connect(ticker_, &AxisTicker::tickLabelFormatChanged, this, &Axis::invalidateTicks);
    connectLabel();
    connect(limits_, &AxisLimits::lowerBoundChanged, this, &Axis::scheduleLimitsCheck);
    connect(limits_, &AxisLimits::upperBoundChanged, this, &Axis::scheduleLimitsCheck);
    connect(limits_, &AxisLimits::minSpanChanged, this, &Axis::scheduleLimitsCheck);
    connect(autoScroll_, &AxisAutoScroll::spanChanged, this, [this]() {
        scrollSpan_ = autoScroll_->span();
        checkAutoScrollConflicts();
        followData();
    });
    connect(autoScroll_, &AxisAutoScroll::pausedChanged, this, &Axis::scrollToNewest);
    // An attached plot checks the limits after a range change itself.
    connect(this, &Axis::rangeChanged, this, [this]() {
        if (!attachedPlot() && (limits_->isRestrictive() || needsPositiveViewport())) {
            scheduleLimitsCheck();
        }
    });
    setSide(side);
    invalidateTicks();
}

qreal Axis::viewportMin() const
{
    return viewportMin_;
}

void Axis::setViewportMin(const qreal m)
{
    if (nearlyEqual(viewportMin_, m)) {
        return;
    }
    viewportMin_ = m;
    requestBound(&Range::min, m);
    emit viewportMinChanged();
    emit rangeChanged();
    invalidateTicks();
}

qreal Axis::viewportMax() const
{
    return viewportMax_;
}

void Axis::setViewportMax(const qreal m)
{
    if (nearlyEqual(viewportMax_, m)) {
        return;
    }
    viewportMax_ = m;
    requestBound(&Range::max, m);
    emit viewportMaxChanged();
    emit rangeChanged();
    invalidateTicks();
}

void Axis::setViewportRange(const qreal min, const qreal max)
{
    if (nearlyEqual(viewportMin_, min) && nearlyEqual(viewportMax_, max)) {
        return;
    }
    requestedRange_ = {min, max};
    requestedPivot_.reset();
    changeViewportRange({min, max});
}

qreal Axis::dataMin() const
{
    ensureDataRange();
    return dataMin_;
}

void Axis::setDataMin(const qreal m)
{
    ensureDataRange();
    markApplicationDataRange();
    const auto hadRoom = std::exchange(fitRoom_.below, false);
    if (nearlyEqual(dataMin_, m)) {
        if (hadRoom) {
            followData();
        }
        return;
    }
    dataMin_ = m;
    emit dataMinChanged();
    followData();
}

qreal Axis::dataMax() const
{
    ensureDataRange();
    return dataMax_;
}

void Axis::setDataMax(const qreal m)
{
    ensureDataRange();
    markApplicationDataRange();
    const auto hadRoom = std::exchange(fitRoom_.above, false);
    if (nearlyEqual(dataMax_, m)) {
        if (hadRoom) {
            followData();
        }
        return;
    }
    dataMax_ = m;
    emit dataMaxChanged();
    followData();
}

void Axis::setDataRange(const qreal min, const qreal max)
{
    dataRangeStale_ = false;
    fitRoom_ = {};
    markApplicationDataRange();
    setDataRangeValues(min, max);
    followData();
}

bool Axis::hasDataRange() const
{
    ensureDataRange();
    return dataRangeOrigin_ != DataRangeOrigin::None;
}

Qt::Orientation Axis::orientation() const
{
    return orientation_;
}

void Axis::setOrientation(const Qt::Orientation o)
{
    if (orientation_ == o) {
        return;
    }
    orientation_ = o;
    emit orientationChanged();
    label_->setDefaultRotation(defaultLabelRotation());
    update();
}

AxisLabel* Axis::label() const
{
    return label_;
}

Axis::Side Axis::side() const
{
    return side_;
}

void Axis::setSide(Side s)
{
    if (side_ == s) {
        return;
    }
    side_ = s;
    if (s == Left || s == Right) {
        setOrientation(Qt::Vertical);
    } else {
        setOrientation(Qt::Horizontal);
    }
    label_->setDefaultRotation(defaultLabelRotation());
    emit sideChanged();
    update();
}

bool Axis::hovered() const
{
    return hovered_;
}

bool Axis::hoverEnabled() const
{
    return hoverEnabled_;
}

void Axis::setHoverEnabled(const bool enabled)
{
    if (hoverEnabled_ == enabled) {
        return;
    }
    hoverEnabled_ = enabled;
    setAcceptHoverEvents(enabled && Internal::hoverAllowedByEnvironment());
    if (!enabled) {
        // Qt would send the leave only on the next frame, and Qt older than 6.3 not at all.
        setHovered(false);
    }
    emit hoverEnabledChanged();
}

QColor Axis::baselineColor() const
{
    return baselineColor_;
}

void Axis::setBaselineColor(const QColor& c)
{
    if (baselineColor_ == c) {
        return;
    }
    baselineColor_ = c;
    label_->setDefaultColor(c);
    emit baselineColorChanged();
    update();
}

qreal Axis::baselineWidth() const
{
    return baselineWidth_;
}

void Axis::setBaselineWidth(const qreal width)
{
    const auto clampedWidth = std::max(qreal{0.0}, width);
    if (nearlyEqual(baselineWidth_, clampedWidth)) {
        return;
    }
    baselineWidth_ = clampedWidth;
    emit baselineWidthChanged();
    update();
}

QColor Axis::hoverColor() const
{
    return hoverColor_;
}

void Axis::setHoverColor(const QColor& c)
{
    if (hoverColor_ == c) {
        return;
    }
    hoverColor_ = c;
    emit hoverColorChanged();
    update();
}

qreal Axis::baselinePadding() const
{
    return baselinePadding_;
}

void Axis::setBaselinePadding(const qreal padding)
{
    if (nearlyEqual(baselinePadding_, padding)) {
        return;
    }
    baselinePadding_ = padding;
    emit baselinePaddingChanged();
    update();
}

qreal Axis::layoutSize() const
{
    return layoutSize_;
}

void Axis::setLayoutSize(const qreal size)
{
    const auto clampedSize = std::max(qreal{0.0}, size);
    if (nearlyEqual(layoutSize_, clampedSize)) {
        return;
    }
    layoutSize_ = clampedSize;
    emit layoutSizeChanged();
}

AxisTicker* Axis::ticker() const
{
    return ticker_;
}

QString Axis::unitText() const
{
    return ticks_.unitText;
}

bool Axis::logScale() const
{
    return logScale_;
}

void Axis::setLogScale(const bool on)
{
    if (logScale_ == on) {
        return;
    }
    logScale_ = on;
    emit logScaleChanged();
    // The series have now reported their data ranges for the new scale. Without data, which may still follow, the
    // check queued by rangeChanged() replaces the bound.
    if (needsPositiveViewport() && hasDataRange()) {
        setLimitedViewportRange(currentViewportRequest(), Internal::ViewportChange::Refresh);
    }
    emit rangeChanged(); // force curves to rebuild
    invalidateTicks();
    if (!std::isnan(autoScroll_->span())) {
        checkAutoScrollConflicts();
        followData();
    }
}

qreal Axis::zoomScaleFactor() const
{
    return zoomScaleFactor_;
}

void Axis::setZoomScaleFactor(const qreal factor)
{
    if (std::isnan(factor)) {
        return;
    }
    const auto clampedFactor = std::clamp(factor, kMinZoomScaleFactor, kMaxZoomScaleFactor);
    if (nearlyEqual(zoomScaleFactor_, clampedFactor)) {
        return;
    }
    zoomScaleFactor_ = clampedFactor;
    emit zoomScaleFactorChanged();
}

bool Axis::autoRescale() const
{
    return autoRescale_;
}

void Axis::setAutoRescale(const bool on)
{
    if (autoRescale_ == on) {
        return;
    }
    autoRescale_ = on;
    emit autoRescaleChanged();
    checkAutoScrollConflicts();
    followData();
}

qreal Axis::rangePadding() const
{
    return rangePadding_;
}

void Axis::setRangePadding(const qreal padding)
{
    if (!std::isfinite(padding) || padding < 0.0) {
        qCWarning(lcQAccelPlot) << "Axis.rangePadding must be finite and not negative, ignoring" << padding;
        return;
    }
    if (nearlyEqual(rangePadding_, padding)) {
        return;
    }
    rangePadding_ = padding;
    emit rangePaddingChanged();
    followData();
}

Axis* Axis::aspectAxis() const
{
    return aspectAxis_;
}

void Axis::setAspectAxis(Axis* axis)
{
    if (aspectAxis_ == axis) {
        return;
    }
    aspectAxis_ = axis;
    emit aspectAxisChanged();
}

qreal Axis::aspectRatio() const
{
    return aspectRatio_;
}

void Axis::setAspectRatio(const qreal ratio)
{
    if (!std::isfinite(ratio) || ratio <= 0.0) {
        qCWarning(lcQAccelPlot) << "Axis.aspectRatio must be positive and finite, ignoring" << ratio;
        return;
    }
    if (nearlyEqual(aspectRatio_, ratio)) {
        return;
    }
    aspectRatio_ = ratio;
    emit aspectRatioChanged();
}

InteractionNS::Interactions Axis::interactions() const
{
    return interactions_;
}

void Axis::setInteractions(const InteractionNS::Interactions interactions)
{
    if (interactions_ == interactions) {
        return;
    }
    interactions_ = interactions;
    emit interactionsChanged();
}

bool Axis::allows(const Interaction interaction) const
{
    return interactions_.testFlag(interaction);
}

AxisLimits* Axis::limits() const
{
    return limits_;
}

AxisAutoScroll* Axis::autoScroll() const
{
    return autoScroll_;
}

void Axis::toggleLogScale()
{
    setLogScale(!logScale_);
}

void Axis::rescaleToData()
{
    if (!hasDataRange()) {
        return;
    }
    setLimitedViewportRange(dataFitRequest(), Internal::ViewportChange::Request);
}

void Axis::paint(QPainter* painter)
{
    const auto r = contentsBoundingRect();
    const auto labelOv = labelOverflow();

    // Data rect: area corresponding to data/ticks (excluding label overflow margins)
    const auto labelOverflowBothEnds = 2.0 * labelOv;
    auto dataRect = r;
    if (orientation_ == Qt::Horizontal) {
        dataRect = QRectF(labelOv, r.y(), r.width() - labelOverflowBothEnds, r.height());
    } else {
        dataRect = QRectF(r.x(), labelOv, r.width(), r.height() - labelOverflowBothEnds);
    }

    // Ensure the axis line is far enough from the item edge to show inward ticks
    const auto maxIn = std::max(static_cast<qreal>(ticker_->tickLengthIn()), static_cast<qreal>(ticker_->subtickLengthIn()));
    const auto pad = std::max(baselinePadding_, maxIn);
    const auto overlap = pad - baselinePadding_;

    // Fill only the axis area, not the overlap or label overflow regions
    auto bgRect = dataRect;
    if (overlap > 0) {
        if (orientation_ == Qt::Horizontal) {
            if (side_ == Bottom) {
                bgRect.setTop(bgRect.top() + overlap);
            } else {
                bgRect.setBottom(bgRect.bottom() - overlap);
            }
        } else {
            if (side_ == Left) {
                bgRect.setRight(bgRect.right() - overlap);
            } else {
                bgRect.setLeft(bgRect.left() + overlap);
            }
        }
    }

    // Determine axis position based on side with padding inward
    auto axisX = qreal{0};
    auto axisY = qreal{0};
    if (orientation_ == Qt::Horizontal) {
        axisY = (side_ == Bottom) ? pad : dataRect.height() - pad;
    } else {
        axisX = (side_ == Right) ? pad : dataRect.width() - pad;
    }

    auto axisPen = QPen(hovered_ ? hoverColor_ : baselineColor_);
    axisPen.setWidthF(baselineWidth_);
    painter->setPen(axisPen);

    // Draw baseline — only across data area
    const auto start = (orientation_ == Qt::Horizontal) ? QPointF{dataRect.x(), axisY} : QPointF{axisX, dataRect.y()};
    const auto end = (orientation_ == Qt::Horizontal) ? QPointF{dataRect.x() + dataRect.width(), axisY} : QPointF{axisX, dataRect.y() + dataRect.height()};
    painter->drawLine(start, end);

    auto tickPen = QPen(hovered_ ? hoverColor_ : ticker_->tickColor());
    tickPen.setWidthF(ticker_->tickWidth());
    painter->setPen(tickPen);

    auto tickPainterParams = AxisTickPainter::Params{};
    tickPainterParams.orientation = orientation_;
    tickPainterParams.side = side_;
    tickPainterParams.hovered = hovered_;
    tickPainterParams.ticker = ticker_;
    tickPainterParams.hoverColor = hoverColor_;
    tickPainterParams.defaultSubtickColor = ticker_->subtickColor();
    tickPainterParams.clampEdgeLabels = clampEdgeLabels_;
    tickPainterParams.labelOverflow = labelOv;

    // Only draw the ticks computed in updatePolish(): this may run on the render thread, where the
    // formatter (and any tickLabel JS callback) must not be called.
    AxisTickPainter::paintTicks(
        painter, dataRect, axisX, axisY, tickPainterParams, ticks_, [this](const auto value, const auto length) { return coordToPixel(value, length); });

    paintLabel(painter, dataRect, axisX, axisY);
}

qreal Axis::inwardTickOverlap() const
{
    const auto maxIn = std::max(static_cast<qreal>(ticker_->tickLengthIn()), static_cast<qreal>(ticker_->subtickLengthIn()));
    return std::max(0.0, maxIn - baselinePadding_);
}

qreal Axis::labelOverflow() const
{
    if (!extendWidgetForLabels_) {
        return 0.0;
    }
    return (orientation_ == Qt::Horizontal) ? kHorizontalLabelOverflow : kVerticalLabelOverflow;
}

AxisMapping Axis::mapping() const
{
    auto result = AxisMapping{};
    result.logarithmic = logScale_;
    result.flipped = orientation_ == Qt::Vertical;
    if (logScale_ && (viewportMin_ <= 0 || viewportMax_ <= 0)) {
        return result;
    }
    result.origin = result.toMapped(viewportMin_);
    result.span = result.toMapped(viewportMax_) - result.origin;
    result.valid = std::isfinite(result.origin) && std::isfinite(result.span) && !nearlyEqual(result.span, 0.0);
    return result;
}

qreal Axis::coordToPixel(const qreal value, const qreal length) const
{
    if (logScale_ && (value <= 0 || viewportMin_ <= 0 || viewportMax_ <= 0)) {
        qCDebug(lcQAccelPlot) << "non-positive value or viewport bounds (value=" << value << "viewportMin=" << viewportMin_ << "viewportMax=" << viewportMax_
                              << "), returning 0";
        return 0;
    }
    const auto axisMapping = mapping();
    if (nearlyEqual(axisMapping.span, 0.0)) {
        qCDebug(lcQAccelPlot) << "zero range (viewportMin=" << viewportMin_ << "viewportMax=" << viewportMax_ << "), returning 0";
        return 0;
    }
    return axisMapping.toPixel(value, length);
}

qreal Axis::pixelToCoord(const qreal pos, const qreal length) const
{
    if (nearlyEqual(length, 0.0)) {
        qCDebug(lcQAccelPlot) << "zero length, returning 0";
        return 0;
    }
    if (logScale_ && (viewportMin_ <= 0 || viewportMax_ <= 0)) {
        qCDebug(lcQAccelPlot) << "non-positive viewport bounds (viewportMin=" << viewportMin_ << "viewportMax=" << viewportMax_ << "), returning 0";
        return 0;
    }
    return mapping().toCoord(pos, length);
}

QString Axis::formatValue(const qreal value, const qreal length) const
{
    if (!std::isfinite(value)) {
        return {};
    }
    return ticker_->tickLabelFormatter()->formatValue(value, valueResolution(value, length), valueFormat());
}

void Axis::addDataRangeSource(const PlotSeries* series, const Qt::Orientation dimension)
{
    dataRangeSources_.append(DataRangeSource{series, dimension});
    invalidateDataRange();
}

void Axis::removeDataRangeSource(const PlotSeries* series, const Qt::Orientation dimension)
{
    const auto removed
        = dataRangeSources_.removeIf([series, dimension](const DataRangeSource& source) { return source.series == series && source.dimension == dimension; });
    if (removed > 0) {
        invalidateDataRange();
    }
}

void Axis::invalidateDataRange()
{
    const auto followsData = autoScrollInEffect() ? !autoScroll_->paused() : autoRescale_;
    if (!followsData) {
        if (!std::exchange(dataRangeStale_, true)) {
            // The new range is not computed until it is read, so this only announces that it may differ.
            emit dataMinChanged();
            emit dataMaxChanged();
        }
        return;
    }

    const auto previousMin = dataMin_;
    const auto previousMax = dataMax_;
    dataRangeStale_ = true;
    ensureDataRange();
    if (!nearlyEqual(previousMin, dataMin_)) {
        emit dataMinChanged();
    }
    if (!nearlyEqual(previousMax, dataMax_)) {
        emit dataMaxChanged();
    }
    // Without series data the viewport is kept, whether the data range is the application's or the fallback.
    if (dataRangeOrigin_ == DataRangeOrigin::Series) {
        followData();
    }
}

void Axis::ensureDataRange() const
{
    if (!std::exchange(dataRangeStale_, false)) {
        return;
    }

    const auto rangeOf
        = [](const DataRangeSource& source) { return source.dimension == Qt::Horizontal ? source.series->xDataRange() : source.series->yDataRange(); };
    auto ranges = RangeAccumulator{};
    for (const auto& source : dataRangeSources_) {
        ranges.include(rangeOf(source));
    }

    fitRoom_ = {};
    if (const auto range = ranges.range()) {
        // A shape that another series reaches past has a size without room.
        for (const auto& source : dataRangeSources_) {
            if (const auto sourceRange = rangeOf(source)) {
                const auto room = source.series->fitRoom(source.dimension);
                fitRoom_.below = fitRoom_.below || (room.below && sourceRange->min <= range->min);
                fitRoom_.above = fitRoom_.above || (room.above && sourceRange->max >= range->max);
            }
        }
        dataMin_ = range->min;
        dataMax_ = range->max;
        dataRangeOrigin_ = DataRangeOrigin::Series;
    } else if (dataRangeOrigin_ == DataRangeOrigin::Series) {
        // A series that never had data must not replace an application-set data range.
        dataMin_ = kFallbackDataMin;
        dataMax_ = kFallbackDataMax;
        dataRangeOrigin_ = DataRangeOrigin::None;
    }
}

void Axis::setDataRangeValues(const qreal min, const qreal max)
{
    const auto minChanged = !nearlyEqual(dataMin_, min);
    const auto maxChanged = !nearlyEqual(dataMax_, max);
    dataMin_ = min;
    dataMax_ = max;
    if (minChanged) {
        emit dataMinChanged();
    }
    if (maxChanged) {
        emit dataMaxChanged();
    }
}

void Axis::markApplicationDataRange()
{
    if (dataRangeOrigin_ == DataRangeOrigin::None) {
        dataRangeOrigin_ = DataRangeOrigin::Application;
    }
}

void Axis::followData()
{
    if (autoScrollInEffect()) {
        scrollToNewest();
    } else if (autoRescale_ && isComponentComplete()) {
        // QML assigns the declared bounds one by one, so an unfinished viewport may look reversed.
        rescaleToData();
    }
}

bool Axis::autoScrollInEffect() const
{
    return !std::isnan(autoScroll_->span()) && !logScale_;
}

void Axis::checkAutoScrollConflicts()
{
    // Properties that QML has not assigned yet may still resolve the conflict.
    if (!isComponentComplete()) {
        return;
    }
    const auto spanSet = !std::isnan(autoScroll_->span());
    const auto logScaleConflict = spanSet && logScale_;
    const auto autoRescaleConflict = spanSet && !logScale_ && autoRescale_;
    if (!std::exchange(logScaleConflict_, logScaleConflict) && logScaleConflict) {
        qCWarning(lcQAccelPlot) << "Axis.autoScroll has no effect on a log scale";
    }
    if (!std::exchange(autoRescaleConflict_, autoRescaleConflict) && autoRescaleConflict) {
        qCWarning(lcQAccelPlot) << "Axis.autoScroll replaces autoRescale on the same axis";
    }
}

bool Axis::isScrolling() const
{
    return autoScrollInEffect() && !autoScroll_->paused() && hasDataRange();
}

Internal::ViewportRequest Axis::scrollRequest(const qreal span)
{
    const auto newest = dataMax();
    const auto oldest = newest - span;
    // Rounding may swallow a span that is tiny next to the newest value.
    if (!std::isfinite(oldest) || nearlyEqual(oldest, newest)) {
        return {this, {viewportMin_, viewportMax_}};
    }
    // A gap past the limits would shift the older end.
    const auto gap = std::min(rangePadding_ * span, roomAfterNewest());
    const auto end = std::min(std::numeric_limits<qreal>::max(), newest + gap);
    const auto range = viewportMin_ > viewportMax_ ? Range{end, oldest} : Range{oldest, end};
    return {this, range, newestPivot(range)};
}

qreal Axis::roomAfterNewest() const
{
    const auto upperLimit = Internal::EffectiveLimits(this).interval().max;
    return std::isnan(upperLimit) ? std::numeric_limits<qreal>::infinity() : std::max(qreal{0.0}, upperLimit - dataMax());
}

qreal Axis::scrolledDataSpan(const Range& range) const
{
    const auto length = Internal::dataLengthOf(range);
    // The second one is larger where the limits cut the gap.
    return std::max(length / (1.0 + rangePadding_), length - roomAfterNewest());
}

void Axis::scrollToNewest()
{
    // QML assigns the declared viewport, which holds the direction, in no guaranteed order.
    if (!isComponentComplete() || !isScrolling()) {
        return;
    }
    // A changed range would cancel the selection. The plot scrolls again when the selection ends.
    const auto* plot = attachedPlot();
    if (!plot || !plot->isSelectingRectangle()) {
        setLimitedViewportRange(scrollRequest(scrollSpan_), Internal::ViewportChange::Request);
    }
}

qreal Axis::newestPivot(const Range& range) const
{
    const auto share = scrolledDataSpan(range) / Internal::dataLengthOf(range);
    // An empty or overflowing range has no share.
    const auto fromOldest = std::isnan(share) ? 1.0 : share;
    return range.min > range.max ? 1.0 - fromOldest : fromOldest;
}

Range Axis::withoutGapPastLimits(const Range& range) const
{
    const auto end = dataMax() + roomAfterNewest();
    if (!isScrolling() || !(rangePadding_ > 0.0) || std::max(range.min, range.max) <= end || std::min(range.min, range.max) >= end) {
        return range;
    }
    return range.min > range.max ? Range{end, range.max} : Range{range.min, end};
}

bool Axis::needsPositiveViewport() const
{
    // QML assigns the scale and the declared bounds in no guaranteed order.
    return logScale_ && isComponentComplete() && std::isfinite(viewportMin_) && std::isfinite(viewportMax_) && std::min(viewportMin_, viewportMax_) <= 0.0;
}

Range Axis::positiveViewportRange()
{
    const auto kept = std::max(viewportMin_, viewportMax_);
    const auto high = kept > 0.0 ? kept : kLogFallbackMaximum;
    auto low = high / kLogFallbackRatio;
    if (hasDataRange() && dataMin() > 0.0) {
        const auto fit = dataFitRequest().range;
        if (kept <= 0.0) {
            return fit;
        }
        // Data that starts above the kept bound would leave only padding in view.
        low = dataFit(0.0).min < high ? std::min(fit.min, fit.max) : low;
    }
    // Limits shift a range that exceeds one bound, which would move the kept bound too.
    const auto lowerLimit = Internal::EffectiveLimits(this).interval().min;
    if (lowerLimit < high) {
        low = std::max(low, lowerLimit);
    }
    return viewportMin_ > viewportMax_ ? Range{high, low} : Range{low, high};
}

Internal::ViewportRequest Axis::currentViewportRequest()
{
    const auto range = withoutGapPastLimits(needsPositiveViewport() ? positiveViewportRange() : Range{viewportMin_, viewportMax_});
    return {this, range, isScrolling() ? newestPivot(range) : Internal::kCenterPivot};
}

Internal::ViewportRequest Axis::lastViewportRequest()
{
    const auto range = withoutGapPastLimits(requestedRange_);
    if (range.min != requestedRange_.min || range.max != requestedRange_.max) {
        return {this, range, newestPivot(range)};
    }
    return {this, range, requestedPivot_.value_or(currentViewportRequest().pivot)};
}

void Axis::showViewportRange(const Range& range, const Internal::ViewportRequest& request)
{
    requestedRange_ = request.range;
    requestedPivot_ = request.pivot;
    if (!nearlyEqual(viewportMin_, range.min) || !nearlyEqual(viewportMax_, range.max)) {
        changeViewportRange(range);
    }
}

void Axis::requestVisibleRange()
{
    requestedRange_ = {viewportMin_, viewportMax_};
    requestedPivot_.reset();
}

void Axis::requestBound(double Range::* const bound, const qreal value)
{
    requestedRange_.*bound = value;
    if ((requestedRange_.min > requestedRange_.max) != (viewportMin_ > viewportMax_)) {
        requestedRange_ = {viewportMin_, viewportMax_};
    }
    requestedPivot_.reset();
}

void Axis::changeViewportRange(const Range& range)
{
    const auto minChanged = !nearlyEqual(viewportMin_, range.min);
    const auto maxChanged = !nearlyEqual(viewportMax_, range.max);
    viewportMin_ = range.min;
    viewportMax_ = range.max;
    if (minChanged) {
        emit viewportMinChanged();
    }
    if (maxChanged) {
        emit viewportMaxChanged();
    }
    emit rangeChanged();
    invalidateTicks();
}

Internal::ViewportRequest Axis::zoomRequest(const qreal factor, const qreal pivot)
{
    const auto viewport = Range{viewportMin_, viewportMax_};
    const auto zoomed = Internal::zoomedRange(viewport, factor, pivot, logScale_);
    if (!isScrolling()) {
        return {this, zoomed, pivot};
    }
    const auto* plot = attachedPlot();
    if (plot && !Internal::aspectLockGroupOf(plot->attachedAxes(), this).members.isEmpty()) {
        // The whole viewport range must scale like those of the locked axes, also where the limits cut the gap.
        return scrollRequest(scrolledDataSpan(zoomed));
    }
    const auto newest = dataMax();
    const auto newestAtMax = 1.0;
    return scrollRequest(Internal::dataLengthOf(Internal::zoomedRange({newest - scrolledDataSpan(viewport), newest}, factor, newestAtMax, logScale_)));
}

Internal::ViewportRequest Axis::doubleClickRequest()
{
    if (autoScrollInEffect()) {
        return scrollRequest(autoScroll_->span());
    }
    return dataFitRequest();
}

Range Axis::dataFit(const qreal padding) const
{
    const auto dataRange = Range{dataMin(), dataMax()};
    const auto exact = Internal::dataFitRange(dataRange, logScale_);
    auto fit = Internal::dataFitRange(dataRange, logScale_, fitRoom_, padding);
    // Limits shift a range that exceeds one bound, so space past it would move the other end away from the data.
    const auto limits = Internal::EffectiveLimits(this).interval();
    if (fit.min < limits.min) {
        fit.min = std::min(exact.min, limits.min);
    }
    if (fit.max > limits.max) {
        fit.max = std::max(exact.max, limits.max);
    }
    return fit;
}

Internal::ViewportRequest Axis::dataFitRequest()
{
    const auto fit = dataFit(rangePadding_);
    return {this, viewportMin_ > viewportMax_ ? Range{fit.max, fit.min} : fit};
}

void Axis::keepZoomedSpan(const bool zoomingIn)
{
    if (!isScrolling()) {
        return;
    }
    // Without the widening of an aspect lock.
    const auto requested = scrolledDataSpan(requestedRange_);
    // The limits may clip the viewport range, so zooming out never gives up a wider span.
    scrollSpan_ = zoomingIn ? requested : std::max(scrollSpan_, requested);
}

void Axis::pauseAutoScroll()
{
    if (autoScrollInEffect()) {
        autoScroll_->setPaused(true);
    }
}

void Axis::resumeAutoScroll()
{
    if (!autoScrollInEffect()) {
        return;
    }
    scrollSpan_ = autoScroll_->span();
    autoScroll_->setPaused(false);
}

void Axis::hoverEnterEvent(QHoverEvent* event)
{
    setHovered(true);
    QQuickPaintedItem::hoverEnterEvent(event);
}

void Axis::hoverLeaveEvent(QHoverEvent* event)
{
    setHovered(false);
    QQuickPaintedItem::hoverLeaveEvent(event);
}

void Axis::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        setFocus(true);
        isDragging_ = true;
        lastMousePos_ = event->position();
        event->accept();
    } else {
        QQuickPaintedItem::mousePressEvent(event);
    }
}

void Axis::mouseMoveEvent(QMouseEvent* event)
{
    if (isDragging_) {
        const auto delta = event->position() - lastMousePos_;
        lastMousePos_ = event->position();
        if (!allows(Interaction::Pan)) {
            event->accept();
            return;
        }

        const auto dataLength = (orientation_ == Qt::Horizontal) ? width() - 2.0 * labelOverflow() : height() - 2.0 * labelOverflow();
        if (nearlyEqual(dataLength, 0.0)) {
            return;
        }

        // The content follows the cursor. Dragging right brings lower values into view. Dragging down
        // brings higher ones, because values grow upward while pixel y grows downward.
        const auto fraction = (orientation_ == Qt::Horizontal) ? -delta.x() / dataLength : delta.y() / dataLength;
        if (fraction != 0.0) {
            pauseAutoScroll();
        }
        setLimitedViewportRange({this, Internal::pannedRange({viewportMin_, viewportMax_}, fraction, logScale_)}, Internal::ViewportChange::Gesture);
        event->accept();
    } else {
        QQuickPaintedItem::mouseMoveEvent(event);
    }
}

void Axis::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && isDragging_) {
        isDragging_ = false;
        event->accept();
    } else {
        QQuickPaintedItem::mouseReleaseEvent(event);
    }
}

void Axis::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        QQuickPaintedItem::mouseDoubleClickEvent(event);
        return;
    }
    // The second press started a drag, whose next move would pan and pause the scrolling that this event resumes.
    isDragging_ = false;
    doubleClickEvent_.reset(*event);
    emit doubleClicked(&doubleClickEvent_);
    auto* plot = attachedPlot();
    if (!doubleClickEvent_.isAccepted() && allows(Interaction::Rescale) && plot) {
        plot->resetAxesByDoubleClick({this});
    }
    // Consumed even when a handler accepted it or Rescale is off, so the plot does not rescale all axes.
    event->accept();
}

void Axis::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_L) {
        toggleLogScale();
        event->accept();
    } else {
        QQuickPaintedItem::keyPressEvent(event);
    }
}

void Axis::updatePolish()
{
    // Runs on the GUI thread before the scene graph sync. Tick labels are formatted here rather than in
    // paint(), because a formatter's tickLabel JS callback must run on the QML engine's thread.
    ticks_ = AxisTickPainter::computeTicks(viewportMin_, viewportMax_, logScale_, ticker_);
    valueFormat_ = ticks_.format;
    label_->setUnitText(ticks_.unitText);
}

void Axis::componentComplete()
{
    QQuickPaintedItem::componentComplete();
    checkAutoScrollConflicts();
    // QML assigns autoRescale, autoScroll, and the declared ranges in no guaranteed order; follow once all are set.
    followData();
    if (needsPositiveViewport()) {
        scheduleLimitsCheck();
    }
    createLabelItem();
}

qreal Axis::valueResolution(const qreal value, const qreal length) const
{
    // Assumed axis length when the caller has no geometry yet.
    constexpr static auto kFallbackLength = qreal{1000.0};
    const auto pixels = std::isfinite(length) && length > 0.0 ? length : kFallbackLength;
    const auto axisMapping = mapping();
    auto perPixel = std::abs(axisMapping.span) / pixels;
    if (logScale_) {
        // A logarithmic pixel covers a constant ratio, so the resolution scales with the value.
        perPixel = std::abs(value) * (std::pow(10.0, perPixel) - 1.0);
    }
    if (!axisMapping.valid || !std::isfinite(perPixel) || !(perPixel > 0.0)) {
        return 0.0;
    }
    // One decimal digit finer than a pixel, so neighboring data points in dense data stay distinguishable.
    return std::pow(10.0, std::floor(std::log10(perPixel)) - 1.0);
}

TickSetFormat Axis::valueFormat() const
{
    if (!valueFormat_) {
        valueFormat_ = AxisTickPainter::computeTicks(viewportMin_, viewportMax_, logScale_, ticker_).format;
    }
    return *valueFormat_;
}

qreal Axis::defaultLabelRotation() const
{
    if (orientation_ == Qt::Horizontal) {
        return 0.0;
    }
    return side_ == Left ? -Internal::kVerticalLabelRotation : Internal::kVerticalLabelRotation;
}

void Axis::paintLabel(QPainter* painter, const QRectF& r, const qreal axisX, const qreal axisY) const
{
    if (labelItem_.item()) {
        return;
    }
    const auto color = hovered_ ? hoverColor_ : label_->color();
    if (orientation_ == Qt::Horizontal) {
        Internal::paintAxisLabel(painter, *label_, r, axisY, side_ == Bottom ? Qt::BottomEdge : Qt::TopEdge, color);
    } else {
        Internal::paintAxisLabel(painter, *label_, r, axisX, side_ == Left ? Qt::LeftEdge : Qt::RightEdge, color);
    }
}

void Axis::createLabelItem()
{
    labelItem_.recreate(label_->delegate(), this, "Axis");
}

void Axis::connectLabel()
{
    const auto repaint = [this]() { update(); };
    connect(label_, &AxisLabel::textChanged, this, repaint);
    connect(label_, &AxisLabel::fontChanged, this, repaint);
    connect(label_, &AxisLabel::colorChanged, this, repaint);
    connect(label_, &AxisLabel::paddingChanged, this, repaint);
    connect(label_, &AxisLabel::unitTextChanged, this, repaint);
    connect(label_, &AxisLabel::unitFormatChanged, this, repaint);
    connect(label_, &AxisLabel::alignmentChanged, this, repaint);
    connect(label_, &AxisLabel::rotationChanged, this, repaint);
    connect(label_, &AxisLabel::offsetChanged, this, repaint);
    connect(label_, &AxisLabel::delegateChanged, this, [this]() {
        if (isComponentComplete()) {
            createLabelItem();
        }
        update();
    });
}

void Axis::invalidateTicks()
{
    valueFormat_.reset();
    polish();
    update();
}

void Axis::setHovered(const bool hovered)
{
    if (hovered_ == hovered) {
        return;
    }
    hovered_ = hovered;
    emit hoveredChanged();
    update();
}

PlotView* Axis::attachedPlot() const
{
    auto* plot = qobject_cast<PlotView*>(parentItem());
    return plot && plot->isAxisRegistered(this) ? plot : nullptr;
}

void Axis::setLimitedViewportRange(const Internal::ViewportRequest& request, const Internal::ViewportChange change)
{
    if (auto* plot = attachedPlot()) {
        // The plot applies the limits and the aspect lock's contain policy, so the range changes at most once.
        plot->setViewportRanges({request}, change);
    } else {
        const auto limited = Internal::withoutRoundingCreep(
            request.range, Internal::EffectiveLimits{this}.limited(request.range, request.pivot), {viewportMin_, viewportMax_});
        setViewportRange(limited.min, limited.max);
    }
}

void Axis::scheduleLimitsCheck()
{
    if (auto* plot = attachedPlot()) {
        plot->scheduleViewportCheck();
        return;
    }
    Internal::invokeQueuedOnce(this, limitsCheckScheduled_, [this]() {
        // The axis may have been attached to a plot meanwhile.
        setLimitedViewportRange(currentViewportRequest(), Internal::ViewportChange::Refresh);
    });
}

} // namespace QAccelPlot
