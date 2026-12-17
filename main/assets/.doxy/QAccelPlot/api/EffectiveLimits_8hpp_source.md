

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

[[nodiscard]] bool areInvertedBounds(double lowerBound, double upperBound);

class EffectiveLimits {
public:
    EffectiveLimits() = default;
    EffectiveLimits(double lowerBound, double upperBound, bool logScale);
    explicit EffectiveLimits(const Axis* axis);

    [[nodiscard]] Range interval() const;
    [[nodiscard]] double dataLength() const;

    [[nodiscard]] Range limited(const Range& viewport) const;
    [[nodiscard]] Range shiftedInside(const Range& viewport) const;

private:
    // Returns whether viewport can be kept inside the limits: they limit an end and viewport is a usable range.
    bool canLimit(const Range& viewport) const;

    Range interval_{std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
    // Maps values to the space spans are measured in; only its logarithmic flag is used.
    AxisMapping scale_;
    bool pinned_{false};
};

} // namespace Internal
} // namespace QAccelPlot
```


