//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/internal/RangeGesture.hpp"
#include "QAccelPlot/grid/Grid.hpp"
#include "QAccelPlot/grid/GridNode.hpp"
#include "QAccelPlot/internal/AspectLock.hpp"
#include "QAccelPlot/internal/EffectiveLimits.hpp"
#include "QAccelPlot/internal/PointerTracker.hpp"
#include "QAccelPlot/internal/QueuedOnce.hpp"
#include "QAccelPlot/internal/RectangleZoomOverlay.hpp"

#include <QCoreApplication>
#include <QHoverEvent>
#include <QKeyEvent>
#include <QMetaMethod>
#include <QMouseEvent>
#include <QPointer>
#include <QQuickWindow>
#include <QSGRectangleNode>
#include <QScopedValueRollback>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>

namespace QAccelPlot {

namespace {

// Above the series (0), the zoom rectangle (0.5), and the legend of Plot (1).
constexpr auto kOverlayZ = qreal{2};
// Width and height layoutAxes() gives an empty plot area; aspect locks apply only to a larger plot area.
constexpr auto kEmptyPlotAreaLength = qreal{1};
// Change of a viewport range, relative to its span, that a wheel step counts as rounding instead of a zoom.
constexpr auto kWheelRoundingTolerance = 1e-9;
constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();

// Returns ratio clamped to [0, 1]. Works on values: MSVC 19.52 miscompiles the reference-returning qBound inlined into
// zoomPlotAreaAtPosition, loading the clamped value where it needs its address.
qreal clampedRatio(const qreal ratio)
{
    if (ratio < 0.0) {
        return 0.0;
    }
    return ratio > 1.0 ? 1.0 : ratio;
}

qreal horizontalRatio(const QPointF& pos, const QRectF& rect)
{
    return clampedRatio((pos.x() - rect.x()) / rect.width());
}

qreal verticalRatio(const QPointF& pos, const QRectF& rect)
{
    return clampedRatio(1.0 - (pos.y() - rect.y()) / rect.height());
}

// Returns the span multiplier for wheelSteps notches with the zoom scale factor of axis.
qreal wheelFactor(const Axis* axis, const qreal wheelSteps)
{
    return Internal::wheelZoomFactor(axis->zoomScaleFactor(), wheelSteps > 0, std::abs(wheelSteps));
}

// Returns the request in entries for axis, which entries must contain.
Internal::ViewportRequest& requestFor(QList<Internal::ViewportRequest>& entries, const Axis* axis)
{
    const auto entry = std::find_if(entries.begin(), entries.end(), [axis](const Internal::ViewportRequest& e) { return e.axis == axis; });
    Q_ASSERT(entry != entries.end());
    return *entry;
}

// Returns the request for axis in entries as contain takes it: drawn on length pixels, with aspectRatio pixels per data
// unit to those of its group's anchor.
Internal::LockedRange lockedRange(QList<Internal::ViewportRequest>& entries, const Axis* axis, const qreal length, const qreal aspectRatio)
{
    const auto& request = requestFor(entries, axis);
    return Internal::LockedRange{request.range, length, aspectRatio, Internal::EffectiveLimits{axis}, request.pivot};
}

// Keeps each range in entries inside its axis' limits. An axis in lockedAxes is only widened to its own smallest span,
// and contain carries the rest of its group.
void limitRequests(QList<Internal::ViewportRequest>& entries, const QList<Axis*>& lockedAxes)
{
    for (auto& entry : entries) {
        if (!entry.axis) {
            continue;
        }
        const auto limits = Internal::EffectiveLimits{entry.axis};
        entry.range = lockedAxes.contains(entry.axis) ? limits.widened(entry.range, entry.pivot) : limits.limited(entry.range, entry.pivot);
    }
}

// Keeps the viewport range of each axis in entries that the limits and contain would only move by rounding; asRequested
// holds the entries before them.
void dropRoundingCreep(QList<Internal::ViewportRequest>& entries, const QList<Internal::ViewportRequest>& asRequested)
{
    for (auto i = qsizetype{0}; i < entries.size(); ++i) {
        auto& entry = entries[i];
        if (entry.axis) {
            entry.range = Internal::withoutRoundingCreep(asRequested.at(i).range, entry.range, Range{entry.axis->viewportMin(), entry.axis->viewportMax()});
        }
    }
}

// Returns whether the viewport range of axis differs from before by more than rounding. Bounds are compared in log10 space
// on a log scale, where a step may move a small bound by far less than the linear span.
bool viewportRangeChanged(const Axis* axis, const Range& before)
{
    const auto logSpace = axis->logScale() && before.min > 0.0 && before.max > 0.0;
    const auto toScale = [logSpace](const double value) { return logSpace ? std::log10(value) : value; };
    const auto min = toScale(before.min);
    const auto max = toScale(before.max);
    // Halved, because the span of a very wide range overflows.
    const auto tolerance = 2.0 * kWheelRoundingTolerance * std::abs(max / 2.0 - min / 2.0);
    return std::abs(toScale(axis->viewportMin()) - min) > tolerance || std::abs(toScale(axis->viewportMax()) - max) > tolerance;
}

// Returns the request that pans axis by delta pixels along length pixels, or nothing when the axis doesn't pan.
std::optional<Internal::ViewportRequest> panRequest(Axis* axis, const qreal delta, const qreal length)
{
    // Read on every move, so clearing Pan during a drag stops the axis at the next move.
    if (length == 0 || !axis->allows(Interaction::Pan)) {
        return std::nullopt;
    }
    return Internal::ViewportRequest{axis, Internal::pannedRange({axis->viewportMin(), axis->viewportMax()}, delta / length, axis->logScale())};
}

const QMetaMethod& mouseMovedSignal()
{
    static const auto signal = QMetaMethod::fromSignal(&PlotView::mouseMoved);
    return signal;
}

bool isFiniteRect(const QRectF& rect)
{
    return std::isfinite(rect.left()) && std::isfinite(rect.top()) && std::isfinite(rect.right()) && std::isfinite(rect.bottom());
}

struct RectangleAxisRange {
    QPointer<Axis> axis;
    Range range;
};

std::optional<RectangleAxisRange> rectangleAxisRange(Axis* axis, const QRectF& selection, const QRectF& plotRect)
{
    const auto horizontal = axis->orientation() == Qt::Horizontal;
    const auto length = horizontal ? plotRect.width() : plotRect.height();
    const auto minPixel = horizontal ? selection.left() - plotRect.left() : selection.bottom() - plotRect.top();
    const auto maxPixel = horizontal ? selection.right() - plotRect.left() : selection.top() - plotRect.top();
    const auto min = axis->pixelToCoord(minPixel, length);
    const auto max = axis->pixelToCoord(maxPixel, length);
    if (!std::isfinite(min) || !std::isfinite(max) || nearlyEqual(min, max) || (axis->logScale() && (min <= 0.0 || max <= 0.0))) {
        return std::nullopt;
    }
    return RectangleAxisRange{axis, Range{min, max}};
}

/// Returns the axes of all \a groups.
QList<Axis*> lockedAxes(const QList<Internal::AspectLockGroup>& groups)
{
    auto axes = QList<Axis*>{};
    for (const auto& group : groups) {
        axes += group.axes();
    }
    return axes;
}

/// Returns whether every axis of \a group allows Zoom, so that the group zooms as one unit.
bool groupAllowsZoom(const Internal::AspectLockGroup& group)
{
    const auto axes = group.axes();
    return std::all_of(axes.cbegin(), axes.cend(), [](const Axis* axis) { return axis->allows(Interaction::Zoom); });
}

/// Returns the axes among \a attached that zoom gestures change: those whose locked group allows Zoom on every axis.
QList<Axis*> zoomableAxes(const QList<Axis*>& attached)
{
    auto zoomable = attached;
    zoomable.removeIf([&attached](Axis* axis) { return !groupAllowsZoom(Internal::aspectLockGroupOf(attached, axis)); });
    return zoomable;
}

/// Returns the orientations in which zoom gestures change at least one of the axes \a attached to one plot.
Qt::Orientations zoomOrientations(const QList<Axis*>& attached)
{
    auto orientations = Qt::Orientations{};
    for (const auto* axis : zoomableAxes(attached)) {
        orientations |= axis->orientation();
    }
    return orientations;
}

/// Returns \a selection stretched to the full size of \a plotRect in each orientation that \a zoom leaves out.
QRectF spanUnzoomedOrientations(QRectF selection, const QRectF& plotRect, const Qt::Orientations zoom)
{
    if (!zoom.testFlag(Qt::Horizontal)) {
        selection.setLeft(plotRect.left());
        selection.setRight(plotRect.right());
    }
    if (!zoom.testFlag(Qt::Vertical)) {
        selection.setTop(plotRect.top());
        selection.setBottom(plotRect.bottom());
    }
    return selection;
}

}

PlotView::PlotView(QQuickItem* parent)
    : QQuickItem(parent)
{
    setFlag(ItemHasContents, true);
    setAcceptedMouseButtons(Qt::AllButtons);
    setAcceptHoverEvents(true);
    setFlag(ItemAcceptsInputMethod, false);
    setFocus(true);
    grid_ = new Grid(this);
    border_ = new Border(Qt::transparent, 0.0, this);
    rectangleZoom_ = new PlotRectangleZoom(this);
    rectangleZoomOverlay_ = new Internal::RectangleZoomOverlay(this, rectangleZoom_);
    overlay_ = new QQuickItem(this);
    overlay_->setZ(kOverlayZ);
    pointer_ = new Internal::PointerTracker(this);
    connect(rectangleZoom_, &PlotRectangleZoom::enabledChanged, this, &PlotView::cancelRectangleSelection);
    connect(this, &QQuickItem::visibleChanged, this, &PlotView::cancelRectangleSelection);
    connect(this, &QQuickItem::enabledChanged, this, &PlotView::cancelRectangleSelection);
    connect(grid_, &Grid::gridLineWidthChanged, this, &PlotView::update);
    connect(grid_, &Grid::subGridLineWidthChanged, this, &PlotView::update);
    connect(grid_, &Grid::gridColorChanged, this, &PlotView::update);
    connect(grid_, &Grid::subGridColorChanged, this, &PlotView::update);
    connect(grid_, &Grid::gridVisibleChanged, this, &PlotView::update);
    connect(grid_, &Grid::subGridVisibleChanged, this, &PlotView::update);
    connect(grid_, &Grid::gridHorizontalLinesVisibleChanged, this, &PlotView::update);
    connect(grid_, &Grid::gridVerticalLinesVisibleChanged, this, &PlotView::update);
    connect(grid_, &Grid::subGridHorizontalLinesVisibleChanged, this, &PlotView::update);
    connect(grid_, &Grid::subGridVerticalLinesVisibleChanged, this, &PlotView::update);
    for (const auto* zeroLine : {grid_->horizontalZeroLine(), grid_->verticalZeroLine()}) {
        connect(zeroLine, &ZeroLine::visibleChanged, this, &PlotView::update);
        connect(zeroLine, &ZeroLine::colorChanged, this, &PlotView::update);
        connect(zeroLine, &ZeroLine::widthChanged, this, &PlotView::update);
    }
    connect(border_, &Border::colorChanged, this, &PlotView::update);
    connect(border_, &Border::widthChanged, this, &PlotView::update);
}

PlotView::~PlotView()
{
    // Release the children while this is still a plot. ~QQuickItem would do it later, when the
    // observers of seriesChanged() and of the children can no longer use their pointers to it.
    for (auto children = childItems(); !children.isEmpty(); children = childItems()) {
        children.constFirst()->setParentItem(nullptr);
    }

    for (auto* axis : {xAxis_, yAxis_, x2Axis_, y2Axis_}) {
        if (axis) {
            disconnectAxisSignals(axis);
        }
    }

    for (auto* axis : std::as_const(extraAxes_)) {
        disconnectAxisSignals(axis);
    }
}

qreal PlotView::dataToPixelX(qreal dataValue) const
{
    if (!xAxis_) {
        return 0.0;
    }
    return plotRect_.x() + xAxis_->coordToPixel(dataValue, plotRect_.width());
}

qreal PlotView::dataToPixelY(qreal dataValue) const
{
    if (!yAxis_) {
        return 0.0;
    }
    return plotRect_.y() + yAxis_->coordToPixel(dataValue, plotRect_.height());
}

qreal PlotView::pixelToDataX(qreal pixelX) const
{
    if (!xAxis_) {
        return 0.0;
    }
    return xAxis_->pixelToCoord(pixelX - plotRect_.x(), plotRect_.width());
}

qreal PlotView::pixelToDataY(qreal pixelY) const
{
    if (!yAxis_) {
        return 0.0;
    }
    return yAxis_->pixelToCoord(pixelY - plotRect_.y(), plotRect_.height());
}

bool PlotView::isInsidePlotArea(qreal x, qreal y) const
{
    return plotRect_.contains(x, y);
}

bool PlotView::zoomToRect(const QRectF& rect)
{
    if (!isFiniteRect(rect) || !isFiniteRect(plotRect_) || plotRect_.isEmpty()) {
        return false;
    }
    const auto zoom = zoomOrientations(attachedAxes());
    const auto selection = rect.normalized().intersected(plotRect_);
    if (selection.isEmpty() || !PlotDragRect::meetsMinimum(selection, rectangleZoom_->minimumSize(), zoom)) {
        return false;
    }
    auto ranges = QList<RectangleAxisRange>{};
    for (auto* axis : zoomableAxes(attachedAxes())) {
        const auto range = rectangleAxisRange(axis, selection, plotRect_);
        if (!range) {
            return false;
        }
        ranges.append(*range);
    }
    if (ranges.isEmpty()) {
        return false;
    }
    cancelRectangleSelection();
    auto requests = QList<Internal::ViewportRequest>{};
    for (const auto& axisRange : ranges) {
        if (axisRange.axis) {
            axisRange.axis->pauseAutoScroll();
        }
        // A pausedChanged() handler may have destroyed the axis.
        if (axisRange.axis) {
            requests.append(Internal::ViewportRequest{axisRange.axis, axisRange.range});
        }
    }
    setViewportRanges(requests, Internal::ViewportChange::Request);
    return true;
}

void PlotView::rescaleAllAxes()
{
    rescaleAxes(attachedAxes());
}

Axis* PlotView::xAxis() const
{
    return xAxis_;
}

void PlotView::setXAxis(Axis* axis)
{
    if (xAxis_ == axis) {
        return;
    }
    if (isAxisRegistered(axis)) {
        qCWarning(lcQAccelPlot) << "Axis is already registered in this plot";
        return;
    }
    cancelRectangleSelection();
    if (xAxis_) {
        disconnectAxis(xAxis_);
    }
    xAxis_ = axis;
    if (xAxis_) {
        connectAxis(xAxis_, Axis::Bottom);
    }
    emit xAxisChanged();
    layoutAxes();
}

Axis* PlotView::yAxis() const
{
    return yAxis_;
}

void PlotView::setYAxis(Axis* axis)
{
    if (yAxis_ == axis) {
        return;
    }
    if (isAxisRegistered(axis)) {
        qCWarning(lcQAccelPlot) << "Axis is already registered in this plot";
        return;
    }
    cancelRectangleSelection();
    if (yAxis_) {
        disconnectAxis(yAxis_);
    }
    yAxis_ = axis;
    if (yAxis_) {
        connectAxis(yAxis_, Axis::Left);
    }
    emit yAxisChanged();
    layoutAxes();
}

Axis* PlotView::x2Axis() const
{
    return x2Axis_;
}

void PlotView::setX2Axis(Axis* axis)
{
    if (x2Axis_ == axis) {
        return;
    }
    if (isAxisRegistered(axis)) {
        qCWarning(lcQAccelPlot) << "Axis is already registered in this plot";
        return;
    }
    cancelRectangleSelection();
    if (x2Axis_) {
        disconnectAxis(x2Axis_);
    }
    x2Axis_ = axis;
    if (x2Axis_) {
        connectAxis(x2Axis_, Axis::Top);
    }
    emit x2AxisChanged();
    layoutAxes();
}

Axis* PlotView::y2Axis() const
{
    return y2Axis_;
}

void PlotView::setY2Axis(Axis* axis)
{
    if (y2Axis_ == axis) {
        return;
    }
    if (isAxisRegistered(axis)) {
        qCWarning(lcQAccelPlot) << "Axis is already registered in this plot";
        return;
    }
    cancelRectangleSelection();
    if (y2Axis_) {
        disconnectAxis(y2Axis_);
    }
    y2Axis_ = axis;
    if (y2Axis_) {
        connectAxis(y2Axis_, Axis::Right);
    }
    emit y2AxisChanged();
    layoutAxes();
}

QQmlListProperty<Axis> PlotView::extraAxes()
{
    return QQmlListProperty<Axis>(this, &extraAxes_, &PlotView::appendExtraAxis, &PlotView::extraAxisCount, &PlotView::extraAxis, &PlotView::clearExtraAxes);
}

qreal PlotView::padding() const
{
    return padding_;
}

void PlotView::setPadding(const qreal p)
{
    if (!std::isfinite(p) || nearlyEqual(padding_, p)) {
        return;
    }
    padding_ = p;
    // Every side follows before the first signal, so that handlers read consistent values.
    const auto leftChanged = leftPadding_.setFallback(p);
    const auto topChanged = topPadding_.setFallback(p);
    const auto rightChanged = rightPadding_.setFallback(p);
    const auto bottomChanged = bottomPadding_.setFallback(p);
    emit paddingChanged();
    if (leftChanged) {
        emit leftPaddingChanged();
    }
    if (topChanged) {
        emit topPaddingChanged();
    }
    if (rightChanged) {
        emit rightPaddingChanged();
    }
    if (bottomChanged) {
        emit bottomPaddingChanged();
    }
    layoutAxes();
}

qreal PlotView::leftPadding() const
{
    return leftPadding_.value();
}

void PlotView::setLeftPadding(const qreal p)
{
    setSidePadding(leftPadding_, p, &PlotView::leftPaddingChanged);
}

void PlotView::resetLeftPadding()
{
    setLeftPadding(kNaN);
}

qreal PlotView::topPadding() const
{
    return topPadding_.value();
}

void PlotView::setTopPadding(const qreal p)
{
    setSidePadding(topPadding_, p, &PlotView::topPaddingChanged);
}

void PlotView::resetTopPadding()
{
    setTopPadding(kNaN);
}

qreal PlotView::rightPadding() const
{
    return rightPadding_.value();
}

void PlotView::setRightPadding(const qreal p)
{
    setSidePadding(rightPadding_, p, &PlotView::rightPaddingChanged);
}

void PlotView::resetRightPadding()
{
    setRightPadding(kNaN);
}

qreal PlotView::bottomPadding() const
{
    return bottomPadding_.value();
}

void PlotView::setBottomPadding(const qreal p)
{
    setSidePadding(bottomPadding_, p, &PlotView::bottomPaddingChanged);
}

void PlotView::resetBottomPadding()
{
    setBottomPadding(kNaN);
}

QRectF PlotView::plotRect() const
{
    return plotRect_;
}

QColor PlotView::plotAreaColor() const
{
    return plotAreaColor_;
}

void PlotView::setPlotAreaColor(const QColor& c)
{
    if (plotAreaColor_ == c) {
        return;
    }
    plotAreaColor_ = c;
    emit plotAreaColorChanged();
    update();
}

QColor PlotView::axesAreaColor() const
{
    return axesAreaColor_;
}

void PlotView::setAxesAreaColor(const QColor& c)
{
    if (axesAreaColor_ == c) {
        return;
    }
    axesAreaColor_ = c;
    emit axesAreaColorChanged();
    update();
}

Border* PlotView::border() const
{
    return border_;
}

PlotRectangleZoom* PlotView::rectangleZoom() const
{
    return rectangleZoom_;
}

Grid* PlotView::grid() const
{
    return grid_;
}

QList<PlotSeries*> PlotView::series() const
{
    return series_;
}

QQuickItem* PlotView::overlay() const
{
    return overlay_;
}

void PlotView::wheelEvent(QWheelEvent* event)
{
    if (dragMode_ == DragMode::RectangleZoom) {
        event->accept();
        return;
    }
    if (event->angleDelta().y() == 0) {
        QQuickItem::wheelEvent(event);
        return;
    }

    const auto pos = event->position();
    const auto wheelSteps = event->angleDelta().y() / 120.0;

    // Only the axis under the cursor zooms, primary axes before extra axes. When it doesn't allow Zoom, the wheel does
    // not fall through to the plot-area zoom.
    auto zoomed = false;
    if (auto* axis = axisAtPosition(pos)) {
        zoomed = zoomAxisAtPosition(axis, pos, wheelSteps);
    } else if (!plotRect_.isEmpty() && plotRect_.contains(pos)) {
        zoomed = zoomPlotAreaAtPosition(pos, wheelSteps);
    }
    // An ignored wheel event reaches the items below and around the plot, such as a Flickable.
    event->setAccepted(zoomed);
}

void PlotView::mousePressEvent(QMouseEvent* event)
{
    pointer_->press(*event);
    mousePressEvent_.reset(*event);
    emit mousePressed(&mousePressEvent_);
    if (mousePressEvent_.isAccepted()) {
        return;
    }
    if (event->button() == Qt::LeftButton) {
        setFocus(true);
        const auto zoom = zoomOrientations(attachedAxes());
        if (rectangleZoom_->enabled() && PlotDragRect::modifiersMatch(event->modifiers(), rectangleZoom_->modifiers()) && zoom != Qt::Orientations{}) {
            if (plotRect_.isEmpty() || !plotRect_.contains(event->position())) {
                event->ignore();
                return;
            }
            dragMode_ = DragMode::RectangleZoom;
            zoomDrag_.begin(event->position());
            showRectangleSelection(zoom);
        } else {
            dragMode_ = DragMode::Pan;
        }
        lastMousePos_ = event->position();
        event->accept();
    } else {
        QQuickItem::mousePressEvent(event);
    }
}

void PlotView::hoverEnterEvent(QHoverEvent* event)
{
    pointer_->hoverEnter(*event);
    QQuickItem::hoverEnterEvent(event);
}

void PlotView::hoverMoveEvent(QHoverEvent* event)
{
    pointer_->hoverMove(*event);
    if (dragMode_ != DragMode::Idle) {
        QQuickItem::hoverMoveEvent(event);
        return;
    }

    if (emitMouseMoved(*event)) {
        event->accept();
        return;
    }

    QQuickItem::hoverMoveEvent(event);
}

void PlotView::hoverLeaveEvent(QHoverEvent* event)
{
    pointer_->hoverLeave();
    QQuickItem::hoverLeaveEvent(event);
}

void PlotView::mouseMoveEvent(QMouseEvent* event)
{
    pointer_->mouseMove(*event);
    if (emitMouseMoved(*event)) {
        return;
    }
    if (dragMode_ == DragMode::RectangleZoom) {
        updateRectangleSelection(event->position());
        event->accept();
    } else if (dragMode_ == DragMode::Pan) {
        const auto delta = event->position() - lastMousePos_;
        lastMousePos_ = event->position();

        // Use plot area dimensions for accurate panning speed
        const auto pw = plotRect_.width() > 0 ? plotRect_.width() : width();
        const auto ph = plotRect_.height() > 0 ? plotRect_.height() : height();

        auto requests = QList<Internal::ViewportRequest>{};
        auto panned = QList<QPointer<Axis>>{};
        for (auto* axis : attachedAxes()) {
            const auto horizontal = axis->orientation() == Qt::Horizontal;
            const auto axisDelta = horizontal ? -delta.x() : delta.y();
            if (const auto request = panRequest(axis, axisDelta, horizontal ? pw : ph)) {
                requests.append(*request);
                if (axisDelta != 0.0) {
                    panned.append(axis);
                }
            }
        }
        for (const auto& axis : std::as_const(panned)) {
            // A pausedChanged() handler may have destroyed an axis paused later.
            if (axis) {
                axis->pauseAutoScroll();
            }
        }
        setViewportRanges(requests, Internal::ViewportChange::Gesture);
        event->accept();
    } else {
        QQuickItem::mouseMoveEvent(event);
    }
}

void PlotView::mouseReleaseEvent(QMouseEvent* event)
{
    pointer_->release();
    const auto endedDrag = event->button() == Qt::LeftButton && dragMode_ != DragMode::Idle;
    mouseReleaseEvent_.reset(*event);
    emit mouseReleased(&mouseReleaseEvent_);
    if (event->button() == Qt::LeftButton) {
        auto selection = QRectF{};
        if (!mouseReleaseEvent_.isAccepted() && dragMode_ == DragMode::RectangleZoom) {
            updateRectangleSelection(event->position());
            selection = rectangleZoom_->selectionRect();
        }
        cancelRectangleSelection();
        dragMode_ = DragMode::Idle;
        if (!selection.isEmpty()) {
            zoomToRect(selection);
        }
    }
    if (mouseReleaseEvent_.isAccepted()) {
        return;
    }
    if (endedDrag) {
        event->accept();
    } else {
        QQuickItem::mouseReleaseEvent(event);
    }
}

void PlotView::mouseUngrabEvent()
{
    pointer_->release();
    cancelRectangleSelection();
    dragMode_ = DragMode::Idle;
    emit pointerGrabLost();
    QQuickItem::mouseUngrabEvent();
}

void PlotView::focusOutEvent(QFocusEvent* event)
{
    cancelRectangleSelection();
    QQuickItem::focusOutEvent(event);
}

void PlotView::mouseDoubleClickEvent(QMouseEvent* event)
{
    cancelRectangleSelection();
    if (event->button() == Qt::LeftButton) {
        // The second press started a drag, whose next move would pan and pause the scrolling that this event resumes.
        dragMode_ = DragMode::Idle;
    }
    mouseDoubleClickEvent_.reset(*event);
    emit mouseDoubleClicked(&mouseDoubleClickEvent_);
    if (mouseDoubleClickEvent_.isAccepted()) {
        return;
    }
    if (event->button() == Qt::LeftButton) {
        // Unlike rescaleAllAxes(), the gesture skips axes that don't allow Rescale.
        auto reset = attachedAxes();
        reset.removeIf([](const Axis* axis) { return !axis->allows(Interaction::Rescale); });
        resetAxesByDoubleClick(reset);
        event->accept();
    } else {
        QQuickItem::mouseDoubleClickEvent(event);
    }
}

void PlotView::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        emit escapePressed();
    }
    if (event->key() == Qt::Key_Escape && dragMode_ == DragMode::RectangleZoom) {
        cancelRectangleSelection();
        event->accept();
        return;
    }
    const auto pointer = pointer_->position();
    if (!pointer) {
        QQuickItem::keyPressEvent(event);
        return;
    }

    for (const auto axis : {xAxis_, yAxis_, x2Axis_, y2Axis_}) {
        if (tryForwardKeyEventToAxis(axis, *pointer, event) && event->isAccepted()) {
            return;
        }
    }

    for (Axis* axis : extraAxes_) {
        if (tryForwardKeyEventToAxis(axis, *pointer, event) && event->isAccepted()) {
            return;
        }
    }

    QQuickItem::keyPressEvent(event);
}

void PlotView::geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry)
{
    cancelRectangleSelection();
    QQuickItem::geometryChange(newGeometry, oldGeometry);
    overlay_->setSize(newGeometry.size());
    layoutAxes();
}

void PlotView::itemChange(ItemChange change, const ItemChangeData& value)
{
    QQuickItem::itemChange(change, value);
    if (change == ItemChildAddedChange) {
        if (qobject_cast<PlotSeries*>(value.item)) {
            registerSeries(value.item);
        } else {
            // A series constructed with this plot as its parent is added from the QQuickItem
            // constructor, before it is a PlotSeries. Check again once construction is done.
            QMetaObject::invokeMethod(this, [this, item = QPointer<QQuickItem>{value.item}]() { registerSeries(item); }, Qt::QueuedConnection);
        }
    } else if (change == ItemChildRemovedChange) {
        // During QQuickItem destruction the child no longer casts to PlotSeries.
        const auto removed = series_.removeIf([item = value.item](const PlotSeries* series) { return series == item; });
        if (removed > 0) {
            emit seriesChanged();
        }
    } else if (change == ItemVisibleHasChanged) {
        shown_ = value.boolValue;
        if (shown_) {
            // Each axis shown before the plot was notified has updated the layout, but not applied contain.
            refreshAspectLocks();
        }
    }
}

QSGNode* PlotView::updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*)
{
    auto* root = oldNode ? static_cast<QSGNode*>(oldNode) : new QSGNode;

    // First call: build persistent child node structure
    if (root->childCount() == 0) {
        auto* axesBg = window()->createRectangleNode();
        auto* plotBg = window()->createRectangleNode();
        gridNode_ = new GridNode;
        auto* borderLeft = window()->createRectangleNode();
        auto* borderTop = window()->createRectangleNode();
        auto* borderRight = window()->createRectangleNode();
        auto* borderBottom = window()->createRectangleNode();
        root->appendChildNode(axesBg);
        root->appendChildNode(plotBg);
        root->appendChildNode(gridNode_);
        root->appendChildNode(borderLeft);
        root->appendChildNode(borderTop);
        root->appendChildNode(borderRight);
        root->appendChildNode(borderBottom);
    }

    auto* axesBg = static_cast<QSGRectangleNode*>(root->firstChild());
    auto* plotBg = static_cast<QSGRectangleNode*>(axesBg->nextSibling());
    auto* borderLeft = static_cast<QSGRectangleNode*>(gridNode_->nextSibling());
    auto* borderTop = static_cast<QSGRectangleNode*>(borderLeft->nextSibling());
    auto* borderRight = static_cast<QSGRectangleNode*>(borderTop->nextSibling());
    auto* borderBottom = static_cast<QSGRectangleNode*>(borderRight->nextSibling());

    axesBg->setRect(QRectF(0, 0, width(), height()));
    axesBg->setColor(transparentBackground_ ? QColor(Qt::transparent) : axesAreaColor_);

    plotBg->setRect(plotRect_);
    plotBg->setColor(transparentBackground_ ? QColor(Qt::transparent) : plotAreaColor_);

    gridNode_->update(grid_, xAxis_, yAxis_, plotRect_);

    const auto borderWidth = std::min({border_->width(), plotRect_.width() / 2.0, plotRect_.height() / 2.0});
    const auto borderColor = borderWidth > 0.0 ? border_->color() : QColor(Qt::transparent);
    borderLeft->setRect(QRectF(plotRect_.left(), plotRect_.top(), borderWidth, plotRect_.height()));
    borderTop->setRect(QRectF(plotRect_.left(), plotRect_.top(), plotRect_.width(), borderWidth));
    borderRight->setRect(QRectF(plotRect_.right() - borderWidth, plotRect_.top(), borderWidth, plotRect_.height()));
    borderBottom->setRect(QRectF(plotRect_.left(), plotRect_.bottom() - borderWidth, plotRect_.width(), borderWidth));
    borderLeft->setColor(borderColor);
    borderTop->setColor(borderColor);
    borderRight->setColor(borderColor);
    borderBottom->setColor(borderColor);

    return root;
}

bool PlotView::isAxisRegistered(const Axis* axis) const
{
    return axis
        && (axis == xAxis_ || axis == yAxis_ || axis == x2Axis_ || axis == y2Axis_
            || std::find(extraAxes_.cbegin(), extraAxes_.cend(), axis) != extraAxes_.cend());
}

void PlotView::appendExtraAxis(QQmlListProperty<Axis>* list, Axis* axis)
{
    auto* plot = list ? qobject_cast<PlotView*>(list->object) : nullptr;
    if (!plot || !axis) {
        return;
    }
    if (plot->isAxisRegistered(axis)) {
        qCWarning(lcQAccelPlot) << "Axis is already registered in this plot";
        return;
    }

    plot->cancelRectangleSelection();
    axis->setParentItem(plot);
    plot->connectAxisSignals(axis);
    plot->extraAxes_.append(axis);
    plot->layoutAxes();
}

qsizetype PlotView::extraAxisCount(QQmlListProperty<Axis>* list)
{
    const auto* plot = list ? qobject_cast<PlotView*>(list->object) : nullptr;
    return plot ? plot->extraAxes_.size() : 0;
}

Axis* PlotView::extraAxis(QQmlListProperty<Axis>* list, qsizetype index)
{
    const auto* plot = list ? qobject_cast<PlotView*>(list->object) : nullptr;
    if (!plot || index < 0 || index >= plot->extraAxes_.size()) {
        qCDebug(lcQAccelPlot) << "invalid list or out-of-bounds extra axis index" << index << ", returning nullptr";
        return nullptr;
    }

    return plot->extraAxes_.at(index);
}

void PlotView::clearExtraAxes(QQmlListProperty<Axis>* list)
{
    auto* plot = list ? qobject_cast<PlotView*>(list->object) : nullptr;
    if (!plot) {
        return;
    }

    plot->cancelRectangleSelection();
    for (const auto axis : plot->extraAxes_) {
        plot->disconnectAxis(axis);
    }
    plot->extraAxes_.clear();
    plot->layoutAxes();
}

bool PlotView::emitMouseMoved(const QSinglePointEvent& event)
{
    if (!isSignalConnected(mouseMovedSignal())) {
        return false;
    }
    mouseMoveEvent_.reset(event);
    emit mouseMoved(&mouseMoveEvent_);
    return mouseMoveEvent_.isAccepted();
}

bool PlotView::tryForwardKeyEventToAxis(Axis* axis, const QPointF& mousePos, QKeyEvent* event)
{
    if (!axis || !axis->isVisible()) {
        return false;
    }
    const QRectF rect(axis->position(), axis->size());
    if (rect.contains(mousePos)) {
        QCoreApplication::sendEvent(axis, event);
        return true;
    }
    return false;
}

Axis* PlotView::axisAtPosition(const QPointF& pos) const
{
    for (auto* axis : QList<Axis*>{xAxis_, x2Axis_, yAxis_, y2Axis_} + extraAxes_) {
        if (axis && axis->isVisible() && QRectF(axis->position(), axis->size()).contains(pos)) {
            return axis;
        }
    }
    return nullptr;
}

bool PlotView::zoomAxisAtPosition(Axis* axis, const QPointF& pos, const qreal wheelSteps)
{
    // A locked group zooms only when every axis in it allows Zoom.
    const auto group = Internal::aspectLockGroupOf(attachedAxes(), axis);
    if (!groupAllowsZoom(group)) {
        return false;
    }
    const auto rect = QRectF(axis->position(), axis->size());
    const auto cursorPivot = (axis->orientation() == Qt::Horizontal) ? horizontalRatio(pos, rect) : verticalRatio(pos, rect);
    // The rest of the axis' locked group zooms by the same factor around its centers.
    const auto factor = wheelFactor(axis, wheelSteps);
    auto requests = QList<Internal::ViewportRequest>{};
    for (auto* zoomed : group.axes()) {
        requests.append(zoomed->zoomRequest(factor, zoomed == axis ? cursorPivot : Internal::kCenterPivot));
    }
    return applyWheelZoom(requests, wheelSteps);
}

bool PlotView::applyWheelZoom(const QList<Internal::ViewportRequest>& requests, const qreal wheelSteps)
{
    auto before = QList<Range>{};
    for (const auto& request : requests) {
        before.append({request.axis->viewportMin(), request.axis->viewportMax()});
    }
    setViewportRanges(requests, Internal::ViewportChange::Gesture);
    auto changed = false;
    for (auto i = qsizetype{0}; i < requests.size(); ++i) {
        const auto& axis = requests.at(i).axis;
        if (!axis) {
            // Destroyed by a handler of a range change.
            changed = true;
            continue;
        }
        changed = changed || viewportRangeChanged(axis, before.at(i));
        axis->keepZoomedSpan(wheelSteps > 0.0);
    }
    return changed;
}

bool PlotView::zoomPlotAreaAtPosition(const QPointF& pos, const qreal wheelSteps)
{
    const auto xPivot = horizontalRatio(pos, plotRect_);
    const auto yPivot = verticalRatio(pos, plotRect_);
    const auto axes = attachedAxes();
    auto requests = QList<Internal::ViewportRequest>{};
    for (auto* axis : zoomableAxes(axes)) {
        const auto factor = wheelFactor(Internal::aspectLockGroupOf(axes, axis).anchor, wheelSteps);
        requests.append(axis->zoomRequest(factor, axis->orientation() == Qt::Horizontal ? xPivot : yPivot));
    }
    return applyWheelZoom(requests, wheelSteps);
}

void PlotView::connectAxisSignals(Axis* axis)
{
    connect(axis, &Axis::viewportMinChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis, &Axis::viewportMaxChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis, &Axis::dataMinChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis, &Axis::dataMaxChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis, &Axis::rangeChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis, &Axis::rangeChanged, this, &PlotView::cancelRectangleSelection, Qt::UniqueConnection);
    connect(axis, &Axis::rangeChanged, this, &PlotView::scheduleViewportCheck, Qt::UniqueConnection);
    connect(axis, &Axis::aspectAxisChanged, this, &PlotView::refreshAspectLocks, Qt::UniqueConnection);
    connect(axis, &Axis::aspectRatioChanged, this, &PlotView::refreshAspectLocks, Qt::UniqueConnection);
    connect(axis, &Axis::logScaleChanged, this, &PlotView::cancelRectangleSelection, Qt::UniqueConnection);
    connect(axis, &Axis::logScaleChanged, this, &PlotView::refreshAspectLocks, Qt::UniqueConnection);
    connect(axis, &Axis::orientationChanged, this, &PlotView::cancelRectangleSelection, Qt::UniqueConnection);
    connect(axis, &QQuickItem::visibleChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
    connect(axis, &Axis::layoutSizeChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
    connect(axis, &QObject::destroyed, this, &PlotView::axisDestroyed, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::tickCountChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::subtickCountChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::tickPlacementChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::tickValuesChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::subtickValuesChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::tickLabelFormatterChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::tickLabelFormatChanged, this, &PlotView::update, Qt::UniqueConnection);
    connect(axis, &Axis::baselinePaddingChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
    connect(axis, &Axis::orientationChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
    connect(axis, &Axis::sideChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::tickLengthInChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
    connect(axis->ticker(), &AxisTicker::subtickLengthInChanged, this, &PlotView::layoutAxes, Qt::UniqueConnection);
}

void PlotView::disconnectAxisSignals(Axis* axis)
{
    disconnect(axis, &Axis::viewportMinChanged, this, &PlotView::update);
    disconnect(axis, &Axis::viewportMaxChanged, this, &PlotView::update);
    disconnect(axis, &Axis::dataMinChanged, this, &PlotView::update);
    disconnect(axis, &Axis::dataMaxChanged, this, &PlotView::update);
    disconnect(axis, &Axis::rangeChanged, this, &PlotView::update);
    disconnect(axis, &Axis::rangeChanged, this, &PlotView::cancelRectangleSelection);
    disconnect(axis, &Axis::rangeChanged, this, &PlotView::scheduleViewportCheck);
    disconnect(axis, &Axis::aspectAxisChanged, this, &PlotView::refreshAspectLocks);
    disconnect(axis, &Axis::aspectRatioChanged, this, &PlotView::refreshAspectLocks);
    disconnect(axis, &Axis::logScaleChanged, this, &PlotView::cancelRectangleSelection);
    disconnect(axis, &Axis::logScaleChanged, this, &PlotView::refreshAspectLocks);
    disconnect(axis, &Axis::orientationChanged, this, &PlotView::cancelRectangleSelection);
    disconnect(axis, &QQuickItem::visibleChanged, this, &PlotView::layoutAxes);
    disconnect(axis, &Axis::layoutSizeChanged, this, &PlotView::layoutAxes);
    disconnect(axis, &QObject::destroyed, this, &PlotView::axisDestroyed);
    disconnect(axis->ticker(), &AxisTicker::tickCountChanged, this, &PlotView::update);
    disconnect(axis->ticker(), &AxisTicker::subtickCountChanged, this, &PlotView::update);
    disconnect(axis->ticker(), &AxisTicker::tickPlacementChanged, this, &PlotView::update);
    disconnect(axis->ticker(), &AxisTicker::tickValuesChanged, this, &PlotView::update);
    disconnect(axis->ticker(), &AxisTicker::subtickValuesChanged, this, &PlotView::update);
    disconnect(axis->ticker(), &AxisTicker::tickLabelFormatterChanged, this, &PlotView::update);
    disconnect(axis->ticker(), &AxisTicker::tickLabelFormatChanged, this, &PlotView::update);
    disconnect(axis, &Axis::baselinePaddingChanged, this, &PlotView::layoutAxes);
    disconnect(axis, &Axis::orientationChanged, this, &PlotView::layoutAxes);
    disconnect(axis, &Axis::sideChanged, this, &PlotView::layoutAxes);
    disconnect(axis->ticker(), &AxisTicker::tickLengthInChanged, this, &PlotView::layoutAxes);
    disconnect(axis->ticker(), &AxisTicker::subtickLengthInChanged, this, &PlotView::layoutAxes);
}

void PlotView::axisDestroyed(QObject* object)
{
    cancelRectangleSelection();
    auto layoutChanged = false;
    if (xAxis_ == object) {
        xAxis_ = nullptr;
        layoutChanged = true;
        emit xAxisChanged();
    }
    if (yAxis_ == object) {
        yAxis_ = nullptr;
        layoutChanged = true;
        emit yAxisChanged();
    }
    if (x2Axis_ == object) {
        x2Axis_ = nullptr;
        layoutChanged = true;
        emit x2AxisChanged();
    }
    if (y2Axis_ == object) {
        y2Axis_ = nullptr;
        layoutChanged = true;
        emit y2AxisChanged();
    }

    const auto removedExtraAxis = extraAxes_.removeIf([object](Axis* axis) { return axis == object; });
    if (layoutChanged || removedExtraAxis > 0) {
        layoutAxes();
    }
}

void PlotView::connectAxis(Axis* axis, Axis::Side side)
{
    axis->setParentItem(this);
    axis->setSide(side);
    connectAxisSignals(axis);
}

void PlotView::disconnectAxis(Axis* axis)
{
    disconnectAxisSignals(axis);
    axis->requestVisibleRange();
    axis->setParentItem(nullptr);
}

QList<Axis*> PlotView::attachedAxes() const
{
    auto axes = QList<Axis*>{};
    const auto append = [&axes](Axis* axis) {
        if (axis && !axes.contains(axis)) {
            axes.append(axis);
        }
    };
    for (auto* axis : {xAxis_, yAxis_, x2Axis_, y2Axis_}) {
        append(axis);
    }
    for (auto* axis : extraAxes_) {
        append(axis);
    }
    return axes;
}

void PlotView::updateRectangleSelection(const QPointF& pos)
{
    if (dragMode_ != DragMode::RectangleZoom || !std::isfinite(pos.x()) || !std::isfinite(pos.y())) {
        return;
    }
    zoomDrag_.moveTo(pos, plotRect_);
    showRectangleSelection(zoomOrientations(attachedAxes()));
}

void PlotView::showRectangleSelection(const Qt::Orientations zoom)
{
    rectangleZoom_->setSelection(true, spanUnzoomedOrientations(zoomDrag_.rect(), plotRect_, zoom));
}

void PlotView::cancelRectangleSelection()
{
    if (dragMode_ == DragMode::RectangleZoom) {
        dragMode_ = DragMode::Idle;
        zoomDrag_.end();
        rectangleZoom_->setSelection(false, {});
        // Catch up on the scrolling that waited for the selection, unless the zoom that ends it pauses the axis.
        QMetaObject::invokeMethod(
            this,
            [this]() {
                for (auto* axis : attachedAxes()) {
                    axis->scrollToNewest();
                }
            },
            Qt::QueuedConnection);
    }
}

bool PlotView::isSelectingRectangle() const
{
    return dragMode_ == DragMode::RectangleZoom;
}

void PlotView::setSidePadding(Internal::ResettableValue<qreal>& side, const qreal p, void (PlotView::*changed)())
{
    if (std::isnan(p) ? side.reset() : side.set(p)) {
        emit(this->*changed)();
        layoutAxes();
    }
}

void PlotView::layoutAxes()
{
    const auto w = width();
    const auto h = height();

    // Extra axes reserve layout space on their own declared side, stacked outward
    // (away from the plot) beyond the primary axis on that side.
    auto extraTopHeight = qreal{0};
    auto extraBottomHeight = qreal{0};
    auto extraLeftWidth = qreal{0};
    auto extraRightWidth = qreal{0};
    for (const auto* axis : extraAxes_) {
        if (!axis->isVisible()) {
            continue;
        }
        if (axis->orientation() == Qt::Horizontal) {
            if (axis->side() == Axis::Top) {
                extraTopHeight += axis->layoutSize() + axis->inwardTickOverlap();
            } else {
                extraBottomHeight += axis->layoutSize() + axis->inwardTickOverlap();
            }
        } else {
            if (axis->side() == Axis::Left) {
                extraLeftWidth += axis->layoutSize() + axis->inwardTickOverlap();
            } else {
                extraRightWidth += axis->layoutSize() + axis->inwardTickOverlap();
            }
        }
    }

    const auto visibleAxisSize = [](const Axis* axis) { return axis && axis->isVisible() ? axis->layoutSize() : qreal{0}; };
    const auto leftW = visibleAxisSize(yAxis_) + extraLeftWidth;
    const auto rightW = visibleAxisSize(y2Axis_) + extraRightWidth;
    const auto topH = visibleAxisSize(x2Axis_) + extraTopHeight;
    const auto botH = visibleAxisSize(xAxis_) + extraBottomHeight;

    const auto plotX = leftPadding() + leftW;
    const auto plotY = topPadding() + topH;
    const auto plotW = std::max(1.0, w - (leftPadding() + rightPadding()) - leftW - rightW);
    const auto plotH = std::max(1.0, h - (topPadding() + bottomPadding()) - topH - botH);

    const auto newRect = QRectF(plotX, plotY, plotW, plotH);
    if (newRect != plotRect_) {
        cancelRectangleSelection();
        plotRect_ = newRect;
        for (auto* series : std::as_const(series_)) {
            series->setPlotRect(plotRect_);
        }
        emit plotRectChanged();
    }

    if (yAxis_ && yAxis_->isVisible()) {
        const auto ov = yAxis_->inwardTickOverlap();
        const auto lOv = yAxis_->labelOverflow();
        yAxis_->setPosition(QPointF(plotX - yAxis_->layoutSize(), plotY - lOv));
        yAxis_->setSize(QSizeF(yAxis_->layoutSize() + ov, plotH + 2.0 * lOv));
    } else if (yAxis_) {
        yAxis_->setSize(QSizeF{});
    }
    if (y2Axis_ && y2Axis_->isVisible()) {
        const auto ov = y2Axis_->inwardTickOverlap();
        const auto lOv = y2Axis_->labelOverflow();
        y2Axis_->setPosition(QPointF(plotX + plotW - ov, plotY - lOv));
        y2Axis_->setSize(QSizeF(y2Axis_->layoutSize() + ov, plotH + 2.0 * lOv));
    } else if (y2Axis_) {
        y2Axis_->setSize(QSizeF{});
    }
    if (xAxis_ && xAxis_->isVisible()) {
        const auto ov = xAxis_->inwardTickOverlap();
        const auto lOv = xAxis_->labelOverflow();
        xAxis_->setPosition(QPointF(plotX - lOv, plotY + plotH - ov));
        xAxis_->setSize(QSizeF(plotW + 2.0 * lOv, xAxis_->layoutSize() + ov));
    } else if (xAxis_) {
        xAxis_->setSize(QSizeF{});
    }
    if (x2Axis_ && x2Axis_->isVisible()) {
        const auto ov = x2Axis_->inwardTickOverlap();
        const auto lOv = x2Axis_->labelOverflow();
        x2Axis_->setPosition(QPointF(plotX - lOv, plotY - x2Axis_->layoutSize()));
        x2Axis_->setSize(QSizeF(plotW + 2.0 * lOv, x2Axis_->layoutSize() + ov));
    } else if (x2Axis_) {
        x2Axis_->setSize(QSizeF{});
    }

    // Stack extra axes outward from the plot on their own side: Bottom/Right extras grow
    // away from the plot past their primary axis; Top/Left extras grow away from the plot
    // starting at the widget edge, ending where their primary axis begins.
    auto currentBottom = plotY + plotH + visibleAxisSize(xAxis_);
    auto currentTop = topPadding();
    auto currentLeft = leftPadding();
    auto currentRight = w - rightPadding();
    for (const auto axis : extraAxes_) {
        if (!axis->isVisible()) {
            axis->setSize(QSizeF{});
            continue;
        }
        const auto ov = axis->inwardTickOverlap();
        const auto lOv = axis->labelOverflow();
        if (axis->orientation() == Qt::Horizontal) {
            axis->setSize(QSizeF(plotW + 2.0 * lOv, axis->layoutSize() + ov));
            if (axis->side() == Axis::Top) {
                axis->setPosition(QPointF(plotX - lOv, currentTop));
                currentTop += axis->layoutSize() + ov;
            } else {
                axis->setPosition(QPointF(plotX - lOv, currentBottom));
                currentBottom += axis->layoutSize() + ov;
            }
        } else {
            axis->setSize(QSizeF(axis->layoutSize() + ov, plotH + 2.0 * lOv));
            if (axis->side() == Axis::Left) {
                axis->setPosition(QPointF(currentLeft, plotY - lOv));
                currentLeft += axis->layoutSize() + ov;
            } else {
                currentRight -= axis->layoutSize() + ov;
                axis->setPosition(QPointF(currentRight, plotY - lOv));
            }
        }
    }

    // Attaching and detaching axes and resizing the plot area all end here. The background, grid,
    // and border follow the plot area and the primary axes, which can change while the item keeps its size.
    update();
    refreshAspectLocks();
}

void PlotView::refreshAspectLocks()
{
    const auto attached = attachedAxes();
    auto statuses = QHash<const Axis*, Internal::AspectLinkStatus>{};
    auto pendingAspectAxes = QList<QPointer<Axis>>{};
    for (const auto* axis : attached) {
        const auto status = Internal::aspectLinkStatus(axis, attached);
        const auto* warning = Internal::aspectLinkWarning(status);
        if (warning && aspectLinkStatus_.value(axis, Internal::AspectLinkStatus::Unlocked) != status) {
            qCWarning(lcQAccelPlot) << warning;
        }
        statuses.insert(axis, status);
        if (status == Internal::AspectLinkStatus::Pending) {
            pendingAspectAxes.append(axis->aspectAxis());
        }
    }
    aspectLinkStatus_ = statuses;
    // A pending link is checked again once its aspectAxis is attached, possibly by another plot.
    for (const auto& target : std::as_const(pendingAspectAxes_)) {
        if (target) {
            disconnect(target, &QQuickItem::parentChanged, this, &PlotView::refreshAspectLocks);
        }
    }
    for (const auto& target : std::as_const(pendingAspectAxes)) {
        connect(target, &QQuickItem::parentChanged, this, &PlotView::refreshAspectLocks, Qt::UniqueConnection);
    }
    pendingAspectAxes_ = pendingAspectAxes;
    const auto locked = lockedAxes(Internal::aspectLockGroups(attached));
    for (auto* axis : attached) {
        if (!locked.contains(axis)) {
            // A lock that takes effect later starts from what is visible then.
            axis->requestVisibleRange();
        }
    }
    setViewportRanges({}, Internal::ViewportChange::Refresh);
}

bool PlotView::canContain() const
{
    return shown_ && isVisible() && plotRect_.width() > kEmptyPlotAreaLength && plotRect_.height() > kEmptyPlotAreaLength;
}

void PlotView::setViewportRanges(const QList<Internal::ViewportRequest>& requests, const Internal::ViewportChange change)
{
    using Internal::ViewportChange;
    auto entries = requests;
    const auto groups = Internal::aspectLockGroups(attachedAxes());
    const auto locked = lockedAxes(groups);
    // While contain waits, locked axes are limited one by one.
    const auto containable = canContain();
    if (containable) {
        for (auto* axis : locked) {
            const auto entry = std::find_if(entries.begin(), entries.end(), [axis](const Internal::ViewportRequest& e) { return e.axis == axis; });
            if (entry == entries.end()) {
                entries.append(change == ViewportChange::Gesture ? axis->currentViewportRequest() : axis->lastViewportRequest());
            } else if (change == ViewportChange::Refresh) {
                *entry = axis->lastViewportRequest();
            }
        }
    }
    const auto asRequested = entries;
    limitRequests(entries, containable ? locked : QList<Axis*>{});
    if (containable) {
        containGroups(entries, groups);
    }
    dropRoundingCreep(entries, asRequested);
    // Before the first rangeChanged() handler runs, which may set other ranges.
    const auto remembered = rememberedRequests(entries, asRequested, change);
    const auto guard = QScopedValueRollback{settingViewportRanges_, true};
    for (auto i = qsizetype{0}; i < entries.size(); ++i) {
        const auto& entry = entries.at(i);
        // A rangeChanged() handler may have destroyed an axis set later.
        if (!entry.axis) {
            continue;
        }
        if (locked.contains(entry.axis)) {
            entry.axis->showViewportRange(entry.range, remembered.at(i));
        } else {
            entry.axis->setViewportRange(entry.range.min, entry.range.max);
        }
    }
}

QList<Internal::ViewportRequest> PlotView::rememberedRequests(
    const QList<Internal::ViewportRequest>& entries, const QList<Internal::ViewportRequest>& asRequested, const Internal::ViewportChange change)
{
    if (change == Internal::ViewportChange::Request) {
        return asRequested;
    }
    auto remembered = QList<Internal::ViewportRequest>{};
    for (const auto& entry : entries) {
        if (!entry.axis) {
            remembered.append(entry);
            continue;
        }
        const auto last = entry.axis->lastViewportRequest();
        const auto visible = Range{entry.axis->viewportMin(), entry.axis->viewportMax()};
        // A scrolling axis keeps its newest value in place, not the one under the cursor or at the center.
        const auto pivot = entry.axis->isScrolling() ? entry.pivot : Internal::kCenterPivot;
        remembered.append(change == Internal::ViewportChange::Gesture ? Internal::movedRequest(last, visible, entry.range, pivot) : last);
    }
    return remembered;
}

void PlotView::containGroups(QList<Internal::ViewportRequest>& entries, const QList<Internal::AspectLockGroup>& groups) const
{
    for (const auto& group : groups) {
        auto members = QList<Internal::LockedRange>{};
        for (auto* member : group.members) {
            members.append(lockedRange(entries, member, plotLength(member), member->aspectRatio()));
        }
        auto& anchorRange = requestFor(entries, group.anchor).range;
        anchorRange = Internal::containLockedRanges(lockedRange(entries, group.anchor, plotLength(group.anchor), 1.0), members);
        for (auto i = qsizetype{0}; i < members.size(); ++i) {
            requestFor(entries, group.members.at(i)).range = members.at(i).range;
        }
    }
}

void PlotView::rescaleAxes(const QList<Axis*>& axes)
{
    auto requests = QList<Internal::ViewportRequest>{};
    for (auto* axis : axes) {
        // An axis without data keeps its viewport instead of jumping to the default data range.
        if (axis->hasDataRange()) {
            requests.append(axis->dataFitRequest());
        }
    }
    setViewportRanges(requests, Internal::ViewportChange::Request);
}

void PlotView::resetAxesByDoubleClick(const QList<Axis*>& axes)
{
    auto requests = QList<Internal::ViewportRequest>{};
    auto reset = QList<QPointer<Axis>>{};
    for (auto* axis : axes) {
        reset.append(axis);
        // An axis without data keeps its viewport, as in rescaleAxes().
        if (axis->hasDataRange()) {
            requests.append(axis->doubleClickRequest());
        }
    }
    setViewportRanges(requests, Internal::ViewportChange::Request);
    for (const auto& axis : std::as_const(reset)) {
        // A rangeChanged() or pausedChanged() handler may have destroyed an axis.
        if (axis) {
            axis->resumeAutoScroll();
        }
    }
}

void PlotView::scheduleViewportCheck()
{
    if (settingViewportRanges_) {
        return;
    }
    // Other bounds and axes may follow, such as the second bound set through a binding, so apply the limits and
    // contain once they all are set.
    Internal::invokeQueuedOnce(this, viewportCheckScheduled_, [this]() {
        auto current = QList<Internal::ViewportRequest>{};
        for (auto* axis : attachedAxes()) {
            current.append(axis->currentViewportRequest());
        }
        setViewportRanges(current, Internal::ViewportChange::Refresh);
    });
}

qreal PlotView::plotLength(const Axis* axis) const
{
    return axis->orientation() == Qt::Horizontal ? plotRect_.width() : plotRect_.height();
}

const Internal::PointerTracker& PlotView::pointer() const
{
    return *pointer_;
}

void PlotView::registerSeries(QQuickItem* item)
{
    auto* series = qobject_cast<PlotSeries*>(item);
    if (!series || series->parentItem() != this || series_.contains(series)) {
        return;
    }
    series->setPlotRect(plotRect_);
    series_.append(series);
    emit seriesChanged();
}

void PlotView::beginExport(const bool transparentBackground)
{
    exporting_ = true;
    transparentBackground_ = transparentBackground;
    if (transparentBackground_) {
        update();
    }
}

void PlotView::endExport()
{
    exporting_ = false;
    if (transparentBackground_) {
        transparentBackground_ = false;
        update();
    }
}

} // namespace QAccelPlot
