//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

#include <QtGlobal>

#include <deque>
#include <functional>
#include <optional>

namespace QAccelPlot::Internal {

/// \brief Ranges of a sliding history of data points, kept per block so that a few new or dropped data points need no full scan.
///
/// Data points are numbered from the first one ever stored, so their numbers stay the same while the oldest
/// ones are dropped. Only the data points at both ends of the history, outside whole blocks, are scanned anew.
class BlockRanges {
public:
    /// \brief Ranges in both dimensions; a dimension without a valid coordinate has none.
    struct Ranges {
        std::optional<Range> x; ///< \brief Range of the X coordinates.
        std::optional<Range> y; ///< \brief Range of the Y coordinates.
    };

    /// \brief Function that returns the ranges of data points [\a first, \a last).
    using Scan = std::function<Ranges(qint64 first, qint64 last)>;

    /// \brief Returns the ranges of the history [\a first, \a last), scanning with \a scan what no block holds yet.
    ///
    /// Neither end moves back from one call to the next, unless clear() was called between them.
    [[nodiscard]] Ranges ranges(qint64 first, qint64 last, const Scan& scan);
    /// \brief Discards the block of data point \a number, which changed.
    void changed(qint64 number);
    /// \brief Discards all blocks.
    void clear();

private:
    // Blocks of consecutive data points from block number firstBlock_ on; unset ones were discarded.
    std::deque<std::optional<Ranges>> blocks_;
    qint64 firstBlock_{0};
};

} // namespace QAccelPlot::Internal
