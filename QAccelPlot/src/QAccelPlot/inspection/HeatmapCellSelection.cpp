//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"

#include "QAccelPlot/PlotDragRect.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/internal/GestureDistances.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QLineF>
#include <QVariantMap>

#include <algorithm>
#include <utility>

namespace QAccelPlot {

HeatmapCellSelection::HeatmapCellSelection(QObject* parent)
    : QObject(parent)
    , fillColor_(ColorPalette::dark().selectionFill)
{
    connect(border_, &Border::colorChanged, this, &HeatmapCellSelection::updateSeriesStyle);
    connect(border_, &Border::widthChanged, this, &HeatmapCellSelection::updateSeriesStyle);
}

HeatmapCellSelection::~HeatmapCellSelection()
{
    detachSeries();
}

HeatmapSeries* HeatmapCellSelection::series() const
{
    return series_;
}

void HeatmapCellSelection::setSeries(HeatmapSeries* series)
{
    if (series_ == series) {
        return;
    }
    if (series && series->cellSelection_) {
        qCWarning(lcQAccelPlot) << "HeatmapCellSelection: the series already has a selection; this one is not attached.";
        return;
    }
    cancelGesture();
    detachSeries();
    series_ = series;
    if (series_) {
        series_->cellSelection_ = this;
        updateSeriesStyle();
        connect(series_, &QQuickItem::parentChanged, this, &HeatmapCellSelection::reconnectPlot);
    }
    reconnectPlot();
    emit seriesChanged();
    clearSelection();
    // The previous series no longer does, when it was replaced while emitting its signals.
    emitPendingChanges();
}

bool HeatmapCellSelection::enabled() const
{
    return enabled_;
}

void HeatmapCellSelection::setEnabled(const bool enabled)
{
    if (enabled_ == enabled) {
        return;
    }
    enabled_ = enabled;
    if (!enabled) {
        cancelGesture();
    }
    emit enabledChanged();
}

Qt::MouseButton HeatmapCellSelection::button() const
{
    return button_;
}

void HeatmapCellSelection::setButton(const Qt::MouseButton button)
{
    if (button_ == button) {
        return;
    }
    cancelGesture();
    button_ = button;
    emit buttonChanged();
}

Qt::KeyboardModifiers HeatmapCellSelection::toggleModifiers() const
{
    return toggleModifiers_;
}

void HeatmapCellSelection::setToggleModifiers(const Qt::KeyboardModifiers modifiers)
{
    if (toggleModifiers_ == modifiers) {
        return;
    }
    toggleModifiers_ = modifiers;
    emit toggleModifiersChanged();
}

Qt::KeyboardModifiers HeatmapCellSelection::dragModifiers() const
{
    return dragModifiers_;
}

void HeatmapCellSelection::setDragModifiers(const Qt::KeyboardModifiers modifiers)
{
    if (dragModifiers_ == modifiers) {
        return;
    }
    dragModifiers_ = modifiers;
    emit dragModifiersChanged();
}

bool HeatmapCellSelection::selecting() const
{
    return gesture_ == Gesture::Drag;
}

int HeatmapCellSelection::count() const
{
    return count_;
}

QVariantList HeatmapCellSelection::selectedCells() const
{
    auto cells = QVariantList{};
    const auto columns = this->columns();
    if (columns <= 0) {
        return cells;
    }
    cells.reserve(count_);
    for (auto index = std::size_t{0}; index < mask_.size(); ++index) {
        if (mask_[index] != 0) {
            const auto cell = static_cast<int>(index);
            cells.append(QVariantMap{{QStringLiteral("row"), cell / columns}, {QStringLiteral("column"), cell % columns}});
        }
    }
    return cells;
}

QColor HeatmapCellSelection::fillColor() const
{
    return fillColor_.value();
}

void HeatmapCellSelection::setFillColor(const QColor& color)
{
    if (!color.isValid()) {
        resetFillColor();
        return;
    }
    if (fillColor_.set(color)) {
        updateSeriesStyle();
        emit fillColorChanged();
    }
}

void HeatmapCellSelection::resetFillColor()
{
    if (fillColor_.reset()) {
        updateSeriesStyle();
        emit fillColorChanged();
    }
}

Border* HeatmapCellSelection::border() const
{
    return border_;
}

QColor HeatmapCellSelection::unselectedFillColor() const
{
    return unselectedFillColor_.value();
}

void HeatmapCellSelection::setUnselectedFillColor(const QColor& color)
{
    if (!color.isValid()) {
        resetUnselectedFillColor();
        return;
    }
    if (unselectedFillColor_.set(color)) {
        updateSeriesStyle();
        emit unselectedFillColorChanged();
    }
}

void HeatmapCellSelection::resetUnselectedFillColor()
{
    if (unselectedFillColor_.reset()) {
        updateSeriesStyle();
        emit unselectedFillColorChanged();
    }
}

const std::vector<std::uint8_t>& HeatmapCellSelection::mask() const
{
    return mask_;
}

void HeatmapCellSelection::setMask(std::vector<std::uint8_t> mask)
{
    if (!mask.empty() && mask.size() != cellCount()) {
        qCWarning(lcQAccelPlot) << "HeatmapCellSelection received a mask of" << mask.size() << "bytes for" << columns() << "x" << rows() << "cells";
        return;
    }
    for (auto& cell : mask) {
        cell = cell != 0 ? 1 : 0;
    }
    const auto count = static_cast<int>(std::count(mask.cbegin(), mask.cend(), std::uint8_t{1}));
    if (count == 0) {
        mask.clear();
    }
    if (mask == mask_) {
        return;
    }
    mask_ = std::move(mask);
    count_ = count;
    finishChange();
}

bool HeatmapCellSelection::isSelected(const int row, const int column) const
{
    const auto index = cellIndex(row, column);
    return index >= 0 && !mask_.empty() && mask_[static_cast<std::size_t>(index)] != 0;
}

void HeatmapCellSelection::select(const int row, const int column)
{
    if (setCell(cellIndex(row, column), true)) {
        finishChange();
    }
}

void HeatmapCellSelection::deselect(const int row, const int column)
{
    if (setCell(cellIndex(row, column), false)) {
        finishChange();
    }
}

void HeatmapCellSelection::selectBlock(const int row0, const int column0, const int row1, const int column1)
{
    if (rows() <= 0 || columns() <= 0) {
        return;
    }
    const auto clampRow = [this](const int row) { return std::clamp(row, 0, rows() - 1); };
    const auto clampColumn = [this](const int column) { return std::clamp(column, 0, columns() - 1); };
    const auto firstRow = clampRow(std::min(row0, row1));
    const auto lastRow = clampRow(std::max(row0, row1));
    const auto firstColumn = clampColumn(std::min(column0, column1));
    const auto lastColumn = clampColumn(std::max(column0, column1));
    auto changed = false;
    for (auto row = firstRow; row <= lastRow; ++row) {
        for (auto column = firstColumn; column <= lastColumn; ++column) {
            changed = setCell(cellIndex(row, column), true) || changed;
        }
    }
    if (changed) {
        finishChange();
    }
}

void HeatmapCellSelection::clearSelection()
{
    if (count_ == 0) {
        return;
    }
    mask_.clear();
    count_ = 0;
    finishChange();
}

int HeatmapCellSelection::columns() const
{
    return series_ ? series_->columns() : 0;
}

int HeatmapCellSelection::rows() const
{
    return series_ ? series_->rows() : 0;
}

std::size_t HeatmapCellSelection::cellCount() const
{
    return static_cast<std::size_t>(rows()) * static_cast<std::size_t>(columns());
}

int HeatmapCellSelection::cellIndex(const int row, const int column) const
{
    if (row < 0 || row >= rows() || column < 0 || column >= columns()) {
        return -1;
    }
    return row * columns() + column;
}

bool HeatmapCellSelection::setCell(const int index, const bool selected)
{
    if (index < 0 || (!selected && mask_.empty())) {
        return false;
    }
    if (mask_.empty()) {
        mask_.assign(cellCount(), 0);
    }
    auto& cell = mask_[static_cast<std::size_t>(index)];
    const auto value = std::uint8_t{selected ? std::uint8_t{1} : std::uint8_t{0}};
    if (cell == value) {
        return false;
    }
    cell = value;
    count_ += selected ? 1 : -1;
    if (count_ == 0) {
        mask_.clear();
    }
    return true;
}

void HeatmapCellSelection::finishChange()
{
    updateSeriesMask();
    selectionChangePending_ = false;
    emit selectionChanged();
}

void HeatmapCellSelection::detachSeries()
{
    if (series_) {
        disconnect(series_, &QQuickItem::parentChanged, this, &HeatmapCellSelection::reconnectPlot);
        series_->cellSelection_ = nullptr;
        series_->setDrawnSelection({});
    }
}

void HeatmapCellSelection::followCells(const Cell& firstKept, const int previousRows, const int previousColumns)
{
    if (mask_.empty() && gesture_ != Gesture::Drag) {
        return;
    }
    const auto [droppedRows, droppedColumns] = firstKept;
    if (!mask_.empty()) {
        auto moved = std::vector<std::uint8_t>(cellCount(), 0);
        for (auto row = droppedRows; row < previousRows; ++row) {
            const auto rowStart = mask_.cbegin() + static_cast<std::ptrdiff_t>(row) * previousColumns;
            std::copy(rowStart + droppedColumns, rowStart + previousColumns, moved.begin() + cellIndex(row - droppedRows, 0));
        }
        mask_ = std::move(moved);
        count_ = static_cast<int>(std::count(mask_.cbegin(), mask_.cend(), std::uint8_t{1}));
        if (count_ == 0) {
            mask_.clear();
        }
        // Without dropped cells, the selected ones keep their rows and columns.
        selectionChangePending_ = selectionChangePending_ || droppedRows > 0 || droppedColumns > 0;
    }
    if (gesture_ == Gesture::Drag) {
        dragAnchor_ = {dragAnchor_.first - droppedRows, dragAnchor_.second - droppedColumns};
        dragCell_ = {std::max(dragCell_.first - droppedRows, 0), std::max(dragCell_.second - droppedColumns, 0)};
        if (dragAnchor_.first >= 0 && dragAnchor_.second >= 0) {
            updatePreview();
            return;
        }
        selectingChangePending_ = endGesture();
    }
    updateSeriesMask();
}

void HeatmapCellSelection::discardCells()
{
    const auto dragging = endGesture();
    if (!dragging && count_ == 0) {
        return;
    }
    selectingChangePending_ = selectingChangePending_ || dragging;
    selectionChangePending_ = selectionChangePending_ || count_ > 0;
    mask_.clear();
    count_ = 0;
    updateSeriesMask();
}

void HeatmapCellSelection::emitPendingChanges()
{
    if (std::exchange(selectingChangePending_, false)) {
        emit selectingChanged();
    }
    if (std::exchange(selectionChangePending_, false)) {
        emit selectionChanged();
    }
}

void HeatmapCellSelection::updateSeriesStyle()
{
    if (series_) {
        series_->setSelectionStyle({fillColor_.value(), unselectedFillColor_.value(), border_->color(), border_->width()});
    }
}

void HeatmapCellSelection::updateSeriesMask()
{
    if (series_) {
        series_->setDrawnSelection(gesture_ == Gesture::Drag ? preview_ : mask_);
    }
}

void HeatmapCellSelection::reconnectPlot()
{
    cancelGesture();
    if (plot_) {
        disconnect(plot_, &PlotView::mousePressed, this, &HeatmapCellSelection::press);
        disconnect(plot_, &PlotView::mouseMoved, this, &HeatmapCellSelection::move);
        disconnect(plot_, &PlotView::mouseReleased, this, &HeatmapCellSelection::release);
        disconnect(plot_, &PlotView::pointerGrabLost, this, &HeatmapCellSelection::cancelGesture);
    }
    plot_ = series_ ? qobject_cast<PlotView*>(series_->parentItem()) : nullptr;
    if (!plot_) {
        return;
    }
    connect(plot_, &PlotView::mousePressed, this, &HeatmapCellSelection::press);
    connect(plot_, &PlotView::mouseMoved, this, &HeatmapCellSelection::move);
    connect(plot_, &PlotView::mouseReleased, this, &HeatmapCellSelection::release);
    connect(plot_, &PlotView::pointerGrabLost, this, &HeatmapCellSelection::cancelGesture);
}

void HeatmapCellSelection::press(PlotMouseEvent* event)
{
    cancelGesture();
    if (event->isAccepted() || !enabled_ || !plot_ || event->button() != button_ || !plot_->isInsidePlotArea(event->x(), event->y())) {
        return;
    }
    const auto modifiers = event->modifiers();
    const auto replacingDrag = PlotDragRect::modifiersMatch(modifiers, dragModifiers_);
    if (replacingDrag || PlotDragRect::modifiersMatch(modifiers, dragModifiers_ | toggleModifiers_)) {
        const auto cell = cellAt(*event, true);
        if (!cell) {
            return;
        }
        gesture_ = Gesture::Drag;
        dragAnchor_ = *cell;
        dragAdds_ = !replacingDrag;
        preview_.clear();
        dragTo(event);
        event->accept();
        emit selectingChanged();
        return;
    }
    if (PlotDragRect::modifiersMatch(modifiers, toggleModifiers_)) {
        gesture_ = Gesture::Toggle;
    } else if (PlotDragRect::modifiersMatch(modifiers, Qt::NoModifier)) {
        gesture_ = Gesture::Click;
    } else {
        return;
    }
    pressPosition_ = {event->x(), event->y()};
    // The plot handles only left presses and ignores the others, which would leave the release undelivered.
    if (button_ != Qt::LeftButton) {
        event->accept();
    }
}

void HeatmapCellSelection::move(PlotMouseEvent* event)
{
    if (gesture_ == Gesture::Drag) {
        dragTo(event);
        event->accept();
    } else if (gesture_ != Gesture::None && QLineF{pressPosition_, {event->x(), event->y()}}.length() > Internal::kCellClickDistance) {
        // Left to panning or rectangle zoom.
        gesture_ = Gesture::None;
    }
}

void HeatmapCellSelection::release(PlotMouseEvent* event)
{
    if (gesture_ == Gesture::None || event->button() != button_) {
        return;
    }
    if (gesture_ != Gesture::Drag) {
        if (!event->isAccepted() && QLineF{pressPosition_, {event->x(), event->y()}}.length() <= Internal::kCellClickDistance) {
            click(event);
        }
        gesture_ = Gesture::None;
        return;
    }
    dragTo(event);
    event->accept();
    auto mask = std::move(preview_);
    preview_.clear();
    gesture_ = Gesture::None;
    // Draws the selection even when the preview equals it.
    updateSeriesMask();
    setMask(std::move(mask));
    emit selectingChanged();
}

void HeatmapCellSelection::click(PlotMouseEvent* event)
{
    const auto cell = cellAt(*event, false);
    if (gesture_ == Gesture::Toggle) {
        if (cell) {
            // Accepting it keeps rectangle zoom from zooming into the click.
            event->accept();
            if (isSelected(cell->first, cell->second)) {
                deselect(cell->first, cell->second);
            } else {
                select(cell->first, cell->second);
            }
        }
        return;
    }
    if (!cell || (count_ == 1 && isSelected(cell->first, cell->second))) {
        clearSelection();
        return;
    }
    auto mask = std::vector<std::uint8_t>(cellCount(), 0);
    mask[static_cast<std::size_t>(cellIndex(cell->first, cell->second))] = 1;
    setMask(std::move(mask));
}

void HeatmapCellSelection::dragTo(PlotMouseEvent* event)
{
    const auto cell = cellAt(*event, true);
    if (!cell || (!preview_.empty() && *cell == dragCell_)) {
        return;
    }
    dragCell_ = *cell;
    updatePreview();
}

void HeatmapCellSelection::updatePreview()
{
    if (dragAdds_ && !mask_.empty()) {
        preview_ = mask_;
    } else {
        preview_.assign(cellCount(), 0);
    }
    const auto [firstRow, lastRow] = std::minmax(dragAnchor_.first, dragCell_.first);
    const auto [firstColumn, lastColumn] = std::minmax(dragAnchor_.second, dragCell_.second);
    for (auto row = firstRow; row <= lastRow; ++row) {
        const auto rowStart = preview_.begin() + cellIndex(row, 0);
        std::fill(rowStart + firstColumn, rowStart + lastColumn + 1, std::uint8_t{1});
    }
    updateSeriesMask();
}

bool HeatmapCellSelection::endGesture()
{
    preview_.clear();
    return std::exchange(gesture_, Gesture::None) == Gesture::Drag;
}

void HeatmapCellSelection::cancelGesture()
{
    if (!endGesture()) {
        return;
    }
    updateSeriesMask();
    emit selectingChanged();
}

std::optional<HeatmapCellSelection::Cell> HeatmapCellSelection::cellAt(const PlotMouseEvent& event, const bool clampToGrid) const
{
    if (!series_ || !plot_) {
        return std::nullopt;
    }
    return series_->cellAt(series_->mapFromItem(plot_, QPointF{event.x(), event.y()}), clampToGrid);
}

} // namespace QAccelPlot
