

# File DataTextureStream.hpp

[**File List**](files.md) **>** [**internal**](dir_3c3be61dbf90c69b9ad6cd32d23f3e24.md) **>** [**DataTextureStream.hpp**](DataTextureStream_8hpp.md)

[Go to the documentation of this file](DataTextureStream_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

namespace QAccelPlot::Internal {

struct DataTextureStream {
    int firstChanged{0}; 
    int reserved{0};     
    int ringStart{0};    

    [[nodiscard]] constexpr DataTextureStream inFloats(const int floatsPerItem) const
    {
        return {firstChanged * floatsPerItem, reserved * floatsPerItem, ringStart * floatsPerItem};
    }
};

} // namespace QAccelPlot::Internal
```


