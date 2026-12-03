

# File MathUtils.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**MathUtils.hpp**](MathUtils_8hpp.md)

[Go to the documentation of this file](MathUtils_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot {

// Default relative tolerance for nearlyEqual. Two machine-epsilon steps keep
// the comparison close to representable double precision at every magnitude.
// Can be overridden at compile time: -DQACCELPLOT_NEARLY_EQUAL_EPSILON=1e-9
#ifndef QACCELPLOT_NEARLY_EQUAL_EPSILON
inline constexpr double kNearlyEqualEpsilon = 2.0 * std::numeric_limits<double>::epsilon();
#else
inline constexpr double kNearlyEqualEpsilon = QACCELPLOT_NEARLY_EQUAL_EPSILON;
#endif

// Returns true if a and b are nearly equal using a relative tolerance and
// an optional absolute tolerance.
//
//  - If a == b exactly (including both infinite with the same sign), returns true.
//  - The relative test scales with max(|a|, |b|) * relativeEpsilon, preserving distinct
//    values near zero.
//  - Pass absoluteEpsilon explicitly when an absolute tolerance is needed.
[[nodiscard]] inline bool nearlyEqual(double a, double b, double relativeEpsilon = kNearlyEqualEpsilon, double absoluteEpsilon = 0.0) noexcept
{
    if (a == b) {
        return true;
    }

    if (!std::isfinite(a) || !std::isfinite(b)) {
        return false;
    }

    const auto diff = std::abs(a - b);
    const auto scale = std::max(std::abs(a), std::abs(b));
    return diff <= std::max(absoluteEpsilon, scale * relativeEpsilon);
}

// Returns true if a and b are nearly equal or both NaN, for values where NaN means unset.
[[nodiscard]] inline bool nearlyEqualOrBothNaN(double a, double b) noexcept
{
    return nearlyEqual(a, b) || (std::isnan(a) && std::isnan(b));
}

// Returns true when float coordinates stored relative to origin lose precision in viewport,
// which may be reversed. Series upload double data to the GPU as floats relative to a render
// origin; far from it, the float spacing becomes visible. At 64 viewport widths the rounding
// error stays below 1e-5 of the viewport.
[[nodiscard]] inline bool renderOriginTooFar(double origin, const Range& viewport) noexcept
{
    constexpr auto kMaxDistanceInViewports = 64.0;
    const auto width = std::abs(viewport.max - viewport.min);
    if (!(width > 0.0) || !std::isfinite(width) || !std::isfinite(origin)) {
        return false;
    }
    const auto center = viewport.min + (viewport.max - viewport.min) * 0.5;
    return std::abs(center - origin) > kMaxDistanceInViewports * width;
}

// Returns origin, or the viewport center when origin is too far from viewport.
[[nodiscard]] inline double renderOriginForViewport(double origin, const Range& viewport) noexcept
{
    return renderOriginTooFar(origin, viewport) ? viewport.min + (viewport.max - viewport.min) * 0.5 : origin;
}

// Returns true if a single coordinate of a data point can be plotted.
//
// A coordinate is invalid when it is non-finite (NaN or +/-Inf) or, on a
// logarithmic dimension, when it is not strictly positive. Invalid coordinates
// break line curves, are excluded from auto-ranging, and are never hit-tested.
//
// Implemented with plain comparisons (false for NaN and +/-Inf) rather than
// std::isfinite(), which some standard libraries do not inline. This check runs
// per coordinate on multi-million-point buffers.
[[nodiscard]] inline bool isValidCoordinate(double value, bool logScale) noexcept
{
    return value >= std::numeric_limits<double>::lowest() && value <= std::numeric_limits<double>::max() && (!logScale || value > 0.0);
}

} // namespace QAccelPlot
```


