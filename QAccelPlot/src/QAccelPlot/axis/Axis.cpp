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
constexpr auto kHorizontalLabelOverflow = 25.0;
constexpr auto kVerticalLabelOverflow = 10.0;

/// \brief Returns the position along the axis for \a alignment: 0 at the minimum-value end, 1 at the maximum-value end.
qreal alignmentFraction(const Axis::LabelAlignment alignment)
{
    switch (alignment) {
    case Axis::Start:
        return 0.0;
    case Axis::End:
        return 1.0;
    case Axis::Center:
        break;
    }
    return 0.5;
}

}

Axis::Axis(QQuickItem* parent, Side side)
    : QQuickPaintedItem(parent)
    , label_(new AxisLabel(this))
    , limits_(new AxisLimits(this))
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
    // An attached plot checks the limits after a range change itself.
    connect(this, &Axis::rangeChanged, this, [this]() {
        if (!attachedPlot() && (!std::isnan(limits_->lowerBound()) || !std::isnan(limits_->upperBound()) || limits_->minSpan() > 0.0)) {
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
    emit viewportMaxChanged();
    emit rangeChanged();
    invalidateTicks();
}

void Axis::setViewportRange(const qreal min, const qreal max)
{
    const auto minChanged = !nearlyEqual(viewportMin_, min);
    const auto maxChanged = !nearlyEqual(viewportMax_, max);
    if (!minChanged && !maxChanged) {
        return;
    }
    viewportMin_ = min;
    viewportMax_ = max;
    if (minChanged) {
        emit viewportMinChanged();
    }
    if (maxChanged) {
        emit viewportMaxChanged();
    }
    emit rangeChanged();
    invalidateTicks();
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
    if (nearlyEqual(dataMin_, m)) {
        return;
    }
    dataMin_ = m;
    emit dataMinChanged();
    autoRescaleToData();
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
    if (nearlyEqual(dataMax_, m)) {
        return;
    }
    dataMax_ = m;
    emit dataMaxChanged();
    autoRescaleToData();
}

void Axis::setDataRange(const qreal min, const qreal max)
{
    dataRangeStale_ = false;
    markApplicationDataRange();
    setDataRangeValues(min, max);
    autoRescaleToData();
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
    if (logScale_ && (viewportMin_ <= 0.0 || viewportMax_ <= 0.0)) {
        // A non-positive viewport is invalid for log scale — coordToPixel() returns 0
        // for every value in that case, collapsing every curve to a single point.
        const auto newMin = viewportMin_ > 0.0 ? viewportMin_ : Internal::kLogScaleMinPositiveValue;
        const auto newMax = viewportMax_ > newMin ? viewportMax_ : newMin * Internal::kLogScaleRangeFactor;
        setViewportRange(newMin, newMax);
    }
    emit logScaleChanged();
    emit rangeChanged(); // force curves to rebuild
    invalidateTicks();
}

qreal Axis::zoomScaleFactor() const
{
    return zoomScaleFactor_;
}

void Axis::setZoomScaleFactor(const qreal factor)
{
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
    autoRescaleToData();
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

void Axis::toggleLogScale()
{
    setLogScale(!logScale_);
}

void Axis::rescaleToData()
{
    if (!hasDataRange()) {
        return;
    }
    setLimitedViewportRange(Internal::dataFitRange({dataMin(), dataMax()}, logScale_));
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
    if (!autoRescale_) {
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
        rescaleToData();
    }
}

void Axis::ensureDataRange() const
{
    if (!std::exchange(dataRangeStale_, false)) {
        return;
    }

    auto ranges = RangeAccumulator{};
    for (const auto& source : dataRangeSources_) {
        ranges.include(source.dimension == Qt::Horizontal ? source.series->xDataRange() : source.series->yDataRange());
    }

    if (const auto range = ranges.range()) {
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

void Axis::autoRescaleToData()
{
    if (autoRescale_) {
        rescaleToData();
    }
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
        setLimitedViewportRange(Internal::pannedRange({viewportMin_, viewportMax_}, fraction, logScale_));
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
    doubleClickEvent_.reset(*event);
    emit doubleClicked(&doubleClickEvent_);
    const auto* plot = qobject_cast<PlotView*>(parentItem());
    if (!doubleClickEvent_.isAccepted() && allows(Interaction::Rescale) && plot && plot->isAxisRegistered(this)) {
        rescaleToData();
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
    // QML assigns autoRescale and the declared ranges in no guaranteed order; fit once all are set.
    autoRescaleToData();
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
    constexpr auto kVerticalLabelRotation = qreal{90.0};
    if (orientation_ == Qt::Horizontal) {
        return 0.0;
    }
    return side_ == Left ? -kVerticalLabelRotation : kVerticalLabelRotation;
}

void Axis::paintLabel(QPainter* painter, const QRectF& r, const qreal axisX, const qreal axisY) const
{
    const auto text = label_->paintedText();
    if (text.isEmpty() || labelItem_) {
        return;
    }
    const auto font = label_->font();
    const auto textSize = QFontMetricsF(font, painter->device()).size(0, text);
    auto params = Internal::AxisLabelLayoutParams{};
    params.dataRect = r;
    if (orientation_ == Qt::Horizontal) {
        params.baseline = axisY;
        params.outward = side_ == Bottom ? Qt::BottomEdge : Qt::TopEdge;
    } else {
        params.baseline = axisX;
        params.outward = side_ == Left ? Qt::LeftEdge : Qt::RightEdge;
    }
    params.alongFraction = alignmentFraction(label_->alignment());
    params.textSize = textSize;
    params.rotation = label_->rotation();
    params.padding = label_->padding();
    params.offset = label_->offset();

    painter->save();
    painter->setFont(font);
    painter->setPen(hovered_ ? hoverColor_ : label_->color());
    painter->translate(Internal::axisLabelCenter(params));
    painter->rotate(params.rotation);
    const auto textRect = QRectF(QPointF{-textSize.width() / 2.0, -textSize.height() / 2.0}, textSize);
    painter->drawText(textRect, Qt::AlignCenter, text);
    painter->restore();
}

void Axis::createLabelItem()
{
    if (labelItem_) {
        // Unparenting would re-evaluate the delegate's parent bindings against null.
        labelItem_->setVisible(false);
        labelItem_->deleteLater();
        labelItem_ = nullptr;
    }
    auto* delegate = label_->delegate();
    if (!delegate) {
        return;
    }
    auto* context = delegate->creationContext();
    if (!context) {
        context = qmlContext(this);
    }
    if (!context) {
        qCWarning(lcQAccelPlot) << "Axis label.delegate needs a QML context";
        return;
    }
    // Passing the parent up front lets the delegate's anchors and bindings see it on first evaluation.
    auto* object = delegate->createWithInitialProperties({{QStringLiteral("parent"), QVariant::fromValue<QObject*>(this)}}, context);
    auto* item = qobject_cast<QQuickItem*>(object);
    if (!item) {
        qCWarning(lcQAccelPlot) << "Axis label.delegate must create an Item:" << delegate->errorString();
        delete object;
        return;
    }
    item->setParent(this);
    labelItem_ = item;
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

void Axis::setLimitedViewportRange(const Range& range)
{
    if (auto* plot = attachedPlot()) {
        // The plot applies the limits and the aspect lock's contain policy, so the range changes at most once.
        plot->setViewportRanges({Internal::ViewportRequest{this, range}});
    } else {
        const auto limited = Internal::settledRange(range, Internal::EffectiveLimits{this}.limited(range), {viewportMin_, viewportMax_});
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
        setLimitedViewportRange({viewportMin_, viewportMax_});
    });
}

} // namespace QAccelPlot
