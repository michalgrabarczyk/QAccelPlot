//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"

#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QVariantMap>

#include <algorithm>
#include <utility>

namespace QAccelPlot {

HeatmapCellSelection::HeatmapCellSelection(QObject* parent)
    : QObject(parent)
    , fillColor_(ColorPalette::dark().selectionFill)
{
    connect(border_, &Border::colorChanged, this, &HeatmapCellSelection::updateSeries);
    connect(border_, &Border::widthChanged, this, &HeatmapCellSelection::updateSeries);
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
    detachSeries();
    series_ = series;
    if (series_) {
        series_->cellSelection_ = this;
        series_->cellSelectionChanged();
        // Cell indexes are meaningless in another shape.
        connections_.push_back(connect(series_, &HeatmapSeries::columnsChanged, this, &HeatmapCellSelection::clearSelection));
        connections_.push_back(connect(series_, &HeatmapSeries::rowsChanged, this, &HeatmapCellSelection::clearSelection));
        connections_.push_back(connect(series_, &QObject::destroyed, this, [this] {
            series_ = nullptr;
            emit seriesChanged();
            clearSelection();
        }));
    }
    emit seriesChanged();
    clearSelection();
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
        updateSeries();
        emit fillColorChanged();
    }
}

void HeatmapCellSelection::resetFillColor()
{
    if (fillColor_.reset()) {
        updateSeries();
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
        updateSeries();
        emit unselectedFillColorChanged();
    }
}

void HeatmapCellSelection::resetUnselectedFillColor()
{
    if (unselectedFillColor_.reset()) {
        updateSeries();
        emit unselectedFillColorChanged();
    }
}

const std::vector<std::uint8_t>& HeatmapCellSelection::mask() const
{
    return mask_;
}

void HeatmapCellSelection::setMask(std::vector<std::uint8_t> mask)
{
    if (!mask.empty() && mask.size() != static_cast<std::size_t>(rows()) * static_cast<std::size_t>(columns())) {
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
        mask_.assign(static_cast<std::size_t>(rows()) * static_cast<std::size_t>(columns()), 0);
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
    if (series_) {
        series_->cellSelectionChanged();
    }
    emit selectionChanged();
}

void HeatmapCellSelection::detachSeries()
{
    for (const auto& connection : std::as_const(connections_)) {
        disconnect(connection);
    }
    connections_.clear();
    if (series_) {
        series_->cellSelection_ = nullptr;
        series_->cellSelectionChanged();
    }
}

void HeatmapCellSelection::updateSeries()
{
    if (series_) {
        series_->update();
    }
}

} // namespace QAccelPlot
