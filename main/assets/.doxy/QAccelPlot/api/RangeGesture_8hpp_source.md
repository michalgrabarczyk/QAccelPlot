

# File RangeGesture.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**internal**](dir_3acc16ec162842b49991cd4d9cea8fc4.md) **>** [**RangeGesture.hpp**](RangeGesture_8hpp.md)

[Go to the documentation of this file](RangeGesture_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

#include <QtGlobal>

namespace QAccelPlot::Internal {

[[nodiscard]] Range pannedRange(const Range& range, qreal fraction, bool logarithmic);

[[nodiscard]] Range zoomedRange(const Range& range, qreal factor, qreal anchorRatio, bool logarithmic);

[[nodiscard]] qreal wheelZoomFactor(qreal zoomScaleFactor, bool zoomingIn, qreal steps = 1.0);

} // namespace QAccelPlot::Internal
```


