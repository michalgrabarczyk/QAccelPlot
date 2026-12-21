//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/RectMaterial.hpp"

#include "QAccelPlot/materials/internal/RectUniforms.hpp"

#include <QByteArray>
#include <QSGMaterialShader>

#include <cstring>
#include <iterator>

namespace QAccelPlot {

class RectShader : public QSGMaterialShader {
public:
    RectShader()
    {
        setShaderFileName(VertexStage, QString::fromLatin1(":/qaccelplot/shaders/rect.vert.qsb"));
        setShaderFileName(FragmentStage, QString::fromLatin1(":/qaccelplot/shaders/rect.frag.qsb"));
    }

    bool updateUniformData(RenderState& state, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        QByteArray* buf = state.uniformData();
        if (!buf || buf->size() < static_cast<int>(sizeof(Internal::RectUbo))) {
            return false;
        }

        auto ubo = Internal::RectUbo{};
        Internal::writeRectUniforms(ubo, state, *static_cast<const RectMaterial*>(newMaterial));
        memcpy(buf->data(), &ubo, sizeof(ubo));
        return true;
    }

    void updateSampledImage(RenderState& state, int binding, QSGTexture** texture, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        auto* mat = static_cast<RectMaterial*>(newMaterial);
        if (binding == 1) {
            DataTextureMaterial::commitTexture(state, binding, texture, mat->dataTexture.get());
        } else if (binding == 2) {
            mat->categoryColors.commit(state, texture);
        }
    }
};

RectMaterial::RectMaterial() = default;

QSGMaterialType* RectMaterial::type() const
{
    static QSGMaterialType type;
    return &type;
}

QSGMaterialShader* RectMaterial::createShader(QSGRendererInterface::RenderMode) const
{
    return new RectShader;
}

const QSGGeometry::AttributeSet& RectMaterial::attributeSet()
{
    static constexpr int kVertexStride{12}; // float id (4) + float corner (4) + float category slot (4)

    static const QSGGeometry::Attribute attributes[] = {
        QSGGeometry::Attribute::create(0, 1, QSGGeometry::FloatType),
        QSGGeometry::Attribute::create(1, 1, QSGGeometry::FloatType),
        QSGGeometry::Attribute::create(2, 1, QSGGeometry::FloatType),
    };

    static const QSGGeometry::AttributeSet attrSet = {static_cast<int>(std::size(attributes)), kVertexStride, attributes};
    return attrSet;
}

int RectMaterial::compareExtra(const QSGMaterial* other) const
{
    const auto* m = static_cast<const RectMaterial*>(other);
    if (rectCount != m->rectCount) {
        return rectCount < m->rectCount ? -1 : 1;
    }
    for (auto i = 0; i < 2; ++i) {
        if (minimumSize[i] != m->minimumSize[i]) {
            return minimumSize[i] < m->minimumSize[i] ? -1 : 1;
        }
    }
    if (borderWidth != m->borderWidth) {
        return borderWidth < m->borderWidth ? -1 : 1;
    }
    if (borderColor.rgba() != m->borderColor.rgba()) {
        return borderColor.rgba() < m->borderColor.rgba() ? -1 : 1;
    }
    if (hoverColor.rgba() != m->hoverColor.rgba()) {
        return hoverColor.rgba() < m->hoverColor.rgba() ? -1 : 1;
    }
    if (hoveredIndex != m->hoveredIndex) {
        return hoveredIndex < m->hoveredIndex ? -1 : 1;
    }
    if (antialiasing != m->antialiasing) {
        return antialiasing < m->antialiasing ? -1 : 1;
    }
    const auto categoryColorsKey = categoryColors.comparisonKey();
    const auto otherCategoryColorsKey = m->categoryColors.comparisonKey();
    if (categoryColorsKey != otherCategoryColorsKey) {
        return categoryColorsKey < otherCategoryColorsKey ? -1 : 1;
    }
    return 0;
}

} // namespace QAccelPlot
