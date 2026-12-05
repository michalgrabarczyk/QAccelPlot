//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/SplitPrecision.hpp"

#include <cmath>
#include <limits>

namespace QAccelPlot::Internal {

SplitPrecisionValue splitPrecision(const double value)
{
    // Converting a finite double beyond the float range is undefined behavior.
    if (std::abs(value) > static_cast<double>(std::numeric_limits<float>::max())) {
        const auto infinity = std::numeric_limits<float>::infinity();
        return {value > 0.0 ? infinity : -infinity, 0.0f};
    }
    const auto high = static_cast<float>(value);
    if (std::isnan(high)) {
        return {high, 0.0f};
    }
    return {high, static_cast<float>(value - static_cast<double>(high))};
}

QVector2D splitPrecisionUniform(const double value)
{
    const auto split = splitPrecision(value);
    return {split.high, split.low};
}

std::vector<float> splitPrecisionValues(const double* values, const std::size_t count)
{
    auto split = std::vector<float>(2 * count);
    for (auto i = std::size_t{0}; i < count; ++i) {
        const auto value = splitPrecision(values[i]);
        split[2 * i] = value.high;
        split[2 * i + 1] = value.low;
    }
    return split;
}

} // namespace QAccelPlot::Internal
