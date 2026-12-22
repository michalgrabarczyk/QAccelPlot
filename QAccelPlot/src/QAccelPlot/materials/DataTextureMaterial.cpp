//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/DataTextureMaterial.hpp"

#include <QSGGeometry>

#include <algorithm>
#include <cstring>
#include <iterator>

namespace QAccelPlot {

constexpr int kCommonUniformSize{116};

struct CommonUbo {
    float matrix[16];      // 0–63
    float color[4];        // 64–79
    float domainMin[2];    // 80–87
    float domainMax[2];    // 88–95
    float viewportSize[2]; // 96–103
    float logScaleX;       // 104–107
    float logScaleY;       // 108–111
    float useVertexColor;  // 112–115
};

static_assert(sizeof(CommonUbo) == kCommonUniformSize);

DataTextureMaterial::DataTextureMaterial()
{
    setFlag(QSGMaterial::Blending | QSGMaterial::RequiresFullMatrix);
}

int DataTextureMaterial::compare(const QSGMaterial* other) const
{
    const auto* m = static_cast<const DataTextureMaterial*>(other);
    if (color.rgba() != m->color.rgba()) {
        return color.rgba() < m->color.rgba() ? -1 : 1;
    }
    if (domainMin != m->domainMin) {
        return domainMin.x() != m->domainMin.x() ? (domainMin.x() < m->domainMin.x() ? -1 : 1) : (domainMin.y() < m->domainMin.y() ? -1 : 1);
    }
    if (domainMax != m->domainMax) {
        return domainMax.x() != m->domainMax.x() ? (domainMax.x() < m->domainMax.x() ? -1 : 1) : (domainMax.y() < m->domainMax.y() ? -1 : 1);
    }
    if (viewportSize != m->viewportSize) {
        return viewportSize.x() != m->viewportSize.x() ? (viewportSize.x() < m->viewportSize.x() ? -1 : 1) : (viewportSize.y() < m->viewportSize.y() ? -1 : 1);
    }
    if (logScaleX != m->logScaleX) {
        return logScaleX < m->logScaleX ? -1 : 1;
    }
    if (logScaleY != m->logScaleY) {
        return logScaleY < m->logScaleY ? -1 : 1;
    }
    if (useVertexColor != m->useVertexColor) {
        return useVertexColor < m->useVertexColor ? -1 : 1;
    }

    const auto* texture = sampledTexture();
    const auto* otherTexture = m->sampledTexture();
    const auto textureKey = texture ? texture->comparisonKey() : qint64{};
    const auto otherTextureKey = otherTexture ? otherTexture->comparisonKey() : qint64{};
    if (textureKey != otherTextureKey) {
        return textureKey < otherTextureKey ? -1 : 1;
    }
    if (const auto fadeOrder = Internal::compareItemFades(itemFade, m->itemFade); fadeOrder != 0) {
        return fadeOrder;
    }
    if (const auto trailOrder = Internal::compareItemTrails(itemTrail, m->itemTrail); trailOrder != 0) {
        return trailOrder;
    }
    if (const auto glowOrder = Internal::compareGlowStyles(glow, m->glow); glowOrder != 0) {
        return glowOrder;
    }
    return compareExtra(other);
}

bool DataTextureMaterial::writeCommonUniforms(char* buf, const int bufSize, const QMatrix4x4& matrix, const DataTextureMaterial* mat)
{
    if (bufSize < kCommonUniformSize) {
        return false;
    }

    auto ubo = CommonUbo{};
    memcpy(ubo.matrix, matrix.constData(), sizeof(ubo.matrix));
    ubo.color[0] = float(mat->color.redF());
    ubo.color[1] = float(mat->color.greenF());
    ubo.color[2] = float(mat->color.blueF());
    ubo.color[3] = float(mat->color.alphaF());
    ubo.domainMin[0] = mat->domainMin.x();
    ubo.domainMin[1] = mat->domainMin.y();
    ubo.domainMax[0] = mat->domainMax.x();
    ubo.domainMax[1] = mat->domainMax.y();
    ubo.viewportSize[0] = mat->viewportSize.x();
    ubo.viewportSize[1] = mat->viewportSize.y();
    ubo.logScaleX = mat->logScaleX;
    ubo.logScaleY = mat->logScaleY;
    ubo.useVertexColor = mat->useVertexColor;
    memcpy(buf, &ubo, sizeof(ubo));
    return true;
}

void DataTextureMaterial::uploadTexture(
    QQuickWindow* window, const float* data, const int floatCount, const int firstChangedFloat, const int reservedFloatCount, const int ringStart)
{
    if (!dataTexture) {
        dataTexture = std::make_shared<DataTexture>();
    }
    if (firstChangedFloat > 0 && writeChangedFloats(window, data, floatCount, firstChangedFloat, ringStart)) {
        return;
    }
    dataTexture->upload(window, data, floatCount, reservedFloatCount, ringStart);
}

void DataTextureMaterial::commitTexture(QSGMaterialShader::RenderState& state, const int binding, QSGTexture** texture, const DataTexture* data)
{
    auto* dataTexture = data ? data->texture() : nullptr;
    if (binding != 1 || !dataTexture) {
        return;
    }

    auto* rhi = state.rhi();
    auto* resourceUpdateBatch = state.resourceUpdateBatch();
    if (!rhi || !resourceUpdateBatch) {
        *texture = nullptr;
        return;
    }

    dataTexture->commitTextureOperations(rhi, resourceUpdateBatch);
    *texture = dataTexture;
}

bool DataTextureMaterial::writeChangedFloats(
    QQuickWindow* window, const float* data, const int floatCount, const int firstChangedFloat, const int ringStart) const
{
    const auto changed = data + firstChangedFloat;
    const auto changedCount = floatCount - firstChangedFloat;
    const auto unchangedAtEnd = floatCount - ringStart;
    // Texel of the first changed float; changed floats past the end of the ring continue at its start.
    const auto texel = firstChangedFloat < unchangedAtEnd ? ringStart + firstChangedFloat : firstChangedFloat - unchangedAtEnd;
    const auto beforeEnd = std::min(changedCount, floatCount - texel);
    // The second write lies before the first one, so it fits too.
    return dataTexture->write(window, texel, changed, beforeEnd) && dataTexture->write(window, 0, changed + beforeEnd, changedCount - beforeEnd);
}

const QSGGeometry::AttributeSet& DataTextureMaterial::vertexIndexAttributeSet()
{
    static constexpr int kVertexStride{4};        // uchar4 placeholder; Metal needs a multiple of 4
    static constexpr int kAttrLocationPadding{0}; // layout(location = 0) in marker_vertex.glsl

    static const QSGGeometry::Attribute attributes[] = {
        QSGGeometry::Attribute::create(kAttrLocationPadding, 4, QSGGeometry::UnsignedByteType),
    };
    static const QSGGeometry::AttributeSet attrSet = {static_cast<int>(std::size(attributes)), kVertexStride, attributes};
    return attrSet;
}

QSGTexture* DataTextureMaterial::sampledTexture() const
{
    return dataTexture ? dataTexture->texture() : nullptr;
}

int DataTextureMaterial::compareExtra([[maybe_unused]] const QSGMaterial* other) const
{
    return 0;
}

} // namespace QAccelPlot
