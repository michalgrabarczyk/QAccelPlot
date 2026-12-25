//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/AxisTickPainter.hpp"

#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/internal/AxisLabelLayout.hpp"
#include "QAccelPlot/axis/internal/CalendarTicks.hpp"
#include "QAccelPlot/formatters/TickLabelFormatter.hpp"
#include "QAccelPlot/formatters/internal/TickLabelStep.hpp"

#include <QFontMetricsF>
#include <QPainter>
#include <QPen>

#include <algorithm>
#include <cmath>
#include <iterator>
#include <optional>
#include <utility>

namespace QAccelPlot {

namespace {

constexpr auto kTickLabelMargin = qreal{1.0};
constexpr auto kMinimumTickLabelHeight = qreal{20.0};

/// \brief Returns the size of \a label's text with margins, measured with \a metrics.
QSizeF measuredTickLabelSize(const QFontMetricsF& metrics, const QString& label)
{
    const auto bounds = metrics.boundingRect(label);
    const auto advance = metrics.horizontalAdvance(label);
    const auto leftOverhang = std::max(qreal{0.0}, -bounds.left());
    const auto rightOverhang = std::max(qreal{0.0}, bounds.right() - advance);
    const auto overhang = std::max(leftOverhang, rightOverhang);
    const auto width = std::ceil(advance + 2.0 * overhang + 2.0 * kTickLabelMargin);
    const auto height = std::ceil(std::max(metrics.height(), bounds.height()) + 2.0 * kTickLabelMargin);
    return {width, height};
}

/// \brief Returns the unit vector pointing from the axis line toward the tick labels on \a side.
QPointF outwardDirection(const Axis::Side side)
{
    switch (side) {
    case Axis::Bottom:
        return {0.0, 1.0};
    case Axis::Top:
        return {0.0, -1.0};
    case Axis::Left:
        return {-1.0, 0.0};
    case Axis::Right:
        return {1.0, 0.0};
    }
    return {};
}

/// \brief Returns the text rectangle of an unrotated label of \a labelSize for the tick at \a center.
QRectF unrotatedTickLabelRect(const QRectF& axisRect, const QPointF& center, const AxisTickPainter::Params& params, const QSizeF& labelSize)
{
    const auto& ticker = *params.ticker;
    switch (params.side) {
    case Axis::Bottom:
        return {center.x() - labelSize.width() / 2.0, center.y() + ticker.tickLengthOut() + ticker.tickLabelPadding(), labelSize.width(), labelSize.height()};
    case Axis::Top:
        return {center.x() - labelSize.width() / 2.0, center.y() - ticker.tickLengthOut() - ticker.tickLabelPadding() - labelSize.height(), labelSize.width(),
            labelSize.height()};
    case Axis::Left: {
        const auto labelRight = center.x() - ticker.tickLengthOut() - ticker.tickLabelPadding();
        return {axisRect.left(), center.y() - labelSize.height() / 2.0, std::max(qreal{0.0}, labelRight - axisRect.left()), labelSize.height()};
    }
    case Axis::Right: {
        const auto labelLeft = center.x() + ticker.tickLengthOut() + ticker.tickLabelPadding();
        return {labelLeft, center.y() - labelSize.height() / 2.0, std::max(qreal{0.0}, axisRect.right() - labelLeft), labelSize.height()};
    }
    }
    return {};
}

/// \brief Returns the text alignment of an unrotated label inside the rectangle from \c unrotatedTickLabelRect().
int unrotatedTickLabelAlignment(const Axis::Side side)
{
    switch (side) {
    case Axis::Left:
        return Qt::AlignRight | Qt::AlignVCenter;
    case Axis::Right:
        return Qt::AlignLeft | Qt::AlignVCenter;
    case Axis::Bottom:
    case Axis::Top:
        break;
    }
    return Qt::AlignCenter;
}

/// \brief Returns the bounds of a rotated label of \a boundsSize: outside \a anchor on \a side, centered on the tick.
QRectF rotatedTickLabelBounds(const QPointF& anchor, const Axis::Side side, const QSizeF& boundsSize)
{
    const auto width = boundsSize.width();
    const auto height = boundsSize.height();
    switch (side) {
    case Axis::Bottom:
        return {anchor.x() - width / 2.0, anchor.y(), width, height};
    case Axis::Top:
        return {anchor.x() - width / 2.0, anchor.y() - height, width, height};
    case Axis::Left:
        return {anchor.x() - width, anchor.y() - height / 2.0, width, height};
    case Axis::Right:
        return {anchor.x(), anchor.y() - height / 2.0, width, height};
    }
    return {};
}

/// \brief Moves label \a bounds along the axis so they stay within \a axisRect extended by the label overflow.
QRectF clampTickLabelRect(const QRectF& bounds, const QRectF& axisRect, const AxisTickPainter::Params& params)
{
    if (!params.clampEdgeLabels) {
        return bounds;
    }
    const auto horizontal = params.orientation == Qt::Horizontal;
    const auto minimum = horizontal ? axisRect.x() - params.labelOverflow : axisRect.y() - params.labelOverflow;
    const auto maximum = horizontal ? axisRect.x() + axisRect.width() + params.labelOverflow : axisRect.y() + axisRect.height() + params.labelOverflow;

    auto clamped = bounds;
    const auto lowerBound = [&clamped, horizontal]() { return horizontal ? clamped.left() : clamped.top(); };
    const auto upperBound = [&clamped, horizontal]() { return horizontal ? clamped.right() : clamped.bottom(); };
    const auto translate = [&clamped, horizontal](const qreal offset) { clamped.translate(horizontal ? QPointF{offset, 0.0} : QPointF{0.0, offset}); };

    if (lowerBound() < minimum) {
        translate(minimum - lowerBound());
    }
    if (upperBound() > maximum) {
        translate(maximum - upperBound());
    }
    return clamped;
}

/// \brief Returns the pixel position of the tick at \a value, on the axis line in \a ctx.
QPointF tickCenter(
    const AxisTickPainter::PaintContext& ctx, const qreal value, const AxisTickPainter::Params& params, const AxisTickPainter::MapToPosition& mapToPosition)
{
    if (params.orientation == Qt::Horizontal) {
        return {ctx.rect.x() + mapToPosition(value, ctx.rect.width()), ctx.axisY};
    }
    return {ctx.axisX, ctx.rect.y() + mapToPosition(value, ctx.rect.height())};
}

/// \brief Moves label \a bounds along the axis to end at the tick at \a center, on the side facing the middle of \a axisRect.
QRectF alignInward(const QRectF& bounds, const QPointF& center, const QRectF& axisRect, const Qt::Orientation orientation)
{
    auto aligned = bounds;
    if (orientation == Qt::Horizontal) {
        aligned.moveLeft(center.x() < axisRect.center().x() ? center.x() : center.x() - bounds.width());
    } else {
        aligned.moveTop(center.y() < axisRect.center().y() ? center.y() : center.y() - bounds.height());
    }
    return aligned;
}

/// \brief Where a tick label is drawn.
struct TickLabelBox {
    QRectF bounds;   ///< \brief Text rectangle of an unrotated label, or the bounding box of a rotated one.
    QSizeF textSize; ///< \brief Unrotated text size of a rotated label; empty for an unrotated one.
};

/// \brief Returns where the label of \a tick at \a center is drawn, measured with \a metrics.
TickLabelBox tickLabelBox(
    const QFontMetricsF& metrics, const QRectF& axisRect, const QPointF& center, const AxisTick& tick, const AxisTickPainter::Params& params)
{
    const auto& ticker = *params.ticker;
    const auto rotation = ticker.tickLabelRotation();
    auto box = TickLabelBox{};
    if (nearlyEqual(rotation, 0.0)) {
        box.bounds = unrotatedTickLabelRect(axisRect, center, params, AxisTickPainter::tickLabelSize(metrics, tick.label));
    } else {
        // Placed by the rotated bounding box: the unrotated space beside the tick would clip a vertical axis label.
        box.textSize = measuredTickLabelSize(metrics, tick.label);
        const auto anchor = center + outwardDirection(params.side) * (ticker.tickLengthOut() + ticker.tickLabelPadding());
        box.bounds = rotatedTickLabelBounds(anchor, params.side, Internal::rotatedBoundingSize(box.textSize, rotation));
    }
    if (tick.bound) {
        box.bounds = alignInward(box.bounds, center, axisRect, params.orientation);
    }
    box.bounds = clampTickLabelRect(box.bounds, axisRect, params);
    return box;
}

/// \brief Returns whether \a first and \a second overlap along an axis of \a orientation.
bool overlapAlongAxis(const QRectF& first, const QRectF& second, const Qt::Orientation orientation)
{
    if (orientation == Qt::Horizontal) {
        return first.left() < second.right() && second.left() < first.right();
    }
    return first.top() < second.bottom() && second.top() < first.bottom();
}

/// \brief Returns which labels of \a ticks are shown, in the same order.
///
/// Hides the upper bound label when the two bound labels overlap, and every round-value label that overlaps a shown
/// bound label.
QList<bool> shownTickLabels(const AxisTickPainter::PaintContext& ctx, const AxisTickPainter::Params& params, const QList<AxisTick>& ticks,
    const AxisTickPainter::MapToPosition& mapToPosition)
{
    auto shown = QList<bool>(ticks.size(), true);
    if (std::none_of(ticks.cbegin(), ticks.cend(), [](const AxisTick& tick) { return tick.bound; })) {
        return shown;
    }
    const auto metrics = QFontMetricsF{ctx.painter->font(), ctx.painter->device()};
    auto boxes = QList<QRectF>{};
    boxes.reserve(ticks.size());
    auto boundIndices = QList<qsizetype>{};
    for (auto i = qsizetype{0}; i < ticks.size(); ++i) {
        const auto& tick = ticks.at(i);
        boxes.append(tickLabelBox(metrics, ctx.rect, tickCenter(ctx, tick.value, params, mapToPosition), tick, params).bounds);
        if (tick.bound) {
            boundIndices.append(i);
        }
    }
    if (boundIndices.size() == 2 && overlapAlongAxis(boxes.at(boundIndices.at(0)), boxes.at(boundIndices.at(1)), params.orientation)) {
        shown[ticks.at(boundIndices.at(0)).value > ticks.at(boundIndices.at(1)).value ? boundIndices.at(0) : boundIndices.at(1)] = false;
    }
    for (auto i = qsizetype{0}; i < ticks.size(); ++i) {
        const auto overlapsBound = std::any_of(boundIndices.cbegin(), boundIndices.cend(),
            [&](const qsizetype bound) { return shown.at(bound) && overlapAlongAxis(boxes.at(i), boxes.at(bound), params.orientation); });
        if (!ticks.at(i).bound && overlapsBound) {
            shown[i] = false;
        }
    }
    return shown;
}

/// \brief The visible range in which ticks are placed, with its bounds in ascending order.
struct VisibleRange {
    /// \brief Returns how far from \a value another value still counts as the same position.
    ///
    /// Covers the rounding error of calculated positions, yet stays invisible at any zoom level.
    qreal tolerance(const qreal value) const
    {
        constexpr static auto kRelativeTolerance = qreal{1e-9};
        // On a logarithmic scale one distance covers more pixels the lower the value is.
        const auto span = logScale ? std::min(high - low, value) : high - low;
        const auto magnitude = logScale ? value : std::max(std::abs(low), std::abs(high));
        return std::max(span * kRelativeTolerance, magnitude * kNearlyEqualEpsilon);
    }

    /// \brief Returns whether \a first and \a second count as the same position.
    bool samePosition(const qreal first, const qreal second) const
    {
        return std::abs(first - second) <= tolerance(second);
    }

    /// \brief Returns whether \a value is inside the range.
    bool contains(const qreal value) const
    {
        return value >= low - tolerance(low) && value <= high + tolerance(high);
    }

    /// \brief Returns whether the scale is logarithmic and a power of ten is inside the range.
    bool holdsPowerOfTen() const
    {
        return logScale && contains(std::pow(10.0, std::floor(std::log10(high + tolerance(high)))));
    }

    qreal low;     ///< \brief Lower viewport bound.
    qreal high;    ///< \brief Upper viewport bound.
    bool logScale; ///< \brief Whether the scale is logarithmic; both bounds are then positive.
};

/// \brief Returns the visible ones of the explicit \a values in ascending order, without duplicates.
///
/// Values that are not finite, or not positive with \a logScale, are not visible. \a logScale is the setting of the axis:
/// it stays on when the viewport reaches zero, where \a range falls back to a linear scale. Keeps the \a limit lowest
/// values.
QList<qreal> visibleExplicitValues(const QList<qreal>& values, const VisibleRange& range, const bool logScale, const int limit)
{
    auto visible = QList<qreal>{};
    std::copy_if(values.cbegin(), values.cend(), std::back_inserter(visible),
        [&](const qreal value) { return isValidCoordinate(value, logScale) && range.contains(value); });
    std::sort(visible.begin(), visible.end());
    visible.erase(
        std::unique(visible.begin(), visible.end(), [&range](const qreal kept, const qreal next) { return range.samePosition(next, kept); }), visible.end());
    visible.resize(std::min(visible.size(), qsizetype{limit}));
    return visible;
}

/// \brief Returns the tick values at calendar steps when \a ticker's formatter asks for them and the calendar covers the range.
std::optional<AxisTickValues> requestedCalendarTickValues(const qreal viewportLow, const qreal viewportHigh, const AxisTicker& ticker)
{
    const auto* const formatter = ticker.tickLabelFormatter();
    if (!formatter->usesCalendarSteps()) {
        return std::nullopt;
    }
    return Internal::calendarTickValues({viewportLow, viewportHigh, std::min(ticker.tickCount(), AxisTickPainter::kMaximumTickCount),
        std::clamp(ticker.subtickCount(), 0, AxisTickPainter::kMaximumSubtickCount), formatter->minimumTickStep(), Internal::localTimeZone()});
}

/// \brief Adds a bound tick at each end of \a range to \a values; a tick already at a bound merges into it.
void addBoundTicks(AxisTickValues& values, const VisibleRange& range)
{
    values.majorValues.removeIf([&range](const qreal value) { return range.samePosition(value, range.low) || range.samePosition(value, range.high); });
    values.majorValues.prepend(range.low);
    values.majorValues.append(range.high);
    values.hasBoundTicks = true;
}

/// \brief Adds \a roundValues, which are no longer major ticks, to the subticks, except where a major tick is.
void joinSubticks(AxisTickValues& values, const QList<qreal>& roundValues, const VisibleRange& range)
{
    values.subtickValues.append(roundValues);
    values.subtickValues.removeIf([&](const qreal value) {
        const auto& majorValues = values.majorValues;
        const auto next = std::lower_bound(majorValues.cbegin(), majorValues.cend(), value);
        return (next != majorValues.cend() && range.samePosition(value, *next))
            || (next != majorValues.cbegin() && range.samePosition(value, *std::prev(next)));
    });
    std::sort(values.subtickValues.begin(), values.subtickValues.end());
}

/// \brief Returns the tick set that labels the major ticks of \a values in the \a viewportLow to \a viewportHigh range.
TickSet tickSetFor(const AxisTickValues& values, const qreal viewportLow, const qreal viewportHigh)
{
    auto tickSet = TickSet{values.majorValues, viewportLow, viewportHigh, values.step, values.logScale, QList<bool>(values.majorValues.size(), false)};
    if (values.hasBoundTicks) {
        tickSet.bounds.first() = true;
        tickSet.bounds.last() = true;
    }
    if (values.hasExplicitTicks) {
        tickSet.explicitValues = true;
        tickSet.step = values.logScale ? 0.0 : Internal::explicitTickStep(tickSet);
    }
    return tickSet;
}

}

AxisTicks AxisTickPainter::computeTicks(const qreal viewportMin, const qreal viewportMax, const bool logScale, const AxisTicker* ticker)
{
    const auto values = computeTickValues(viewportMin, viewportMax, logScale, ticker);
    auto ticks = AxisTicks{};
    // With Bounds, the calculated subticks are drawn by the subgrid only.
    if (ticker != nullptr && (ticker->tickPlacement() != TickPlacement::Bounds || ticker->hasSubtickValues())) {
        ticks.subtickValues = values.subtickValues;
    }
    // Explicit ticks that are all outside the viewport still have a unit text and a format for readouts.
    if (values.majorValues.isEmpty() && !values.hasExplicitTicks) {
        return ticks;
    }

    const auto tickSet = tickSetFor(values, std::min(viewportMin, viewportMax), std::max(viewportMin, viewportMax));
    const auto labels = ticker->tickLabelFormatter()->formatTicks(tickSet);
    ticks.majorTicks.reserve(tickSet.values.size());
    for (auto i = qsizetype{0}; i < tickSet.values.size(); ++i) {
        ticks.majorTicks.append(AxisTick{tickSet.values.at(i), labels.labels.at(i), tickSet.isBound(i)});
    }
    ticks.unitText = labels.unitText;
    ticks.format = labels.format;
    return ticks;
}

AxisTickValues AxisTickPainter::computeTickValues(const qreal viewportMin, const qreal viewportMax, const bool logScale, const AxisTicker* ticker)
{
    const auto viewportLow = std::min(viewportMin, viewportMax);
    const auto viewportHigh = std::max(viewportMin, viewportMax);
    if (ticker == nullptr || !std::isfinite(viewportLow) || !std::isfinite(viewportHigh) || viewportLow >= viewportHigh) {
        return {};
    }
    const auto range = VisibleRange{viewportLow, viewportHigh, logScale && viewportLow > 0};
    const auto placement = ticker->tickPlacement();
    const auto hidesRoundValues = ticker->hasTickValues() || placement == TickPlacement::Bounds;
    auto values = AxisTickValues{};
    if (!ticker->hasTickValues() || !ticker->hasSubtickValues()) {
        values = computeRoundTickValues(viewportLow, viewportHigh, logScale, *ticker);
    }

    auto hiddenRoundValues = QList<qreal>{};
    if (ticker->hasTickValues()) {
        hiddenRoundValues = std::exchange(values.majorValues, visibleExplicitValues(ticker->tickValues(), range, logScale, kMaximumTickCount));
        values.hasExplicitTicks = true;
        // Without a power of ten, the labels follow the linear rules, as for the round values and bound ticks there.
        values.logScale = range.holdsPowerOfTen();
    } else if (placement == TickPlacement::Bounds) {
        hiddenRoundValues = std::exchange(values.majorValues, {});
    }
    if (placement != TickPlacement::RoundValues && (ticker->hasTickValues() || ticker->tickCount() > 0)) {
        addBoundTicks(values, range);
    }

    if (ticker->hasSubtickValues()) {
        values.subtickValues = visibleExplicitValues(ticker->subtickValues(), range, logScale, kMaximumExplicitSubtickCount);
    } else if (hidesRoundValues && ticker->subtickCount() > 0) {
        joinSubticks(values, hiddenRoundValues, range);
    }
    return values;
}

void AxisTickPainter::paintTicks(QPainter* painter, const QRectF& rect, const qreal axisX, const qreal axisY, const Params& params, const AxisTicks& ticks,
    const MapToPosition& mapToPosition)
{
    if (params.ticker == nullptr) {
        return;
    }

    painter->save();
    painter->setFont(params.ticker->tickLabelFont());
    const auto ctx = PaintContext{painter, rect, axisX, axisY};

    // Pass 1: subticks
    if (!ticks.subtickValues.isEmpty()) {
        const auto savedPen = painter->pen();
        const auto effectiveSubtickColor = params.ticker->subtickColor().isValid() ? params.ticker->subtickColor() : params.defaultSubtickColor;
        auto subtickPen = QPen(params.hovered ? params.hoverColor : effectiveSubtickColor);
        subtickPen.setWidthF(params.ticker->subtickWidth());
        painter->setPen(subtickPen);
        for (const auto value : ticks.subtickValues) {
            paintSubtick(ctx, value, params, mapToPosition);
        }
        painter->setPen(savedPen);
    }

    // Pass 2: major ticks (drawn on top of subticks)
    const auto shownLabels = shownTickLabels(ctx, params, ticks.majorTicks, mapToPosition);
    for (auto i = qsizetype{0}; i < ticks.majorTicks.size(); ++i) {
        paintTick(ctx, ticks.majorTicks.at(i), params, mapToPosition, shownLabels.at(i));
    }
    painter->restore();
}

qreal AxisTickPainter::computeNiceStep(const qreal viewportMin, const qreal viewportMax, const int tickCount)
{
    const auto range = viewportMax - viewportMin;
    if (range <= 0.0 || tickCount <= 0) {
        return 1.0;
    }
    const auto roughStep = range / tickCount;
    const auto magnitude = std::pow(10.0, std::floor(std::log10(roughStep)));
    const auto residual = roughStep / magnitude;
    // Fallback "nice" step residual: the top of the 1-2-5-10 sequence, representing the next decimal decade.
    constexpr static auto kNiceStepNextDecade = qreal{10.0};
    auto niceResidual = kNiceStepNextDecade;
    if (residual <= 1.0) {
        niceResidual = 1.0;
    } else if (residual <= 2.0) {
        niceResidual = 2.0;
    } else if (residual <= 5.0) {
        niceResidual = 5.0;
    }
    return niceResidual * magnitude;
}

QSizeF AxisTickPainter::tickLabelSize(const QFontMetricsF& metrics, const QString& label)
{
    const auto size = measuredTickLabelSize(metrics, label);
    return {size.width(), std::max(kMinimumTickLabelHeight, size.height())};
}

QSizeF AxisTickPainter::rotatedTickLabelSize(const QFontMetricsF& metrics, const QString& label, const qreal rotation)
{
    if (nearlyEqual(rotation, 0.0)) {
        return tickLabelSize(metrics, label);
    }
    return Internal::rotatedBoundingSize(measuredTickLabelSize(metrics, label), rotation);
}

AxisTickValues AxisTickPainter::computeRoundTickValues(const qreal viewportLow, const qreal viewportHigh, const bool logScale, const AxisTicker& ticker)
{
    if (ticker.tickCount() <= 0) {
        return {};
    }
    if (logScale && viewportLow > 0) {
        const auto values = computeLogScaleTickValues(viewportLow, viewportHigh, ticker);
        // A log viewport inside one decade holds no power of ten; linear round values keep it labeled.
        if (!values.majorValues.isEmpty()) {
            return values;
        }
    }
    if (const auto calendarValues = requestedCalendarTickValues(viewportLow, viewportHigh, ticker)) {
        return *calendarValues;
    }
    return computeLinearTickValues(viewportLow, viewportHigh, ticker);
}

AxisTickValues AxisTickPainter::computeLogScaleTickValues(const qreal viewportLow, const qreal viewportHigh, const AxisTicker& ticker)
{
    const auto logMin = static_cast<int>(std::floor(std::log10(viewportLow)));
    const auto logMax = static_cast<int>(std::ceil(std::log10(viewportHigh)));

    auto values = AxisTickValues{};
    values.logScale = true;
    for (auto exponent = logMin; exponent <= logMax; ++exponent) {
        const auto value = std::pow(10.0, exponent);
        if (value >= viewportLow && value <= viewportHigh) {
            values.majorValues.append(value);
        }
        if (ticker.subtickCount() <= 0 || exponent == logMax) {
            continue;
        }
        for (auto multiplier = 2; multiplier <= 9; ++multiplier) {
            const auto subValue = multiplier * value;
            if (subValue >= viewportLow && subValue <= viewportHigh) {
                values.subtickValues.append(subValue);
            }
        }
    }
    return values;
}

AxisTickValues AxisTickPainter::computeLinearTickValues(const qreal viewportLow, const qreal viewportHigh, const AxisTicker& ticker)
{
    // Compute a "nice" world-aligned tick step from the requested tick count, no finer than the formatter allows.
    const auto tickCount = std::min(ticker.tickCount(), kMaximumTickCount);
    const auto step = std::max(computeNiceStep(viewportLow, viewportHigh, tickCount), ticker.tickLabelFormatter()->minimumTickStep());
    if (!std::isfinite(step) || step <= 0.0) {
        return {};
    }

    // Start at the first world-aligned tick >= viewportLow.
    const auto firstTick = std::ceil(viewportLow / step) * step;

    // Begin one interval before firstTick so that subticks in [firstTick-step, firstTick]
    // that fall inside the viewport are still included even though their owning major tick is
    // outside the visible range.
    const auto loopStart = firstTick - step;

    // Small fraction of the step used as a boundary tolerance: prevents floating-point rounding
    // from excluding ticks that lie exactly on a viewport edge.
    constexpr static auto kRelativeTolerance = 1e-9;

    const auto subtickCount = std::clamp(ticker.subtickCount(), 0, kMaximumSubtickCount);
    const auto subStep = step / (subtickCount + 1);

    auto values = AxisTickValues{};
    values.step = step;
    auto tickIndex = 0;
    for (auto tickBase = loopStart; tickBase <= viewportHigh + step * kRelativeTolerance; tickBase = loopStart + (++tickIndex) * step) {
        if (tickBase >= viewportLow - step * kRelativeTolerance) {
            values.majorValues.append(tickBase);
        }
        for (auto subIndex = 1; subIndex <= subtickCount; ++subIndex) {
            const auto subValue = tickBase + subIndex * subStep;
            if (subValue < viewportLow - subStep * kRelativeTolerance) {
                continue;
            }
            if (subValue > viewportHigh + subStep * kRelativeTolerance) {
                break;
            }
            values.subtickValues.append(subValue);
        }
    }
    return values;
}

void AxisTickPainter::paintTick(const PaintContext& ctx, const AxisTick& tick, const Params& params, const MapToPosition& mapToPosition, const bool showLabel)
{
    const auto& ticker = *params.ticker;
    const auto center = tickCenter(ctx, tick.value, params, mapToPosition);
    const auto outward = outwardDirection(params.side);
    ctx.painter->drawLine(center + outward * ticker.tickLengthOut(), center - outward * ticker.tickLengthIn());
    if (!showLabel) {
        return;
    }

    const auto linePen = ctx.painter->pen();
    auto labelPen = linePen;
    labelPen.setColor(params.hovered ? params.hoverColor : ticker.tickLabelColor());
    ctx.painter->setPen(labelPen);

    const auto metrics = QFontMetricsF{ctx.painter->font(), ctx.painter->device()};
    const auto box = tickLabelBox(metrics, ctx.rect, center, tick, params);
    if (box.textSize.isEmpty()) {
        drawTickLabel(ctx.painter, box.bounds, unrotatedTickLabelAlignment(params.side), tick.label);
    } else {
        drawRotatedTickLabel(ctx.painter, box.bounds, box.textSize, tick.label, ticker.tickLabelRotation());
    }
    ctx.painter->setPen(linePen);
}

void AxisTickPainter::paintSubtick(const PaintContext& ctx, const qreal value, const Params& params, const MapToPosition& mapToPosition)
{
    if (params.orientation == Qt::Horizontal) {
        const auto x = ctx.rect.x() + mapToPosition(value, ctx.rect.width());
        const auto center = QPointF{x, ctx.axisY};
        if (params.side == Axis::Bottom) {
            ctx.painter->drawLine(center + QPointF(0, params.ticker->subtickLengthOut()), center + QPointF(0, -params.ticker->subtickLengthIn()));
        } else {
            ctx.painter->drawLine(center + QPointF(0, -params.ticker->subtickLengthOut()), center + QPointF(0, params.ticker->subtickLengthIn()));
        }
    } else {
        const auto y = ctx.rect.y() + mapToPosition(value, ctx.rect.height());
        const auto center = QPointF{ctx.axisX, y};
        if (params.side == Axis::Left) {
            ctx.painter->drawLine(center + QPointF(-params.ticker->subtickLengthOut(), 0), center + QPointF(params.ticker->subtickLengthIn(), 0));
        } else {
            ctx.painter->drawLine(center + QPointF(params.ticker->subtickLengthOut(), 0), center + QPointF(-params.ticker->subtickLengthIn(), 0));
        }
    }
}

void AxisTickPainter::drawTickLabel(QPainter* painter, const QRectF& labelRect, const int alignment, const QString& label)
{
    painter->drawText(labelRect, alignment, label);
}

void AxisTickPainter::drawRotatedTickLabel(QPainter* painter, const QRectF& bounds, const QSizeF& textSize, const QString& label, const qreal rotation)
{
    painter->save();
    painter->translate(bounds.center());
    painter->rotate(rotation);
    painter->drawText(QRectF{QPointF{-textSize.width() / 2.0, -textSize.height() / 2.0}, textSize}, Qt::AlignCenter, label);
    painter->restore();
}

} // namespace QAccelPlot
