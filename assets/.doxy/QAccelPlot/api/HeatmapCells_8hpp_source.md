

# File HeatmapCells.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**HeatmapCells.hpp**](HeatmapCells_8hpp.md)

[Go to the documentation of this file](HeatmapCells_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/internal/CellValues.hpp"

#include <Qt>
#include <QtGlobal>

#include <cstdint>
#include <vector>

namespace QAccelPlot::Internal {

class HeatmapCells {
public:
    void assign(std::vector<float>&& values, int columns);
    void assign(std::vector<double>&& values, int columns);
    void setColumns(int columns);
    template <typename T> int append(const std::vector<T>& values, int count, Qt::Orientation direction, int capacity);
    void dropOldest(int count, Qt::Orientation direction);

    [[nodiscard]] int columns() const noexcept;
    [[nodiscard]] int rows() const noexcept;
    [[nodiscard]] int count() const noexcept;
    [[nodiscard]] int countAlong(Qt::Orientation direction) const noexcept;
    [[nodiscard]] double at(int row, int column) const noexcept;

    [[nodiscard]] const CellValues& values() const noexcept;
    [[nodiscard]] Qt::Orientation order() const noexcept;
    [[nodiscard]] int stripCount() const noexcept;
    [[nodiscard]] int stripSize() const noexcept;
    [[nodiscard]] qint64 firstStrip() const noexcept;
    [[nodiscard]] std::uint64_t revision() const noexcept;

private:
    // Rearranges the values so that the strips are the rows or columns along direction.
    void setOrder(Qt::Orientation direction);
    void splitIntoRows(int columns);

    CellValues values_;
    Qt::Orientation order_{Qt::Vertical};
    int stripSize_{0};
    int stripCount_{0};
    qint64 firstStrip_{0};
    std::uint64_t revision_{1};
};

} // namespace QAccelPlot::Internal
```


