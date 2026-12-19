

# File AxisLimits.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**AxisLimits.hpp**](AxisLimits_8hpp.md)

[Go to the documentation of this file](AxisLimits_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

class AxisLimits : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(qreal lowerBound READ lowerBound WRITE setLowerBound RESET resetLowerBound NOTIFY lowerBoundChanged)
    Q_PROPERTY(qreal upperBound READ upperBound WRITE setUpperBound RESET resetUpperBound NOTIFY upperBoundChanged)
    Q_PROPERTY(qreal minSpan READ minSpan WRITE setMinSpan RESET resetMinSpan NOTIFY minSpanChanged)

public:
    explicit AxisLimits(QObject* parent = nullptr);

    qreal lowerBound() const;
    void setLowerBound(qreal bound);
    void resetLowerBound();

    qreal upperBound() const;
    void setUpperBound(qreal bound);
    void resetUpperBound();

    qreal minSpan() const;
    void setMinSpan(qreal span);
    void resetMinSpan();

    bool isInverted() const;
    bool isRestrictive() const;

signals:
    void lowerBoundChanged();
    void upperBoundChanged();
    void minSpanChanged();

private:
    // Sets bound to value unless value is infinite; returns whether it changed.
    bool setBound(qreal& bound, qreal value, const char* name);
    // Warns when a change made the bounds inverted.
    void warnIfInverted(bool wasInverted) const;

    qreal lowerBound_;
    qreal upperBound_;
    qreal minSpan_;
};

} // namespace QAccelPlot
```


