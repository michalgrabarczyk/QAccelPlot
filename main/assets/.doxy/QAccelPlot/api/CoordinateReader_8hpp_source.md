

# File CoordinateReader.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**CoordinateReader.hpp**](CoordinateReader_8hpp.md)

[Go to the documentation of this file](CoordinateReader_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QString>
#include <QVariant>
#include <QtGlobal>

namespace QAccelPlot::Internal {

class CoordinateReader {
public:
    explicit CoordinateReader(const char* seriesName);

    double read(const QVariant& value, const QString& key, qsizetype index, double missing);
    double readRequired(const QVariant& value, const QString& key, qsizetype index);
    void warnUnreadableDataPoint(const QVariant& value, qsizetype index);

private:
    const char* seriesName_;
    bool warned_ = false;
};

} // namespace QAccelPlot::Internal
```


