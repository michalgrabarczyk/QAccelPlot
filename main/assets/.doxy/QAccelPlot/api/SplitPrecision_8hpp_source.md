

# File SplitPrecision.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**SplitPrecision.hpp**](SplitPrecision_8hpp.md)

[Go to the documentation of this file](SplitPrecision_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QVector2D>

#include <cstddef>
#include <vector>

namespace QAccelPlot::Internal {

struct SplitPrecisionValue {
    float high{0.0f}; 
    float low{0.0f};  
};

SplitPrecisionValue splitPrecision(double value);

QVector2D splitPrecisionUniform(double value);

std::vector<float> splitPrecisionValues(const double* values, std::size_t count);

} // namespace QAccelPlot::Internal
```


