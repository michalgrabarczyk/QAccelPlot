//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QSGMaterialShader>

#include <vector>

QT_FORWARD_DECLARE_CLASS(QQuickWindow)
QT_FORWARD_DECLARE_CLASS(QSGTexture)

namespace QAccelPlot::Internal {

/// \brief Lookup texture of the fill and border color of each category slot, see \c CategoryTable::slot().
///
/// Slot \c s holds its fill color in texel \c 2s and its border color in texel \c 2s+1, in rows
/// as wide as the GPU allows; rect_geometry.glsl reads it. Changing the colors replaces only this
/// texture, never the vertices that carry the slots.
class CategoryColorTexture {
public:
    /// \brief Fill and border color of one slot.
    struct SlotColors {
        QColor fill;   ///< \brief Fill color.
        QColor border; ///< \brief Border color.
    };

    CategoryColorTexture() = default;
    ~CategoryColorTexture();

    CategoryColorTexture(const CategoryColorTexture&) = delete;
    CategoryColorTexture& operator=(const CategoryColorTexture&) = delete;

    /// \brief Replaces the texture when \a slotColors, the colors of slots 0 onward, changed.
    ///
    /// An empty \a slotColors uploads slot 0 alone in white, which keeps the sampler valid. Slots
    /// beyond the GPU texture limit are dropped; the shader draws them in the series colors.
    void upload(QQuickWindow* window, const std::vector<SlotColors>& slotColors);
    /// \brief Commits the texture for the sampler being updated.
    void commit(QSGMaterialShader::RenderState& state, QSGTexture** texture);
    /// \brief Returns the scene-graph comparison key for the uploaded texture, or zero when no texture exists.
    qint64 comparisonKey() const;

private:
    QSGTexture* texture_{nullptr};
    // The uploaded colors, two per slot.
    std::vector<QRgb> texels_;
};

} // namespace QAccelPlot::Internal
