//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/HeatmapCells.hpp"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <utility>

namespace QAccelPlot::Internal {

namespace {

std::size_t cellCount(const int strips, const int stripSize)
{
    return static_cast<std::size_t>(strips) * static_cast<std::size_t>(stripSize);
}

// Returns the values of strips of stripSize cells rearranged so that the cells of equal position in their strip are contiguous.
template <typename T> std::vector<T> transposed(const T* values, const int strips, const int stripSize)
{
    auto result = std::vector<T>(cellCount(strips, stripSize));
    auto* target = result.data();
    for (auto cell = 0; cell < stripSize; ++cell) {
        const auto* source = values + cell;
        for (auto strip = 0; strip < strips; ++strip) {
            *target++ = source[cellCount(strip, stripSize)];
        }
    }
    return result;
}

} // namespace

void HeatmapCells::assign(std::vector<float>&& values, const int columns)
{
    values_.assign(std::move(values));
    splitIntoRows(columns);
}

void HeatmapCells::assign(std::vector<double>&& values, const int columns)
{
    values_.assign(std::move(values));
    splitIntoRows(columns);
}

void HeatmapCells::setColumns(const int columns)
{
    setOrder(Qt::Vertical);
    splitIntoRows(columns);
}

template <typename T> int HeatmapCells::append(const std::vector<T>& values, const int count, const Qt::Orientation direction, const int capacity)
{
    if (stripCount_ == 0 || stripSize_ == 0) {
        values_.assign(std::vector<T>{});
        order_ = direction;
        stripSize_ = static_cast<int>(values.size() / static_cast<std::size_t>(count));
        stripCount_ = 0;
        ++revision_;
    } else {
        setOrder(direction);
        // Values of an incomplete last row are in the way of the new ones.
        values_.truncate(cellCount(stripCount_, stripSize_));
    }

    const auto wasDouble = values_.isDouble();
    const auto limit = capacity > 0 ? capacity : std::numeric_limits<int>::max();
    const auto added = std::min(count, limit);
    const auto skipped = count - added;
    const auto dropped = std::max(stripCount_ - (limit - added), 0);
    values_.dropFront(cellCount(dropped, stripSize_));
    values_.append(values.data() + cellCount(skipped, stripSize_), cellCount(added, stripSize_));
    stripCount_ += added - dropped;
    firstStrip_ += qint64{dropped} + skipped;
    if (values_.isDouble() != wasDouble) {
        ++revision_;
    }
    return dropped;
}

template int HeatmapCells::append(const std::vector<float>& values, int count, Qt::Orientation direction, int capacity);
template int HeatmapCells::append(const std::vector<double>& values, int count, Qt::Orientation direction, int capacity);

void HeatmapCells::dropOldest(const int count, const Qt::Orientation direction)
{
    setOrder(direction);
    values_.dropFront(cellCount(count, stripSize_));
    stripCount_ -= count;
    firstStrip_ += count;
    ++revision_;
}

int HeatmapCells::columns() const noexcept
{
    return order_ == Qt::Vertical ? stripSize_ : stripCount_;
}

int HeatmapCells::rows() const noexcept
{
    return order_ == Qt::Vertical ? stripCount_ : stripSize_;
}

int HeatmapCells::count() const noexcept
{
    return stripCount_ * stripSize_;
}

int HeatmapCells::countAlong(const Qt::Orientation direction) const noexcept
{
    if (count() == 0) {
        return 0;
    }
    return direction == Qt::Vertical ? rows() : columns();
}

double HeatmapCells::at(const int row, const int column) const noexcept
{
    return order_ == Qt::Vertical ? values_.at(cellCount(row, stripSize_) + static_cast<std::size_t>(column))
                                  : values_.at(cellCount(column, stripSize_) + static_cast<std::size_t>(row));
}

const CellValues& HeatmapCells::values() const noexcept
{
    return values_;
}

Qt::Orientation HeatmapCells::order() const noexcept
{
    return order_;
}

int HeatmapCells::stripCount() const noexcept
{
    return stripCount_;
}

int HeatmapCells::stripSize() const noexcept
{
    return stripSize_;
}

qint64 HeatmapCells::firstStrip() const noexcept
{
    return firstStrip_;
}

std::uint64_t HeatmapCells::revision() const noexcept
{
    return revision_;
}

void HeatmapCells::setOrder(const Qt::Orientation direction)
{
    if (order_ == direction) {
        return;
    }
    if (values_.isDouble()) {
        values_.assign(transposed(values_.doubles(), stripCount_, stripSize_));
    } else {
        values_.assign(transposed(values_.floats(), stripCount_, stripSize_));
    }
    order_ = direction;
    std::swap(stripCount_, stripSize_);
    ++revision_;
}

void HeatmapCells::splitIntoRows(const int columns)
{
    order_ = Qt::Vertical;
    stripSize_ = columns;
    stripCount_ = columns > 0 ? static_cast<int>(values_.size() / static_cast<std::size_t>(columns)) : 0;
    ++revision_;
}

} // namespace QAccelPlot::Internal
