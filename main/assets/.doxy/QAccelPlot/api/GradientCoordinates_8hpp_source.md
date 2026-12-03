

# File GradientCoordinates.hpp

[**File List**](files.md) **>** [**effects**](dir_2cb1ffa6338b0172fd78b92843e0e53d.md) **>** [**internal**](dir_549760165a8bc07353c1d6f09e5e91eb.md) **>** [**GradientCoordinates.hpp**](GradientCoordinates_8hpp.md)

[Go to the documentation of this file](GradientCoordinates_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/effects/GradientColorTypes.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>

namespace QAccelPlot::Internal {

inline std::optional<qreal> valueIfSet(const qreal value)
{
    return std::isnan(value) ? std::nullopt : std::optional<qreal>{value};
}

inline float unboundedGradientCoordinate(const Qt::Orientation direction, const qreal value, const qreal minimum, const qreal maximum)
{
    constexpr auto zeroRangeStep = qreal{1e-12};
    const auto signedRange = maximum - minimum;
    const auto range = signedRange == 0.0 ? zeroRangeStep : signedRange;
    const auto normalized = (value - minimum) / range;
    return static_cast<float>(direction == Qt::Vertical ? 1.0 - normalized : normalized);
}

struct LogGradientMapping {
    qreal reference{1.0}; 
    float scale{0.0f};    
    float offset{0.0f};   
};

inline LogGradientMapping logGradientMapping(const Qt::Orientation direction, const qreal minimum, const qreal maximum)
{
    const auto largest = std::max(std::abs(minimum), std::abs(maximum));
    const auto reference = largest > 0.0 ? largest : 1.0;
    const auto offset = unboundedGradientCoordinate(direction, reference, minimum, maximum);
    return {reference, offset - unboundedGradientCoordinate(direction, 0.0, minimum, maximum), offset};
}

inline float logGradientValue(const qreal value, const qreal reference)
{
    return static_cast<float>(std::log10(std::max(value, std::numeric_limits<qreal>::min())) - std::log10(reference));
}

template <typename Payload> void resolveGradientValueRange(Payload& payload, const Range& dataRange)
{
    const auto fixedMin = payload.gradientValueMin;
    const auto fixedMax = payload.gradientValueMax;
    payload.gradientValueMin = fixedMin.value_or(fixedMax ? std::min(dataRange.min, *fixedMax) : dataRange.min);
    payload.gradientValueMax = fixedMax.value_or(fixedMin ? std::max(dataRange.max, *fixedMin) : dataRange.max);
}

} // namespace QAccelPlot::Internal
```


