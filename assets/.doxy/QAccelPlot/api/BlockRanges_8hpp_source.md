

# File BlockRanges.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**BlockRanges.hpp**](BlockRanges_8hpp.md)

[Go to the documentation of this file](BlockRanges_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

#include <QtGlobal>

#include <deque>
#include <functional>
#include <optional>

namespace QAccelPlot::Internal {

class BlockRanges {
public:
    struct Ranges {
        std::optional<Range> x; 
        std::optional<Range> y; 
    };

    using Scan = std::function<Ranges(qint64 first, qint64 last)>;

    [[nodiscard]] Ranges ranges(qint64 first, qint64 last, const Scan& scan);
    void changed(qint64 number);
    void clear();

private:
    // Blocks of consecutive data points from block number firstBlock_ on; unset ones were discarded.
    std::deque<std::optional<Ranges>> blocks_;
    qint64 firstBlock_{0};
};

} // namespace QAccelPlot::Internal
```


