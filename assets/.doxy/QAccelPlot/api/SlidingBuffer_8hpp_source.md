

# File SlidingBuffer.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**SlidingBuffer.hpp**](SlidingBuffer_8hpp.md)

[Go to the documentation of this file](SlidingBuffer_8hpp.md)


```C++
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

template <typename T> class SlidingBuffer {
public:
    void assign(std::vector<T>&& values);

    void resetSize(std::size_t size);

    void clear() noexcept;

    T* extend(std::size_t count);

    void dropFront(std::size_t count);

    void truncate(std::size_t count);

    [[nodiscard]] T* data() noexcept;

    [[nodiscard]] const T* data() const noexcept;

    [[nodiscard]] std::size_t size() const noexcept;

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
```


