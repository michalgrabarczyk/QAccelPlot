//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace QAccelPlot::Internal {

/// \brief Contiguous buffer of numbers that grows at its end and drops elements from its front.
///
/// Holds a bounded history: the elements slide through a vector of up to about twice their number and move
/// back to its start only once as many were dropped as are left. Appending and dropping an element
/// therefore takes amortized constant time, however many elements the buffer holds.
template <typename T> class SlidingBuffer {
public:
    /// \brief Replaces the elements with those moved from \a values.
    void assign(std::vector<T>&& values);

    /// \brief Resizes the buffer to \a size elements for overwriting; their values are unspecified.
    void resetSize(std::size_t size);

    /// \brief Removes all elements, keeping the allocation.
    void clear() noexcept;

    /// \brief Adds \a count elements at the end and returns a pointer to the first of them, to be overwritten.
    T* extend(std::size_t count);

    /// \brief Removes the first \a count elements.
    void dropFront(std::size_t count);

    /// \brief Removes the elements after the first \a count.
    void truncate(std::size_t count);

    /// \brief Returns a pointer to the first element.
    [[nodiscard]] T* data() noexcept;

    /// \brief Returns a pointer to the first element.
    [[nodiscard]] const T* data() const noexcept;

    /// \brief Returns the number of elements.
    [[nodiscard]] std::size_t size() const noexcept;

    /// \brief Returns whether there are no elements.
    [[nodiscard]] bool empty() const noexcept;

private:
    // Moves the elements to the start of a new allocation for capacity elements.
    void relocate(std::size_t capacity);

    std::vector<T> values_;
    std::size_t first_{0};
};

template <typename T> void SlidingBuffer<T>::assign(std::vector<T>&& values)
{
    values_ = std::move(values);
    first_ = 0;
}

template <typename T> void SlidingBuffer<T>::resetSize(const std::size_t size)
{
    values_.resize(size);
    first_ = 0;
}

template <typename T> void SlidingBuffer<T>::clear() noexcept
{
    values_.clear();
    first_ = 0;
}

template <typename T> T* SlidingBuffer<T>::extend(const std::size_t count)
{
    if (first_ > 0 && values_.size() + count > values_.capacity()) {
        // Leaves room to slide, so that a buffer of constant size reallocates only once.
        relocate((size() + count) * 2);
    }
    const auto end = values_.size();
    values_.resize(end + count);
    return values_.data() + end;
}

template <typename T> void SlidingBuffer<T>::dropFront(const std::size_t count)
{
    Q_ASSERT(count <= size());
    first_ += count;
    const auto left = size();
    if (first_ < left) {
        return;
    }
    // Gives back the memory of a buffer that became much shorter.
    constexpr auto kMaxExcess = std::size_t{3};
    if (left > 0 && values_.capacity() > left * kMaxExcess) {
        relocate(left);
        return;
    }
    std::copy(values_.cbegin() + static_cast<std::ptrdiff_t>(first_), values_.cend(), values_.begin());
    resetSize(left);
}

template <typename T> void SlidingBuffer<T>::truncate(const std::size_t count)
{
    Q_ASSERT(count <= size());
    values_.resize(first_ + count);
}

template <typename T> T* SlidingBuffer<T>::data() noexcept
{
    return values_.data() + first_;
}

template <typename T> const T* SlidingBuffer<T>::data() const noexcept
{
    return values_.data() + first_;
}

template <typename T> std::size_t SlidingBuffer<T>::size() const noexcept
{
    return values_.size() - first_;
}

template <typename T> bool SlidingBuffer<T>::empty() const noexcept
{
    return size() == 0;
}

template <typename T> void SlidingBuffer<T>::relocate(const std::size_t capacity)
{
    auto moved = std::vector<T>{};
    moved.reserve(capacity);
    moved.assign(values_.cbegin() + static_cast<std::ptrdiff_t>(first_), values_.cend());
    values_ = std::move(moved);
    first_ = 0;
}

} // namespace QAccelPlot::Internal
