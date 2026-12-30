

# File CalendarUnits.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**CalendarUnits.hpp**](CalendarUnits_8hpp.md)

[Go to the documentation of this file](CalendarUnits_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot::Internal {

inline constexpr auto kSecondMs = qint64{1000};
inline constexpr auto kMinuteMs = 60 * kSecondMs;
inline constexpr auto kHourMs = 60 * kMinuteMs;
inline constexpr auto kDayMs = 24 * kHourMs;
inline constexpr auto kMonthMs = 30 * kDayMs;
inline constexpr auto kYearMs = 365 * kDayMs;

} // namespace QAccelPlot::Internal
```


