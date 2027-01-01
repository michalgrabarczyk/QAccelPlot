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

/// \brief Vertices of a series that draws each rectangle as a quad positioned from a data texture.
///
/// Each rectangle has 6 vertices (two triangles) in the \c RectMaterial::attributeSet() layout:
/// rectangle index, quad corner (0–5), and category slot. The vertices hold no coordinates or
/// colors, so only a change of the rectangle count or of a rectangle's slot requires a rebuild.
class RectVertexCache final {
public:
    /// \brief Returns the category slot of rectangle \a index, see \c CategoryTable::slot().
    using SlotFunction = std::function<int(int index)>;

    /// \brief Number of vertices per rectangle.
    static constexpr int kVerticesPerRect{6};
    /// \brief Size of the vertices of one rectangle in bytes.
    static constexpr int kBytesPerRect{72};

    /// \brief Rebuilds the vertices of \a rectCount rectangles, keeping the allocation when it fits.
    ///
    /// Category slots come from \a slotAt, or are 0 (the series colors) when it is empty.
    void rebuild(int rectCount, const SlotFunction& slotAt);

    /// \brief Marks the vertices stale, keeping their allocation for the next rebuild.
    void invalidate() noexcept;

    /// \brief Returns whether the vertices were rebuilt since the last \c invalidate().
    [[nodiscard]] bool valid() const noexcept;

    /// \brief Returns the number of cached vertices.
    [[nodiscard]] int vertexCount() const noexcept;

    /// \brief Reallocates \a geometry to \c vertexCount vertices and copies the vertices into it.
    ///
    /// \a geometry must use the \c RectMaterial::attributeSet() layout.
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

/// \brief Returns the colors of every slot of \a table, see \c CategoryTable::slot(): slot 0 in
/// \a seriesFill and \a seriesBorder, and each category in its colors, falling back to the series
/// colors where it sets none.
std::vector<CategoryColorTexture::SlotColors> categorySlotColors(const CategoryTable& table, const QColor& seriesFill, const QColor& seriesBorder);

} // namespace QAccelPlot::Internal
