

# File ColormapExtremes.hpp

[**File List**](files.md) **>** [**effects**](dir_2cb1ffa6338b0172fd78b92843e0e53d.md) **>** [**ColormapExtremes.hpp**](ColormapExtremes_8hpp.md)

[Go to the documentation of this file](ColormapExtremes_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

class ColormapExtremes : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(QColor overColor READ overColor WRITE setOverColor RESET resetOverColor NOTIFY overColorChanged)
    Q_PROPERTY(qreal overThreshold READ overThreshold WRITE setOverThreshold RESET resetOverThreshold NOTIFY overThresholdChanged)
    Q_PROPERTY(QColor underColor READ underColor WRITE setUnderColor RESET resetUnderColor NOTIFY underColorChanged)
    Q_PROPERTY(qreal underThreshold READ underThreshold WRITE setUnderThreshold RESET resetUnderThreshold NOTIFY underThresholdChanged)
    Q_PROPERTY(QColor invalidColor READ invalidColor WRITE setInvalidColor RESET resetInvalidColor NOTIFY invalidColorChanged)

public:
    explicit ColormapExtremes(QObject* parent = nullptr);

    QColor overColor() const;
    void setOverColor(const QColor& color);
    void resetOverColor();

    qreal overThreshold() const;
    void setOverThreshold(qreal value);
    void resetOverThreshold();

    QColor underColor() const;
    void setUnderColor(const QColor& color);
    void resetUnderColor();

    qreal underThreshold() const;
    void setUnderThreshold(qreal value);
    void resetUnderThreshold();

    QColor invalidColor() const;
    void setInvalidColor(const QColor& color);
    void resetInvalidColor();

signals:
    void overColorChanged();
    void overThresholdChanged();
    void underColorChanged();
    void underThresholdChanged();
    void invalidColorChanged();

private:
    // Sets stored to color, an invalid color unsetting it; returns whether it changed.
    static bool assign(QColor& stored, const QColor& color);
    // Sets stored to value, NaN unsetting it; returns whether it changed. Compares exactly.
    static bool assign(qreal& stored, qreal value);

    QColor overColor_;
    qreal overThreshold_;
    QColor underColor_;
    qreal underThreshold_;
    QColor invalidColor_;
};

} // namespace QAccelPlot
```


