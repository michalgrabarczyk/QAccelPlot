//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/NumberView.hpp"

#include <cstddef>
#include <limits>

namespace QAccelPlot::Internal {

bool NumberView::empty() const noexcept
{
    return !doubles && !floats;
}

double NumberView::at(const int index, const int offset) const noexcept
{
    const auto element = static_cast<std::size_t>(index) * static_cast<std::size_t>(stride) + static_cast<std::size_t>(offset);
    if (doubles) {
        return doubles[element];
    }
    return floats ? static_cast<double>(floats[element]) : std::numeric_limits<double>::quiet_NaN();
}

} // namespace QAccelPlot::Internal
