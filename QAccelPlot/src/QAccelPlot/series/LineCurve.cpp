//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/LineCurve.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/data/LockFreeQueue.hpp"
#include "QAccelPlot/effects/FadeTrail.hpp"
#include "QAccelPlot/effects/Glow.hpp"
#include "QAccelPlot/effects/GradientFill.hpp"
#include "QAccelPlot/effects/GradientStroke.hpp"
#include "QAccelPlot/effects/internal/GradientCoordinates.hpp"
#include "QAccelPlot/inspection/internal/InspectionTypes.hpp"
#include "QAccelPlot/internal/Hover.hpp"
#include "QAccelPlot/internal/MaxTextureSize.hpp"
#include "QAccelPlot/legend/LegendEntry.hpp"
#include "QAccelPlot/materials/internal/DataTextureLayout.hpp"
#include "QAccelPlot/series/LineCurveGapFilter.hpp"
#include "QAccelPlot/series/internal/InputQueueReader.hpp"
#include "QAccelPlot/series/internal/SeriesEffectList.hpp"
#include "QAccelPlot/series/internal/SeriesSupport.hpp"
#include "QAccelPlot/series/internal/StepPath.hpp"
#include "QAccelPlot/transitions/DataTransition.hpp"
#include "QAccelPlot/transitions/TransitionRunner.hpp"

#include <QHoverEvent>
#include <QQuickWindow>
#include <QSGGeometryNode>
#include <QtMath>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>

namespace QAccelPlot {

namespace {

// Fallback data-range bounds used when no axis is attached to resolve gradient normalization.
constexpr auto kFallbackDataMin = qreal{0.0};
constexpr auto kFallbackDataMax = qreal{1.0};
// Values of one data point in an input queue: X and Y.
constexpr auto kCoordinatesPerPoint = 2;
// Smallest number of points a growing curve makes room for on the GPU.
constexpr auto kMinReservedPoints = 256;

// Bounds of a chunk's culling box in one dimension; a dimension without a valid coordinate gets
// min > max, which no hit test overlaps.
std::pair<qreal, qreal> chunkBounds(const std::optional<Range>& range)
{
    if (!range) {
        return {std::numeric_limits<qreal>::max(), std::numeric_limits<qreal>::lowest()};
    }
    return {range->min, range->max};
}

// Returns the first enabled Effect with a valid payload. Effects snapshot their payloads on the
// GUI thread, so this does not touch QML objects and is safe in updatePaintNode().
template <typename Effect> const Effect* firstActiveGradientEffect(const QList<SeriesEffect*>& effects)
{
    for (const auto effect : effects) {
        const auto gradientEffect = qobject_cast<const Effect*>(effect);
        if (gradientEffect && gradientEffect->enabled() && gradientEffect->payload().isValid()) {
            return gradientEffect;
        }
    }

    return nullptr;
}

// Returns the payload of the first active Effect with unset value bounds resolved by
// rangeFn(direction). Using the data range keeps gradient colors invariant to pan/zoom.
template <typename Effect, typename Payload, typename RangeFn> Payload resolveGradientPayload(const QList<SeriesEffect*>& effects, const RangeFn& rangeFn)
{
    const auto gradientEffect = firstActiveGradientEffect<Effect>(effects);
    if (!gradientEffect) {
        return {};
    }

    auto payload = gradientEffect->payload();
    // Reading the data range can scan the records, so it is skipped when both bounds are fixed.
    if (!payload.gradientValueMin.has_value() || !payload.gradientValueMax.has_value()) {
        Internal::resolveGradientValueRange(payload, rangeFn(payload.direction));
    }
    return payload;
}

constexpr auto kMarkerVertexBytesPerPoint = LineCurvePointRenderer::kVerticesPerPoint * static_cast<int>(sizeof(PointVertex));
// QSGGeometry sizes the marker vertex buffer in int bytes.
constexpr auto kMaxMarkerPoints = std::numeric_limits<int>::max() / kMarkerVertexBytesPerPoint;
// The line shaders find the item opacity of a data point by its index as a float, exact up to 2^24.
constexpr auto kMaxLinePoints = 1 << 24;

// Number of markers drawn in \a window. Markers read their points by integer vertex index, so the
// float vertex id limit of lines does not apply.
int markerCapacity(QQuickWindow* window)
{
    return static_cast<int>(std::min<qint64>(Internal::dataTextureItemCapacity(Internal::maxTextureSize(window), 2), kMaxMarkerPoints));
}

// Number of points a curve with these parts draws in \a window.
int pointCapacity(QQuickWindow* window, const bool hasLine, const bool hasPoints, const StepMode stepMode)
{
    auto capacity = hasPoints ? markerCapacity(window) : std::numeric_limits<int>::max();
    if (hasLine) {
        // Dashed lines have the larger vertices.
        const auto lineVertexBytes = LineCurveLineRenderer::verticesPerPoint(stepMode) * static_cast<int>(sizeof(DashedLineVertex));
        capacity = std::min(capacity, Internal::recordCapacity(window, 2, lineVertexBytes));
    }
    return capacity;
}

}

LineCurve::LineCurve(QQuickItem* parent)
    : PlotSeries(DataPointStore::Layout{{DataPointStore::Dimension::X, DataPointStore::Dimension::Y}, DataPointStore::RangeRule::EachCoordinate, 0},
          DataPointWording{"data point", "points", "doubles", "floats"}, parent)
    , hoverRadius_(Internal::kDefaultHoverRadius)
    , inputQueueReader_(new Internal::InputQueueReader(this))
    , transition_(std::make_unique<TransitionRunner>(this))
{
    setFlag(ItemHasContents, true);
    setAntialiasing(true);
    supportHover();
    connect(gaps_, &LineCurveGaps::nanModeChanged, this, &LineCurve::onNanGapModeChanged);
    connect(marker_, &SeriesMarker::shapeChanged, this, &LineCurve::onMarkerShapeChanged);
    // Size, fill, and outline width are material uniforms, so they need no vertex rebuild.
    connect(marker_, &SeriesMarker::sizeChanged, this, &QQuickItem::update);
    connect(marker_, &SeriesMarker::filledChanged, this, &QQuickItem::update);
    connect(marker_, &SeriesMarker::strokeWidthChanged, this, &QQuickItem::update);
    connect(transition_.get(), &TransitionRunner::frameDue, this, &LineCurve::advanceTransition);
    connect(transition_.get(), &TransitionRunner::interrupted, this, &LineCurve::finishTransition);
    transition_->notifyTransitionChanges(this);
    connect(transition_.get(), &TransitionRunner::transitionChanged, this, [this] { update(); });
    connect(transition_.get(), &TransitionRunner::activeChanged, this, [this] { setAnimating(transition_->active()); });
    for (const auto signal : {&LineCurve::colorChanged, &LineCurve::lineWidthChanged, &LineCurve::lineStyleChanged, &LineCurve::antialiasingFeatherChanged}) {
        connect(this, signal, this, &PlotSeries::legendEntryChanged);
    }
    connect(this, &QQuickItem::antialiasingChanged, this, &PlotSeries::legendEntryChanged);
    for (const auto signal : {&SeriesMarker::shapeChanged, &SeriesMarker::sizeChanged, &SeriesMarker::filledChanged, &SeriesMarker::strokeWidthChanged}) {
        connect(marker_, signal, this, &PlotSeries::legendEntryChanged);
    }
}

LineCurve::~LineCurve()
{
    // runningChanged handlers can still read the series until QObject destruction.
    transition_->cancel();
}

QColor LineCurve::color() const
{
    return color_;
}

void LineCurve::setColor(const QColor& c)
{
    if (color_ == c) {
        return;
    }
    color_ = c;
    emit colorChanged();
    update();
}

qreal LineCurve::lineWidth() const
{
    return lineWidth_;
}

void LineCurve::setLineWidth(const qreal width)
{
    if (!Internal::assignNonNegative(lineWidth_, width)) {
        return;
    }
    emit lineWidthChanged();
    // lineWidth is a material uniform — no vertex rebuild needed.
    update();
}

QColor LineCurve::hoverColor() const
{
    return hoverColor_;
}

void LineCurve::setHoverColor(const QColor& color)
{
    if (hoverColor_ == color) {
        return;
    }
    hoverColor_ = color;
    emit hoverColorChanged();
    if (hovered()) {
        update();
    }
}

void LineCurve::resetHoverColor()
{
    setHoverColor(QColor{});
}

qreal LineCurve::hoverRadius() const
{
    return hoverRadius_;
}

void LineCurve::setHoverRadius(const qreal radius)
{
    if (!Internal::assignNonNegative(hoverRadius_, radius)) {
        return;
    }
    emit hoverRadiusChanged();
    // Marks the item dirty so the window re-delivers hover at the cursor and updates hovered.
    update();
}

EnterExitTransition* LineCurve::enterTransition() const
{
    return qobject_cast<EnterExitTransition*>(transition_->transition(TransitionRunner::Slot::Enter));
}

void LineCurve::setEnterTransition(EnterExitTransition* transition)
{
    transition_->setTransition(TransitionRunner::Slot::Enter, transition);
}

DataTransition* LineCurve::updateTransition() const
{
    return transition_->transition(TransitionRunner::Slot::Update);
}

void LineCurve::setUpdateTransition(DataTransition* transition)
{
    transition_->setTransition(TransitionRunner::Slot::Update, transition);
}

EnterExitTransition* LineCurve::exitTransition() const
{
    return qobject_cast<EnterExitTransition*>(transition_->transition(TransitionRunner::Slot::Exit));
}

void LineCurve::setExitTransition(EnterExitTransition* transition)
{
    transition_->setTransition(TransitionRunner::Slot::Exit, transition);
}

LineStyle* LineCurve::lineStyle() const
{
    return lineStyle_;
}

void LineCurve::setLineStyle(LineStyle* style)
{
    if (lineStyle_ == style) {
        return;
    }
    if (lineStyle_) {
        disconnect(lineStyle_, &LineStyle::styleChanged, this, &LineCurve::onLineStyleChanged);
        disconnect(lineStyle_, &QObject::destroyed, this, &LineCurve::onLineStyleDestroyed);
    }
    lineStyle_ = style;
    if (lineStyle_) {
        connect(lineStyle_, &LineStyle::styleChanged, this, &LineCurve::onLineStyleChanged);
        connect(lineStyle_, &QObject::destroyed, this, &LineCurve::onLineStyleDestroyed);
    }
    styleChanged_ = true;
    emit lineStyleChanged();
    invalidateVertices();
    update();
}

qreal LineCurve::antialiasingFeather() const
{
    return antialiasingFeather_;
}

void LineCurve::setAntialiasingFeather(const qreal feather)
{
    const auto clamped = Internal::clampAntialiasingFeather(feather);
    if (nearlyEqual(antialiasingFeather_, clamped)) {
        return;
    }
    antialiasingFeather_ = clamped;
    emit antialiasingFeatherChanged();
    update();
}

LineCurveGaps* LineCurve::gaps() const
{
    return gaps_;
}

SeriesMarker* LineCurve::marker() const
{
    return marker_;
}

StepMode LineCurve::stepMode() const
{
    return stepMode_;
}

void LineCurve::setStepMode(const StepMode mode)
{
    if (stepMode_ == mode) {
        return;
    }
    stepMode_ = mode;
    emit stepModeChanged();
    invalidateVertices();
    invalidateInspection();
    update();
}

int LineCurve::capacity() const
{
    return dataPoints().capacity();
}

void LineCurve::setCapacity(const int capacity)
{
    const auto limit = std::max(capacity, 0);
    if (dataPoints().capacity() == limit) {
        return;
    }
    const auto previousCount = dataPoints().count();
    if (limit > 0 && previousCount > limit) {
        finishTransition();
    }
    dataPoints().setCapacity(limit);
    if (dataPoints().count() != previousCount) {
        notifyDataPointsReplaced(previousCount);
    }
    emit capacityChanged();
}

void LineCurve::appendData(const qreal x, const qreal y)
{
    finishTransition();
    const auto point = std::array<double, 2>{x, y};
    appendDataPoint(point.data());
}

void LineCurve::appendData(const std::vector<double>& data, const int count)
{
    if (!validateDataSize(data.size(), count, false) || count == 0) {
        return;
    }
    finishTransition();
    appendDataPoints(data.data(), count);
}

void LineCurve::appendDataF(const std::vector<float>& data, const int count)
{
    if (!validateDataSize(data.size(), count, true) || count == 0) {
        return;
    }
    finishTransition();
    appendDataPointsF(data.data(), count);
}

void LineCurve::postAppendData(std::vector<double>&& data, const int count)
{
    // The curve is the context object, so Qt drops the call if the curve is destroyed first.
    QMetaObject::invokeMethod(this, [this, batch = std::move(data), count] { appendData(batch, count); }, Qt::QueuedConnection);
}

void LineCurve::postAppendDataF(std::vector<float>&& data, const int count)
{
    QMetaObject::invokeMethod(this, [this, batch = std::move(data), count] { appendDataF(batch, count); }, Qt::QueuedConnection);
}

void LineCurve::setInputQueue(std::shared_ptr<LockFreeQueue<double>> queue)
{
    readInputQueue(std::move(queue));
}

void LineCurve::setInputQueue(std::shared_ptr<LockFreeQueue<float>> queue)
{
    readInputQueue(std::move(queue));
}

void LineCurve::setInputQueue(std::nullptr_t)
{
    inputQueueReader_->setDrain({});
}

void LineCurve::replaceData(const int index, const qreal x, const qreal y)
{
    if (!validateDataPointIndex(index)) {
        return;
    }
    finishTransition();
    const auto point = std::array<double, 2>{x, y};
    replaceDataPoint(index, point.data());
}

void LineCurve::setData(const QList<QPointF>& data)
{
    auto newCount = static_cast<int>(data.size());
    auto newData = std::vector<double>(static_cast<std::size_t>(newCount) * 2);
    for (int i = 0; i < newCount; ++i) {
        newData[static_cast<std::size_t>(i) * 2] = static_cast<double>(data[i].x());
        newData[static_cast<std::size_t>(i) * 2 + 1] = static_cast<double>(data[i].y());
    }
    applyNewData(std::move(newData), newCount);
}

void LineCurve::setData(const std::vector<double>& xs, const std::vector<double>& ys)
{
    const auto newCount = static_cast<int>(std::min(xs.size(), ys.size()));
    auto newData = std::vector<double>(static_cast<std::size_t>(newCount) * 2);
    for (auto i = int{0}; i < newCount; ++i) {
        newData[static_cast<std::size_t>(i) * 2] = xs[static_cast<std::size_t>(i)];
        newData[static_cast<std::size_t>(i) * 2 + 1] = ys[static_cast<std::size_t>(i)];
    }
    applyNewData(std::move(newData), newCount);
}

void LineCurve::clearData()
{
    if (transition_->animates(dataPoints().count(), 0)) {
        // Every point is removed, so the exit transition animates them.
        applyNewData(std::vector<double>{}, 0);
        return;
    }
    const auto previousCount = dataPoints().count();
    cancelRunningTransition();
    dataPoints().clear();
    notifyDataPointsReplaced(previousCount);
}

std::optional<LegendEntry> LineCurve::legendEntry() const
{
    auto entry = LegendEntry{};
    entry.symbol = legendSymbol();
    entry.color = color();
    entry.lineWidth = lineWidth();
    entry.lineStyle = lineStyle();
    entry.markerShape = marker_->shape();
    entry.markerSize = marker_->size();
    entry.markerFilled = marker_->filled();
    entry.markerStrokeWidth = marker_->strokeWidth();
    entry.antialiasing = antialiasing();
    entry.antialiasingFeather = antialiasingFeather();
    return entry;
}

Internal::InspectionSource LineCurve::inspectionSource() const
{
    const auto points = dataPoints().view();
    auto source = Internal::InspectionSource{};
    source.count = points.count;
    source.logX = logScaleX();
    source.logY = logScaleY();
    source.doubleCoordinates = points.doubles;
    source.floatCoordinates = points.floats;
    source.stepMode = stepMode_;
    return source;
}

bool LineCurve::inspectionAvailable() const
{
    return !transition_->pending();
}

void LineCurve::updatePolish()
{
    inputQueueReader_->read();
}

QSGNode* LineCurve::updatePaintNode(QSGNode* oldNode, [[maybe_unused]] UpdatePaintNodeData* updatePaintNodeData)
{
    if (!Internal::supportsCustomShaderRendering(window())) {
        static bool warned = false;
        if (!warned) {
            qCWarning(lcQAccelPlot) << "LineCurve custom rendering requires a hardware scene graph backend. Skipping updatePaintNode on the software backend.";
            warned = true;
        }
        delete oldNode;
        return nullptr;
    }

    const auto hasLine = lineStyle_ && lineStyle_->showLine();
    const auto hasPoints = marker_->shape() != MarkerShape::None;
    if (!hasLine && !hasPoints) {
        delete oldNode;
        return nullptr;
    }
    if (!xAxis() || !yAxis()) {
        qCDebug(lcQAccelPlot) << "missing xAxis or yAxis, returning nullptr";
        delete oldNode;
        return nullptr;
    }

    // When the style changes the node type must be recreated from scratch.
    if (styleChanged_) {
        delete oldNode;
        oldNode = nullptr;
        styleChanged_ = false;
    }

    const auto capacity = pointCapacity(window(), hasLine, hasPoints, stepMode_);
    updateRenderCapacity(capacity, renderPointCount());
    const auto drawnPointCount = std::min(renderPointCount(), capacity);
    const auto minPoints = hasPoints ? 1 : 2;
    if (drawnPointCount < minPoints) {
        delete oldNode;
        return nullptr;
    }

    const auto revision = dataPoints().renderRevision();
    const auto cacheLayout = hasLine ? LineCurveVertexCache::Layout::Line : LineCurveVertexCache::Layout::Points;
    if (revision != vertexCacheRevision_ && !vertexCache_.isReusableForDataChange(cacheLayout, drawnPointCount)) {
        vertexCache_.invalidate();
    }
    const auto dataChanged = dataChanged_ || revision != uploadedRevision_;
    const auto stream = dataTextureStream(drawnPointCount, capacity);

    const auto pr = resolvePlotRect();
    const auto originX = dataPoints().renderOrigin(DataPointStore::Dimension::X);
    const auto originY = dataPoints().renderOrigin(DataPointStore::Dimension::Y);
    const auto domainMin = QVector2D(static_cast<float>(xAxis()->viewportMin() - originX), static_cast<float>(yAxis()->viewportMin() - originY));
    const auto domainMax = QVector2D(static_cast<float>(xAxis()->viewportMax() - originX), static_cast<float>(yAxis()->viewportMax() - originY));
    const auto viewportSize = QVector2D(static_cast<float>(pr.width()), static_cast<float>(pr.height()));
    const auto gradientPayload = resolveGradientColorPayload();
    const auto gradientFillPayload = resolveGradientFillPayload();
    auto renderGradientPayload = gradientPayload;
    if (renderGradientPayload.isValid()) {
        const auto origin = renderGradientPayload.direction == Qt::Horizontal ? originX : originY;
        if (renderGradientPayload.gradientValueMin.has_value()) {
            renderGradientPayload.gradientValueMin = *renderGradientPayload.gradientValueMin - origin;
        }
        if (renderGradientPayload.gradientValueMax.has_value()) {
            renderGradientPayload.gradientValueMax = *renderGradientPayload.gradientValueMax - origin;
        }
    }

    const auto* cache = vertexCache_.data();
    const auto fade = renderedFade();
    const auto glow = effectList().glowStyle(color_);
    const auto trail = effectList().itemTrail(drawnPointCount);
    const auto drawnColor = hovered() && hoverColor_.isValid() ? hoverColor_ : color_;

    // A root container node holds both child nodes when both line and points are active.
    // When only one is active we return it directly (no container overhead).
    const auto dualMode = hasLine && hasPoints;

    QSGNode* rootNode = nullptr;
    QSGNode* lineOldNode = nullptr;
    QSGNode* pointOldNode = nullptr;

    if (dualMode) {
        if (!oldNode) {
            rootNode = new QSGNode;
        } else {
            rootNode = oldNode;
        }
        lineOldNode = rootNode->childCount() > 0 ? rootNode->firstChild() : nullptr;
        pointOldNode = rootNode->childCount() > 1 ? rootNode->firstChild()->nextSibling() : nullptr;
    } else {
        lineOldNode = hasLine ? oldNode : nullptr;
        pointOldNode = hasPoints ? oldNode : nullptr;
    }

    QSGNode* lineNode = nullptr;
    QSGNode* pointNode = nullptr;

    if (hasLine) {
        const auto lineParams = LineCurveRenderParams{window(), renderData(), sourceDataView(), drawnPointCount, dataChanged, drawnColor, lineWidth_, domainMin,
            domainMax, viewportSize, xAxis(), yAxis(), xAxis()->logScale(), yAxis()->logScale(), antialiasing(), antialiasingFeather_, renderGradientPayload,
            gradientFillPayload, hasPoints ? nullptr : cache, lineStyle_, stepMode_, fade, trail, glow, stream};
        lineNode = lineRenderer_.paint(lineOldNode, lineParams);
    }

    if (hasPoints) {
        const auto shapeType = static_cast<int>(marker_->shape()) - 1;
        // Markers draw the points the line already uploaded.
        const auto pointParams
            = PointCurveRenderParams{window(), renderData(), drawnPointCount, dataChanged, hasLine ? LineCurveLineRenderer::dataTexture(lineNode) : nullptr,
                drawnColor, marker_->size(), domainMin, domainMax, viewportSize, xAxis()->logScale(), yAxis()->logScale(), antialiasing(), antialiasingFeather_,
                renderGradientPayload, hasLine ? nullptr : cache, shapeType, marker_->strokeWidth(), marker_->filled(), fade, trail, glow, stream};
        pointNode = pointRenderer_.paint(pointOldNode, pointParams);
    }

    QSGNode* node = nullptr;
    if (dualMode) {
        // Sync children into rootNode: first=lineNode, second=pointNode
        if (rootNode->childCount() == 0) {
            rootNode->appendChildNode(lineNode);
            rootNode->appendChildNode(pointNode);
        } else {
            if (rootNode->firstChild() != lineNode) {
                rootNode->removeChildNode(rootNode->firstChild());
                rootNode->prependChildNode(lineNode);
            }
            auto* second = rootNode->firstChild()->nextSibling();
            if (second != pointNode) {
                if (second) {
                    rootNode->removeChildNode(second);
                }
                rootNode->appendChildNode(pointNode);
            }
        }
        node = rootNode;
    } else {
        node = hasLine ? lineNode : pointNode;
    }

    dataChanged_ = false;
    uploadedRevision_ = revision;
    uploadedPointCount_ = drawnPointCount;
    uploadedDroppedCount_ = dataPoints().renderDroppedCount();
    return node;
}

void LineCurve::hoverEnterEvent(QHoverEvent* event)
{
    setHovered(true);
    // The hover color is a material uniform, so no vertex rebuild is needed.
    if (hoverColor_.isValid()) {
        update();
    }
    QQuickItem::hoverEnterEvent(event);
}

void LineCurve::hoverLeaveEvent(QHoverEvent* event)
{
    if (hovered()) {
        setHovered(false);
        if (hoverColor_.isValid()) {
            update();
        }
    }
    QQuickItem::hoverLeaveEvent(event);
}

bool LineCurve::contains(const QPointF& point) const
{
    if (!xAxis() || !yAxis()) {
        qCDebug(lcQAccelPlot) << "missing xAxis or yAxis, returning false";
        return false;
    }
    if (!boundingRect().contains(point)) {
        return false;
    }

    if (!chunksValid_) {
        rebuildChunks();
    }

    const qreal w = width();
    const qreal h = height();
    const auto logX = logScaleX();
    const auto logY = logScaleY();
    const auto drawnPointCount = std::min(renderPointCount(), renderCapacity_);

    if (marker_->shape() != MarkerShape::None) {
        // Pixel markers ignore the marker size and draw one pixel.
        constexpr static auto kPixelMarkerRadiusPx = qreal{0.5};
        const auto markerRadius = marker_->shape() == MarkerShape::Pixel ? kPixelMarkerRadiusPx : marker_->size();
        const auto hitRadius = markerRadius + hoverRadius_;
        if (pointRenderer_.contains(point, CurveHitTestParams{sourceDataView(), drawnPointCount, chunks_, xAxis(), yAxis(), w, h, hitRadius, logX, logY})) {
            return true;
        }
    }

    if (lineStyle_ && lineStyle_->showLine()) {
        const auto hitThreshold = 0.5 * lineWidth_ + hoverRadius_;
        return lineRenderer_.contains(
            point, CurveHitTestParams{sourceDataView(), drawnPointCount, chunks_, xAxis(), yAxis(), w, h, hitThreshold, logX, logY, stepMode_});
    }

    return false;
}

bool LineCurve::supportsEffect(const SeriesEffect& effect) const
{
    return qobject_cast<const GradientFill*>(&effect) || qobject_cast<const GradientStroke*>(&effect) || qobject_cast<const Glow*>(&effect)
        || qobject_cast<const FadeTrail*>(&effect);
}

void LineCurve::applyDataPoints(DataPointInput&& input)
{
    if (dataPoints().keptCount(input.count) < input.count) {
        discardDataBounds();
    }
    if (input.floatArray) {
        applyFloatArray(input.floatArray, input.count);
    } else if (!input.isDouble) {
        applyNewData(std::move(input.floats), input.count);
    } else {
        const auto count = input.count;
        applyNewData(std::move(input).toDoubles(), count);
    }
}

void LineCurve::onAxisScaleChanged()
{
    invalidateData();
    refreshVertexCacheForDataChange();
    update();
}

void LineCurve::onDataPointsChanged(const DataUpdate& dataUpdate)
{
    if (dataUpdate.change == DataChange::Appended) {
        growing_ = true;
        chunksValid_ = false;
        chunksDroppedCount_ += dataUpdate.droppedCount;
        return;
    }
    growing_ = growing_ && dataUpdate.change == DataChange::Modified;
    dataChanged_ = true;
    refreshVertexCacheForDataChange();
    // The first hit test after the change rebuilds the chunk AABBs, so streamed data costs no
    // scan while the pointer is away from the curve.
    clearChunks();
}

void LineCurve::onLineStyleChanged()
{
    styleChanged_ = true;
    invalidateVertices();
    update();
}

void LineCurve::onLineStyleDestroyed()
{
    // lineStyle_ is a QPointer and has already been cleared; repaint without the style.
    emit lineStyleChanged();
    onLineStyleChanged();
}

void LineCurve::onNanGapModeChanged()
{
    dataPoints().setSkipInvalid(gaps_->nanMode() == NanGapMode::Connect);
    invalidateData();
    refreshVertexCacheForDataChange();
    update();
}

void LineCurve::onMarkerShapeChanged()
{
    styleChanged_ = true;
    invalidateVertices();
    update();
}

bool LineCurve::hasGradientEffect() const
{
    const auto& effects = effectList().effects();
    return firstActiveGradientEffect<GradientStroke>(effects) || firstActiveGradientEffect<GradientFill>(effects);
}

GradientColorPayload LineCurve::resolveGradientColorPayload() const
{
    return resolveGradientPayload<GradientStroke, GradientColorPayload>(
        effectList().effects(), [this](const Qt::Orientation direction) { return gradientDataRange(direction); });
}

GradientFillPayload LineCurve::resolveGradientFillPayload() const
{
    return resolveGradientPayload<GradientFill, GradientFillPayload>(
        effectList().effects(), [this](const Qt::Orientation direction) { return gradientDataRange(direction); });
}

Range LineCurve::gradientDataRange(const Qt::Orientation direction) const
{
    const auto horizontal = direction == Qt::Horizontal;
    if (const auto range = horizontal ? xDataRange() : yDataRange()) {
        return *range;
    }
    const auto* axis = horizontal ? xAxis() : yAxis();
    return axis ? Range{axis->dataMin(), axis->dataMax()} : Range{kFallbackDataMin, kFallbackDataMax};
}

Internal::ItemFade LineCurve::renderedFade() const
{
    auto fade = transition_->fade();
    if (!fade.active() || !dataPoints().skipInvalid()) {
        return fade;
    }
    const auto drawnCount = dataPoints().drawnView().count;
    if (dataPoints().renderedView().count == drawnCount) {
        return fade;
    }
    auto kept = std::vector<int>{};
    for (auto& group : fade.groups) {
        if (!group.active()) {
            continue;
        }
        kept.clear();
        for (auto item = 0; item < group.count; ++item) {
            // Group items the frame does not show yet, or no longer, keep their places in the stagger order.
            const auto index = group.first + item;
            if (index >= drawnCount || dataPoints().rendered(index)) {
                kept.push_back(item);
            }
        }
        group = Internal::compactedFadeGroup(group, dataPoints().renderedCount(group.first), kept);
    }
    return fade;
}

template <typename T> void LineCurve::readInputQueue(std::shared_ptr<LockFreeQueue<T>> queue)
{
    if (!queue) {
        setInputQueue(nullptr);
        return;
    }
    if (queue->valuesPerItem() != kCoordinatesPerPoint) {
        qCWarning(lcQAccelPlot).nospace() << "LineCurve input queue needs " << kCoordinatesPerPoint << " values per item, got " << queue->valuesPerItem();
        return;
    }
    // The buffer is kept for the next read.
    inputQueueReader_->setDrain([this, queue = std::move(queue), batch = std::vector<T>{}]() mutable {
        const auto count = queue->count();
        if (count == 0) {
            return false;
        }
        batch.resize(static_cast<std::size_t>(count) * static_cast<std::size_t>(kCoordinatesPerPoint));
        queue->tryPop(batch.data(), count);
        if constexpr (std::is_same_v<T, float>) {
            appendDataF(batch, count);
        } else {
            appendData(batch, count);
        }
        return true;
    });
}

void LineCurve::applyNewData(std::vector<float>&& newData, const int newPointCount)
{
    if (transition_->animates(dataPoints().count(), dataPoints().keptCount(newPointCount))) {
        // Transitions animate doubles.
        applyNewData(std::vector<double>(newData.begin(), newData.end()), newPointCount);
        return;
    }
    const auto previousCount = dataPoints().count();
    cancelRunningTransition();
    dataPoints().setFloat(std::move(newData), newPointCount);
    notifyDataPointsReplaced(previousCount);
}

void LineCurve::applyNewData(std::vector<double>&& newData, const int newPointCount)
{
    const auto previousCount = dataPoints().count();
    if (!transition_->animates(dataPoints().count(), dataPoints().keptCount(newPointCount))) {
        cancelRunningTransition();
        dataPoints().setDouble(std::move(newData), newPointCount);
        notifyDataPointsReplaced(previousCount);
        return;
    }
    // Copied before the data changes: the transition starts from the points drawn now.
    const auto drawn = dataPoints().drawnView();
    auto from = std::vector<double>(static_cast<std::size_t>(drawn.count) * 2);
    for (auto index = 0; index < drawn.count; ++index) {
        from[static_cast<std::size_t>(index) * 2] = drawn.value(index, 0);
        from[static_cast<std::size_t>(index) * 2 + 1] = drawn.value(index, 1);
    }
    dataPoints().setDouble(std::move(newData), newPointCount);
    startTransition(std::move(from), drawn.count);
    notifyDataPointsReplaced(previousCount);
}

void LineCurve::applyFloatArray(const float* xyInterleaved, const int pointCount)
{
    if (transition_->animates(dataPoints().count(), dataPoints().keptCount(pointCount))) {
        // Transitions animate doubles.
        applyNewData(std::vector<double>(xyInterleaved, xyInterleaved + static_cast<std::size_t>(pointCount) * 2), pointCount);
        return;
    }
    const auto previousCount = dataPoints().count();
    cancelRunningTransition();
    // Reuses the allocation of the stored points.
    dataPoints().assignFloat(xyInterleaved, pointCount);
    notifyDataPointsReplaced(previousCount);
}

const float* LineCurve::renderData() const
{
    return dataPoints().renderData().data();
}

CurveDataView LineCurve::sourceDataView() const
{
    const auto points = dataPoints().renderedView();
    return CurveDataView{points.floats, points.doubles};
}

int LineCurve::renderPointCount() const
{
    return dataPoints().renderCount();
}

void LineCurve::refreshVertexCacheForDataChange()
{
    const auto isDash = lineStyle_ && lineStyle_->showLine() && lineStyle_->dashParameters().enabled;
    const auto hasLine = lineStyle_ && lineStyle_->showLine();
    const auto hasPoints = marker_->shape() != MarkerShape::None;

    if (hasGradientEffect() || isDash || (hasLine && hasPoints)) {
        vertexCache_.invalidate();
        return;
    }

    // Solid-line and marker cache vertices contain no XY values, so they remain
    // valid across same-sized data updates.
    const auto layout = hasLine ? LineCurveVertexCache::Layout::Line : LineCurveVertexCache::Layout::Points;
    if (vertexCache_.isReusableForDataChange(layout, renderPointCount())) {
        return;
    }

    updateVertexCache();
}

Internal::DataTextureStream LineCurve::dataTextureStream(const int drawnPointCount, const int capacity) const
{
    auto stream = Internal::DataTextureStream{};
    stream.firstChanged = firstChangedPoint(drawnPointCount);
    stream.reserved = growing_ ? Internal::reservedItemCount(drawnPointCount, capacity, kMinReservedPoints) : drawnPointCount;
    // Appended points overwrite the dropped ones in the data texture. Points are dropped only from a full curve, so the
    // drawn ones then fill the ring.
    stream.ringStart = static_cast<int>(dataPoints().renderDroppedCount() % drawnPointCount);
    return stream;
}

int LineCurve::firstChangedPoint(const int drawnPointCount) const
{
    if (dataChanged_ || !dataPoints().onlyAppendedSince(uploadedRevision_)) {
        return 0;
    }
    const auto droppedCount = dataPoints().renderDroppedCount();
    const auto uploadedEnd = uploadedDroppedCount_ + uploadedPointCount_;
    // A ring of another size holds the points in other records, unless they had not wrapped around yet.
    if (droppedCount > 0 && uploadedPointCount_ != drawnPointCount && uploadedEnd > drawnPointCount) {
        return 0;
    }
    return static_cast<int>(std::clamp(uploadedEnd - droppedCount, qint64{0}, qint64{drawnPointCount}));
}

void LineCurve::updateVertexCache()
{
    if (hasGradientEffect() || transition_->active() || renderPointCount() == 0) {
        vertexCache_.invalidate();
        return;
    }
    const auto pointCount = renderPointCount();
    const auto isDash = lineStyle_ && lineStyle_->showLine() && lineStyle_->dashParameters().enabled;
    // A cache of more points than the curve draws would not be used.
    if (lineStyle_ && lineStyle_->showLine() && !isDash && pointCount >= 2 && pointCount <= kMaxLinePoints) {
        const auto stepMode = stepMode_;
        vertexCache_.update(LineCurveVertexCache::Layout::Line, pointCount, LineCurveLineRenderer::vertexCacheBytesPerPoint(stepMode),
            [pointCount, stepMode](
                std::vector<char>& bytes, const int firstPoint) { LineCurveLineRenderer::writeVertexCache(bytes, firstPoint, pointCount, stepMode); });
    } else if (marker_->shape() != MarkerShape::None && pointCount >= 1 && pointCount <= kMaxMarkerPoints) {
        vertexCache_.update(LineCurveVertexCache::Layout::Points, pointCount, LineCurvePointRenderer::kVertexCacheBytesPerPoint,
            [pointCount](std::vector<char>& bytes, const int firstPoint) { LineCurvePointRenderer::writeVertexCache(bytes, firstPoint, pointCount); });
    } else {
        vertexCache_.invalidate();
    }
    vertexCacheRevision_ = dataPoints().renderRevision();
}

void LineCurve::rebuildChunks() const
{
    const auto pointCount = renderPointCount();
    slideChunks();
    // Points appended after the last chunk can add to it, but no other chunk reaches past it.
    if (!chunks_.empty()) {
        chunks_.pop_back();
    }

    constexpr static auto kChunkSize = int{512};
    const auto logX = logScaleX();
    const auto logY = logScaleY();
    const auto firstStart = chunks_.empty() ? 0 : chunks_.back().start + chunks_.back().count;
    for (auto start = firstStart; start < pointCount; start += kChunkSize) {
        const auto count = std::min(kChunkSize, pointCount - start);
        // Extend AABB one point beyond the chunk boundary on each side so that
        // line segments bridging adjacent chunks are fully covered. Invalid coordinates
        // are excluded; a chunk without valid data points keeps min > max and is skipped.
        const auto aabbBegin = std::max(0, start - 1);
        const auto aabbEnd = std::min(start + count + 1, pointCount); // exclusive
        const auto ranges = dataPoints().renderedRanges(logX, logY, aabbBegin, aabbEnd);
        const auto [minX, maxX] = chunkBounds(ranges.x);
        const auto [minY, maxY] = chunkBounds(ranges.y);
        chunks_.push_back(CurveChunk{start, count, minX, maxX, minY, maxY});
    }
    chunksValid_ = true;
}

void LineCurve::slideChunks() const
{
    const auto dropped = std::exchange(chunksDroppedCount_, 0);
    if (dropped == 0) {
        return;
    }
    if (dataPoints().skipInvalid()) {
        // The chunks index the valid data points, and how many of those were dropped is not known.
        chunks_.clear();
        return;
    }
    const auto kept = std::find_if(chunks_.cbegin(), chunks_.cend(), [dropped](const CurveChunk& chunk) { return chunk.start + chunk.count > dropped; });
    chunks_.erase(chunks_.cbegin(), kept);
    for (auto& chunk : chunks_) {
        // The box of a partly dropped chunk may be larger than needed, which is safe for culling.
        const auto end = static_cast<int>(chunk.start + chunk.count - dropped);
        chunk.start = static_cast<int>(std::max(qint64{0}, chunk.start - dropped));
        chunk.count = end - chunk.start;
    }
}

void LineCurve::clearChunks()
{
    chunks_.clear();
    chunksDroppedCount_ = 0;
    chunksValid_ = false;
}

void LineCurve::invalidateVertices()
{
    dataChanged_ = true;
    vertexCache_.invalidate();
}

void LineCurve::invalidateData()
{
    dataChanged_ = true;
    vertexCache_.invalidate();
    clearChunks();
}

void LineCurve::cancelRunningTransition()
{
    transition_->cancel();
    dataPoints().clearDrawn();
    frameBuffer_ = std::vector<double>{};
}

void LineCurve::finishTransition()
{
    if (!transition_->pending()) {
        return;
    }
    // The stored points are already the target of the run.
    cancelRunningTransition();
    invalidateData();
    invalidateInspection();
    update();
}

void LineCurve::startTransition(std::vector<double>&& from, const int fromCount)
{
    const auto target = dataPoints().view();
    auto targetPoints = std::vector<double>(target.doubles, target.doubles + static_cast<std::size_t>(target.count) * 2);
    if (!transition_->start(
            from, fromCount, std::move(targetPoints), target.count, TransitionRunner::Layout{2, {1}, Internal::growBaseline(0.0, yAxis()), true})) {
        dataPoints().clearDrawn();
        frameBuffer_ = std::vector<double>{};
        return;
    }
    showTransitionFrame();
}

void LineCurve::showTransitionFrame()
{
    auto frameCount = 0;
    transition_->advance(frameBuffer_, frameCount);
    if (transition_->pending()) {
        frameBuffer_ = dataPoints().setDrawn(std::move(frameBuffer_), frameCount);
        return;
    }
    // The run ended at its target, which the stored points already are.
    dataPoints().clearDrawn();
    frameBuffer_ = std::vector<double>{};
    invalidateInspection();
}

void LineCurve::advanceTransition()
{
    showTransitionFrame();
    invalidateData();
    update();
}

} // namespace QAccelPlot
