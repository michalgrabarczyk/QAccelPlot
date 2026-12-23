

# File BarBorder.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**series**](dir_70064bc2bead69da871bd372e93dce80.md) **>** [**BarBorder.hpp**](BarBorder_8hpp.md)

[Go to the documentation of this file](BarBorder_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Border.hpp"
#include "QAccelPlot/series/BarSeries.hpp"

#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

class BarBorder : public Border {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(BarSeries::Edges edges READ edges WRITE setEdges NOTIFY edgesChanged)

public:
    explicit BarBorder(const QColor& color, qreal width, QObject* parent = nullptr);

    BarSeries::Edges edges() const;
    void setEdges(BarSeries::Edges edges);

signals:
    void edgesChanged();

private:
    BarSeries::Edges edges_{BarSeries::Edge::AllEdges};
};

} // namespace QAccelPlot
```


