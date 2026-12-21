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
    return columns_;
}

void HeatmapSeries::setColumns(const int columns)
{
    const auto clamped = std::max(columns, 0);
    if (columns_ == clamped) {
        return;
    }
    applyShape(clamped);
}

int HeatmapSeries::rows() const
{
    return rows_;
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
    setBound(&Edges::xMin, value, &HeatmapSeries::xMinChanged);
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
    setBound(&Edges::xMax, value, &HeatmapSeries::xMaxChanged);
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
    setBound(&Edges::yMin, value, &HeatmapSeries::yMinChanged);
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
    setBound(&Edges::yMax, value, &HeatmapSeries::yMaxChanged);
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

qreal HeatmapSeries::valueAt(const int row, const int column) const
{
    if (row < 0 || row >= rows_ || column < 0 || column >= columns_) {
        return kNaN;
    }
    const auto index = static_cast<std::size_t>(row) * static_cast<std::size_t>(columns_) + static_cast<std::size_t>(column);
    return values_.at(index);
}

void HeatmapSeries::clearData()
{
    storeValues(std::vector<float>{}, columns_);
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
    if (count > 0 && (columns_ <= 0 || count % columns_ != 0)) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries received" << count << "values, which is not a whole number of rows of" << columns_ << "columns";
        return;
    }
    if (input.floatArray) {
        storeValues(std::vector<float>(input.floatArray, input.floatArray + static_cast<std::size_t>(count)), columns_);
    } else if (!input.isDouble) {
        storeValues(std::move(input.floats), columns_);
    } else {
        storeValues(std::move(input).toDoubles(), columns_);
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
    const auto row = index / columns_;
    const auto column = index % columns_;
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
    return cell ? inspectionRecord(cell->first * columns_ + cell->second) : InspectionRecord{};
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
    result.index = row * columns_ + column;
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
    range.include(values_.view(), static_cast<std::size_t>(cellCount()));
}

bool HeatmapSeries::Edges::isFinite() const
{
    return std::isfinite(xMin) && std::isfinite(xMax) && std::isfinite(yMin) && std::isfinite(yMax);
}

HeatmapSeries::Edges HeatmapSeries::resolvedEdges() const
{
    const auto resolve = [](const qreal edge, const qreal fallback) { return std::isnan(edge) ? fallback : edge; };
    return {resolve(edges_.xMin, 0.0), resolve(edges_.xMax, columns_), resolve(edges_.yMin, 0.0), resolve(edges_.yMax, rows_)};
}

Internal::HeatmapGridDimension HeatmapSeries::xDimension() const
{
    const auto edges = resolvedEdges();
    return {edges.xMin, edges.xMax, columns_, xSpacing_ == Spacing::Log};
}

Internal::HeatmapGridDimension HeatmapSeries::yDimension() const
{
    const auto edges = resolvedEdges();
    return {edges.yMin, edges.yMax, rows_, ySpacing_ == Spacing::Log};
}

int HeatmapSeries::cellCount() const
{
    return columns_ * rows_;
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

void HeatmapSeries::storeValues(std::vector<float>&& values, const int columns)
{
    values_.assign(std::move(values));
    applyShape(columns);
}

void HeatmapSeries::storeValues(std::vector<double>&& values, const int columns)
{
    values_.assign(std::move(values));
    applyShape(columns);
}

void HeatmapSeries::applyShape(const int columns)
{
    const auto previousCount = cellCount();
    const auto previousColumns = std::exchange(columns_, columns);
    const auto rows = columns_ > 0 ? static_cast<int>(values_.size() / static_cast<std::size_t>(columns_)) : 0;
    const auto previousRows = std::exchange(rows_, rows);
    ++valuesRevision_;
    updateValueRange();
    invalidateDataRanges();
    inspectionDataChanged();
    if (columns_ != previousColumns) {
        emit columnsChanged();
        if (std::isnan(edges_.xMax)) {
            emit xMaxChanged();
        }
    }
    if (rows_ != previousRows) {
        emit rowsChanged();
        if (std::isnan(edges_.yMax)) {
            emit yMaxChanged();
        }
    }
    if (cellCount() != previousCount) {
        emit countChanged();
    }
    update();
}

void HeatmapSeries::setBound(qreal Edges::* edge, const qreal value, void (HeatmapSeries::*changed)())
{
    auto& bound = edges_.*edge;
    if ((std::isnan(bound) && std::isnan(value)) || bound == value) {
        return;
    }
    const auto previous = resolvedEdges().*edge;
    bound = value;
    invalidateDataRanges();
    // The cell centers the records report moved.
    inspectionDataChanged();
    if (resolvedEdges().*edge != previous) {
        emit(this->*changed)();
    }
    update();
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
        column = std::clamp(column, 0.0, static_cast<double>(columns_ - 1));
        row = std::clamp(row, 0.0, static_cast<double>(rows_ - 1));
    }
    // Equal edges give NaN or infinity.
    if (!std::isfinite(column) || !std::isfinite(row) || column < 0.0 || column >= columns_ || row < 0.0 || row >= rows_) {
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

    const auto overPrecision = columns_ > kMaxShaderCellsPerDimension || rows_ > kMaxShaderCellsPerDimension;
    if (overPrecision && !overPrecision_) {
        qCWarning(lcQAccelPlot) << "HeatmapSeries has" << columns_ << "x" << rows_ << "cells; grids of more than" << kMaxShaderCellsPerDimension
                                << "columns or rows are not drawn.";
    }
    overPrecision_ = overPrecision;
    if (overPrecision) {
        return false;
    }

    const auto floatsPerCell = values_.floatsPerValue();
    const auto capacity = std::min(Internal::dataTextureItemCapacity(Internal::maxTextureSize(window), floatsPerCell), qint64{std::numeric_limits<int>::max()});
    updateRenderCapacity(static_cast<int>(capacity), cellCount(), CapacityOverflow::DropsAll);
    return !overRenderCapacity_;
}

void HeatmapSeries::updateMaterial(HeatmapMaterial& material, QQuickWindow* window, const bool newNode)
{
    if (uploadedRevision_ != valuesRevision_ || newNode) {
        if (const auto* doubles = values_.doubles()) {
            const auto split = Internal::splitPrecisionValues(doubles, static_cast<std::size_t>(cellCount()));
            material.values.upload(window, split.data(), static_cast<int>(split.size()));
        } else {
            material.values.upload(window, values_.floats(), cellCount());
        }
        uploadedRevision_ = valuesRevision_;
    }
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
    material.splitValues = values_.isDouble();
    material.valueMin = Internal::splitPrecisionUniform(dataValueMin());
    material.valueMax = Internal::splitPrecisionUniform(dataValueMax());
    material.valueLogScale = colormap()->logScale() ? 1.0f : 0.0f;
    material.extremes = Internal::colormapExtremeSettings(colormap());
    material.columns = columns_;
    material.rows = rows_;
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
