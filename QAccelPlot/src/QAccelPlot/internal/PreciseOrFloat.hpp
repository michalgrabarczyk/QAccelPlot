//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <cstddef>
#include <limits>

namespace QAccelPlot::Internal {

/// \brief Returns element \a offset of \a precise when set, else of \a floats widened to double, else NaN.
///
/// For buffers kept in either double or float precision, of which at most one pointer is set.
[[nodiscard]] inline double preciseOrFloat(const double* precise, const float* floats, const std::size_t offset) noexcept
{
    if (precise) {
        return precise[offset];
    }
    return floats ? static_cast<double>(floats[offset]) : std::numeric_limits<double>::quiet_NaN();
}

} // namespace QAccelPlot::Internal
