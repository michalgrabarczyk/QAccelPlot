//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/HeatmapSeries.hpp"
#include "QAccelPlot/inspection/internal/InspectionTypes.hpp"

#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisMapping.hpp"
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"
#include "QAccelPlot/internal/MaxTextureSize.hpp"
#include "QAccelPlot/internal/SplitPrecision.hpp"
#include "QAccelPlot/materials/HeatmapMaterial.hpp"
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"
#include "QAccelPlot/materials/internal/DataTextureLayout.hpp"
#include "QAccelPlot/series/internal/HeatmapGrid.hpp"
#include "QAccelPlot/series/internal/SeriesSupport.hpp"

#include <QLineF>
#include <QQuickWindow>
#include <QSGGeometryNode>

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();
constexpr auto kQuadVertexCount = 4;
// The fragment shader locates cells in single precision, which counts exactly up to 2^24.
constexpr auto kMaxShaderCellsPerDimension = 1 << 24;
constexpr auto kDefaultCellSpan = 1.0;

QSGGeometryNode* createHeatmapNode()
{
    auto* geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), kQuadVertexCount);
    geometry->setDrawingMode(QSGGeometry::DrawTriangleStrip);

    auto* node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(new HeatmapMaterial);
    node->setFlag(QSGNode::OwnsMaterial);
    return node;
}

// Sets the quad to cover an item of \a size and returns whether it changed. A \a fresh geometry
// holds no vertices yet.
bool setQuad(QSGGeometry* geometry, const QSizeF& size, const bool fresh)
{
    auto* vertices = geometry->vertexDataAsPoint2D();
    const auto width = static_cast<float>(size.width());
    const auto height = static_cast<float>(size.height());
    if (!fresh && vertices[3].x == width && vertices[3].y == height) {
        return false;
    }
    vertices[0].set(0.0f, 0.0f);
    vertices[1].set(width, 0.0f);
    vertices[2].set(0.0f, height);
    vertices[3].set(width, height);
    return true;
}

// Returns the pixel of the center of cell \a index. When a log axis cannot place that center, returns
// the middle of the part of the cell above zero that the viewport shows. \a hoveredPixel lies in the cell.
qreal cellCenterPixel(const Axis& axis, const Internal::HeatmapGridDimension& dimension, const int index, const qreal hoveredPixel, const qreal length)
{
    const auto center = dimension.cellCenter(index);
    if (!axis.logScale() || center > 0.0) {
        return axis.coordToPixel(center, length);
    }
    // Rounding can leave the computed edge at or below a hovered value just above zero.
    const auto cellHigh = std::max(center + std::abs(dimension.to - dimension.from) / dimension.count / 2.0, axis.pixelToCoord(hoveredPixel, length));
    const auto visibleHigh = std::min(cellHigh, std::max(axis.viewportMin(), axis.viewportMax()));
    const auto visibleLow = std::min({visibleHigh, axis.viewportMin(), axis.viewportMax()});
    return (axis.coordToPixel(visibleLow, length) + axis.coordToPixel(visibleHigh, length)) / 2.0;
}

} // namespace

HeatmapSeries::HeatmapSeries(QQuickItem* parent)
    : ColormappedSeries(DataPointStore::Layout{}, DataPointWording{"cell", "cells", "values", "values"}, parent)
    , edges_{kNaN, kNaN, kNaN, kNaN}
{
    setFlag(ItemHasContents, true);
    setAcceptedMouseButtons(Qt::NoButton);
    // Owned by the series, so it renders without setup; a shared colormap replaces it.
    setColormap(new Colormap(this));
}

HeatmapSeries::~HeatmapSeries()
{
    // Detached while the series is whole: the QQuickItem destructor reparents it, which the selection follows.
    if (cellSelection_) {
        cellSelection_->setSeries(nullptr);
    }
}

int HeatmapSeries::columns() const
{
    return cells_.columns();
}

void HeatmapSeries::setColumns(const int columns)
{
    const auto clamped = std::max(columns, 0);
    if (cells_.columns() == clamped) {
        return;
    }
    const auto previous = gridState();
    cells_.setColumns(clamped);
    applyCapacity();
    finishCellChange(previous, std::nullopt);
}

int HeatmapSeries::rows() const
{
    return cells_.rows();
}

int HeatmapSeries::count() const
{
    return cellCount();
}

qreal HeatmapSeries::xMin() const
{
    return resolvedEdges().xMin;
}

void HeatmapSeries::setXMin(const qreal value)
{
    setBound({&Edges::xMin, Qt::Horizontal, true}, value);
}

void HeatmapSeries::resetXMin()
{
    setXMin(kNaN);
}

qreal HeatmapSeries::xMax() const
{
    return resolvedEdges().xMax;
}

void HeatmapSeries::setXMax(const qreal value)
{
    setBound({&Edges::xMax, Qt::Horizontal, false}, value);
}

void HeatmapSeries::resetXMax()
{
    setXMax(kNaN);
}

qreal HeatmapSeries::yMin() const
{
    return resolvedEdges().yMin;
}

void HeatmapSeries::setYMin(const qreal value)
{
    setBound({&Edges::yMin, Qt::Vertical, true}, value);
}

void HeatmapSeries::resetYMin()
{
    setYMin(kNaN);
}

qreal HeatmapSeries::yMax() const
{
    return resolvedEdges().yMax;
}

void HeatmapSeries::setYMax(const qreal value)
{
    setBound({&Edges::yMax, Qt::Vertical, false}, value);
}

void HeatmapSeries::resetYMax()
{
    setYMax(kNaN);
}

HeatmapSeries::Spacing HeatmapSeries::xSpacing() const
{
    return xSpacing_;
}

void HeatmapSeries::setXSpacing(const Spacing spacing)
{
    setSpacing(xSpacing_, spacing, &HeatmapSeries::xSpacingChanged);
}

HeatmapSeries::Spacing HeatmapSeries::ySpacing() const
{
    return ySpacing_;
}

void HeatmapSeries::setYSpacing(const Spacing spacing)
{
    setSpacing(ySpacing_, spacing, &HeatmapSeries::ySpacingChanged);
}

int HeatmapSeries::capacity() const
{
    return capacity_;
}

void HeatmapSeries::setCapacity(const int capacity)
{
    const auto limit = std::max(capacity, 0);
    if (capacity_ == limit) {
        return;
    }
    const auto previous = gridState();
    capacity_ = limit;
    if (const auto dropped = applyCapacity(); dropped > 0) {
        finishCellChange(previous, dropped);
    }
    emit capacityChanged();
}

qreal HeatmapSeries::cellSpan() const
{
    return cellSpan_.value();
}

void HeatmapSeries::setCellSpan(const qreal value)
{
    if (std::isinf(value) || value == 0.0) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries ignores a cellSpan of" << value << "; it must be finite and not zero.";
        return;
    }
    const auto previous = gridState();
    if (scroll_) {
        // The start edge stays put.
        scroll_->anchor = scroll_->edge(cells_.firstStrip(), cellSpan_.value());
        scroll_->anchorCell = cells_.firstStrip();
    }
    if (!(std::isnan(value) ? cellSpan_.reset() : cellSpan_.set(value))) {
        return;
    }
    if (scroll_) {
        finishEdgeChange(previous);
    } else {
        emit cellSpanChanged();
    }
}

void HeatmapSeries::resetCellSpan()
{
    setCellSpan(kNaN);
}

void HeatmapSeries::setValues(const QList<qreal>& values, const int columns)
{
    if (values.isEmpty()) {
        clearData();
        return;
    }
    if (columns <= 0 || values.size() % columns != 0) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries received" << values.size() << "values, which is not a whole number of rows of" << columns << "columns";
        return;
    }
    const auto rows = static_cast<int>(values.size() / columns);
    if (!validateShape(static_cast<std::size_t>(values.size()), columns, rows)) {
        return;
    }
    storeValues(std::vector<double>(values.cbegin(), values.cend()), columns);
}

void HeatmapSeries::setValues(std::vector<double>&& values, const int columns, const int rows)
{
    if (!validateShape(values.size(), columns, rows)) {
        return;
    }
    storeValues(std::move(values), columns);
}

void HeatmapSeries::setValuesF(std::vector<float>&& values, const int columns, const int rows)
{
    if (!validateShape(values.size(), columns, rows)) {
        return;
    }
    storeValues(std::move(values), columns);
}

void HeatmapSeries::postValues(std::vector<double>&& values, const int columns, const int rows)
{
    // The series is the context object, so Qt drops the call if the series is destroyed first.
    QMetaObject::invokeMethod(
        this, [this, cellValues = std::move(values), columns, rows]() mutable { setValues(std::move(cellValues), columns, rows); }, Qt::QueuedConnection);
}

void HeatmapSeries::postValuesF(std::vector<float>&& values, const int columns, const int rows)
{
    QMetaObject::invokeMethod(
        this, [this, cellValues = std::move(values), columns, rows]() mutable { setValuesF(std::move(cellValues), columns, rows); }, Qt::QueuedConnection);
}

void HeatmapSeries::appendRows(const std::vector<double>& values, const int rows)
{
    appendCells(values, rows, Qt::Vertical);
}

void HeatmapSeries::appendRowsF(const std::vector<float>& values, const int rows)
{
    appendCells(values, rows, Qt::Vertical);
}

void HeatmapSeries::postAppendRows(std::vector<double>&& values, const int rows)
{
    QMetaObject::invokeMethod(this, [this, batch = std::move(values), rows] { appendRows(batch, rows); }, Qt::QueuedConnection);
}

void HeatmapSeries::postAppendRowsF(std::vector<float>&& values, const int rows)
{
    QMetaObject::invokeMethod(this, [this, batch = std::move(values), rows] { appendRowsF(batch, rows); }, Qt::QueuedConnection);
}

void HeatmapSeries::appendColumns(const std::vector<double>& values, const int columns)
{
    appendCells(values, columns, Qt::Horizontal);
}

void HeatmapSeries::appendColumnsF(const std::vector<float>& values, const int columns)
{
    appendCells(values, columns, Qt::Horizontal);
}

void HeatmapSeries::postAppendColumns(std::vector<double>&& values, const int columns)
{
    QMetaObject::invokeMethod(this, [this, batch = std::move(values), columns] { appendColumns(batch, columns); }, Qt::QueuedConnection);
}

void HeatmapSeries::postAppendColumnsF(std::vector<float>&& values, const int columns)
{
    QMetaObject::invokeMethod(this, [this, batch = std::move(values), columns] { appendColumnsF(batch, columns); }, Qt::QueuedConnection);
}

qreal HeatmapSeries::valueAt(const int row, const int column) const
{
    if (row < 0 || row >= cells_.rows() || column < 0 || column >= cells_.columns()) {
        return kNaN;
    }
    return cells_.at(row, column);
}

void HeatmapSeries::clearData()
{
    storeValues(std::vector<float>{}, cells_.columns());
}

QSGNode* HeatmapSeries::updatePaintNode(QSGNode* oldNode, [[maybe_unused]] UpdatePaintNodeData* updatePaintNodeData)
{
    auto* window = this->window();
    if (!Internal::supportsCustomShaderRendering(window)) {
        static auto warned = false;
        if (!warned) {
            qCWarning(lcQAccelPlot)
                << "HeatmapSeries custom rendering requires a hardware scene graph backend. Skipping updatePaintNode on the software backend.";
            warned = true;
        }
        delete oldNode;
        return nullptr;
    }
    const auto plotArea = resolvePlotRect();
    const auto edges = resolvedEdges();
    const auto drawable = cellCount() > 0 && xAxis() && yAxis() && xAxis()->mapping().valid && yAxis()->mapping().valid && plotArea.width() > 0.0
        && plotArea.height() > 0.0 && colorStops().size() >= 2 && edges.isFinite() && edges.xMin != edges.xMax && edges.yMin != edges.yMax;
    if (!drawable || !canDraw(window)) {
        delete oldNode;
        return nullptr;
    }

    auto* node = oldNode ? static_cast<QSGGeometryNode*>(oldNode) : createHeatmapNode();
    if (setQuad(node->geometry(), plotArea.size(), !oldNode)) {
        node->markDirty(QSGNode::DirtyGeometry);
    }
    auto& material = *static_cast<HeatmapMaterial*>(node->material());
    updateMaterial(material, window, !oldNode);
    updateSelection(material, window, !oldNode);
    node->markDirty(QSGNode::DirtyMaterial);
    return node;
}

void HeatmapSeries::applyDataPoints(DataPointInput&& input)
{
    const auto count = input.count;
    const auto columns = cells_.columns();
    if (count > 0 && (columns <= 0 || count % columns != 0)) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries received" << count << "values, which is not a whole number of rows of" << columns << "columns";
        return;
    }
    if (input.floatArray) {
        storeValues(std::vector<float>(input.floatArray, input.floatArray + static_cast<std::size_t>(count)), columns);
    } else if (!input.isDouble) {
        storeValues(std::move(input.floats), columns);
    } else {
        storeValues(std::move(input).toDoubles(), columns);
    }
}

int HeatmapSeries::dataPointValueCount() const
{
    return 1;
}

bool HeatmapSeries::recordInspectionSupported() const
{
    return true;
}

InspectionRecord HeatmapSeries::inspectionRecord(const int index) const
{
    auto result = InspectionRecord{};
    if (index < 0 || index >= cellCount()) {
        result.status = InspectionStatus::InvalidArgument;
        return result;
    }
    if (!xDimension().isValid() || !yDimension().isValid()) {
        result.status = InspectionStatus::Unavailable;
        return result;
    }
    const auto row = index / cells_.columns();
    const auto column = index % cells_.columns();
    const auto center = cellCenter(row, column);
    result.index = index;
    result.fields = QVariantMap{
        {QStringLiteral("x"), center.x()},
        {QStringLiteral("y"), center.y()},
        {QStringLiteral("value"), valueAt(row, column)},
        {QStringLiteral("row"), row},
        {QStringLiteral("column"), column},
    };
    result.status = InspectionStatus::Ready;
    return result;
}

InspectionRecord HeatmapSeries::inspectionRecordAt(const QPointF& position) const
{
    const auto cell = cellAt(position);
    return cell ? inspectionRecord(cell->first * cells_.columns() + cell->second) : InspectionRecord{};
}

bool HeatmapSeries::positionInspectionSupported() const
{
    return true;
}

InspectionDataPoint HeatmapSeries::inspectionDataPointAt(const QPointF& position) const
{
    auto result = InspectionDataPoint{};
    const auto cell = cellAt(position);
    if (!cell) {
        return result;
    }
    const auto [row, column] = *cell;
    const auto center = cellCenter(row, column);
    result.status = InspectionStatus::Ready;
    result.index = row * cells_.columns() + column;
    result.x = center.x();
    result.y = center.y();
    result.value = valueAt(row, column);
    result.pixelX = cellCenterPixel(*xAxis(), xDimension(), column, position.x(), width());
    result.pixelY = cellCenterPixel(*yAxis(), yDimension(), row, position.y(), height());
    result.distance = QLineF{position, QPointF{result.pixelX, result.pixelY}}.length();
    return result;
}

PlotSeries::DataRanges HeatmapSeries::computeDataRanges() const
{
    if (cellCount() <= 0) {
        return {};
    }
    auto ranges = DataRanges{};
    ranges.x = xDimension().dataRange(logScaleX());
    ranges.y = yDimension().dataRange(logScaleY());
    return ranges;
}

void HeatmapSeries::onAxisScaleChanged()
{
    update();
}

void HeatmapSeries::collectColorValues(ColorValueRange& range) const
{
    const auto logScale = colormap() && colormap()->logScale();
    if (valueBlocksRevision_ != cells_.revision() || valueBlocksLogScale_ != logScale) {
        valueBlocks_.clear();
        valueBlocksRevision_ = cells_.revision();
        valueBlocksLogScale_ = logScale;
    }
    // Cells are numbered like the strips, so blocks of them keep their numbers while old cells are dropped.
    const auto first = cells_.firstStrip() * cells_.stripSize();
    const auto ranges = valueBlocks_.ranges(first, first + cellCount(), [this, logScale, first](const qint64 begin, const qint64 end) {
        const auto& values = cells_.values();
        const auto offset = begin - first;
        auto block = ColorValueRange{logScale};
        if (const auto* doubles = values.doubles()) {
            block.include(doubles + offset, static_cast<std::size_t>(end - begin));
        } else {
            block.include(values.floats() + offset, static_cast<std::size_t>(end - begin));
        }
        // Blocks hold one range per coordinate of a data point; a cell has only its value.
        return Internal::BlockRanges::Ranges{block.range(), std::nullopt};
    });
    if (ranges.x) {
        range.include(ranges.x->min);
        range.include(ranges.x->max);
    }
}

bool HeatmapSeries::Edges::isFinite() const
{
    return std::isfinite(xMin) && std::isfinite(xMax) && std::isfinite(yMin) && std::isfinite(yMax);
}

HeatmapSeries::Edges HeatmapSeries::resolvedEdges() const
{
    auto edges = fixedEdges();
    if (scroll_) {
        const auto first = cells_.firstStrip();
        const auto start = scroll_->edge(first, cellSpan_.value());
        const auto end = scroll_->edge(first + cells_.countAlong(scroll_->direction), cellSpan_.value());
        if (scroll_->direction == Qt::Horizontal) {
            edges.xMin = start;
            edges.xMax = end;
        } else {
            edges.yMin = start;
            edges.yMax = end;
        }
    }
    return edges;
}

HeatmapSeries::Edges HeatmapSeries::fixedEdges() const
{
    const auto resolve = [](const qreal edge, const qreal fallback) { return std::isnan(edge) ? fallback : edge; };
    return {resolve(edges_.xMin, 0.0), resolve(edges_.xMax, cells_.columns()), resolve(edges_.yMin, 0.0), resolve(edges_.yMax, cells_.rows())};
}

Internal::HeatmapGridDimension HeatmapSeries::xDimension() const
{
    const auto edges = resolvedEdges();
    return {edges.xMin, edges.xMax, cells_.columns(), xSpacing_ == Spacing::Log};
}

Internal::HeatmapGridDimension HeatmapSeries::yDimension() const
{
    const auto edges = resolvedEdges();
    return {edges.yMin, edges.yMax, cells_.rows(), ySpacing_ == Spacing::Log};
}

int HeatmapSeries::cellCount() const
{
    return cells_.count();
}

bool HeatmapSeries::scrollsAlong(const Qt::Orientation orientation) const
{
    return scroll_ && scroll_->direction == orientation;
}

bool HeatmapSeries::validateShape(const std::size_t valueCount, const int columns, const int rows) const
{
    if (columns < 0 || rows < 0) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries columns and rows cannot be negative:" << columns << "x" << rows;
        return false;
    }
    const auto cells = static_cast<qint64>(columns) * rows;
    if (cells > std::numeric_limits<int>::max()) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries grid of" << columns << "x" << rows << "cells exceeds" << std::numeric_limits<int>::max() << "cells";
        return false;
    }
    if (valueCount != static_cast<std::size_t>(cells)) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries received" << valueCount << "values for" << columns << "x" << rows << "cells";
        return false;
    }
    return true;
}

bool HeatmapSeries::validateAppend(const std::size_t valueCount, const int count, const Qt::Orientation direction) const
{
    const auto appendsRows = direction == Qt::Vertical;
    const auto* appended = appendsRows ? "rows" : "columns";
    if ((appendsRows ? ySpacing_ : xSpacing_) == Spacing::Log) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries cannot append" << appended << "with Log spacing in that dimension.";
        return false;
    }
    // Without cells, the batch decides the size of the other dimension.
    const auto fitsCount = count > 0 ? valueCount > 0 && valueCount % static_cast<std::size_t>(count) == 0 : count == 0 && valueCount == 0;
    if (!fitsCount) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries received" << valueCount << "values for" << count << "appended" << appended;
        return false;
    }
    if (count == 0) {
        return true;
    }
    const auto cellsEach = valueCount / static_cast<std::size_t>(count);
    const auto gridSize = appendsRows ? cells_.columns() : cells_.rows();
    if (cellCount() > 0 && cellsEach != static_cast<std::size_t>(gridSize)) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries received" << cellsEach << "values for each of" << count << "appended" << appended << "; the grid has"
                                << gridSize << "cells in each";
        return false;
    }
    const auto keptCount = std::min(qint64{cells_.countAlong(direction)} + count, capacity_ > 0 ? qint64{capacity_} : std::numeric_limits<qint64>::max());
    if (cellsEach > static_cast<std::size_t>(std::numeric_limits<int>::max() / keptCount)) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries grid of" << keptCount << appended << "of" << cellsEach << "cells exceeds" << std::numeric_limits<int>::max()
                                << "cells; set a capacity.";
        return false;
    }
    return true;
}

template <typename T> void HeatmapSeries::storeValues(std::vector<T>&& values, const int columns)
{
    const auto previous = gridState();
    cells_.assign(std::move(values), columns);
    if (scroll_) {
        // The grid keeps its start edge. A grid that was emptied continues where its last cells ended.
        const auto horizontal = scroll_->direction == Qt::Horizontal;
        const auto start = horizontal ? previous.edges.xMin : previous.edges.yMin;
        const auto end = horizontal ? previous.edges.xMax : previous.edges.yMax;
        scroll_->anchor = cellCount() > 0 ? start : end;
        scroll_->anchorCell = cells_.firstStrip();
        if (applyCapacity() > 0) {
            discardDataBounds();
        }
    }
    finishCellChange(previous, std::nullopt);
}

template <typename T> void HeatmapSeries::appendCells(const std::vector<T>& values, const int count, const Qt::Orientation direction)
{
    if (!validateAppend(values.size(), count, direction) || count == 0) {
        return;
    }
    const auto previous = gridState();
    startScrolling(direction);
    const auto dropped = cells_.append(values, count, direction, capacity_);
    finishCellChange(previous, dropped);
}

void HeatmapSeries::startScrolling(const Qt::Orientation direction)
{
    if (scrollsAlong(direction)) {
        return;
    }
    const auto edges = resolvedEdges();
    if (scroll_ && cellCount() > 0) {
        // The edges of the previous direction stay where they are.
        const auto fixed = fixedEdges();
        for (const auto edge : {&Edges::xMin, &Edges::xMax, &Edges::yMin, &Edges::yMax}) {
            if (edges.*edge != fixed.*edge) {
                edges_.*edge = edges.*edge;
            }
        }
    }

    const auto start = direction == Qt::Horizontal ? edges.xMin : edges.yMin;
    const auto end = direction == Qt::Horizontal ? edges.xMax : edges.yMax;
    if (const auto count = cells_.countAlong(direction); count > 0) {
        const auto span = (end - start) / count;
        cellSpan_.setFallback(std::isfinite(span) && span != 0.0 ? span : kDefaultCellSpan);
    } else if (scroll_) {
        // The span followed from the other dimension.
        cellSpan_.setFallback(kDefaultCellSpan);
    }
    scroll_ = std::make_unique<Internal::HeatmapScroll>(Internal::HeatmapScroll{direction, start, cells_.firstStrip()});
}

int HeatmapSeries::applyCapacity()
{
    if (!scroll_ || capacity_ == 0) {
        return 0;
    }
    const auto excess = std::max(cells_.countAlong(scroll_->direction) - capacity_, 0);
    if (excess > 0) {
        cells_.dropOldest(excess, scroll_->direction);
    }
    return excess;
}

HeatmapSeries::GridState HeatmapSeries::gridState() const
{
    return {cells_.columns(), cells_.rows(), cellCount(), resolvedEdges(), cellSpan_.value()};
}

void HeatmapSeries::finishCellChange(const GridState& previous, const std::optional<int> dropped)
{
    // Before the first signal, so that every handler reads a selection that matches the grid.
    updateCellSelection(previous, dropped);
    updateValueRange();
    finishEdgeChange(previous);
    if (cellSelection_) {
        cellSelection_->emitPendingChanges();
    }
}

void HeatmapSeries::updateCellSelection(const GridState& previous, const std::optional<int> dropped)
{
    if (!cellSelection_) {
        return;
    }
    if (dropped) {
        const auto firstKept = scrollsAlong(Qt::Vertical) ? std::pair{*dropped, 0} : std::pair{0, *dropped};
        cellSelection_->followCells(firstKept, previous.rows, previous.columns);
    } else if (cells_.columns() != previous.columns || cells_.rows() != previous.rows) {
        cellSelection_->discardCells();
    }
}

void HeatmapSeries::finishEdgeChange(const GridState& previous)
{
    invalidateDataRanges();
    // The records report cell centers, which move with the edges.
    inspectionDataChanged();
    emitGridChanges(previous);
    update();
}

void HeatmapSeries::emitGridChanges(const GridState& previous)
{
    const auto current = gridState();
    if (current.columns != previous.columns) {
        emit columnsChanged();
    }
    if (current.rows != previous.rows) {
        emit rowsChanged();
    }
    if (current.cellSpan != previous.cellSpan) {
        emit cellSpanChanged();
    }
    if (current.edges.xMin != previous.edges.xMin) {
        emit xMinChanged();
    }
    if (current.edges.xMax != previous.edges.xMax) {
        emit xMaxChanged();
    }
    if (current.edges.yMin != previous.edges.yMin) {
        emit yMinChanged();
    }
    if (current.edges.yMax != previous.edges.yMax) {
        emit yMaxChanged();
    }
    if (current.count != previous.count) {
        emit countChanged();
    }
}

void HeatmapSeries::setBound(const EdgeRole& edge, const qreal value)
{
    const auto previous = gridState();
    auto& bound = edges_.*edge.position;
    if (!scrollsAlong(edge.orientation)) {
        if ((std::isnan(bound) && std::isnan(value)) || bound == value) {
            return;
        }
        bound = value;
        finishEdgeChange(previous);
        return;
    }

    bound = value;
    if (cellCount() == 0) {
        // The application places a new grid.
        scroll_.reset();
        finishEdgeChange(previous);
        return;
    }
    if (previous.edges.*edge.position == value || (std::isnan(value) && !edge.isStart)) {
        // An unset end edge follows from the start edge.
        return;
    }
    scroll_->anchor = std::isnan(value) ? 0.0 : value;
    scroll_->anchorCell = cells_.firstStrip() + (edge.isStart ? 0 : cells_.countAlong(edge.orientation));
    finishEdgeChange(previous);
}

void HeatmapSeries::setSpacing(Spacing& current, const Spacing spacing, void (HeatmapSeries::*changed)())
{
    if (current == spacing) {
        return;
    }
    current = spacing;
    invalidateDataRanges();
    inspectionDataChanged();
    emit(this->*changed)();
    update();
}

std::optional<std::pair<int, int>> HeatmapSeries::cellAt(const QPointF& position, const bool clampToGrid) const
{
    if (cellCount() <= 0 || !xAxis() || !yAxis() || !xAxis()->mapping().valid || !yAxis()->mapping().valid || width() <= 0.0 || height() <= 0.0) {
        return std::nullopt;
    }
    const auto columns = xDimension();
    const auto rows = yDimension();
    if (!columns.isValid() || !rows.isValid()) {
        return std::nullopt;
    }
    auto column = std::floor(columns.cellCoordinate(xAxis()->pixelToCoord(position.x(), width())));
    auto row = std::floor(rows.cellCoordinate(yAxis()->pixelToCoord(position.y(), height())));
    if (clampToGrid) {
        column = std::clamp(column, 0.0, static_cast<double>(cells_.columns() - 1));
        row = std::clamp(row, 0.0, static_cast<double>(cells_.rows() - 1));
    }
    // Equal edges give NaN or infinity.
    if (!std::isfinite(column) || !std::isfinite(row) || column < 0.0 || column >= cells_.columns() || row < 0.0 || row >= cells_.rows()) {
        return std::nullopt;
    }
    return std::pair<int, int>{static_cast<int>(row), static_cast<int>(column)};
}

QPointF HeatmapSeries::cellCenter(const int row, const int column) const
{
    return {xDimension().cellCenter(column), yDimension().cellCenter(row)};
}

bool HeatmapSeries::canDraw(QQuickWindow* window)
{
    const auto invalidLogSpacing = !xDimension().isValid() || !yDimension().isValid();
    if (invalidLogSpacing && !invalidLogSpacing_) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries with Log spacing needs positive grid edges in that dimension; the heatmap is not drawn.";
    }
    invalidLogSpacing_ = invalidLogSpacing;
    if (invalidLogSpacing) {
        return false;
    }

    const auto overPrecision = cells_.columns() > kMaxShaderCellsPerDimension || cells_.rows() > kMaxShaderCellsPerDimension;
    if (overPrecision && !overPrecision_) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries has" << cells_.columns() << "x" << cells_.rows() << "cells; grids of more than" << kMaxShaderCellsPerDimension
                                << "columns or rows are not drawn.";
    }
    overPrecision_ = overPrecision;
    if (overPrecision) {
        return false;
    }

    const auto floatsPerCell = cells_.values().floatsPerValue();
    const auto capacity = std::min(Internal::dataTextureItemCapacity(Internal::maxTextureSize(window), floatsPerCell), qint64{std::numeric_limits<int>::max()});
    updateRenderCapacity(static_cast<int>(capacity), cellCount(), CapacityOverflow::DropsAll);
    return !overRenderCapacity_;
}

void HeatmapSeries::updateMaterial(HeatmapMaterial& material, QQuickWindow* window, const bool newNode)
{
    uploadCells(material, window, newNode);
    material.colorMap.upload(window, colorStops());

    const auto plotArea = resolvePlotRect();
    auto xMapping = xAxis()->mapping();
    xMapping.flipped = false;
    // Rows run upward whatever the orientation of the y axis.
    auto yMapping = yAxis()->mapping();
    yMapping.flipped = true;
    const auto columns = xDimension().shaderMapping(xMapping, plotArea.width());
    const auto rows = yDimension().shaderMapping(yMapping, plotArea.height());
    material.cellScale = QVector2D(static_cast<float>(columns.scale), static_cast<float>(rows.scale));
    material.cellOffset = QVector2D(static_cast<float>(columns.offset), static_cast<float>(rows.offset));
    material.cellRate = QVector2D(static_cast<float>(columns.rate), static_cast<float>(rows.rate));
    material.cellShift = QVector2D(static_cast<float>(columns.shift), static_cast<float>(rows.shift));
    material.columnMapping = static_cast<int>(columns.mode);
    material.rowMapping = static_cast<int>(rows.mode);
    material.splitValues = cells_.values().isDouble();
    material.valueMin = Internal::splitPrecisionUniform(dataValueMin());
    material.valueMax = Internal::splitPrecisionUniform(dataValueMax());
    material.valueLogScale = colormap()->logScale() ? 1.0f : 0.0f;
    material.extremes = Internal::colormapExtremeSettings(colormap());
    material.columns = cells_.columns();
    material.rows = cells_.rows();
}

void HeatmapSeries::uploadCells(HeatmapMaterial& material, QQuickWindow* window, const bool newNode)
{
    if (newNode || uploaded_.revision != cells_.revision() || !uploadAppendedStrips(material, window)) {
        const auto& values = cells_.values();
        const auto ringSize = reservedStripCount();
        const auto reservedFloats = ringSize * cells_.stripSize() * values.floatsPerValue();
        if (const auto* doubles = values.doubles()) {
            const auto split = Internal::splitPrecisionValues(doubles, static_cast<std::size_t>(cellCount()));
            material.values.upload(window, split.data(), static_cast<int>(split.size()), reservedFloats);
        } else {
            material.values.upload(window, values.floats(), cellCount(), reservedFloats);
        }
        uploaded_ = {cells_.revision(), cells_.firstStrip(), cells_.firstStrip() + cells_.stripCount(), ringSize};
    }
    material.storesColumns = cells_.order() == Qt::Horizontal;
    material.ringStart = static_cast<int>((cells_.firstStrip() - uploaded_.first) % uploaded_.ringSize);
    material.ringSize = uploaded_.ringSize;
}

bool HeatmapSeries::uploadAppendedStrips(HeatmapMaterial& material, QQuickWindow* window)
{
    if (cells_.stripCount() > uploaded_.ringSize) {
        return false;
    }
    const auto& values = cells_.values();
    const auto stripSize = cells_.stripSize();
    const auto end = cells_.firstStrip() + cells_.stripCount();
    auto strip = std::max(uploaded_.end, cells_.firstStrip());
    // Two writes when the appended strips continue at the start of the ring.
    while (strip < end) {
        const auto slot = static_cast<int>((strip - uploaded_.first) % uploaded_.ringSize);
        const auto count = static_cast<int>(std::min(end - strip, qint64{uploaded_.ringSize - slot}));
        const auto firstCell = (strip - cells_.firstStrip()) * stripSize;
        const auto firstFloat = slot * stripSize * values.floatsPerValue();
        auto written = false;
        if (const auto* doubles = values.doubles()) {
            const auto split = Internal::splitPrecisionValues(doubles + firstCell, static_cast<std::size_t>(count) * static_cast<std::size_t>(stripSize));
            written = material.values.write(window, firstFloat, split.data(), static_cast<int>(split.size()));
        } else {
            written = material.values.write(window, firstFloat, values.floats() + firstCell, count * stripSize);
        }
        if (!written) {
            return false;
        }
        strip += count;
    }
    uploaded_.end = end;
    return true;
}

int HeatmapSeries::reservedStripCount() const
{
    const auto count = cells_.stripCount();
    if (!scroll_ || scroll_->direction != cells_.order()) {
        return count;
    }
    const auto drawable = renderCapacity_ / cells_.stripSize();
    const auto limit = capacity_ > 0 ? std::min(capacity_, drawable) : drawable;
    // Doubling the room keeps the number of reallocations low.
    auto reserved = qint64{1};
    while (reserved < count) {
        reserved *= 2;
    }
    return static_cast<int>(std::max(qint64{count}, std::min(reserved, qint64{limit})));
}

void HeatmapSeries::updateSelection(HeatmapMaterial& material, QQuickWindow* window, const bool newNode)
{
    const auto hasSelection = !drawnSelection_.empty() && drawnSelection_.size() == static_cast<std::size_t>(cellCount());
    if (uploadedSelectionRevision_ != selectionRevision_ || newNode) {
        if (hasSelection) {
            material.selection.uploadBytes(window, drawnSelection_.data(), cellCount());
        } else if (!material.selection.texture()) {
            // The shader samples the mask even while nothing is selected, so it needs a texture bound.
            const auto unselected = std::uint8_t{0};
            material.selection.uploadBytes(window, &unselected, 1);
        }
        uploadedSelectionRevision_ = selectionRevision_;
    }
    material.hasSelection = hasSelection;
    if (!hasSelection) {
        // The shader ignores the style while nothing is selected.
        return;
    }
    material.selectionFillColor = selectionStyle_.fillColor;
    material.unselectedFillColor = selectionStyle_.unselectedFillColor;
    material.selectionBorderColor = selectionStyle_.borderColor;
    material.selectionBorderWidth = selectionStyle_.borderWidth;
}

void HeatmapSeries::setDrawnSelection(const std::vector<std::uint8_t>& mask)
{
    drawnSelection_ = mask;
    ++selectionRevision_;
    update();
}

void HeatmapSeries::setSelectionStyle(const SelectionStyle& style)
{
    selectionStyle_ = style;
    update();
}

} // namespace QAccelPlot
