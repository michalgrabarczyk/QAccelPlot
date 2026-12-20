

# File ColormapColorUniforms.hpp

[**File List**](files.md) **>** [**internal**](dir_3c3be61dbf90c69b9ad6cd32d23f3e24.md) **>** [**ColormapColorUniforms.hpp**](ColormapColorUniforms_8hpp.md)

[Go to the documentation of this file](ColormapColorUniforms_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>

namespace QAccelPlot::Internal {

struct ColormapColorUniforms {
    float invalidColor[4]; 
};

static_assert(sizeof(ColormapColorUniforms) == 16);

ColormapColorUniforms colormapColorUniforms(const QColor& invalidColor);

int compareInvalidColors(const QColor& left, const QColor& right);

} // namespace QAccelPlot::Internal
```


