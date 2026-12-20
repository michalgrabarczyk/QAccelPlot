//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/ColorBar.hpp"

#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/axis/internal/AxisLabelLayout.hpp"
#include "QAccelPlot/axis/internal/RangeGesture.hpp"
#include "QAccelPlot/internal/Hover.hpp"

#include <QFontMetricsF>
#include <QHoverEvent>
#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>

namespace QAccelPlot {

namespace {

constexpr auto kDefaultLength = qreal{160.0};
// Stops sharing a position would collapse in QGradient, which keeps only the last color set at a
// position. Separating them by this much keeps a hard edge in the ramp.
constexpr auto kHardEdgeOffset = qreal{1e-6};
constexpr auto kUnset = std::numeric_limits<qreal>::quiet_NaN();
constexpr auto kFloatMax = static_cast<qreal>(std::numeric_limits<float>::max());
// Smallest positive normalized float. A logarithmic range must not start below it, or its
// minimum reaches the shader as zero.
constexpr auto kSmallestPositiveFloat = static_cast<qreal>(std::numeric_limits<float>::min());
// Narrowest range a gesture may produce, relative to its larger bound. Below it, single-precision
// values no longer resolve into distinct colors.
constexpr auto kMinRelativeSpan = qreal{1e-6};

qreal defaultLabelRotation(const Qt::Orientation orientation)
{
    // A vertical bar's title reads top to bottom, like a right-side axis title.
    return orientation == Qt::Vertical ? 90.0 : 0.0;
}

qreal rampPosition(const qreal value, const qreal minimum, const qreal maximum, const bool logScale)
{
    if (logScale) {
        if (value <= 0.0) {
            return 0.0;
        }
        const auto logMin = std::log10(minimum);
        const auto logRange = std::log10(maximum) - logMin;
        return nearlyEqual(logRange, 0.0) ? 0.0 : (std::log10(value) - logMin) / logRange;
    }
    const auto range = maximum - minimum;
    return nearlyEqual(range, 0.0) ? 0.0 : (value - minimum) / range;
}

Range resolvedRange(const ColormappedSeries& series)
{
    return {series.dataValueMin(), series.dataValueMax()};
}

bool mapsThroughLog(const Colormap& colormap, const Range& range)
{
    return colormap.logScale() && range.min > 0.0 && range.max > 0.0;
}

// The series hands its range to the shader in single precision. The range may be reversed, with
// its minimum above its maximum.
bool isRepresentable(const Range& range, const bool logSpace)
{
    // False for NaN and infinity as well.
    const auto fitsFloat = [](const qreal value) { return std::abs(value) <= kFloatMax; };
    if (!fitsFloat(range.min) || !fitsFloat(range.max)) {
        return false;
    }
    if (logSpace && std::min(range.min, range.max) < kSmallestPositiveFloat) {
        return false;
    }
    return std::abs(range.max - range.min) > kMinRelativeSpan * std::max(std::abs(range.min), std::abs(range.max));
}

void applyRange(Colormap& colormap, const Range& range, const bool logSpace)
{
    if (isRepresentable(range, logSpace)) {
        colormap.setRange(range.min, range.max);
    }
}

} // namespace

ColorBar::ColorBar(QQuickItem* parent)
    : QQuickPaintedItem(parent)
    , ticker_(new AxisTicker(this))
{
    ticker_->setTickLengthIn(0.0);
    ticker_->setTickLengthOut(4.0);
    ticker_->setSubtickLengthIn(0.0);
    ticker_->setSubtickLengthOut(2.0);
    ticker_->setSubtickCount(0);
    ticker_->setTickWidth(1.0);
    setAcceptHoverEvents(Internal::hoverAllowedByEnvironment() && hoverEnabled_);

    const auto tickerSignals = {&AxisTicker::tickColorChanged, &AxisTicker::tickLabelColorChanged, &AxisTicker::tickCountChanged,
        &AxisTicker::subtickCountChanged, &AxisTicker::tickPlacementChanged, &AxisTicker::tickLengthChanged, &AxisTicker::subtickLengthChanged,
        &AxisTicker::tickLengthInChanged, &AxisTicker::tickLengthOutChanged, &AxisTicker::subtickLengthInChanged, &AxisTicker::subtickLengthOutChanged,
        &AxisTicker::subtickColorChanged, &AxisTicker::tickWidthChanged, &AxisTicker::subtickWidthChanged, &AxisTicker::tickLabelPaddingChanged,
        &AxisTicker::tickLabelRotationChanged, &AxisTicker::tickLabelFontChanged, &AxisTicker::tickLabelFormatterChanged, &AxisTicker::tickLabelFormatChanged};
    for (const auto signal : tickerSignals) {
        connect(ticker_, signal, this, &ColorBar::invalidate);
    }
    connect(border_, &Border::colorChanged, this, [this]() { update(); });
    connect(border_, &Border::widthChanged, this, &ColorBar::invalidate);
    label_->setDefaultRotation(defaultLabelRotation(orientation_));
    // The label never changes the layout, so its changes only repaint.
    const auto repaint = [this]() { update(); };
    connect(label_, &AxisLabel::textChanged, this, repaint);
    connect(label_, &AxisLabel::fontChanged, this, repaint);
    connect(label_, &AxisLabel::colorChanged, this, repaint);
    connect(label_, &AxisLabel::paddingChanged, this, repaint);
    connect(label_, &AxisLabel::unitFormatChanged, this, repaint);
    connect(label_, &AxisLabel::alignmentChanged, this, repaint);
    connect(label_, &AxisLabel::rotationChanged, this, repaint);
    connect(label_, &AxisLabel::offsetChanged, this, repaint);
    connect(label_, &AxisLabel::delegateChanged, this, [this]() {
        if (isComponentComplete()) {
            labelItem_.recreate(label_->delegate(), this, "ColorBar");
        }
        update();
    });
    updateImplicitSize();
    invalidate();
}

ColormappedSeries* ColorBar::series() const
{
    return series_.data();
}

void ColorBar::setSeries(ColormappedSeries* series)
{
    if (series_ == series) {
        return;
    }
    series_ = series;
    reconnectSeries();
    emit seriesChanged();
    invalidate();
}

Qt::Orientation ColorBar::orientation() const
{
    return orientation_;
}

void ColorBar::setOrientation(const Qt::Orientation orientation)
{
    if (orientation_ == orientation) {
        return;
    }
    orientation_ = orientation;
    label_->setDefaultRotation(defaultLabelRotation(orientation_));
    emit orientationChanged();
    updateImplicitSize();
    invalidate();
}

AxisLabel* ColorBar::label() const
{
    return label_;
}

qreal ColorBar::barThickness() const
{
    return barThickness_;
}

void ColorBar::setBarThickness(const qreal thickness)
{
    const auto clampedThickness = std::max(qreal{0.0}, thickness);
    if (nearlyEqual(barThickness_, clampedThickness)) {
        return;
    }
    barThickness_ = clampedThickness;
    emit barThicknessChanged();
    invalidate();
}

Border* ColorBar::border() const
{
    return border_;
}

qreal ColorBar::tickLabelWidth() const
{
    return tickLabelWidth_;
}

void ColorBar::setTickLabelWidth(const qreal width)
{
    const auto clampedWidth = std::max(qreal{0.0}, width);
    if (nearlyEqual(tickLabelWidth_, clampedWidth)) {
        return;
    }
    tickLabelWidth_ = clampedWidth;
    emit tickLabelWidthChanged();
    invalidate();
}

qreal ColorBar::layoutSize() const
{
    return layoutSize_;
}

void ColorBar::setLayoutSize(const qreal size)
{
    const auto clampedSize = std::max(qreal{0.0}, size);
    if (nearlyEqual(layoutSize_, clampedSize)) {
        return;
    }
    layoutSize_ = clampedSize;
    emit layoutSizeChanged();
    updateImplicitSize();
}

InteractionNS::Interactions ColorBar::interactions() const
{
    return interactions_;
}

void ColorBar::setInteractions(const InteractionNS::Interactions interactions)
{
    if (interactions_ == interactions) {
        return;
    }
    interactions_ = interactions;
    // The bar consumes presses even for gestures it doesn't allow. The wheel reaches it without accepted buttons.
    setAcceptedMouseButtons(interactions_ != Interaction::None ? Qt::LeftButton : Qt::NoButton);
    if (!interactions_.testFlag(Interaction::Pan)) {
        // No release event follows.
        isDragging_ = false;
    }
    emit interactionsChanged();
}

qreal ColorBar::zoomScaleFactor() const
{
    return zoomScaleFactor_;
}

void ColorBar::setZoomScaleFactor(const qreal factor)
{
    if (std::isnan(factor)) {
        return;
    }
    const auto clampedFactor = std::clamp(factor, 0.0, 1.0);
    if (nearlyEqual(zoomScaleFactor_, clampedFactor)) {
        return;
    }
    zoomScaleFactor_ = clampedFactor;
    emit zoomScaleFactorChanged();
}

bool ColorBar::hoverEnabled() const
{
    return hoverEnabled_;
}

void ColorBar::setHoverEnabled(const bool enabled)
{
    if (hoverEnabled_ == enabled) {
        return;
    }
    hoverEnabled_ = enabled;
    setAcceptHoverEvents(Internal::hoverAllowedByEnvironment() && hoverEnabled_);
    if (!hoverEnabled_) {
        // No hover leave event follows.
        setHovered(false);
    }
    emit hoverEnabledChanged();
}

bool ColorBar::hovered() const
{
    return hovered_;
}

AxisTicker* ColorBar::ticker() const
{
    return ticker_;
}

QString ColorBar::unitText() const
{
    return ticks_.unitText;
}

void ColorBar::rescaleToData()
{
    if (auto* const colormap = seriesColormap()) {
        colormap->setRange(kUnset, kUnset);
    }
}

qreal ColorBar::valueToPixel(const qreal value, const qreal length) const
{
    const auto position = rampPosition(value, valueMin_, valueMax_, logScale_);
    return orientation_ == Qt::Horizontal ? position * length : (1.0 - position) * length;
}

qreal ColorBar::pixelToValue(const qreal pixel, const qreal length) const
{
    if (nearlyEqual(length, 0.0)) {
        return valueMin_;
    }
    const auto position = orientation_ == Qt::Horizontal ? pixel / length : 1.0 - pixel / length;
    if (logScale_) {
        const auto logMin = std::log10(valueMin_);
        return std::pow(10.0, logMin + position * (std::log10(valueMax_) - logMin));
    }
    return valueMin_ + position * (valueMax_ - valueMin_);
}

void ColorBar::paint(QPainter* painter)
{
    if (stops_.size() < 2) {
        return;
    }
    paintStrip(painter);
    paintTicks(painter);
    paintTitle(painter);
}

void ColorBar::hoverEnterEvent(QHoverEvent* event)
{
    setHovered(true);
    QQuickPaintedItem::hoverEnterEvent(event);
}

void ColorBar::hoverLeaveEvent(QHoverEvent* event)
{
    setHovered(false);
    QQuickPaintedItem::hoverLeaveEvent(event);
}

void ColorBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton || !consumesGestures()) {
        QQuickPaintedItem::mousePressEvent(event);
        return;
    }
    isPressed_ = true;
    isDragging_ = interactions_.testFlag(Interaction::Pan);
    lastMousePos_ = event->position();
    event->accept();
}

void ColorBar::mouseMoveEvent(QMouseEvent* event)
{
    if (!isPressed_) {
        QQuickPaintedItem::mouseMoveEvent(event);
        return;
    }
    const auto delta = event->position() - lastMousePos_;
    lastMousePos_ = event->position();

    const auto length = stripLength();
    if (isDragging_ && length > 0.0) {
        // The colors follow the cursor. Dragging right brings lower values into view. Dragging down
        // brings higher ones, because the minimum is at the bottom.
        panRange(orientation_ == Qt::Horizontal ? -delta.x() / length : delta.y() / length);
    }
    event->accept();
}

void ColorBar::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && isPressed_) {
        isPressed_ = false;
        isDragging_ = false;
        event->accept();
    } else {
        QQuickPaintedItem::mouseReleaseEvent(event);
    }
}

void ColorBar::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton || !consumesGestures()) {
        QQuickPaintedItem::mouseDoubleClickEvent(event);
        return;
    }
    if (interactions_.testFlag(Interaction::Rescale)) {
        rescaleToData();
    }
    event->accept();
}

void ColorBar::mouseUngrabEvent()
{
    isPressed_ = false;
    isDragging_ = false;
    QQuickPaintedItem::mouseUngrabEvent();
}

void ColorBar::wheelEvent(QWheelEvent* event)
{
    if (!consumesGestures()) {
        QQuickPaintedItem::wheelEvent(event);
        return;
    }
    const auto steps = event->angleDelta().y() / 120.0;
    const auto& strip = layout_.strip;
    if (interactions_.testFlag(Interaction::Zoom) && steps != 0 && !strip.isEmpty()) {
        const auto position = event->position();
        const auto pivot = orientation_ == Qt::Horizontal ? (position.x() - strip.left()) / strip.width() : (strip.bottom() - position.y()) / strip.height();
        zoomRange(Internal::wheelZoomFactor(zoomScaleFactor_, steps > 0, std::abs(steps)), std::clamp(pivot, 0.0, 1.0));
    }
    event->accept();
}

void ColorBar::componentComplete()
{
    QQuickPaintedItem::componentComplete();
    labelItem_.recreate(label_->delegate(), this, "ColorBar");
}

void ColorBar::updatePolish()
{
    // Tick labels are formatted here rather than in paint(), because a formatter's tickLabel JS
    // callback must run on the QML engine's thread.
    captureColormap();
    ticks_ = stops_.empty() ? AxisTicks{} : AxisTickPainter::computeTicks(valueMin_, valueMax_, logScale_, ticker_);
    label_->setUnitText(ticks_.unitText);
    layout_ = computeLayout();
    update();
}

void ColorBar::geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry)
{
    QQuickPaintedItem::geometryChange(newGeometry, oldGeometry);
    if (newGeometry.size() != oldGeometry.size()) {
        polish();
    }
}

void ColorBar::setHovered(const bool hovered)
{
    if (hovered_ == hovered) {
        return;
    }
    hovered_ = hovered;
    emit hoveredChanged();
}

Colormap* ColorBar::seriesColormap() const
{
    return series_ ? series_->colormap() : nullptr;
}

bool ColorBar::consumesGestures() const
{
    // A bar without a colormap draws nothing, so it leaves every gesture to the items below it.
    return interactions_ != Interaction::None && seriesColormap();
}

qreal ColorBar::stripLength() const
{
    return orientation_ == Qt::Vertical ? layout_.strip.height() : layout_.strip.width();
}

void ColorBar::panRange(const qreal fraction)
{
    if (auto* const colormap = seriesColormap()) {
        const auto range = resolvedRange(*series_);
        const auto logSpace = mapsThroughLog(*colormap, range);
        applyRange(*colormap, Internal::pannedRange(range, fraction, logSpace), logSpace);
    }
}

void ColorBar::zoomRange(const qreal factor, const qreal pivot)
{
    if (auto* const colormap = seriesColormap()) {
        const auto range = resolvedRange(*series_);
        const auto logSpace = mapsThroughLog(*colormap, range);
        applyRange(*colormap, Internal::zoomedRange(range, factor, pivot, logSpace), logSpace);
    }
}

void ColorBar::reconnectSeries()
{
    for (const auto& connection : seriesConnections_) {
        disconnect(connection);
    }
    seriesConnections_.clear();

    if (series_) {
        seriesConnections_.append(connect(series_.data(), &ColormappedSeries::colormapChanged, this, [this]() {
            reconnectColormap();
            invalidate();
        }));
        seriesConnections_.append(connect(series_.data(), &ColormappedSeries::valueRangeChanged, this, &ColorBar::invalidate));
        seriesConnections_.append(connect(series_.data(), &QObject::destroyed, this, [this]() {
            reconnectSeries();
            emit seriesChanged();
            invalidate();
        }));
    }
    reconnectColormap();
}

void ColorBar::reconnectColormap()
{
    disconnect(colormapConnection_);
    if (auto* const colormap = seriesColormap()) {
        colormapConnection_ = connect(colormap, &Colormap::colormapChanged, this, &ColorBar::invalidate);
    }
}

void ColorBar::invalidate()
{
    polish();
    update();
}

void ColorBar::captureColormap()
{
    const auto* const colormap = seriesColormap();
    if (!colormap) {
        stops_.clear();
        valueMin_ = 0.0;
        valueMax_ = 1.0;
        logScale_ = false;
        return;
    }
    stops_ = colormap->resolvedStops();
    valueMin_ = series_->dataValueMin();
    valueMax_ = series_->dataValueMax();
    // The series leaves every point unmapped when a log range is not positive; ticks fall back to linear.
    logScale_ = colormap->logScale() && valueMin_ > 0.0 && valueMax_ > 0.0;
}

void ColorBar::updateImplicitSize()
{
    if (orientation_ == Qt::Vertical) {
        setImplicitSize(layoutSize_, kDefaultLength);
    } else {
        setImplicitSize(kDefaultLength, layoutSize_);
    }
}

ColorBar::Layout ColorBar::computeLayout() const
{
    auto layout = Layout{};
    layout.endInset = endInset();
    if (orientation_ == Qt::Vertical) {
        const auto length = std::max(qreal{0.0}, height() - 2.0 * layout.endInset);
        layout.strip = QRectF{0.0, layout.endInset, barThickness_, length};
        layout.tickArea = QRectF{0.0, layout.endInset, width(), length};
        layout.tickClip = QRectF{0.0, 0.0, tickLabelColumnEnd(), height()};
    } else {
        const auto length = std::max(qreal{0.0}, width() - 2.0 * layout.endInset);
        layout.strip = QRectF{layout.endInset, 0.0, length, barThickness_};
        layout.tickArea = QRectF{layout.endInset, 0.0, length, height()};
    }
    return layout;
}

qreal ColorBar::endInset() const
{
    const auto lineInset = std::max(border_->width(), ticker_->tickWidth()) / 2.0;
    if (orientation_ == Qt::Vertical) {
        return std::max(lineInset, tickLabelHeight() / 2.0);
    }
    return lineInset;
}

qreal ColorBar::tickLabelHeight() const
{
    return AxisTickPainter::tickLabelSize(QFontMetricsF{ticker_->tickLabelFont()}, QStringLiteral("0")).height();
}

qreal ColorBar::tickLabelThickness() const
{
    return orientation_ == Qt::Vertical ? tickLabelWidth_ : tickLabelHeight();
}

qreal ColorBar::tickLabelColumnEnd() const
{
    return barThickness_ + ticker_->tickLengthOut() + ticker_->tickLabelPadding() + tickLabelThickness();
}

void ColorBar::paintStrip(QPainter* painter) const
{
    const auto& strip = layout_.strip;
    auto gradient = QLinearGradient{};
    if (orientation_ == Qt::Vertical) {
        gradient.setStart(strip.bottomLeft());
        gradient.setFinalStop(strip.topLeft());
    } else {
        gradient.setStart(strip.topLeft());
        gradient.setFinalStop(strip.topRight());
    }
    auto previous = qreal{-1.0};
    for (const auto& stop : stops_) {
        const auto position = std::min(qreal{1.0}, std::max(static_cast<qreal>(stop.position), previous + kHardEdgeOffset));
        gradient.setColorAt(position, stop.color);
        previous = position;
    }
    painter->fillRect(strip, gradient);

    const auto borderWidth = border_->width();
    if (borderWidth > 0.0) {
        auto pen = QPen{border_->color()};
        pen.setWidthF(borderWidth);
        pen.setJoinStyle(Qt::MiterJoin);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);
        const auto half = borderWidth / 2.0;
        painter->drawRect(strip.adjusted(half, half, -half, -half));
    }
}

void ColorBar::paintTicks(QPainter* painter) const
{
    painter->save();
    if (orientation_ == Qt::Vertical) {
        painter->setClipRect(layout_.tickClip, Qt::IntersectClip);
    }
    auto pen = QPen{ticker_->tickColor()};
    pen.setWidthF(ticker_->tickWidth());
    painter->setPen(pen);

    auto params = AxisTickPainter::Params{};
    params.orientation = orientation_;
    params.side = orientation_ == Qt::Vertical ? Axis::Right : Axis::Bottom;
    params.ticker = ticker_;
    params.hoverColor = ticker_->tickColor();
    params.defaultSubtickColor = ticker_->subtickColor();
    params.clampEdgeLabels = true;
    params.labelOverflow = layout_.endInset;

    AxisTickPainter::paintTicks(painter, layout_.tickArea, layout_.strip.right(), layout_.strip.bottom(), params, ticks_,
        [this](const auto value, const auto length) { return valueToPixel(value, length); });
    painter->restore();
}

void ColorBar::paintTitle(QPainter* painter) const
{
    const auto text = label_->paintedText();
    if (text.isEmpty() || labelItem_.item()) {
        return;
    }
    const auto font = label_->font();
    const auto textSize = QFontMetricsF(font, painter->device()).size(0, text);
    const auto& strip = layout_.strip;
    auto params = Internal::AxisLabelLayoutParams{};
    params.dataRect = strip;
    if (orientation_ == Qt::Vertical) {
        params.baseline = strip.right();
        params.outward = Qt::RightEdge;
    } else {
        params.baseline = strip.bottom();
        params.outward = Qt::BottomEdge;
    }
    params.alongFraction = Internal::alignmentFraction(label_->alignment());
    params.textSize = textSize;
    params.rotation = label_->rotation();
    params.padding = label_->padding();
    params.offset = label_->offset();

    painter->save();
    painter->setFont(font);
    painter->setPen(label_->color());
    painter->translate(Internal::axisLabelCenter(params));
    painter->rotate(params.rotation);
    painter->drawText(QRectF{QPointF{-textSize.width() / 2.0, -textSize.height() / 2.0}, textSize}, Qt::AlignCenter, text);
    painter->restore();
}

} // namespace QAccelPlot
