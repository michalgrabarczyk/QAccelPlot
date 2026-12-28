

# File ZeroLine.hpp

[**File List**](files.md) **>** [**grid**](dir_112dd686688a4740e45fb78d5fc35b31.md) **>** [**ZeroLine.hpp**](ZeroLine_8hpp.md)

[Go to the documentation of this file](ZeroLine_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

class ZeroLine : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(bool visible READ visible WRITE setVisible NOTIFY visibleChanged)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(qreal width READ width WRITE setWidth NOTIFY widthChanged)

public:
    explicit ZeroLine(QObject* parent = nullptr);

    bool visible() const;
    void setVisible(bool on);

    QColor color() const;
    void setColor(const QColor& color);

    qreal width() const;
    void setWidth(qreal width);

signals:
    void visibleChanged();
    void colorChanged();
    void widthChanged();

private:
    bool visible_{false};
    QColor color_{ColorPalette::dark().zeroLine};
    qreal width_{2.0};
};

} // namespace QAccelPlot
```


