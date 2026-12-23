

# File GestureDistances.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**GestureDistances.hpp**](GestureDistances_8hpp.md)

[Go to the documentation of this file](GestureDistances_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot::Internal {

constexpr auto kRectangleZoomMinimumSize = qreal{6.0};

constexpr auto kCellClickDistance = qreal{4.0};
static_assert(kCellClickDistance < kRectangleZoomMinimumSize, "a cell click must not reach rectangle zoom's minimum size");

} // namespace QAccelPlot::Internal
```


