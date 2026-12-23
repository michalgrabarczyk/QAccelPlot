

# File QueuedOnce.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**QueuedOnce.hpp**](QueuedOnce_8hpp.md)

[Go to the documentation of this file](QueuedOnce_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QMetaObject>
#include <QObject>

#include <utility>

namespace QAccelPlot::Internal {

template <typename Function> void invokeQueuedOnce(QObject* context, bool& queued, Function function)
{
    if (std::exchange(queued, true)) {
        return;
    }
    QMetaObject::invokeMethod(
        context,
        [&queued, function = std::move(function)]() mutable {
            queued = false;
            function();
        },
        Qt::QueuedConnection);
}

} // namespace QAccelPlot::Internal
```


