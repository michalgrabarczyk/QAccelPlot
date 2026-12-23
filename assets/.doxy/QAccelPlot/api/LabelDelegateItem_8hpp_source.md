

# File LabelDelegateItem.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**internal**](dir_3acc16ec162842b49991cd4d9cea8fc4.md) **>** [**LabelDelegateItem.hpp**](LabelDelegateItem_8hpp.md)

[Go to the documentation of this file](LabelDelegateItem_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QPointer>
#include <QQmlComponent>
#include <QQuickItem>

namespace QAccelPlot::Internal {

class LabelDelegateItem {
public:
    [[nodiscard]] QQuickItem* item() const;

    void recreate(QQmlComponent* delegate, QQuickItem* owner, const char* ownerType);

private:
    QPointer<QQuickItem> item_;
};

} // namespace QAccelPlot::Internal
```


