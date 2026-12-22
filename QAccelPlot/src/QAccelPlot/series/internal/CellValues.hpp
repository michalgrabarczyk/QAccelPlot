//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/internal/SlidingBuffer.hpp"

#include <cstddef>
#include <vector>

namespace QAccelPlot::Internal {

/// \brief Cell values stored as floats or as doubles.
///
/// Holds exactly one of the two buffers; assigning one releases the other.
class CellValues {
public:
    /// \brief Replaces the values with float \a values, moved without copying.
    void assign(std::vector<float>&& values);
    /// \brief Replaces the values with double \a values, moved without copying.
    void assign(std::vector<double>&& values);
    /// \brief Adds \a count float \a values at the end. Stored doubles stay doubles.
    void append(const float* values, std::size_t count);
    /// \brief Adds \a count double \a values at the end. Stored floats become doubles.
    void append(const double* values, std::size_t count);
    /// \brief Removes the first \a count values.
    void dropFront(std::size_t count);
    /// \brief Removes the values after the first \a count.
    void truncate(std::size_t count);

    /// \brief Returns the number of stored values.
    [[nodiscard]] std::size_t size() const noexcept;
    /// \brief Returns whether the values are doubles.
    [[nodiscard]] bool isDouble() const noexcept;
    /// \brief Returns the float values, or \c nullptr while the values are doubles.
    [[nodiscard]] const float* floats() const noexcept;
    /// \brief Returns the double values, or \c nullptr while the values are floats.
    [[nodiscard]] const double* doubles() const noexcept;
    /// \brief Returns the value at \a index, which must be below \c size(), widened to double.
    [[nodiscard]] double at(std::size_t index) const noexcept;
    /// \brief Returns the floats each value takes in a GPU texture: 2 for split-precision doubles, else 1.
    [[nodiscard]] int floatsPerValue() const noexcept;

private:
    SlidingBuffer<float> floats_;
    SlidingBuffer<double> doubles_;
    bool isDouble_{false};
};

} // namespace QAccelPlot::Internal
