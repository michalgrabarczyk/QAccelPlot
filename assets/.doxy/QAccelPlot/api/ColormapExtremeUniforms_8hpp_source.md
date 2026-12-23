

# File ColormapExtremeUniforms.hpp

[**File List**](files.md) **>** [**internal**](dir_3c3be61dbf90c69b9ad6cd32d23f3e24.md) **>** [**ColormapExtremeUniforms.hpp**](ColormapExtremeUniforms_8hpp.md)

[Go to the documentation of this file](ColormapExtremeUniforms_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QVector2D>

#include <optional>

namespace QAccelPlot {

class Colormap;

namespace Internal {

struct ColormapExtremeSettings {
    QColor invalidColor; 
    QColor underColor;   
    QColor overColor;    
    std::optional<QVector2D> underThreshold;
    std::optional<QVector2D> overThreshold;
};

ColormapExtremeSettings colormapExtremeSettings(const Colormap* colormap, double origin = 0.0);

struct ColormapExtremeUniforms {
    float invalidColor[4];   
    float underColor[4];     
    float overColor[4];      
    float underThreshold[4]; 
    float overThreshold[4];  
};

static_assert(sizeof(ColormapExtremeUniforms) == 80);

ColormapExtremeUniforms colormapExtremeUniforms(const ColormapExtremeSettings& settings);

int compareColormapExtremeSettings(const ColormapExtremeSettings& left, const ColormapExtremeSettings& right);

} // namespace Internal

} // namespace QAccelPlot
```


