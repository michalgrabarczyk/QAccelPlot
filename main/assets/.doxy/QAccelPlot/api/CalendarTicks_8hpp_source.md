

# File CalendarTicks.hpp

[**File List**](files.md) **>** [**formatters**](dir_4eeeb48ede2263d8d479500d459323d3.md) **>** [**internal**](dir_5d21a914f9fc6a0914b7bb5bdcf315a8.md) **>** [**CalendarTicks.hpp**](CalendarTicks_8hpp.md)

[Go to the documentation of this file](CalendarTicks_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/AxisTickValues.hpp"

#include <QTimeZone>

#include <optional>

namespace QAccelPlot::Internal {

struct CalendarTickParams {
    qreal viewportLow{0.0};  
    qreal viewportHigh{0.0}; 
    int tickCount{1};        
    int subtickCount{0};     
    qreal minimumStep{0.0};  
    QTimeZone timeZone;      
};

[[nodiscard]] QTimeZone localTimeZone();

[[nodiscard]] std::optional<AxisTickValues> calendarTickValues(const CalendarTickParams& params);

} // namespace QAccelPlot::Internal
```


