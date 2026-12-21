//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/RectVertexCache.hpp"

#include "QAccelPlot/series/internal/CategoryTable.hpp"

#include <QSGGeometry>

#include <cstring>

namespace QAccelPlot::Internal {

void RectVertexCache::rebuild(const int rectCount, const SlotFunction& slotAt)
{
    static_assert(sizeof(Vertex) == 12, "Must match RectMaterial::attributeSet()");
    static_assert(sizeof(Vertex) * kVerticesPerRect == kBytesPerRect);
    vertices_.resize(static_cast<size_t>(rectCount) * kVerticesPerRect);
    for (auto i = 0; i < rectCount; ++i) {
        const auto base = static_cast<size_t>(i) * kVerticesPerRect;
        const auto id = static_cast<float>(i);
        const auto slot = static_cast<float>(slotAt ? slotAt(i) : 0);
        for (auto c = 0; c < kVerticesPerRect; ++c) {
            vertices_[base + static_cast<size_t>(c)] = Vertex{id, static_cast<float>(c), slot};
        }
    }
    valid_ = true;
}

void RectVertexCache::invalidate() noexcept
{
    valid_ = false;
}

bool RectVertexCache::valid() const noexcept
{
    return valid_;
}

int RectVertexCache::vertexCount() const noexcept
{
    return static_cast<int>(vertices_.size());
}

void RectVertexCache::copyTo(QSGGeometry& geometry) const
{
    Q_ASSERT(geometry.sizeOfVertex() == static_cast<int>(sizeof(Vertex)));
    geometry.allocate(vertexCount());
    if (!vertices_.empty()) {
        memcpy(geometry.vertexData(), vertices_.data(), vertices_.size() * sizeof(Vertex));
    }
}

std::vector<CategoryColorTexture::SlotColors> categorySlotColors(const CategoryTable& table, const QColor& seriesFill, const QColor& seriesBorder)
{
    auto slotColors = std::vector<CategoryColorTexture::SlotColors>{{seriesFill, seriesBorder}};
    slotColors.reserve(static_cast<std::size_t>(table.slotCount()));
    for (const auto& category : table.entries()) {
        slotColors.push_back({category.color.isValid() ? category.color : seriesFill, category.borderColor.isValid() ? category.borderColor : seriesBorder});
    }
    return slotColors;
}

} // namespace QAccelPlot::Internal
