

# File AxisLabelPainter.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**internal**](dir_3acc16ec162842b49991cd4d9cea8fc4.md) **>** [**AxisLabelPainter.hpp**](AxisLabelPainter_8hpp.md)

[Go to the documentation of this file](AxisLabelPainter_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QRectF>
#include <Qt>

class QPainter;

namespace QAccelPlot {
class AxisLabel;
}

namespace QAccelPlot::Internal {

void paintAxisLabel(QPainter* painter, const AxisLabel& label, const QRectF& dataRect, qreal baseline, Qt::Edge outward, const QColor& color);

} // namespace QAccelPlot::Internal
```


