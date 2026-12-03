

# File GradientCoordinates.hpp

[**File List**](files.md) **>** [**effects**](dir_2cb1ffa6338b0172fd78b92843e0e53d.md) **>** [**internal**](dir_549760165a8bc07353c1d6f09e5e91eb.md) **>** [**GradientCoordinates.hpp**](GradientCoordinates_8hpp.md)

[Go to the documentation of this file](GradientCoordinates_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/effects/GradientColorTypes.hpp"

#include <algorithm>
#include <cmath>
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

template <typename Payload> void resolveGradientValueRange(Payload& payload, const qreal dataMin, const qreal dataMax)
{
    const auto fixedMin = payload.gradientValueMin;
    const auto fixedMax = payload.gradientValueMax;
    payload.gradientValueMin = fixedMin.value_or(fixedMax ? std::min(dataMin, *fixedMax) : dataMin);
    payload.gradientValueMax = fixedMax.value_or(fixedMin ? std::max(dataMax, *fixedMin) : dataMax);
}

} // namespace QAccelPlot::Internal
```


