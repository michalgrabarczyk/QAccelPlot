

# File DataPointHover.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**DataPointHover.hpp**](DataPointHover_8hpp.md)

[Go to the documentation of this file](DataPointHover_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>

#include <functional>

namespace QAccelPlot {

class PlotSeries;

namespace Internal {

class DataPointHover {
public:
    DataPointHover(PlotSeries& series, std::function<void()> indexChanged, const QColor& color = {});

    int index() const;
    void setIndex(int index);
    void keepWithin(int count);

    QColor color() const;
    bool setColor(const QColor& color);

    QColor shaderColor() const;
    float shaderIndex() const;

private:
    PlotSeries& series_;
    std::function<void()> indexChanged_;
    QColor color_;
    int index_{-1};
};

} // namespace Internal
} // namespace QAccelPlot
```


