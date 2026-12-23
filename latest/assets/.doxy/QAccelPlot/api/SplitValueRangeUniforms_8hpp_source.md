

# File SplitValueRangeUniforms.hpp

[**File List**](files.md) **>** [**internal**](dir_3c3be61dbf90c69b9ad6cd32d23f3e24.md) **>** [**SplitValueRangeUniforms.hpp**](SplitValueRangeUniforms_8hpp.md)

[Go to the documentation of this file](SplitValueRangeUniforms_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QVector2D>

namespace QAccelPlot::Internal {

struct SplitValueRangeUniforms {
    float valueMin[2]; 
    float valueMax[2]; 
};

static_assert(sizeof(SplitValueRangeUniforms) == 16);

struct SplitPrecisionUniforms {
    int splitValues;         
    float splitPrecisionOne; 
};

static_assert(sizeof(SplitPrecisionUniforms) == 8);

SplitValueRangeUniforms splitValueRangeUniforms(const QVector2D& min, const QVector2D& max);

SplitPrecisionUniforms splitPrecisionUniforms(bool splitValues);

} // namespace QAccelPlot::Internal
```


