//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/PlotSeries.hpp"

#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/inspection/internal/InspectionTypes.hpp"
#include "QAccelPlot/internal/Hover.hpp"
#include "QAccelPlot/legend/LegendEntry.hpp"
#include "QAccelPlot/series/internal/SeriesEffectList.hpp"

#include <QHoverEvent>
#include <QVarLengthArray>

#include <algorithm>
#include <cmath>
#include <string_view>
#include <utility>

namespace QAccelPlot {

namespace {

// Qt Quick older than 6.3 also delivers an ignored hover event to the items beneath the hovered one.
constexpr auto kHoverReachesSeriesBeneath = QT_VERSION < QT_VERSION_CHECK(6, 3, 0);

// The name of the library class a series is, without the namespace, as the data argument warnings
// name the series. QML types and C++ subclasses are named after the library class they derive from.
const char* seriesName(const QObject& series)
{
    constexpr auto kNamespace = std::string_view{"QAccelPlot::"};
    for (const auto* type = series.metaObject(); type; type = type->superClass()) {
        const auto* name = type->className();
        if (std::string_view{name}.substr(0, kNamespace.size()) == kNamespace) {
            return name + kNamespace.size();
        }
    }
    return series.metaObject()->className();
}

DataPointStore::DimensionState dimensionState(const Axis* axis)
{
    if (!axis) {
        return {};
    }
    return DataPointStore::DimensionState{axis->logScale(), Range{axis->viewportMin(), axis->viewportMax()}};
}

QHoverEvent hoverLeave()
{
    const auto outside = QPointF{-1.0, -1.0};
#if QT_VERSION >= QT_VERSION_CHECK(6, 3, 0)
    return QHoverEvent{QEvent::HoverLeave, outside, outside, outside};
#else
    return QHoverEvent{QEvent::HoverLeave, outside, outside};
#endif
}

std::optional<Range> validRange(const std::optional<Range>& range)
{
    if (range && std::isfinite(range->min) && std::isfinite(range->max) && range->min <= range->max) {
        return range;
    }
    return std::nullopt;
}

// Widens range to include added. Returns false when it already did, leaving range unchanged.
bool widen(std::optional<Range>& range, const Range& added)
{
    if (range && added.min >= range->min && added.max <= range->max) {
        return false;
    }
    auto widened = RangeAccumulator{range};
    widened.include(added);
    range = widened.range();
    return true;
}

} // namespace

PlotSeries::PlotSeries(QQuickItem* parent)
    : PlotSeries(DataPointStore::Layout{}, DataPointWording{"data point", "points", "doubles", "floats"}, parent)
{
}

PlotSeries::PlotSeries(DataPointStore::Layout layout, DataPointWording wording, QQuickItem* parent)
    : QQuickItem(parent)
    , effects_(new Internal::SeriesEffectList(this, [this](const SeriesEffect& effect) { return supportsEffect(effect); }))
    , dataPoints_(std::move(layout))
    , wording_(std::move(wording))
{
    setClip(true);
    // A parent already in a window adds the series to it from the QQuickItem constructor, where the
    // ItemSceneChange does not reach this class's itemChange().
    effects_->connectWindow(window());
    connect(this, &PlotSeries::legendSymbolChanged, this, &PlotSeries::legendEntryChanged);
    // resetAntialiasing() does not mark the item dirty.
    connect(this, &QQuickItem::antialiasingChanged, this, &QQuickItem::update);
    if (parent) {
        // The ItemParentHasChanged does not reach itemChange() either. Queued, because binding an axis
        // reads the data ranges, which the derived class computes.
        QMetaObject::invokeMethod(this, &PlotSeries::followPlotAxes, Qt::QueuedConnection);
    }
}

PlotSeries::~PlotSeries()
{
    // Keep the bound axes while leaving the plot, so that a series being destroyed reports no axis change.
    xAxisSetting_.set(xAxis_);
    yAxisSetting_.set(yAxis_);

    // Leave the plot while this is still a PlotSeries. ~QQuickItem would do it later, when the
    // observers of PlotView::seriesChanged() can no longer use their pointers to this series.
    setParentItem(nullptr);

    if (xAxis_) {
        xAxis_->removeDataRangeSource(this, Qt::Horizontal);
    }
    if (yAxis_) {
        yAxis_->removeDataRangeSource(this, Qt::Vertical);
    }
}

quint64 PlotSeries::dataRevision() const
{
    return dataRevision_;
}

SeriesInspection* PlotSeries::inspection() const
{
    if (!inspection_) {
        // Parented to the series, so it is destroyed with it.
        inspection_ = new SeriesInspection(const_cast<PlotSeries&>(*this));
    }
    return inspection_;
}

int PlotSeries::count() const
{
    return dataPoints_.count();
}

QString PlotSeries::name() const
{
    return name_;
}

void PlotSeries::setName(const QString& name)
{
    if (name_ == name) {
        return;
    }
    name_ = name;
    emit nameChanged();
}

Axis* PlotSeries::xAxis() const
{
    return xAxis_.data();
}

void PlotSeries::setXAxis(Axis* axis)
{
    xAxisSetting_.set(axis);
    updateAxes();
}

void PlotSeries::resetXAxis()
{
    xAxisSetting_.reset();
    updateAxes();
}

Axis* PlotSeries::yAxis() const
{
    return yAxis_.data();
}

void PlotSeries::setYAxis(Axis* axis)
{
    yAxisSetting_.set(axis);
    updateAxes();
}

void PlotSeries::resetYAxis()
{
    yAxisSetting_.reset();
    updateAxes();
}

QRectF PlotSeries::plotRect() const
{
    return plotRect_;
}

void PlotSeries::setPlotRect(const QRectF& rect)
{
    if (plotRect_ == rect) {
        return;
    }
    if (plotRect_.isEmpty()) {
        polish();
    }
    plotRect_ = rect;
    setPosition(rect.topLeft());
    setSize(rect.size());
    emit plotRectChanged();
    update();
}

PlotSeries::LegendSymbol PlotSeries::legendSymbol() const
{
    return legendSymbol_;
}

void PlotSeries::setLegendSymbol(const LegendSymbol symbol)
{
    if (legendSymbol_ == symbol) {
        return;
    }
    legendSymbol_ = symbol;
    emit legendSymbolChanged();
}

bool PlotSeries::hoverEnabled() const
{
    return hoverEnabled_;
}

void PlotSeries::setHoverEnabled(const bool enabled)
{
    if (hoverEnabled_ == enabled) {
        return;
    }
    hoverEnabled_ = enabled;
    updateAcceptHoverEvents();
    emit hoverEnabledChanged();
}

bool PlotSeries::hovered() const
{
    return hovered_;
}

bool PlotSeries::animating() const
{
    return animating_;
}

std::optional<LegendEntry> PlotSeries::legendEntry() const
{
    return std::nullopt;
}

QList<LegendEntry> PlotSeries::legendEntries() const
{
    const auto entry = legendEntry();
    return entry ? QList<LegendEntry>{*entry} : QList<LegendEntry>{};
}

QQmlListProperty<SeriesEffect> PlotSeries::effects()
{
    return effects_->property();
}

void PlotSeries::setData(const double* data, const int count)
{
    if (!validateRawDataArguments(data, count)) {
        return;
    }
    auto input = DataPointInput{};
    input.doubleArray = data;
    input.count = count;
    input.stride = dataPointValueCount();
    applyDataPoints(std::move(input));
}

void PlotSeries::setData(std::vector<double>&& data, const int count)
{
    if (!validateDataSize(data.size(), count, false, dataPointValueCount())) {
        return;
    }
    auto input = DataPointInput{};
    input.doubles = std::move(data);
    input.count = count;
    input.stride = dataPointValueCount();
    applyDataPoints(std::move(input));
}

void PlotSeries::setDataF(const float* data, const int count)
{
    if (!validateRawDataArguments(data, count)) {
        return;
    }
    auto input = DataPointInput{};
    input.floatArray = data;
    input.count = count;
    input.stride = dataPointValueCount();
    input.isDouble = false;
    applyDataPoints(std::move(input));
}

void PlotSeries::setDataF(std::vector<float>&& data, const int count)
{
    if (!validateDataSize(data.size(), count, true, dataPointValueCount())) {
        return;
    }
    auto input = DataPointInput{};
    input.floats = std::move(data);
    input.count = count;
    input.stride = dataPointValueCount();
    input.isDouble = false;
    applyDataPoints(std::move(input));
}

void PlotSeries::setData(const double* data, const int count, const DataBounds& bounds)
{
    updateBounds_ = bounds;
    setData(data, count);
    updateBounds_.reset();
}

void PlotSeries::setData(std::vector<double>&& data, const int count, const DataBounds& bounds)
{
    updateBounds_ = bounds;
    setData(std::move(data), count);
    updateBounds_.reset();
}

void PlotSeries::setDataF(const float* data, const int count, const DataBounds& bounds)
{
    updateBounds_ = bounds;
    setDataF(data, count);
    updateBounds_.reset();
}

void PlotSeries::setDataF(std::vector<float>&& data, const int count, const DataBounds& bounds)
{
    updateBounds_ = bounds;
    setDataF(std::move(data), count);
    updateBounds_.reset();
}

void PlotSeries::postData(std::vector<double>&& data, const int count)
{
    // The series is the context object, so Qt drops the call if the series is destroyed first.
    QMetaObject::invokeMethod(this, [this, values = std::move(data), count]() mutable { setData(std::move(values), count); }, Qt::QueuedConnection);
}

void PlotSeries::postDataF(std::vector<float>&& data, const int count)
{
    QMetaObject::invokeMethod(this, [this, values = std::move(data), count]() mutable { setDataF(std::move(values), count); }, Qt::QueuedConnection);
}

void PlotSeries::clearData()
{
    const auto previousCount = dataPoints_.count();
    dataPoints_.clear();
    notifyDataPointsReplaced(previousCount);
}

std::optional<Range> PlotSeries::xDataRange() const
{
    ensureDataRanges();
    return xDataRange_;
}

std::optional<Range> PlotSeries::yDataRange() const
{
    ensureDataRanges();
    return yDataRange_;
}

std::vector<double> PlotSeries::DataPointInput::toDoubles() &&
{
    const auto size = static_cast<std::size_t>(std::max(count, 0)) * static_cast<std::size_t>(stride);
    if (doubleArray) {
        return std::vector<double>(doubleArray, doubleArray + size);
    }
    if (floatArray) {
        return std::vector<double>(floatArray, floatArray + size);
    }
    if (isDouble) {
        return std::move(doubles);
    }
    return std::vector<double>(floats.cbegin(), floats.cend());
}

void PlotSeries::applyDataPoints(DataPointInput&& input)
{
    storeDataPoints(std::move(input));
}

void PlotSeries::storeDataPoints(DataPointInput&& input)
{
    const auto previousCount = dataPoints_.count();
    if (input.doubleArray) {
        dataPoints_.assignDouble(input.doubleArray, input.count);
    } else if (input.floatArray) {
        // Reuses the allocation of the stored data points.
        dataPoints_.assignFloat(input.floatArray, input.count);
    } else if (input.isDouble) {
        dataPoints_.setDouble(std::move(input.doubles), input.count);
    } else {
        dataPoints_.setFloat(std::move(input.floats), input.count);
    }
    notifyDataPointsReplaced(previousCount);
}

int PlotSeries::dataPointValueCount() const
{
    return dataPoints_.columnCount();
}

DataPointStore& PlotSeries::dataPoints()
{
    return dataPoints_;
}

const DataPointStore& PlotSeries::dataPoints() const
{
    return dataPoints_;
}

bool PlotSeries::logScaleX() const
{
    return xAxis_ && xAxis_->logScale();
}

bool PlotSeries::logScaleY() const
{
    return yAxis_ && yAxis_->logScale();
}

bool PlotSeries::validateRawDataArguments(const void* data, const int count) const
{
    const auto* series = seriesName(*this);
    if (count < 0) {
        qCWarning(lcQAccelPlot).nospace() << series << " " << wording_.countName.c_str() << " count cannot be negative: " << count;
        return false;
    }
    if (count > 0 && !data) {
        qCWarning(lcQAccelPlot).nospace() << series << " received a null data pointer for " << count << " " << wording_.plural.c_str();
        return false;
    }
    return true;
}

bool PlotSeries::validateDataSize(const std::size_t valueCount, const int count, const bool floatData, const int valuesPerDataPoint) const
{
    const auto* series = seriesName(*this);
    if (count < 0) {
        qCWarning(lcQAccelPlot).nospace() << series << " " << wording_.countName.c_str() << " count cannot be negative: " << count;
        return false;
    }
    const auto stride = valuesPerDataPoint > 0 ? valuesPerDataPoint : dataPoints_.columnCount();
    const auto expectedValueCount = static_cast<std::size_t>(count) * static_cast<std::size_t>(stride);
    if (valueCount != expectedValueCount) {
        qCWarning(lcQAccelPlot).nospace() << series << " received " << valueCount << " " << (floatData ? wording_.floatUnit : wording_.doubleUnit).c_str()
                                          << " for " << count << " " << wording_.plural.c_str() << "; expected " << expectedValueCount;
        return false;
    }
    return true;
}

void PlotSeries::appendDataPoint(const double* coordinates)
{
    appendDataPoints(coordinates, 1);
}

void PlotSeries::appendDataPoints(const double* coordinates, const int count)
{
    appendInOneChange(count, [&] { dataPoints_.append(coordinates, count); });
}

void PlotSeries::appendDataPointsF(const float* coordinates, const int count)
{
    appendInOneChange(count, [&] { dataPoints_.appendFloats(coordinates, count); });
}

bool PlotSeries::validateDataPointIndex(const int index) const
{
    const auto count = dataPoints_.count();
    if (index < 0 || index >= count) {
        qCWarning(lcQAccelPlot).nospace() << seriesName(*this) << " " << wording_.countName.c_str() << " index " << index << " is out of range for " << count
                                          << " " << wording_.plural.c_str();
        return false;
    }
    return true;
}

void PlotSeries::replaceDataPoint(const int index, const double* coordinates)
{
    Q_ASSERT(index >= 0 && index < dataPoints_.count());
    const auto previousRanges = dataPointRanges(index, index + 1);
    auto previousCoordinates = QVarLengthArray<double, 8>(dataPoints_.columnCount());
    for (auto column = 0; column < previousCoordinates.size(); ++column) {
        previousCoordinates[column] = dataPoints_.value(index, column);
    }
    dataPoints_.replace(index, coordinates);
    finishDataChange({DataChange::Modified, dataPoints_.count(), index, previousCoordinates.constData()}, previousRanges);
}

DataPointStore::Ranges PlotSeries::dataPointRanges(const int first, const int last) const
{
    return dataPoints_.ranges(logScaleX(), logScaleY(), first, last);
}

void PlotSeries::notifyDataPointsReplaced(const int previousCount)
{
    finishDataChange({DataChange::Replaced, previousCount});
}

bool PlotSeries::updateDataRangeInputs([[maybe_unused]] const DataUpdate& dataUpdate)
{
    return false;
}

void PlotSeries::onDataPointsChanged([[maybe_unused]] const DataUpdate& dataUpdate)
{
}

void PlotSeries::inspectionDataChanged(const DataChange change, const int index, const int droppedCount)
{
    ++dataRevision_;
    if (inspection_ && change == DataChange::Modified) {
        inspection_->sourceModified(index);
    } else if (inspection_ && change == DataChange::Appended) {
        inspection_->sourceAppended(index, droppedCount);
    } else if (inspection_) {
        inspection_->sourceInvalidated();
    }
    emit dataRevisionChanged();
}

void PlotSeries::invalidateInspection()
{
    if (inspection_) {
        inspection_->sourceInvalidated();
    }
}

Internal::InspectionSource PlotSeries::inspectionSource() const
{
    return {};
}

bool PlotSeries::inspectionAvailable() const
{
    return true;
}

bool PlotSeries::recordInspectionSupported() const
{
    return false;
}

InspectionRecord PlotSeries::inspectionRecord([[maybe_unused]] const int index) const
{
    auto result = InspectionRecord{};
    result.status = InspectionStatus::Unsupported;
    return result;
}

InspectionRecord PlotSeries::inspectionRecordAt([[maybe_unused]] const QPointF& position) const
{
    auto result = InspectionRecord{};
    result.status = InspectionStatus::Unsupported;
    return result;
}

bool PlotSeries::positionInspectionSupported() const
{
    return false;
}

InspectionDataPoint PlotSeries::inspectionDataPointAt([[maybe_unused]] const QPointF& position) const
{
    auto result = InspectionDataPoint{};
    result.status = InspectionStatus::Unsupported;
    return result;
}

PlotSeries::DataRanges PlotSeries::computeDataRanges() const
{
    const auto ranges = dataPoints_.ranges(logScaleX(), logScaleY());
    return {ranges.x, ranges.y};
}

Internal::FitRoom PlotSeries::fitRoom(const Qt::Orientation dimension) const
{
    ensureDataRanges();
    return dimension == Qt::Horizontal ? xFitRoom_ : yFitRoom_;
}

void PlotSeries::invalidateDataRanges()
{
    dataRangesGiven_ = updateBounds_.has_value();
    if (dataRangesGiven_) {
        xDataRange_ = validRange(Range{updateBounds_->xMin, updateBounds_->xMax});
        yDataRange_ = validRange(Range{updateBounds_->yMin, updateBounds_->yMax});
        xFitRoom_ = {};
        yFitRoom_ = {};
        dataRangesStale_ = false;
    } else {
        dataRangesStale_ = true;
    }
    reportDataRangesChanged();
}

void PlotSeries::discardDataBounds()
{
    updateBounds_.reset();
}

void PlotSeries::extendXDataRange(const qreal x)
{
    widenDataRanges({Range{x, x}, std::nullopt});
}

void PlotSeries::extendYDataRange(const qreal y)
{
    widenDataRanges({std::nullopt, Range{y, y}});
}

void PlotSeries::onAxisScaleChanged()
{
}

void PlotSeries::onAxisRangeChanged()
{
    update();
}

QRectF PlotSeries::resolvePlotRect() const
{
    if (!plotRect_.isEmpty()) {
        // setPlotRect() already aligned the item geometry with it.
        return plotRect_;
    }
    return QRectF(0, 0, width(), height());
}

void PlotSeries::updateRenderCapacity(const int capacity, const int recordCount, const CapacityOverflow overflow)
{
    const auto wasOverCapacity = overRenderCapacity_;
    renderCapacity_ = capacity;
    overRenderCapacity_ = recordCount > capacity;
    if (!overRenderCapacity_ || wasOverCapacity) {
        return;
    }
    const auto* series = seriesName(*this);
    const auto* records = wording_.plural.c_str();
    if (overflow == CapacityOverflow::DropsAll) {
        qCWarning(lcQAccelPlot) << series << "has" << recordCount << records << "but draws at most" << capacity << "; the series is not drawn.";
    } else {
        qCWarning(lcQAccelPlot) << series << "has" << recordCount << records << "but draws at most" << capacity << "; the remaining" << records
                                << "are not drawn.";
    }
}

void PlotSeries::supportHover()
{
    hoverSupported_ = true;
    updateAcceptHoverEvents();
}

void PlotSeries::setHovered(const bool hovered)
{
    if (hovered_ == hovered) {
        return;
    }
    hovered_ = hovered;
    emit hoveredChanged();
}

void PlotSeries::setAnimating(const bool animating)
{
    if (animating_ == animating) {
        return;
    }
    animating_ = animating;
    emit animatingChanged();
}

bool PlotSeries::event(QEvent* event)
{
    if constexpr (kHoverReachesSeriesBeneath) {
        switch (event->type()) {
        case QEvent::HoverEnter:
        case QEvent::HoverMove:
        case QEvent::HoverLeave:
            deliverTopmostHover(static_cast<QHoverEvent*>(event));
            return true;
        default:
            break;
        }
    }
    return QQuickItem::event(event);
}

void PlotSeries::classBegin()
{
    QQuickItem::classBegin();
    effects_->classBegin();
}

void PlotSeries::componentComplete()
{
    QQuickItem::componentComplete();
    updateAxes();
    effects_->componentComplete();
}

void PlotSeries::itemChange(const ItemChange change, const ItemChangeData& value)
{
    QQuickItem::itemChange(change, value);
    if (change == ItemSceneChange) {
        effects_->connectWindow(value.window);
    } else if (change == ItemParentHasChanged) {
        followPlotAxes();
    } else if (change == ItemVisibleHasChanged) {
        polish();
    }
}

void PlotSeries::updatePolish()
{
    // A series that the plot has not registered yet has no plot area, and still gets its default axes.
    const auto inPlot = qobject_cast<const PlotView*>(parentItem()) && !plotRect_.isEmpty();
    if ((xAxis_ && yAxis_) || !inPlot || !isVisible() || count() <= 0) {
        return;
    }
    const auto label = name_.isEmpty() ? QString{} : QStringLiteral(" \"%1\"").arg(name_);
    const auto* missing = xAxis_ ? "yAxis" : (yAxis_ ? "xAxis" : "xAxis or yAxis");
    qCWarning(lcQAccelPlot).nospace().noquote() << seriesName(*this) << label << " has data but no " << missing << "; the series is not drawn.";
}

bool PlotSeries::supportsEffect([[maybe_unused]] const SeriesEffect& effect) const
{
    return false;
}

const Internal::SeriesEffectList& PlotSeries::effectList() const
{
    return *effects_;
}

void PlotSeries::followPlotAxes()
{
    // The connections to a previous plot may stay: updateDefaultAxes() only reads the current one.
    if (const auto* plot = qobject_cast<const PlotView*>(parentItem())) {
        connect(plot, &PlotView::xAxisChanged, this, &PlotSeries::updateDefaultAxes, Qt::UniqueConnection);
        connect(plot, &PlotView::yAxisChanged, this, &PlotSeries::updateDefaultAxes, Qt::UniqueConnection);
    }
    updateDefaultAxes();
    polish();
}

void PlotSeries::updateDefaultAxes()
{
    const auto* plot = qobject_cast<const PlotView*>(parentItem());
    xAxisSetting_.setFallback(plot ? plot->xAxis() : nullptr);
    yAxisSetting_.setFallback(plot ? plot->yAxis() : nullptr);
    updateAxes();
}

void PlotSeries::updateAxes()
{
    const auto axisInEffect = [this](const Internal::ResettableValue<QPointer<Axis>>& setting) {
        return setting.isSet() || isComponentComplete() ? setting.value().data() : nullptr;
    };
    bindAxis(Qt::Horizontal, axisInEffect(xAxisSetting_));
    bindAxis(Qt::Vertical, axisInEffect(yAxisSetting_));
}

void PlotSeries::bindAxis(const Qt::Orientation dimension, Axis* axis)
{
    const auto horizontal = dimension == Qt::Horizontal;
    auto& bound = horizontal ? xAxis_ : yAxis_;
    auto& destroyed = horizontal ? xAxisDestroyed_ : yAxisDestroyed_;
    const auto changed = horizontal ? &PlotSeries::xAxisChanged : &PlotSeries::yAxisChanged;
    if (bound == axis) {
        return;
    }
    if (bound) {
        disconnect(bound, &Axis::rangeChanged, this, &PlotSeries::handleAxisRangeChanged);
        disconnect(bound, &Axis::logScaleChanged, this, &PlotSeries::handleAxisScaleChanged);
        bound->removeDataRangeSource(this, dimension);
    }
    disconnect(destroyed);
    bound = axis;
    if (bound) {
        connect(bound, &Axis::rangeChanged, this, &PlotSeries::handleAxisRangeChanged);
        connect(bound, &Axis::logScaleChanged, this, &PlotSeries::handleAxisScaleChanged);
        destroyed = connect(bound, &QObject::destroyed, this, [this, changed] {
            handleAxisScaleChanged();
            emit(this->*changed)();
            polish();
            update();
        });
    }
    // Not skipped when the scales match: a destroyed previous axis can no longer report its scale.
    handleAxisScaleChanged();
    if (bound) {
        bound->addDataRangeSource(this, dimension);
    } else {
        polish();
    }
    emit(this->*changed)();
    update();
}

void PlotSeries::handleAxisScaleChanged()
{
    // Log scale changes which coordinates are valid.
    if (syncDataPointDimensions()) {
        invalidateDataRanges();
    }
    invalidateInspection();
    onAxisScaleChanged();
}

void PlotSeries::handleAxisRangeChanged()
{
    // Only the viewports: an axis switching scale may move its viewport before every series heard of the new scale.
    using Dimension = DataPointStore::Dimension;
    for (const auto dimension : {Dimension::X, Dimension::Y}) {
        auto state = dimensionState(dimension == Dimension::X ? xAxis_ : yAxis_);
        state.logScale = dataPoints_.dimensionState(dimension).logScale;
        dataPoints_.setDimensionState(dimension, state);
    }
    onAxisRangeChanged();
}

bool PlotSeries::syncDataPointDimensions()
{
    const auto x = dimensionState(xAxis_);
    const auto y = dimensionState(yAxis_);
    using Dimension = DataPointStore::Dimension;
    const auto scaleChanged
        = x.logScale != dataPoints_.dimensionState(Dimension::X).logScale || y.logScale != dataPoints_.dimensionState(Dimension::Y).logScale;
    dataPoints_.setDimensionState(Dimension::X, x);
    dataPoints_.setDimensionState(Dimension::Y, y);
    return scaleChanged;
}

void PlotSeries::ensureDataRanges() const
{
    if (!std::exchange(dataRangesStale_, false)) {
        return;
    }
    const auto ranges = computeDataRanges();
    xDataRange_ = validRange(ranges.x);
    yDataRange_ = validRange(ranges.y);
    xFitRoom_ = ranges.xRoom;
    yFitRoom_ = ranges.yRoom;
}

bool PlotSeries::replacementMayShrinkDataRanges(const DataPointStore::Ranges& previous, const DataPointStore::Ranges& replaced) const
{
    if (dataRangesStale_) {
        return false;
    }
    // An edge the previous data points reached can only move inward when the replacement no longer reaches it.
    const auto leavesEdge = [](const std::optional<Range>& before, const std::optional<Range>& after, const std::optional<Range>& range) {
        if (!before || !range) {
            return false;
        }
        const auto leavesMin = before->min <= range->min && (!after || after->min > range->min);
        const auto leavesMax = before->max >= range->max && (!after || after->max < range->max);
        return leavesMin || leavesMax;
    };
    return leavesEdge(previous.x, replaced.x, xDataRange_) || leavesEdge(previous.y, replaced.y, yDataRange_);
}

void PlotSeries::finishDataChange(const DataUpdate& dataUpdate, const DataPointStore::Ranges& previousRanges)
{
    const auto otherRangesMoved = updateDataRangeInputs(dataUpdate);
    // Given bounds don't tell which data points reach them, so they can't shrink with the dropped ones.
    const auto boundsOutdated = dataRangesGiven_ && dataUpdate.droppedCount > 0;
    if (otherRangesMoved || boundsOutdated || dataUpdate.change == DataChange::Replaced) {
        invalidateDataRanges();
    } else {
        // The ranges of the changed data points update the data ranges without a rescan of the others.
        const auto last = dataUpdate.change == DataChange::Appended ? dataPoints_.count() : dataUpdate.index + 1;
        const auto ranges = dataPointRanges(dataUpdate.index, last);
        if (replacementMayShrinkDataRanges(previousRanges, ranges)) {
            invalidateDataRanges();
        } else {
            widenDataRanges(ranges);
        }
    }
    onDataPointsChanged(dataUpdate);
    if (dataPoints_.count() != dataUpdate.previousCount) {
        emit countChanged();
    }
    if (dataUpdate.previousCount == 0) {
        polish();
    }
    inspectionDataChanged(dataUpdate.change, dataUpdate.index, dataUpdate.droppedCount);
    update();
}

template <typename Append> void PlotSeries::appendInOneChange(const int count, const Append& append)
{
    const auto previousCount = dataPoints_.count();
    const auto dropped = dataPoints_.droppedByAppending(count);
    const auto droppedRanges = dropped > 0 ? dataPointRanges(0, dropped) : DataPointStore::Ranges{};
    append();
    finishDataChange({DataChange::Appended, previousCount, previousCount - dropped, nullptr, dropped}, droppedRanges);
}

void PlotSeries::widenDataRanges(const DataPointStore::Ranges& ranges)
{
    // Stale ranges stay stale: the next reader scans the records, including the new ones.
    const auto widened
        = [this](std::optional<Range>& current, const std::optional<Range>& added) { return added && (dataRangesStale_ || widen(current, *added)); };
    // Both ranges are up to date before an axis is notified, and each axis only once.
    const auto xWidened = widened(xDataRange_, validRange(ranges.x));
    const auto yWidened = widened(yDataRange_, validRange(ranges.y));
    if (xWidened && xAxis_) {
        xAxis_->invalidateDataRange();
    }
    if (yWidened && yAxis_) {
        yAxis_->invalidateDataRange();
    }
}

void PlotSeries::reportDataRangesChanged() const
{
    if (xAxis_) {
        xAxis_->invalidateDataRange();
    }
    if (yAxis_) {
        yAxis_->invalidateDataRange();
    }
}

void PlotSeries::deliverTopmostHover(QHoverEvent* event)
{
    const auto hover = event->type() != QEvent::HoverLeave && !coveredBySeriesAbove(event->position());
    const auto wasDelivered = std::exchange(hoverDelivered_, hover);
    if (hover && wasDelivered) {
        hoverMoveEvent(event);
    } else if (hover) {
        hoverEnterEvent(event);
    } else if (wasDelivered) {
        hoverLeaveEvent(event);
    } else {
        // Ignored like a delivered event, so the series beneath and the plot still receive it.
        event->ignore();
    }
}

bool PlotSeries::coveredBySeriesAbove(const QPointF& position) const
{
    const auto* parent = parentItem();
    if (!parent) {
        return false;
    }
    // Siblings are stacked by z and, for equal z, in child order.
    auto afterThis = false;
    const auto siblings = parent->childItems();
    for (const auto* sibling : siblings) {
        if (sibling == this) {
            afterThis = true;
            continue;
        }
        const auto above = sibling->z() > z() || (afterThis && sibling->z() >= z());
        if (above && qobject_cast<const PlotSeries*>(sibling) && sibling->isVisible() && sibling->acceptHoverEvents()
            && sibling->contains(mapToItem(sibling, position))) {
            return true;
        }
    }
    return false;
}

void PlotSeries::updateAcceptHoverEvents()
{
    const auto accept = hoverSupported_ && hoverEnabled_ && Internal::hoverAllowedByEnvironment();
    if (accept == acceptHoverEvents()) {
        return;
    }
    setAcceptHoverEvents(accept);
    if (!accept) {
        // Qt would send the leave only on the next frame, and Qt older than 6.3 not at all.
        hoverDelivered_ = false;
        auto leave = hoverLeave();
        hoverLeaveEvent(&leave);
    }
}

} // namespace QAccelPlot
