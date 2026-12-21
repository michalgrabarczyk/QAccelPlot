//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/CategoryColorTexture.hpp"

#include "QAccelPlot/internal/MaxTextureSize.hpp"
#include "QAccelPlot/materials/internal/DataTextureLayout.hpp"

#include <QColorSpace>
#include <QImage>
#include <QQuickWindow>
#include <QSGTexture>

#include <algorithm>

namespace QAccelPlot::Internal {

namespace {

// Texels per slot: the fill color, then the border color.
constexpr auto kTexelsPerSlot = int{2};

} // namespace

CategoryColorTexture::~CategoryColorTexture()
{
    delete texture_;
}

void CategoryColorTexture::upload(QQuickWindow* window, const std::vector<SlotColors>& slotColors)
{
    if (!window) {
        return;
    }
    const auto maxSize = maxTextureSize(window);
    // An even width keeps both colors of a slot in one row.
    const auto maxWidth = dataTextureWidth(maxSize) / kTexelsPerSlot * kTexelsPerSlot;
    const auto maxSlots = static_cast<qint64>(maxWidth) / kTexelsPerSlot * maxSize;
    const auto slotCount = std::clamp(static_cast<qint64>(slotColors.size()), qint64{1}, maxSlots);
    auto texels = std::vector<QRgb>(static_cast<std::size_t>(slotCount * kTexelsPerSlot), qRgba(255, 255, 255, 255));
    for (std::size_t slot = 0; slot < std::min(slotColors.size(), static_cast<std::size_t>(slotCount)); ++slot) {
        texels[slot * kTexelsPerSlot] = slotColors[slot].fill.rgba();
        texels[slot * kTexelsPerSlot + 1] = slotColors[slot].border.rgba();
    }
    if (texture_ && texels == texels_) {
        return;
    }

    const auto texelCount = static_cast<int>(texels.size());
    const auto width = std::min(texelCount, maxWidth);
    auto image = QImage(width, dataTextureHeight(texelCount, width), QImage::Format_RGBA8888);
    if (image.isNull()) {
        return;
    }
    image.setColorSpace(QColorSpace());
    image.fill(Qt::transparent);
    for (auto i = 0; i < texelCount; ++i) {
        image.setPixel(i % width, i / width, texels[static_cast<std::size_t>(i)]);
    }
    // The shaders premultiply the sampled color, and Qt uploads this format without converting it.
    image.reinterpretAsFormat(QImage::Format_RGBA8888_Premultiplied);
    auto* replacement = window->createTextureFromImage(image);
    if (!replacement) {
        return;
    }
    replacement->setFiltering(QSGTexture::Nearest);
    replacement->setHorizontalWrapMode(QSGTexture::ClampToEdge);
    replacement->setVerticalWrapMode(QSGTexture::ClampToEdge);
    delete texture_;
    texture_ = replacement;
    texels_ = std::move(texels);
}

void CategoryColorTexture::commit(QSGMaterialShader::RenderState& state, QSGTexture** texture)
{
    if (!texture_) {
        *texture = nullptr;
        return;
    }
    auto* rhi = state.rhi();
    auto* updates = state.resourceUpdateBatch();
    if (!rhi || !updates) {
        *texture = nullptr;
        return;
    }
    texture_->commitTextureOperations(rhi, updates);
    *texture = texture_;
}

qint64 CategoryColorTexture::comparisonKey() const
{
    return texture_ ? texture_->comparisonKey() : qint64{};
}

} // namespace QAccelPlot::Internal
