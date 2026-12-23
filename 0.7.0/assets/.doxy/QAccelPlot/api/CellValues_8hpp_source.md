

# File CellValues.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**CellValues.hpp**](CellValues_8hpp.md)

[Go to the documentation of this file](CellValues_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/internal/SlidingBuffer.hpp"

#include <cstddef>
#include <vector>

namespace QAccelPlot::Internal {

class CellValues {
public:
    void assign(std::vector<float>&& values);
    void assign(std::vector<double>&& values);
    void append(const float* values, std::size_t count);
    void append(const double* values, std::size_t count);
    void dropFront(std::size_t count);
    void truncate(std::size_t count);

    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] bool isDouble() const noexcept;
    [[nodiscard]] const float* floats() const noexcept;
    [[nodiscard]] const double* doubles() const noexcept;
    [[nodiscard]] double at(std::size_t index) const noexcept;
    [[nodiscard]] int floatsPerValue() const noexcept;

private:
    SlidingBuffer<float> floats_;
    SlidingBuffer<double> doubles_;
    bool isDouble_{false};
};

} // namespace QAccelPlot::Internal
```


