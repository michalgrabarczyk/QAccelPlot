//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/BlockRanges.hpp"

#include <cstddef>

namespace QAccelPlot::Internal {

namespace {

constexpr auto kBlockSize = qint64{1024};

} // namespace

BlockRanges::Ranges BlockRanges::ranges(const qint64 first, const qint64 last, const Scan& scan)
{
    const auto beginBlock = (first + kBlockSize - 1) / kBlockSize;
    const auto endBlock = last / kBlockSize;
    if (beginBlock >= endBlock) {
        return scan(first, last);
    }

    for (; firstBlock_ < beginBlock && !blocks_.empty(); ++firstBlock_) {
        blocks_.pop_front();
    }
    if (blocks_.empty()) {
        firstBlock_ = beginBlock;
    }
    blocks_.resize(static_cast<std::size_t>(endBlock - firstBlock_));

    auto x = RangeAccumulator{};
    auto y = RangeAccumulator{};
    const auto include = [&x, &y](const Ranges& ranges) {
        x.include(ranges.x);
        y.include(ranges.y);
    };
    include(scan(first, beginBlock * kBlockSize));
    auto start = firstBlock_ * kBlockSize;
    for (auto& block : blocks_) {
        if (!block) {
            block = scan(start, start + kBlockSize);
        }
        include(*block);
        start += kBlockSize;
    }
    include(scan(endBlock * kBlockSize, last));
    return {x.range(), y.range()};
}

void BlockRanges::changed(const qint64 number)
{
    const auto index = number / kBlockSize - firstBlock_;
    if (index >= 0 && index < static_cast<qint64>(blocks_.size())) {
        blocks_[static_cast<std::size_t>(index)].reset();
    }
}

void BlockRanges::clear()
{
    blocks_.clear();
}

} // namespace QAccelPlot::Internal
