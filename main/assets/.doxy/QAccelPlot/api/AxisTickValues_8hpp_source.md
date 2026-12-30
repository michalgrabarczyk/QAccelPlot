

# File AxisTickValues.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**AxisTickValues.hpp**](AxisTickValues_8hpp.md)

[Go to the documentation of this file](AxisTickValues_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QList>

namespace QAccelPlot {

struct AxisTickValues {
    QList<qreal> majorValues;   
    QList<qreal> subtickValues; 
    qreal step{0.0};            
    bool logScale{false};
    bool hasBoundTicks{false};    
    bool hasExplicitTicks{false}; 
};

} // namespace QAccelPlot
```


