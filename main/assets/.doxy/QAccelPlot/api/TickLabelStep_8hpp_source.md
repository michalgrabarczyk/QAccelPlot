

# File TickLabelStep.hpp

[**File List**](files.md) **>** [**formatters**](dir_4eeeb48ede2263d8d479500d459323d3.md) **>** [**internal**](dir_5d21a914f9fc6a0914b7bb5bdcf315a8.md) **>** [**TickLabelStep.hpp**](TickLabelStep_8hpp.md)

[Go to the documentation of this file](TickLabelStep_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot {
struct TickSet;
}

namespace QAccelPlot::Internal {

qreal explicitTickStep(const TickSet& tickSet);

qreal tickLabelStep(const TickSet& tickSet, qsizetype index);

qreal ownPrefixTickLabelStep(const TickSet& tickSet, qsizetype index);

} // namespace QAccelPlot::Internal
```


