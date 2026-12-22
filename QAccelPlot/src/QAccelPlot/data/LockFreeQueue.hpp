//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <memory>
#include <type_traits>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4324) // The padding of the aligned members is intended.
#endif

namespace QAccelPlot {

/// \brief A fixed-size queue that hands items from one producer thread to one consumer thread without locks.
///
/// An item is a fixed number of values, such as the X and Y of a data point. All memory is allocated in the
/// constructor. \c tryPush() and \c tryPop() never wait, lock, or allocate, so a driver or audio callback can call them.
/// A full queue refuses new items and keeps the unread ones.
///
/// Only one thread at a time may push, and only one may pop. \a T must be trivially copyable.
///
/// \code
/// auto queue = std::make_shared<QAccelPlot::LockFreeQueue<double>>(65536, 2);
/// curve->setInputQueue(queue);
/// // On the producer thread, with interleaved XY values:
/// const auto accepted = queue->tryPush(values, count);
/// \endcode
///
/// \sa LineCurve::setInputQueue()
template <typename T> class LockFreeQueue { // NOLINT(clang-analyzer-optin.performance.Padding): the padding separates cache lines.
    static_assert(std::is_trivially_copyable_v<T>, "LockFreeQueue copies its values without locks, so they must be trivially copyable");
    static_assert(std::atomic<std::size_t>::is_always_lock_free);

public:
    /// \brief Constructs an empty queue for up to \a capacity items of \a valuesPerItem values each.
    ///
    /// Sizes below 1 count as 1.
    LockFreeQueue(int capacity, int valuesPerItem);

    LockFreeQueue(const LockFreeQueue&) = delete;
    LockFreeQueue& operator=(const LockFreeQueue&) = delete;

    /// \brief Returns how many items fit into the queue.
    int capacity() const noexcept;

    /// \brief Returns how many values make up one item.
    int valuesPerItem() const noexcept;

    /// \brief Appends up to \a count items from \a values, which holds \c valuesPerItem() values per item. Producer thread only.
    ///
    /// Accepts the first items that fit and adds the others to \c refusedCount().
    /// \return the number of accepted items.
    int tryPush(const T* values, int count) noexcept;

    /// \brief Moves up to \a count of the oldest items to \a values, which has room for \c valuesPerItem() values per item. Consumer thread only.
    /// \return the number of items moved.
    int tryPop(T* values, int count) noexcept;

    /// \brief Returns the number of unread items.
    ///
    /// The other thread can change it at any time: on the consumer thread at least this many items can be
    /// popped, and on the producer thread at least \c capacity() minus this many can be pushed.
    int count() const noexcept;

    /// \brief Returns how many items \c tryPush() has refused so far because the queue was full. Thread-safe.
    std::size_t refusedCount() const noexcept;

private:
    // A common cache line size. std::hardware_destructive_interference_size is missing from some standard libraries.
    static constexpr auto kCacheLineSize = std::size_t{64};

    // One slot stays free, so that a full queue differs from an empty one.
    std::size_t slotCount() const noexcept;

    T* slot(std::size_t index) const noexcept;

    // Number of unread items between the slot to read next and the slot to write next.
    std::size_t distance(std::size_t read, std::size_t write) const noexcept;

    std::size_t advanced(std::size_t index, std::size_t count) const noexcept;

    std::size_t capacity_;
    std::size_t valuesPerItem_;
    std::unique_ptr<T[]> values_;
    // Each thread writes its own cache line, so that they don't slow each other down.
    alignas(kCacheLineSize) std::atomic<std::size_t> writeSlot_{0};
    std::atomic<std::size_t> refusedCount_{0};
    alignas(kCacheLineSize) std::atomic<std::size_t> readSlot_{0};
};

template <typename T>
LockFreeQueue<T>::LockFreeQueue(int capacity, int valuesPerItem)
    : capacity_(static_cast<std::size_t>(std::max(capacity, 1)))
    , valuesPerItem_(static_cast<std::size_t>(std::max(valuesPerItem, 1)))
    , values_(std::make_unique<T[]>(slotCount() * valuesPerItem_))
{
}

template <typename T> int LockFreeQueue<T>::capacity() const noexcept
{
    return static_cast<int>(capacity_);
}

template <typename T> int LockFreeQueue<T>::valuesPerItem() const noexcept
{
    return static_cast<int>(valuesPerItem_);
}

template <typename T> int LockFreeQueue<T>::tryPush(const T* values, int count) noexcept
{
    if (count <= 0) {
        return 0;
    }
    // Acquire pairs with the release in tryPop(): the consumer has finished reading the slots it freed.
    const auto read = readSlot_.load(std::memory_order_acquire);
    // Only this thread writes writeSlot_.
    const auto write = writeSlot_.load(std::memory_order_relaxed);
    const auto wanted = static_cast<std::size_t>(count);
    const auto accepted = std::min(wanted, capacity_ - distance(read, write));

    const auto beforeWrap = std::min(accepted, slotCount() - write);
    std::copy_n(values, beforeWrap * valuesPerItem_, slot(write));
    std::copy_n(values + beforeWrap * valuesPerItem_, (accepted - beforeWrap) * valuesPerItem_, slot(0));

    // Release makes the copied values visible to the consumer before the new position.
    writeSlot_.store(advanced(write, accepted), std::memory_order_release);
    if (accepted < wanted) {
        // A plain counter that orders nothing.
        refusedCount_.fetch_add(wanted - accepted, std::memory_order_relaxed);
    }
    return static_cast<int>(accepted);
}

template <typename T> int LockFreeQueue<T>::tryPop(T* values, int count) noexcept
{
    if (count <= 0) {
        return 0;
    }
    // Acquire pairs with the release in tryPush(): the values up to this position are written.
    const auto write = writeSlot_.load(std::memory_order_acquire);
    // Only this thread writes readSlot_.
    const auto read = readSlot_.load(std::memory_order_relaxed);
    const auto popped = std::min(static_cast<std::size_t>(count), distance(read, write));

    const auto beforeWrap = std::min(popped, slotCount() - read);
    std::copy_n(slot(read), beforeWrap * valuesPerItem_, values);
    std::copy_n(slot(0), (popped - beforeWrap) * valuesPerItem_, values + beforeWrap * valuesPerItem_);

    // Release keeps the reads above before the producer reuses the slots.
    readSlot_.store(advanced(read, popped), std::memory_order_release);
    return static_cast<int>(popped);
}

template <typename T> int LockFreeQueue<T>::count() const noexcept
{
    const auto read = readSlot_.load(std::memory_order_relaxed);
    const auto write = writeSlot_.load(std::memory_order_relaxed);
    return static_cast<int>(distance(read, write));
}

template <typename T> std::size_t LockFreeQueue<T>::refusedCount() const noexcept
{
    return refusedCount_.load(std::memory_order_relaxed);
}

template <typename T> std::size_t LockFreeQueue<T>::slotCount() const noexcept
{
    return capacity_ + 1;
}

template <typename T> T* LockFreeQueue<T>::slot(const std::size_t index) const noexcept
{
    return values_.get() + index * valuesPerItem_;
}

template <typename T> std::size_t LockFreeQueue<T>::distance(const std::size_t read, const std::size_t write) const noexcept
{
    return write >= read ? write - read : write + slotCount() - read;
}

template <typename T> std::size_t LockFreeQueue<T>::advanced(const std::size_t index, const std::size_t count) const noexcept
{
    const auto next = index + count;
    return next >= slotCount() ? next - slotCount() : next;
}

} // namespace QAccelPlot

#if defined(_MSC_VER)
#pragma warning(pop)
#endif
