//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/BarMaterial.hpp"

#include "QAccelPlot/materials/internal/ColormapColorUniforms.hpp"
#include "QAccelPlot/materials/internal/GlowUniforms.hpp"
#include "QAccelPlot/materials/internal/ItemOpacityUniforms.hpp"
#include "QAccelPlot/materials/internal/RectUniforms.hpp"

#include <QByteArray>
#include <QSGMaterialShader>

#include <array>
#include <cstring>
#include <utility>

namespace QAccelPlot {

namespace {

// Mirrors the std140 block in bar.vert: the rect.vert block followed by the bar geometry and colormap.
struct BarUbo {
    Internal::RectUbo rect;                         // 0–175
    float barWidth;                                 // 176–179
    float barOffset;                                // 180–183
    float baseline;                                 // 184–187
    float horizontal;                               // 188–191
    float ranged;                                   // 192–195
    float colorSource;                              // 196–199
    float valueMin;                                 // 200–203
    float valueMax;                                 // 204–207
    float valueOrigin;                              // 208–211
    float valueLogScale;                            // 212–215
    float padding[2];                               // 216–223
    Internal::ItemOpacityUniforms itemOpacity;      // 224–751
    Internal::GlowUniforms glow;                    // 752–783
    Internal::ColormapColorUniforms colormapColors; // 784–799
};

static_assert(sizeof(BarUbo) == 800);

class BarShader : public QSGMaterialShader {
public:
    BarShader()
    {
        setShaderFileName(VertexStage, QString::fromLatin1(":/qaccelplot/shaders/bar.vert.qsb"));
        setShaderFileName(FragmentStage, QString::fromLatin1(":/qaccelplot/shaders/rect.frag.qsb"));
    }

    bool updateUniformData(RenderState& state, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        QByteArray* buf = state.uniformData();
        if (!buf || buf->size() < static_cast<int>(sizeof(BarUbo))) {
            return false;
        }

        const auto* mat = static_cast<const BarMaterial*>(newMaterial);
        auto ubo = BarUbo{};
        Internal::writeRectUniforms(ubo.rect, state, *mat);
        ubo.barWidth = mat->barWidth;
        ubo.barOffset = mat->barOffset;
        ubo.baseline = mat->baseline;
        ubo.horizontal = mat->horizontal;
        ubo.ranged = mat->ranged;
        ubo.colorSource = mat->colorSource;
        ubo.valueMin = mat->valueMin;
        ubo.valueMax = mat->valueMax;
        ubo.valueOrigin = mat->valueOrigin;
        ubo.valueLogScale = mat->valueLogScale;
        ubo.itemOpacity = Internal::itemOpacityUniforms(mat->itemFade, mat->itemTrail);
        ubo.glow = Internal::glowUniforms(mat->glow);
        ubo.colormapColors = Internal::colormapColorUniforms(mat->invalidColor);
        memcpy(buf->data(), &ubo, sizeof(ubo));
        return true;
    }

    void updateSampledImage(RenderState& state, int binding, QSGTexture** texture, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        auto* mat = static_cast<BarMaterial*>(newMaterial);
        if (binding == 1) {
            DataTextureMaterial::commitTexture(state, binding, texture, mat->dataTexture.get());
        } else if (binding == 2) {
            mat->colorMap.commit(state, texture);
        }
    }
};

}

BarMaterial::BarMaterial() = default;

QSGMaterialType* BarMaterial::type() const
{
    static QSGMaterialType type;
    return &type;
}

QSGMaterialShader* BarMaterial::createShader(QSGRendererInterface::RenderMode) const
{
    return new BarShader;
}

int BarMaterial::compareExtra(const QSGMaterial* other) const
{
    const auto rectResult = RectMaterial::compareExtra(other);
    if (rectResult != 0) {
        return rectResult;
    }
    const auto* m = static_cast<const BarMaterial*>(other);
    const auto mine = std::array<float, 10>{barWidth, barOffset, baseline, horizontal, ranged, colorSource, valueMin, valueMax, valueOrigin, valueLogScale};
    const auto theirs = std::array<float, 10>{
        m->barWidth, m->barOffset, m->baseline, m->horizontal, m->ranged, m->colorSource, m->valueMin, m->valueMax, m->valueOrigin, m->valueLogScale};
    for (size_t i = 0; i < mine.size(); ++i) {
        if (mine[i] != theirs[i]) {
            return mine[i] < theirs[i] ? -1 : 1;
        }
    }
    const auto invalidKey = std::pair{invalidColor.isValid(), quint64{invalidColor.rgba64()}};
    const auto otherInvalidKey = std::pair{m->invalidColor.isValid(), quint64{m->invalidColor.rgba64()}};
    if (invalidKey != otherInvalidKey) {
        return invalidKey < otherInvalidKey ? -1 : 1;
    }
    const auto colorMapKey = colorMap.comparisonKey();
    const auto otherColorMapKey = m->colorMap.comparisonKey();
    if (colorMapKey != otherColorMapKey) {
        return colorMapKey < otherColorMapKey ? -1 : 1;
    }
    return 0;
}

} // namespace QAccelPlot
