//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/data/LockFreeQueue.hpp"

#include <QtTest/QtTest>

#include <algorithm>
#include <array>
#include <cstdint>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {

template <typename T> std::vector<T> popAll(LockFreeQueue<T>& queue)
{
    auto values = std::vector<T>(static_cast<std::size_t>(queue.count()) * static_cast<std::size_t>(queue.valuesPerItem()));
    const auto popped = queue.tryPop(values.data(), queue.count());
    values.resize(static_cast<std::size_t>(popped) * static_cast<std::size_t>(queue.valuesPerItem()));
    return values;
}

} // namespace

class LockFreeQueueTest : public QObject {
    Q_OBJECT

private slots:
    void itemsLeaveInTheOrderTheyArrived();
    void wholeCapacityIsUsable();
    void itemsWrapAroundTheEnd();
    void fullQueueAcceptsOnlyWholeItemsThatFit();
    void popTakesAtMostTheRequestedItems();
    void emptyBatchesChangeNothing();
    void sizesBelowOneCountAsOne();
    void itemsCrossThreadsWholeAndInOrder();
};

void LockFreeQueueTest::itemsLeaveInTheOrderTheyArrived()
{
    auto queue = LockFreeQueue<double>{8, 2};
    const auto first = std::vector<double>{1, 10, 2, 20};
    const auto second = std::vector<double>{3, 30};

    QCOMPARE(queue.tryPush(first.data(), 2), 2);
    QCOMPARE(queue.tryPush(second.data(), 1), 1);
    QCOMPARE(queue.count(), 3);

    QCOMPARE(popAll(queue), (std::vector<double>{1, 10, 2, 20, 3, 30}));
    QCOMPARE(queue.count(), 0);
}

void LockFreeQueueTest::wholeCapacityIsUsable()
{
    auto queue = LockFreeQueue<int>{3, 1};
    const auto values = std::vector<int>{1, 2, 3};

    QCOMPARE(queue.capacity(), 3);
    QCOMPARE(queue.tryPush(values.data(), 3), 3);
    QCOMPARE(popAll(queue), values);
    QCOMPARE(queue.refusedCount(), std::size_t{0});
}

void LockFreeQueueTest::itemsWrapAroundTheEnd()
{
    auto queue = LockFreeQueue<int>{5, 3};
    auto next = 0;
    // Batches of 3 in a queue of 5 start at every slot, so the wrap falls at every place in a batch.
    for (auto round = 0; round < 20; ++round) {
        auto values = std::vector<int>(9);
        for (auto& value : values) {
            value = next++;
        }
        QCOMPARE(queue.tryPush(values.data(), 3), 3);
        QCOMPARE(popAll(queue), values);
    }
}

void LockFreeQueueTest::fullQueueAcceptsOnlyWholeItemsThatFit()
{
    auto queue = LockFreeQueue<float>{3, 2};
    const auto values = std::vector<float>{1, 10, 2, 20, 3, 30, 4, 40, 5, 50};

    QCOMPARE(queue.tryPush(values.data(), 5), 3);
    QCOMPARE(queue.refusedCount(), std::size_t{2});
    QCOMPARE(queue.tryPush(values.data(), 1), 0);
    QCOMPARE(queue.refusedCount(), std::size_t{3});

    // The unread items are still there.
    QCOMPARE(popAll(queue), (std::vector<float>{1, 10, 2, 20, 3, 30}));
    QCOMPARE(queue.tryPush(values.data() + 6, 2), 2);
    QCOMPARE(popAll(queue), (std::vector<float>{4, 40, 5, 50}));
    QCOMPARE(queue.refusedCount(), std::size_t{3});
}

void LockFreeQueueTest::popTakesAtMostTheRequestedItems()
{
    auto queue = LockFreeQueue<int>{4, 2};
    const auto values = std::vector<int>{1, 10, 2, 20, 3, 30};
    queue.tryPush(values.data(), 3);

    auto popped = std::array<int, 8>{};
    QCOMPARE(queue.tryPop(popped.data(), 2), 2);
    QCOMPARE(popped, (std::array<int, 8>{1, 10, 2, 20}));
    QCOMPARE(queue.tryPop(popped.data(), 4), 1);
    QCOMPARE(popped, (std::array<int, 8>{3, 30, 2, 20}));
    QCOMPARE(queue.tryPop(popped.data(), 4), 0);
}

void LockFreeQueueTest::emptyBatchesChangeNothing()
{
    auto queue = LockFreeQueue<int>{2, 1};
    QCOMPARE(queue.tryPush(nullptr, 0), 0);
    QCOMPARE(queue.tryPush(nullptr, -1), 0);
    QCOMPARE(queue.tryPop(nullptr, 0), 0);
    QCOMPARE(queue.tryPop(nullptr, -1), 0);
    QCOMPARE(queue.count(), 0);
    QCOMPARE(queue.refusedCount(), std::size_t{0});
}

void LockFreeQueueTest::sizesBelowOneCountAsOne()
{
    auto queue = LockFreeQueue<int>{0, -2};
    QCOMPARE(queue.capacity(), 1);
    QCOMPARE(queue.valuesPerItem(), 1);
}

void LockFreeQueueTest::itemsCrossThreadsWholeAndInOrder()
{
    // Static, because MSVC 2019 can't use other constants in a lambda that doesn't capture them.
    static constexpr auto kItems = std::uint64_t{2'000'000};
    // Neither batch size divides the capacity, so batches wrap everywhere, and the queue runs both full and empty.
    static constexpr auto kPushBatch = std::size_t{7};
    constexpr auto kPopBatch = std::size_t{11};
    auto queue = LockFreeQueue<std::uint64_t>{61, 2};
    auto refused = std::size_t{0};

    auto producer = std::thread{[&queue, &refused] {
        auto next = std::uint64_t{0};
        while (next < kItems) {
            auto batch = std::array<std::uint64_t, kPushBatch * 2>{};
            const auto count = static_cast<int>(std::min(std::uint64_t{kPushBatch}, kItems - next));
            for (auto i = std::size_t{0}; i < static_cast<std::size_t>(count); ++i) {
                batch[i * 2] = next + i;
                batch[i * 2 + 1] = ~(next + i);
            }
            const auto accepted = queue.tryPush(batch.data(), count);
            next += static_cast<std::uint64_t>(accepted);
            refused += static_cast<std::size_t>(count - accepted);
            if (accepted == 0) {
                std::this_thread::yield();
            }
        }
    }};

    auto expected = std::uint64_t{0};
    auto wrong = std::uint64_t{0};
    while (expected < kItems) {
        auto batch = std::array<std::uint64_t, kPopBatch * 2>{};
        const auto popped = queue.tryPop(batch.data(), static_cast<int>(kPopBatch));
        for (auto i = std::size_t{0}; i < static_cast<std::size_t>(popped); ++i) {
            wrong += batch[i * 2] != expected || batch[i * 2 + 1] != ~expected ? 1 : 0;
            ++expected;
        }
        if (popped == 0) {
            std::this_thread::yield();
        }
    }
    producer.join();

    QCOMPARE(wrong, std::uint64_t{0});
    QCOMPARE(queue.count(), 0);
    QCOMPARE(queue.refusedCount(), refused);
}

} // namespace QAccelPlot

QTEST_APPLESS_MAIN(QAccelPlot::LockFreeQueueTest)

#include "tst_lock_free_queue.moc"
