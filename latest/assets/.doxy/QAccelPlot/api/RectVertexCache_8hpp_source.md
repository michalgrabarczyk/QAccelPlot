

# File RectVertexCache.hpp

[**File List**](files.md) **>** [**internal**](dir_70e6e0d61970c92b37b608a046280901.md) **>** [**RectVertexCache.hpp**](RectVertexCache_8hpp.md)

[Go to the documentation of this file](RectVertexCache_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/internal/CategoryColorTexture.hpp"

#include <functional>
#include <vector>

class QSGGeometry;

namespace QAccelPlot::Internal {

class CategoryTable;

class RectVertexCache final {
public:
    using SlotFunction = std::function<int(int index)>;

    static constexpr int kVerticesPerRect{6};
    static constexpr int kBytesPerRect{72};

    void rebuild(int rectCount, const SlotFunction& slotAt);

    void invalidate() noexcept;

    [[nodiscard]] bool valid() const noexcept;

    [[nodiscard]] int vertexCount() const noexcept;

    void copyTo(QSGGeometry& geometry) const;

private:
    struct Vertex {
        float id;
        float corner;
        float slot;
    };

    std::vector<Vertex> vertices_;
    bool valid_{false};
};

std::vector<CategoryColorTexture::SlotColors> categorySlotColors(const CategoryTable& table, const QColor& seriesFill, const QColor& seriesBorder);

} // namespace QAccelPlot::Internal
```


