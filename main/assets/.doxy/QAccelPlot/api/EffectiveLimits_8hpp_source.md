

# File EffectiveLimits.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**EffectiveLimits.hpp**](EffectiveLimits_8hpp.md)

[Go to the documentation of this file](EffectiveLimits_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/axis/AxisMapping.hpp"

#include <limits>

namespace QAccelPlot {

class Axis;

namespace Internal {

inline constexpr auto kCenterRatio = 0.5;

[[nodiscard]] bool areInvertedBounds(double lowerBound, double upperBound);

[[nodiscard]] double dataLengthOf(const Range& range);

[[nodiscard]] Range withoutRoundingCreep(const Range& requested, const Range& result, const Range& current);

class EffectiveLimits {
public:
    EffectiveLimits() = default;
    EffectiveLimits(double lowerBound, double upperBound, double minSpan, bool logScale);
    explicit EffectiveLimits(const Axis* axis);

    [[nodiscard]] Range interval() const;
    [[nodiscard]] double dataLength() const;

    [[nodiscard]] Range limited(const Range& viewport, double fixedRatio = kCenterRatio) const;
    [[nodiscard]] Range widened(const Range& viewport, double fixedRatio) const;
    [[nodiscard]] Range shiftedInside(const Range& viewport) const;

private:
    // Returns whether viewport can be kept inside the limits: they limit an end and viewport is a usable range.
    bool canLimit(const Range& viewport) const;
    // Returns whether viewport is finite and, on a log scale, positive.
    bool isUsable(const Range& viewport) const;
    // Returns the smallest value of the log-scale range from low to high widened to minSpan_ in log10 space around
    // the value at fixedPosition along it, 0 at low and 1 at high, or NaN when no positive range keeps that value.
    double logWidenedLow(double low, double high, double fixedPosition) const;

    Range interval_{std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
    // Maps values to the space spans are measured in; only its logarithmic flag is used.
    AxisMapping scale_;
    // Smallest span in data units; 0 when unset.
    double minSpan_{0.0};
    bool pinned_{false};
};

} // namespace Internal
} // namespace QAccelPlot
```


