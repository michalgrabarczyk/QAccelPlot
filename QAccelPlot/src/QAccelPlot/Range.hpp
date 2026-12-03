//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <limits>
#include <optional>

namespace QAccelPlot {

/// \brief Interval of values along one dimension, from \c min to \c max.
///
/// A range is reversed when \c min is above \c max, as the viewport range of a reversed axis. Where
/// a range comes from decides whether it can be reversed: a data range never is.
struct Range {
    double min; ///< \brief Value at the start of the range; the smallest unless the range is reversed.
    double max; ///< \brief Value at the end of the range; the largest unless the range is reversed.
};

/// \brief Collects values into the \c Range that covers them.
///
/// Starts empty, or from an existing range. NaN is ignored; deciding which other values are valid,
/// such as non-positive ones on a log axis, is left to the caller.
class RangeAccumulator {
public:
    /// \brief Creates an empty accumulator.
    RangeAccumulator() = default;
    /// \brief Creates an accumulator holding \a initial; \c std::nullopt makes it empty.
    explicit RangeAccumulator(const std::optional<Range>& initial);

    /// \brief Widens the range to include \a value; NaN leaves it unchanged.
    void include(double value);
    /// \brief Widens the range to cover \a other; \c std::nullopt leaves it unchanged.
    void include(const std::optional<Range>& other);
    /// \brief Returns the range of the values included so far, never reversed, or \c std::nullopt when there are none.
    [[nodiscard]] std::optional<Range> range() const;

private:
    double min_{std::numeric_limits<double>::infinity()};
    double max_{-std::numeric_limits<double>::infinity()};
};

// Defined here so that per-coordinate data scans inline them.

inline RangeAccumulator::RangeAccumulator(const std::optional<Range>& initial)
{
    include(initial);
}

inline void RangeAccumulator::include(const double value)
{
    // NaN fails both comparisons, so it never replaces a bound.
    min_ = value < min_ ? value : min_;
    max_ = value > max_ ? value : max_;
}

inline void RangeAccumulator::include(const std::optional<Range>& other)
{
    if (other) {
        include(other->min);
        include(other->max);
    }
}

inline std::optional<Range> RangeAccumulator::range() const
{
    if (min_ > max_) {
        return std::nullopt;
    }
    return Range{min_, max_};
}

} // namespace QAccelPlot
