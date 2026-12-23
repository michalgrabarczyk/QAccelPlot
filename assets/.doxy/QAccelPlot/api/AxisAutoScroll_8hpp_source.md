

# File AxisAutoScroll.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**AxisAutoScroll.hpp**](AxisAutoScroll_8hpp.md)

[Go to the documentation of this file](AxisAutoScroll_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

class AxisAutoScroll : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(qreal span READ span WRITE setSpan RESET resetSpan NOTIFY spanChanged)
    Q_PROPERTY(bool paused READ paused WRITE setPaused NOTIFY pausedChanged)

public:
    explicit AxisAutoScroll(QObject* parent = nullptr);

    qreal span() const;
    void setSpan(qreal span);
    void resetSpan();

    bool paused() const;
    void setPaused(bool paused);

signals:
    void spanChanged();
    void pausedChanged();

private:
    qreal span_;
    bool paused_{false};
};

} // namespace QAccelPlot
```


