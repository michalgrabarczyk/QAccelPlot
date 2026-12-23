

# File Range.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**Range.hpp**](Range_8hpp.md)

[Go to the documentation of this file](Range_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <limits>
#include <optional>

namespace QAccelPlot {

struct Range {
    double min; 
    double max; 
};

class RangeAccumulator {
public:
    RangeAccumulator() = default;
    explicit RangeAccumulator(const std::optional<Range>& initial);

    void include(double value);
    void include(const std::optional<Range>& other);
    [[nodiscard]] std::optional<Range> range() const;

private:
    double min_{std::numeric_limits<double>::infinity()};
    double max_{-std::numeric_limits<double>::infinity()};
};

// Defined here so that per-coordinate data scans inline them.

inline RangeAccumulator::RangeAccumulator(const std::optional<Range>& initial)
{
    include(initial);
}

inline void RangeAccumulator::include(const double value)
{
    // NaN fails both comparisons, so it never replaces a bound.
    min_ = value < min_ ? value : min_;
    max_ = value > max_ ? value : max_;
}

inline void RangeAccumulator::include(const std::optional<Range>& other)
{
    if (other) {
        include(other->min);
        include(other->max);
    }
}

inline std::optional<Range> RangeAccumulator::range() const
{
    if (min_ > max_) {
        return std::nullopt;
    }
    return Range{min_, max_};
}

} // namespace QAccelPlot
```


