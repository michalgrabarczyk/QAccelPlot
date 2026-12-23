

# File Interaction.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**Interaction.hpp**](Interaction_8hpp.md)

[Go to the documentation of this file](Interaction_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QFlags>
#include <QObject>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

namespace QAccelPlot {

namespace InteractionNS {
Q_NAMESPACE
QML_NAMED_ELEMENT(Interaction)


enum class Interaction {
    None = 0x0,                 
    Pan = 0x1,                  
    Zoom = 0x2,                 
    Rescale = 0x4,              
    All = Pan | Zoom | Rescale, 
};
Q_DECLARE_FLAGS(Interactions, Interaction)
Q_FLAG_NS(Interactions)
Q_DECLARE_OPERATORS_FOR_FLAGS(Interactions)
} // namespace InteractionNS

using Interaction = InteractionNS::Interaction;
using Interactions = InteractionNS::Interactions;

} // namespace QAccelPlot
```


