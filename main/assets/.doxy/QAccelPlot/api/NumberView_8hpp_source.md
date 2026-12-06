

# File NumberView.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**NumberView.hpp**](NumberView_8hpp.md)

[Go to the documentation of this file](NumberView_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

namespace QAccelPlot::Internal {

struct NumberView {
    const double* doubles{nullptr}; 
    const float* floats{nullptr};   
    int stride{1};                  

    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] double at(int index, int offset = 0) const noexcept;
};

} // namespace QAccelPlot::Internal
```


