//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/DataPointStore.hpp"

#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/internal/SplitPrecision.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <utility>

namespace QAccelPlot {

namespace {

constexpr auto kMaxColumns = 8;

// True when a range from the unchecked pass is empty, or its min and max are valid coordinates.
bool fastRangeUsable(const RangeAccumulator& accumulator, const bool logScale)
{
    const auto range = accumulator.range();
    return !range || (isValidCoordinate(range->min, logScale) && isValidCoordinate(range->max, logScale));
}

// The first pass is a branch-free min/max scan in the buffer's own type. It is exact whenever every
// coordinate is valid, and NaN never wins a `value < min ? value : min` comparison, so NaN is
// ignored as required. +/-Inf and non-positive log-scale values show up in the resulting range,
// which sends the caller to the validity-checked scan.
template <typename T>
void scanUnchecked(const T* data, const int stride, const int first, const int last, const int columnCount, std::array<RangeAccumulator, kMaxColumns>& columns)
{
    auto mins = std::array<T, kMaxColumns>{};
    auto maxs = std::array<T, kMaxColumns>{};
    mins.fill(std::numeric_limits<T>::max());
    maxs.fill(std::numeric_limits<T>::lowest());
    const auto* end = data + static_cast<std::size_t>(last) * static_cast<std::size_t>(stride);
    for (const auto* point = data + static_cast<std::size_t>(first) * static_cast<std::size_t>(stride); point != end; point += stride) {
        for (auto column = 0; column < columnCount; ++column) {
            const auto value = point[column];
            mins[column] = value < mins[column] ? value : mins[column];
            maxs[column] = value > maxs[column] ? value : maxs[column];
        }
    }
    // Without data points, or with only NaN in a column, its minimum stays above its maximum.
    for (auto column = 0; column < columnCount; ++column) {
        if (mins[column] <= maxs[column]) {
            columns[column].include(static_cast<double>(mins[column]));
            columns[column].include(static_cast<double>(maxs[column]));
        }
    }
}

// Ranges of data points [first, last) of data, whose data points have layout; last of -1 means the end.
DataPointStore::Ranges scanRanges(
    const DataPointStore::View& data, const DataPointStore::Layout& layout, const bool logScaleX, const bool logScaleY, const int first, const int last)
{
    using RangeRule = DataPointStore::RangeRule;
    const auto begin = std::clamp(first, 0, data.count);
    const auto end = last < 0 ? data.count : std::clamp(last, begin, data.count);
    const auto columns = static_cast<int>(layout.columns.size());
    const auto isX = [&](const int column) { return layout.columns[static_cast<std::size_t>(column)] == DataPointStore::Dimension::X; };
    const auto logScaleOf = [&](const int column) { return isX(column) ? logScaleX : logScaleY; };

    auto columnRanges = std::array<RangeAccumulator, kMaxColumns>{};
    auto checked = true;
    if (layout.rangeRule == RangeRule::EachCoordinate) {
        if (data.doubles) {
            scanUnchecked(data.doubles, data.stride, begin, end, columns, columnRanges);
        } else {
            scanUnchecked(data.floats, data.stride, begin, end, columns, columnRanges);
        }
        checked = false;
        for (auto column = 0; column < columns; ++column) {
            if (!fastRangeUsable(columnRanges[column], logScaleOf(column))) {
                checked = true;
                break;
            }
        }
    }

    if (checked) {
        columnRanges.fill(RangeAccumulator{});
        for (auto i = begin; i < end; ++i) {
            auto hasNaN = false;
            auto allValid = true;
            for (auto column = 0; column < columns; ++column) {
                const auto value = data.value(i, column);
                hasNaN = hasNaN || std::isnan(value);
                allValid = allValid && isValidCoordinate(value, logScaleOf(column));
            }
            if ((layout.rangeRule == RangeRule::WholeDataPoint && !allValid) || (layout.rangeRule == RangeRule::SkipOnNaN && hasNaN)) {
                continue;
            }
            for (auto column = 0; column < columns; ++column) {
                const auto value = data.value(i, column);
                if (isValidCoordinate(value, logScaleOf(column))) {
                    columnRanges[column].include(value);
                }
            }
        }
    }

    auto x = RangeAccumulator{};
    auto y = RangeAccumulator{};
    for (auto column = 0; column < columns; ++column) {
        (isX(column) ? x : y).include(columnRanges[column].range());
    }
    return DataPointStore::Ranges{x.range(), y.range()};
}

} // namespace

double DataPointStore::View::value(const int index, const int column) const noexcept
{
    // An empty vector may have no buffer, so a view of no data points can have neither pointer.
    return Internal::NumberView{doubles, floats, stride}.at(index, column);
}

DataPointStore::DataPointStore(Layout layout)
    : layout_(std::move(layout))
{
    Q_ASSERT(!layout_.columns.empty() && layout_.columns.size() <= kMaxColumns);
}

const DataPointStore::Layout& DataPointStore::layout() const noexcept
{
    return layout_;
}

void DataPointStore::setLayout(Layout layout)
{
    Q_ASSERT(!layout.columns.empty() && layout.columns.size() <= kMaxColumns);
    layout_ = std::move(layout);
    clear();
}

void DataPointStore::remapColumns(std::vector<Dimension> columns)
{
    Q_ASSERT(columns.size() == layout_.columns.size());
    layout_.columns = std::move(columns);
    blockRanges_.clear();
    compacted_.valid = false;
    invalidateRender();
}

int DataPointStore::columnCount() const noexcept
{
    return static_cast<int>(layout_.columns.size());
}

int DataPointStore::dataPointStride() const noexcept
{
    return columnCount() + (hasAttributes_ ? layout_.attributeCount : 0);
}

void DataPointStore::setCapacity(const int capacity)
{
    Q_ASSERT(capacity >= 0);
    capacity_ = capacity;
    dropExcess();
    renderData_ = {};
    compacted_.valid = false;
    invalidateRender();
}

int DataPointStore::capacity() const noexcept
{
    return capacity_;
}

int DataPointStore::keptCount(const int count) const noexcept
{
    return capacity_ > 0 ? std::min(count, capacity_) : count;
}

int DataPointStore::droppedByAppending(const int count) const noexcept
{
    return capacity_ > 0 ? static_cast<int>(std::clamp(qint64{count_} + count - capacity_, qint64{0}, qint64{count_})) : 0;
}

void DataPointStore::setDouble(std::vector<double>&& coordinates, const int count, std::vector<double>&& attributes)
{
    Q_ASSERT(coordinates.size() == static_cast<std::size_t>(count) * static_cast<std::size_t>(columnCount()));
    Q_ASSERT(attributes.empty() || attributes.size() == static_cast<std::size_t>(count) * static_cast<std::size_t>(layout_.attributeCount));
    doubles_.assign(std::move(coordinates));
    attributes_ = std::move(attributes);
    floats_.clear();
    count_ = count;
    isDouble_ = true;
    hasAttributes_ = !attributes_.empty() && layout_.attributeCount > 0;
    categories_.clear();
    dropExcess();
    dataPointsChanged();
}

void DataPointStore::assignDouble(const double* coordinates, const int count)
{
    const auto kept = keptCount(count);
    const auto size = static_cast<std::size_t>(kept) * static_cast<std::size_t>(columnCount());
    doubles_.resetSize(size);
    if (size > 0) {
        std::memcpy(doubles_.data(), coordinates + static_cast<std::size_t>(count - kept) * static_cast<std::size_t>(columnCount()), size * sizeof(double));
    }
    attributes_.clear();
    floats_.clear();
    count_ = kept;
    isDouble_ = true;
    hasAttributes_ = false;
    categories_.clear();
    dataPointsChanged();
}

void DataPointStore::setFloat(std::vector<float>&& coordinates, const int count, std::vector<float>&& attributes)
{
    Q_ASSERT(coordinates.size() == static_cast<std::size_t>(count) * static_cast<std::size_t>(columnCount()));
    Q_ASSERT(attributes.empty() || attributes.size() == static_cast<std::size_t>(count) * static_cast<std::size_t>(layout_.attributeCount));
    count_ = count;
    storeFloatCoordinates(std::move(coordinates), std::move(attributes));
    categories_.clear();
    dropExcess();
    dataPointsChanged();
}

void DataPointStore::assignFloat(const float* coordinates, const int count)
{
    const auto kept = keptCount(count);
    const auto size = static_cast<std::size_t>(kept) * static_cast<std::size_t>(columnCount());
    floats_.resetSize(size);
    if (size > 0) {
        std::memcpy(floats_.data(), coordinates + static_cast<std::size_t>(count - kept) * static_cast<std::size_t>(columnCount()), size * sizeof(float));
    }
    doubles_.clear();
    attributes_.clear();
    count_ = kept;
    isDouble_ = false;
    hasAttributes_ = false;
    categories_.clear();
    dataPointsChanged();
}

void DataPointStore::setAttributes(std::vector<double>&& attributes)
{
    Q_ASSERT(attributes.empty() || attributes.size() == static_cast<std::size_t>(count_) * static_cast<std::size_t>(layout_.attributeCount));
    if (!isDouble_ && attributes.empty()) {
        // Float data keeps its attributes interleaved, so the coordinates are moved out and back in.
        const auto columns = static_cast<std::size_t>(columnCount());
        const auto stride = static_cast<std::size_t>(dataPointStride());
        auto coordinates = std::vector<float>(static_cast<std::size_t>(count_) * columns);
        for (auto i = std::size_t{0}; i < static_cast<std::size_t>(count_); ++i) {
            std::copy_n(floats_.data() + i * stride, columns, coordinates.data() + i * columns);
        }
        storeFloatCoordinates(std::move(coordinates), {});
        dataPointsChanged();
        return;
    }
    promoteToDouble();
    attributes_ = std::move(attributes);
    hasAttributes_ = !attributes_.empty() && layout_.attributeCount > 0;
    dataPointsChanged();
}

void DataPointStore::setCategories(std::vector<int>&& categories, std::vector<bool>&& uncategorized)
{
    Q_ASSERT(categories.empty() || categories.size() == static_cast<std::size_t>(count_));
    Q_ASSERT(uncategorized.empty() || uncategorized.size() == categories.size());
    categories_ = std::move(categories);
    uncategorized_ = std::move(uncategorized);
}

void DataPointStore::setCategory(const int index, const int category)
{
    Q_ASSERT(index >= 0 && index < count_);
    if (categories_.empty()) {
        categories_.assign(static_cast<std::size_t>(count_), -1);
        uncategorized_.assign(static_cast<std::size_t>(count_), true);
    }
    categories_[static_cast<std::size_t>(index)] = category;
    if (!uncategorized_.empty()) {
        uncategorized_[static_cast<std::size_t>(index)] = false;
    }
}

void DataPointStore::clearCategory(const int index)
{
    Q_ASSERT(index >= 0 && index < count_);
    if (categories_.empty()) {
        return;
    }
    if (uncategorized_.empty()) {
        uncategorized_.assign(static_cast<std::size_t>(count_), false);
    }
    categories_[static_cast<std::size_t>(index)] = -1;
    uncategorized_[static_cast<std::size_t>(index)] = true;
}

void DataPointStore::append(const double* coordinates, const int count)
{
    promoteToDouble();
    appendToDoubles(coordinates, count);
}

void DataPointStore::appendFloats(const float* coordinates, const int count)
{
    if (count_ == 0) {
        assignFloat(coordinates, count);
        return;
    }
    if (hasAttributes_) {
        // Float data interleaves its attributes with the coordinates.
        promoteToDouble();
    }
    if (isDouble_) {
        appendToDoubles(coordinates, count);
        return;
    }
    const auto kept = keptCount(count);
    const auto columns = static_cast<std::size_t>(columnCount());
    dropOldest(droppedByAppending(count));
    std::copy_n(coordinates + static_cast<std::size_t>(count - kept) * columns, static_cast<std::size_t>(kept) * columns,
        floats_.extend(static_cast<std::size_t>(kept) * columns));
    appendUnsetAttributes(kept);
    count_ += kept;
    compacted_.valid = false;
    if (hasDrawn_ || skipInvalid_) {
        invalidateRender();
        return;
    }
    ++renderRevision_;
}

void DataPointStore::replace(const int index, const double* coordinates)
{
    Q_ASSERT(index >= 0 && index < count_);
    promoteToDouble();
    const auto columns = static_cast<std::size_t>(columnCount());
    const auto first = static_cast<std::size_t>(index) * columns;
    std::copy_n(coordinates, columns, doubles_.data() + first);
    blockRanges_.changed(droppedCount_ + index);
    compacted_.valid = false;

    if (!renderDataWritableInPlace()) {
        invalidateRender();
        return;
    }
    for (auto column = std::size_t{0}; column < columns; ++column) {
        renderData_.data()[first + column] = renderCoordinate(static_cast<int>(column), coordinates[column]);
    }
    rebuiltRevision_ = ++renderRevision_;
}

void DataPointStore::promoteToDouble()
{
    if (isDouble_) {
        return;
    }
    const auto columns = static_cast<std::size_t>(columnCount());
    const auto stride = static_cast<std::size_t>(dataPointStride());
    doubles_.resetSize(static_cast<std::size_t>(count_) * columns);
    if (hasAttributes_) {
        attributes_.resize(static_cast<std::size_t>(count_) * static_cast<std::size_t>(layout_.attributeCount));
    }
    for (auto i = std::size_t{0}; i < static_cast<std::size_t>(count_); ++i) {
        const auto* point = floats_.data() + i * stride;
        std::copy_n(point, columns, doubles_.data() + i * columns);
        if (hasAttributes_) {
            std::copy_n(point + columns, layout_.attributeCount, attributes_.data() + i * static_cast<std::size_t>(layout_.attributeCount));
        }
    }
    floats_.clear();
    isDouble_ = true;
    dataPointsChanged();
}

void DataPointStore::clear()
{
    doubles_.clear();
    floats_.clear();
    attributes_.clear();
    categories_.clear();
    count_ = 0;
    isDouble_ = false;
    hasAttributes_ = false;
    dataPointsChanged();
}

int DataPointStore::count() const noexcept
{
    return count_;
}

bool DataPointStore::isDouble() const noexcept
{
    return isDouble_;
}

bool DataPointStore::hasAttributes() const noexcept
{
    return hasAttributes_;
}

bool DataPointStore::hasCategories() const noexcept
{
    return !categories_.empty();
}

DataPointStore::View DataPointStore::view() const noexcept
{
    if (isDouble_) {
        return View{doubles_.data(), nullptr, columnCount(), count_};
    }
    return View{nullptr, floats_.data(), dataPointStride(), count_};
}

double DataPointStore::value(const int index, const int column) const noexcept
{
    return view().value(index, column);
}

Internal::NumberView DataPointStore::attributes() const noexcept
{
    if (!hasAttributes_) {
        return {};
    }
    if (isDouble_) {
        return Internal::NumberView{attributes_.data(), nullptr, layout_.attributeCount};
    }
    return Internal::NumberView{nullptr, floats_.data() + columnCount(), dataPointStride()};
}

double DataPointStore::attribute(const int index, const int which) const noexcept
{
    if (!hasAttributes_ || index < 0 || index >= count_ || which < 0 || which >= layout_.attributeCount) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return attributes().at(index, which);
}

const std::vector<int>& DataPointStore::categories() const noexcept
{
    return categories_;
}

const std::vector<bool>& DataPointStore::uncategorized() const noexcept
{
    return uncategorized_;
}

std::optional<int> DataPointStore::category(const int index) const noexcept
{
    const auto position = static_cast<std::size_t>(index);
    if (position >= categories_.size() || (!uncategorized_.empty() && uncategorized_[position])) {
        return std::nullopt;
    }
    return categories_[position];
}

DataPointStore::Ranges DataPointStore::ranges(const bool logScaleX, const bool logScaleY, const int first, const int last) const
{
    if (first > 0 || last >= 0 || droppedCount_ == 0) {
        return scanRanges(view(), layout_, logScaleX, logScaleY, first, last);
    }
    if (blockLogScaleX_ != logScaleX || blockLogScaleY_ != logScaleY) {
        blockRanges_.clear();
        blockLogScaleX_ = logScaleX;
        blockLogScaleY_ = logScaleY;
    }
    return blockRanges_.ranges(droppedCount_, droppedCount_ + count_, [&](const qint64 firstNumber, const qint64 lastNumber) {
        return scanRanges(view(), layout_, logScaleX, logScaleY, static_cast<int>(firstNumber - droppedCount_), static_cast<int>(lastNumber - droppedCount_));
    });
}

DataPointStore::Ranges DataPointStore::renderedRanges(const bool logScaleX, const bool logScaleY, const int first, const int last) const
{
    return scanRanges(renderedView(), layout_, logScaleX, logScaleY, first, last);
}

std::vector<double> DataPointStore::setDrawn(std::vector<double>&& dataPoints, const int count)
{
    Q_ASSERT(dataPoints.size() == static_cast<std::size_t>(count) * static_cast<std::size_t>(dataPointStride()));
    auto previous = std::exchange(drawn_, std::move(dataPoints));
    drawnCount_ = count;
    hasDrawn_ = true;
    compacted_.valid = false;
    invalidateRender();
    return previous;
}

void DataPointStore::clearDrawn()
{
    if (!hasDrawn_) {
        return;
    }
    drawn_.clear();
    drawnCount_ = 0;
    hasDrawn_ = false;
    compacted_.valid = false;
    invalidateRender();
}

bool DataPointStore::hasDrawn() const noexcept
{
    return hasDrawn_;
}

DataPointStore::View DataPointStore::drawnView() const
{
    return sourceView();
}

DataPointStore::View DataPointStore::renderedView() const
{
    ensureCompacted();
    if (!compacted_.active) {
        return sourceView();
    }
    const auto source = sourceView();
    if (source.doubles) {
        return View{compacted_.doubles.data(), nullptr, source.stride, compacted_.count};
    }
    return View{nullptr, compacted_.floats.data(), source.stride, compacted_.count};
}

int DataPointStore::renderedCount(const int count) const
{
    ensureCompacted();
    const auto source = sourceView();
    const auto clamped = std::clamp(count, 0, source.count);
    if (!compacted_.active) {
        return clamped;
    }
    auto rendered = 0;
    for (auto i = 0; i < clamped; ++i) {
        rendered += dataPointValid(source, i) ? 1 : 0;
    }
    return rendered;
}

bool DataPointStore::rendered(const int index) const
{
    ensureCompacted();
    const auto source = sourceView();
    if (index < 0 || index >= source.count) {
        return false;
    }
    return !compacted_.active || dataPointValid(source, index);
}

void DataPointStore::setSkipInvalid(const bool skip)
{
    if (skipInvalid_ == skip) {
        return;
    }
    skipInvalid_ = skip;
    compacted_.valid = false;
    invalidateRender();
}

bool DataPointStore::skipInvalid() const noexcept
{
    return skipInvalid_;
}

void DataPointStore::setDimensionState(const Dimension dimension, const DimensionState& state)
{
    auto& current = dimension == Dimension::X ? x_ : y_;
    const auto scaleChanged = current.logScale != state.logScale;
    current = state;
    if (scaleChanged) {
        compacted_.valid = false;
        invalidateRender();
        return;
    }
    const auto& renderOrigin = dimension == Dimension::X ? originX_ : originY_;
    if (renderValid_ && usesOrigin() && !state.logScale && state.viewport && renderOriginTooFar(renderOrigin.value, *state.viewport)) {
        invalidateRender();
    }
}

const DataPointStore::DimensionState& DataPointStore::dimensionState(const Dimension dimension) const noexcept
{
    return dimension == Dimension::X ? x_ : y_;
}

const Internal::SlidingBuffer<float>& DataPointStore::renderData() const
{
    ensureCompacted();
    if (!usesOrigin()) {
        return compacted_.active ? compacted_.floats : floats_;
    }
    ensureRenderData();
    return renderData_;
}

int DataPointStore::renderStride() const noexcept
{
    return dataPointStride() + (splitsAttributes() ? layout_.attributeCount : 0);
}

bool DataPointStore::splitsAttributes() const noexcept
{
    return isDouble_ && hasAttributes_;
}

int DataPointStore::renderCount() const
{
    ensureCompacted();
    if (compacted_.active) {
        return compacted_.count;
    }
    return hasDrawn_ ? drawnCount_ : count_;
}

double DataPointStore::renderOrigin(const Dimension dimension) const
{
    if (!usesOrigin()) {
        return 0.0;
    }
    ensureCompacted();
    ensureRenderData();
    return originValue(dimension);
}

std::uint64_t DataPointStore::renderRevision() const noexcept
{
    return renderRevision_;
}

bool DataPointStore::onlyAppendedSince(const std::uint64_t revision) const noexcept
{
    return revision >= rebuiltRevision_;
}

qint64 DataPointStore::renderDroppedCount() const noexcept
{
    return droppedCount_ - renderFirstNumber_;
}

DataPointStore::View DataPointStore::sourceView() const noexcept
{
    if (hasDrawn_) {
        return View{drawn_.data(), nullptr, dataPointStride(), drawnCount_};
    }
    return view();
}

bool DataPointStore::usesOrigin() const noexcept
{
    return isDouble_ || hasDrawn_;
}

bool DataPointStore::dataPointValid(const View& view, const int index) const noexcept
{
    for (auto column = 0; column < columnCount(); ++column) {
        const auto logScale = layout_.columns[static_cast<std::size_t>(column)] == Dimension::X ? x_.logScale : y_.logScale;
        if (!isValidCoordinate(view.value(index, column), logScale)) {
            return false;
        }
    }
    return true;
}

DataPointStore::Origin& DataPointStore::origin(const Dimension dimension) const noexcept
{
    return dimension == Dimension::X ? originX_ : originY_;
}

double DataPointStore::originValue(const Dimension dimension) const noexcept
{
    return dimension == Dimension::X ? originX_.value : originY_.value;
}

bool DataPointStore::renderDataWritableInPlace() const noexcept
{
    return renderValid_ && !hasDrawn_ && !skipInvalid_ && !hasAttributes_ && originX_.settled && originY_.settled && renderLogScaleX_ == x_.logScale
        && renderLogScaleY_ == y_.logScale && renderData_.size() == static_cast<std::size_t>(count_) * static_cast<std::size_t>(columnCount());
}

float DataPointStore::renderCoordinate(const int column, const double value) const noexcept
{
    return static_cast<float>(value - originValue(layout_.columns[static_cast<std::size_t>(column)]));
}

void DataPointStore::storeFloatCoordinates(std::vector<float>&& coordinates, std::vector<float>&& attributes)
{
    doubles_.clear();
    attributes_.clear();
    isDouble_ = false;
    hasAttributes_ = !attributes.empty() && layout_.attributeCount > 0;
    if (!hasAttributes_) {
        floats_.assign(std::move(coordinates));
        return;
    }
    const auto columns = static_cast<std::size_t>(columnCount());
    const auto attributeCount = static_cast<std::size_t>(layout_.attributeCount);
    const auto stride = columns + attributeCount;
    // Interleaves into the existing buffer, whose capacity is reused across same-sized updates.
    floats_.resetSize(static_cast<std::size_t>(count_) * stride);
    const auto* coordinate = coordinates.data();
    const auto* attribute = attributes.data();
    auto* out = floats_.data();
    if (columns == 2 && attributeCount == 1) {
        // The layout of a point cloud with values, unrolled because it streams every frame.
        for (auto i = std::size_t{0}; i < static_cast<std::size_t>(count_); ++i) {
            out[i * 3] = coordinate[i * 2];
            out[i * 3 + 1] = coordinate[i * 2 + 1];
            out[i * 3 + 2] = attribute[i];
        }
        return;
    }
    for (auto i = std::size_t{0}; i < static_cast<std::size_t>(count_); ++i) {
        for (auto column = std::size_t{0}; column < columns; ++column) {
            *out++ = *coordinate++;
        }
        for (auto which = std::size_t{0}; which < attributeCount; ++which) {
            *out++ = *attribute++;
        }
    }
}

void DataPointStore::dropOldest(const int count)
{
    if (count == 0) {
        return;
    }
    Q_ASSERT(!hasAttributes_ && categories_.empty());
    const auto values = static_cast<std::size_t>(count) * static_cast<std::size_t>(columnCount());
    if (isDouble_) {
        doubles_.dropFront(values);
    } else {
        floats_.dropFront(values);
    }
    count_ -= count;
    droppedCount_ += count;
}

void DataPointStore::dropExcess()
{
    dropOldest(count_ - keptCount(count_));
}

template <typename T> void DataPointStore::appendToDoubles(const T* coordinates, const int count)
{
    const auto columns = columnCount();
    const auto extendInPlace = renderDataWritableInPlace();
    const auto kept = keptCount(count);
    const auto dropped = droppedByAppending(count);
    const auto addedValues = static_cast<std::size_t>(kept) * static_cast<std::size_t>(columns);
    const auto* added = coordinates + static_cast<std::size_t>(count - kept) * static_cast<std::size_t>(columns);

    dropOldest(dropped);
    std::copy_n(added, addedValues, doubles_.extend(addedValues));
    appendUnsetAttributes(kept);
    count_ += kept;
    compacted_.valid = false;

    if (!extendInPlace) {
        invalidateRender();
        return;
    }
    renderData_.dropFront(static_cast<std::size_t>(dropped) * static_cast<std::size_t>(columns));
    auto* out = renderData_.extend(addedValues);
    for (auto i = 0; i < kept; ++i) {
        for (auto column = 0; column < columns; ++column) {
            *out++ = renderCoordinate(column, static_cast<double>(*added++));
        }
    }
    ++renderRevision_;
}

void DataPointStore::appendUnsetAttributes(const int count)
{
    const auto added = static_cast<std::size_t>(count);
    if (hasAttributes_) {
        attributes_.insert(attributes_.end(), added * static_cast<std::size_t>(layout_.attributeCount), std::numeric_limits<double>::quiet_NaN());
    }
    if (!categories_.empty()) {
        if (uncategorized_.empty()) {
            uncategorized_.assign(categories_.size(), false);
        }
        categories_.insert(categories_.end(), added, -1);
        uncategorized_.insert(uncategorized_.end(), added, true);
    }
}

void DataPointStore::dataPointsChanged()
{
    if (categories_.size() != static_cast<std::size_t>(count_)) {
        categories_.clear();
    }
    if (categories_.empty()) {
        uncategorized_.clear();
    }
    if (hasDrawn_ && drawn_.size() != static_cast<std::size_t>(drawnCount_) * static_cast<std::size_t>(dataPointStride())) {
        drawn_.clear();
        drawnCount_ = 0;
        hasDrawn_ = false;
    }
    droppedCount_ = 0;
    blockRanges_.clear();
    compacted_.valid = false;
    invalidateRender();
}

void DataPointStore::invalidateRender()
{
    renderValid_ = false;
    renderFirstNumber_ = droppedCount_;
    rebuiltRevision_ = ++renderRevision_;
}

void DataPointStore::ensureCompacted() const
{
    if (!skipInvalid_) {
        compacted_.active = false;
        return;
    }
    if (compacted_.valid) {
        return;
    }
    compacted_.valid = true;
    const auto source = sourceView();
    auto invalidCount = 0;
    for (auto i = 0; i < source.count; ++i) {
        invalidCount += dataPointValid(source, i) ? 0 : 1;
    }
    compacted_.active = invalidCount > 0;
    compacted_.doubles.clear();
    compacted_.floats.clear();
    compacted_.attributes.clear();
    compacted_.count = source.count - invalidCount;
    if (!compacted_.active) {
        return;
    }

    const auto stride = static_cast<std::size_t>(source.stride);
    const auto storedAttributes = source.doubles && !hasDrawn_ && hasAttributes_;
    const auto attributeCount = static_cast<std::size_t>(layout_.attributeCount);
    if (source.doubles) {
        compacted_.doubles.reserve(static_cast<std::size_t>(compacted_.count) * stride);
    } else {
        compacted_.floats.resetSize(static_cast<std::size_t>(compacted_.count) * stride);
    }
    auto* floats = compacted_.floats.data();
    for (auto i = 0; i < source.count; ++i) {
        if (!dataPointValid(source, i)) {
            continue;
        }
        const auto offset = static_cast<std::size_t>(i) * stride;
        if (source.doubles) {
            compacted_.doubles.insert(compacted_.doubles.end(), source.doubles + offset, source.doubles + offset + stride);
        } else {
            floats = std::copy_n(source.floats + offset, stride, floats);
        }
        if (storedAttributes) {
            const auto* first = attributes_.data() + static_cast<std::size_t>(i) * attributeCount;
            compacted_.attributes.insert(compacted_.attributes.end(), first, first + attributeCount);
        }
    }
}

void DataPointStore::ensureRenderData() const
{
    if (renderValid_) {
        return;
    }
    renderValid_ = true;
    const auto source = sourceView();
    chooseOrigins(source);
    const auto storedAttributes = !hasDrawn_ && hasAttributes_;
    if (compacted_.active) {
        const auto compacted = View{compacted_.doubles.data(), nullptr, source.stride, compacted_.count};
        writeRenderData(compacted, storedAttributes ? compacted_.attributes.data() : nullptr, layout_.attributeCount);
        return;
    }
    writeRenderData(source, storedAttributes ? attributes_.data() : nullptr, layout_.attributeCount);
}

void DataPointStore::chooseOrigins(const View& source) const
{
    renderLogScaleX_ = x_.logScale;
    renderLogScaleY_ = y_.logScale;
    // Log-scale values aren't translation-invariant, so a log-scale dimension is never shifted.
    originX_ = Origin{0.0, x_.logScale};
    originY_ = Origin{0.0, y_.logScale};
    for (auto i = 0; i < source.count && !(originX_.settled && originY_.settled); ++i) {
        for (auto column = 0; column < columnCount(); ++column) {
            auto& candidate = origin(layout_.columns[static_cast<std::size_t>(column)]);
            const auto value = source.value(i, column);
            if (!candidate.settled && std::isfinite(value)) {
                candidate = Origin{value, true};
            }
        }
    }
    if (!x_.logScale && x_.viewport) {
        originX_.value = renderOriginForViewport(originX_.value, *x_.viewport);
    }
    if (!y_.logScale && y_.viewport) {
        originY_.value = renderOriginForViewport(originY_.value, *y_.viewport);
    }
}

void DataPointStore::writeRenderData(const View& source, const double* attributes, const int attributeStride) const
{
    const auto columns = columnCount();
    const auto attributeCount = dataPointStride() - columns;
    const auto attributesAreSplit = splitsAttributes();
    auto columnOrigins = std::array<double, kMaxColumns>{};
    for (auto column = 0; column < columns; ++column) {
        columnOrigins[column] = originValue(layout_.columns[static_cast<std::size_t>(column)]);
    }
    renderData_.resetSize(static_cast<std::size_t>(source.count) * static_cast<std::size_t>(renderStride()));
    auto* out = renderData_.data();
    for (auto i = 0; i < source.count; ++i) {
        for (auto column = 0; column < columns; ++column) {
            *out++ = static_cast<float>(source.value(i, column) - columnOrigins[column]);
        }
        const auto* first = attributes ? attributes + static_cast<std::size_t>(i) * static_cast<std::size_t>(attributeStride) : nullptr;
        for (auto which = 0; which < attributeCount; ++which) {
            // Drawn data points carry their attributes after the coordinates.
            const auto attribute = first ? first[which] : source.value(i, columns + which);
            if (attributesAreSplit) {
                const auto value = Internal::splitPrecision(attribute);
                *out++ = value.high;
                *out++ = value.low;
            } else {
                *out++ = static_cast<float>(attribute);
            }
        }
    }
}

} // namespace QAccelPlot
