//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/RectVertexCache.hpp"

#include "QAccelPlot/series/internal/CategoryTable.hpp"

#include <QSGGeometry>

#include <cstring>

namespace QAccelPlot::Internal {

void RectVertexCache::rebuild(const int rectCount, const ColorFunction& colorAt)
{
    static_assert(sizeof(Vertex) == 16, "Must match RectMaterial::attributeSet()");
    static_assert(sizeof(Vertex) * kVerticesPerRect == kBytesPerRect);
    vertices_.resize(static_cast<size_t>(rectCount) * kVerticesPerRect);
    for (auto i = 0; i < rectCount; ++i) {
        const auto base = static_cast<size_t>(i) * kVerticesPerRect;
        const auto id = static_cast<float>(i);
        const auto colors = colorAt ? colorAt(i) : Colors{Qt::white, Qt::white};
        const auto fill = toRgba8(colors.fill);
        const auto border = toRgba8(colors.border);
        for (auto c = 0; c < kVerticesPerRect; ++c) {
            vertices_[base + static_cast<size_t>(c)] = Vertex{id, static_cast<float>(c), fill, border};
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

RectVertexCache::Rgba8 RectVertexCache::toRgba8(const QColor& color)
{
    const auto rgb = color.toRgb();
    return Rgba8{static_cast<unsigned char>(rgb.red()), static_cast<unsigned char>(rgb.green()), static_cast<unsigned char>(rgb.blue()),
        static_cast<unsigned char>(rgb.alpha())};
}

RectVertexCache::Colors categoryColors(const CategoryTable& table, const std::optional<int> category, const QColor& seriesFill, const QColor& seriesBorder)
{
    if (!category) {
        return RectVertexCache::Colors{seriesFill, seriesBorder};
    }
    const auto fill = table.color(*category);
    const auto border = table.borderColor(*category);
    return RectVertexCache::Colors{fill.isValid() ? fill : seriesFill, border.isValid() ? border : seriesBorder};
}

} // namespace QAccelPlot::Internal
