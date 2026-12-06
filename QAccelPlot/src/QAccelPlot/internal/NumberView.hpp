//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

namespace QAccelPlot::Internal {

/// \brief Read-only strided view over numbers stored as doubles or as floats; at most one pointer is set.
///
/// The pointers refer to buffers the view does not own.
struct NumberView {
    const double* doubles{nullptr}; ///< \brief Numbers stored as doubles, or \c nullptr.
    const float* floats{nullptr};   ///< \brief Numbers stored as floats, or \c nullptr when \c doubles is set.
    int stride{1};                  ///< \brief Elements between consecutive numbers in the set buffer.

    /// \brief Returns whether neither pointer is set.
    [[nodiscard]] bool empty() const noexcept;
    /// \brief Returns element \a offset of number \a index widened to double, or NaN when empty; no bounds check.
    [[nodiscard]] double at(int index, int offset = 0) const noexcept;
};

} // namespace QAccelPlot::Internal
