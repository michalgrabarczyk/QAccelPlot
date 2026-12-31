

# File AspectLock.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**AspectLock.hpp**](AspectLock_8hpp.md)

[Go to the documentation of this file](AspectLock_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/internal/EffectiveLimits.hpp"

#include <QList>
#include <QPointer>
#include <QtGlobal>

namespace QAccelPlot {

class Axis;

namespace Internal {

enum class AspectLinkStatus {
    Unlocked,        
    Active,          
    Pending,         
    LogScale,        
    Chain,           
    SameOrientation, 
    OtherPlot,       
};

[[nodiscard]] AspectLinkStatus aspectLinkStatus(const Axis* axis, const QList<Axis*>& attached);

[[nodiscard]] const char* aspectLinkWarning(AspectLinkStatus status);

struct AspectLockGroup {
    Axis* anchor{nullptr}; 
    QList<Axis*> members;  

    [[nodiscard]] QList<Axis*> axes() const;
};

[[nodiscard]] QList<AspectLockGroup> aspectLockGroups(const QList<Axis*>& attached);

[[nodiscard]] AspectLockGroup aspectLockGroupOf(const QList<Axis*>& attached, Axis* axis);

struct ViewportRequest {
    QPointer<Axis> axis; 
    Range range;         
    qreal pivot{kCenterPivot};
};

enum class ViewportChange {
    Request, 
    Gesture, 
    Refresh, 
};

[[nodiscard]] ViewportRequest movedRequest(const ViewportRequest& request, const Range& before, const Range& after, qreal unwidenedPivot);

struct LockedRange {
    Range range;            
    qreal length;           
    qreal ratio{1.0};       
    EffectiveLimits limits; 
    qreal pivot{kCenterPivot};
};

[[nodiscard]] Range containLockedRanges(const LockedRange& anchor, QList<LockedRange>& members);

} // namespace Internal
} // namespace QAccelPlot
```


