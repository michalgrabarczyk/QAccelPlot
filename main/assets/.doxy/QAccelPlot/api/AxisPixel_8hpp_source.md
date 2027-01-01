

# File AxisPixel.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**AxisPixel.hpp**](AxisPixel_8hpp.md)

[Go to the documentation of this file](AxisPixel_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot {
class Axis;
}

namespace QAccelPlot::Internal {

[[nodiscard]] qreal edgePixel(double value, const Axis& axis, qreal length);

[[nodiscard]] qreal finiteEdgePixel(double value, const Axis& axis, qreal length);

} // namespace QAccelPlot::Internal
```


