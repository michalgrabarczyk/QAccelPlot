

# File PointListReader.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**PointListReader.hpp**](PointListReader_8hpp.md)

[Go to the documentation of this file](PointListReader_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QJSValue>

#include <optional>
#include <vector>

namespace QAccelPlot::Internal {

std::optional<std::vector<double>> readPointList(const char* seriesName, const QJSValue& points);

std::optional<std::vector<double>> readCoordinateLists(const char* seriesName, const QJSValue& xs, const QJSValue& ys);

} // namespace QAccelPlot::Internal
```


