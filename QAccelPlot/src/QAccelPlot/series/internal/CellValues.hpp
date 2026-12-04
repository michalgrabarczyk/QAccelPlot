//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <cstddef>
#include <vector>

namespace QAccelPlot::Internal {

/// \brief Cell values kept in either float or double precision.
///
/// Holds exactly one of the two buffers; assigning one releases the other.
class CellValues {
public:
    /// \brief Replaces the values with float \a values, moved without copying.
    void assign(std::vector<float>&& values);
    /// \brief Replaces the values with double \a values, moved without copying.
    void assign(std::vector<double>&& values);

    /// \brief Returns the number of stored values.
    [[nodiscard]] std::size_t size() const noexcept;
    /// \brief Returns whether no values are stored.
    [[nodiscard]] bool empty() const noexcept;
    /// \brief Returns whether the values are doubles.
    [[nodiscard]] bool isPrecise() const noexcept;
    /// \brief Returns the float values, or \c nullptr while the values are doubles.
    [[nodiscard]] const float* floats() const noexcept;
    /// \brief Returns the double values, or \c nullptr while the values are floats.
    [[nodiscard]] const double* precise() const noexcept;
    /// \brief Returns the value at \a index, which must be below \c size(), widened to double.
    [[nodiscard]] double at(std::size_t index) const noexcept;
    /// \brief Returns the floats each value takes in a GPU texture: 2 for split-precision doubles, else 1.
    [[nodiscard]] int floatsPerValue() const noexcept;

private:
    std::vector<float> floats_;
    std::vector<double> precise_;
    bool isPrecise_{false};
};

} // namespace QAccelPlot::Internal
