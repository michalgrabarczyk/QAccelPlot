

# File HeatmapGrid.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**HeatmapGrid.hpp**](HeatmapGrid_8hpp.md)

[Go to the documentation of this file](HeatmapGrid_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/DataPointStore.hpp"

#include <Qt>
#include <QtGlobal>

#include <optional>

namespace QAccelPlot {
struct AxisMapping;
}

namespace QAccelPlot::Internal {

struct HeatmapShaderMapping {
    enum class Mode {
        Affine = 0,      
        Exponential = 1, 
        Logarithmic = 2  
    };

    Mode mode{Mode::Affine}; 
    double scale{0.0};       
    double offset{0.0};      
    double rate{0.0};        
    double shift{0.0};       
};

struct HeatmapGridDimension {
    double from;     
    double to;       
    int count;       
    bool logSpacing; 

    bool isValid() const;
    double cellCoordinate(double value) const;
    double cellCenter(int index) const;
    std::optional<Range> dataRange(bool logAxis) const;
    HeatmapShaderMapping shaderMapping(const AxisMapping& axis, double length) const;
};

struct HeatmapScroll {
    Qt::Orientation direction{Qt::Horizontal}; 
    double anchor{0.0};                        
    qint64 anchorCell{0};                      

    double edge(qint64 cell, double cellSpan) const;
};

} // namespace QAccelPlot::Internal
```


