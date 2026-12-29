

# File DataFitRange.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**DataFitRange.hpp**](DataFitRange_8hpp.md)

[Go to the documentation of this file](DataFitRange_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

namespace QAccelPlot::Internal {

inline constexpr auto kLogScaleMinPositiveValue = 1e-10;
inline constexpr auto kLogScaleRangeFactor = 10.0;

struct FitRoom {
    bool below{false}; 
    bool above{false}; 
};

[[nodiscard]] Range dataFitRange(const Range& dataRange, bool logScale, const FitRoom& room = {});

} // namespace QAccelPlot::Internal
```


