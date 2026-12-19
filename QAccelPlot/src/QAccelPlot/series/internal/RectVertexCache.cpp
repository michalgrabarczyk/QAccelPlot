//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/RectVertexCache.hpp"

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
        const auto fill = colors.fill.toRgb();
        const auto border = colors.border.toRgb();
        for (auto c = 0; c < kVerticesPerRect; ++c) {
            auto& v = vertices_[base + static_cast<size_t>(c)];
            v.id = id;
            v.corner = static_cast<float>(c);
            v.r = static_cast<unsigned char>(fill.red());
            v.g = static_cast<unsigned char>(fill.green());
            v.b = static_cast<unsigned char>(fill.blue());
            v.a = static_cast<unsigned char>(fill.alpha());
            v.borderR = static_cast<unsigned char>(border.red());
            v.borderG = static_cast<unsigned char>(border.green());
            v.borderB = static_cast<unsigned char>(border.blue());
            v.borderA = static_cast<unsigned char>(border.alpha());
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

} // namespace QAccelPlot::Internal
