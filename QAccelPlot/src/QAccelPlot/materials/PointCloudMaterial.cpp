//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/PointCloudMaterial.hpp"

#include "QAccelPlot/materials/internal/GlowUniforms.hpp"
#include "QAccelPlot/materials/internal/ItemOpacityUniforms.hpp"

#include <QByteArray>
#include <QSGMaterialShader>

#include <cstring>

namespace QAccelPlot {

namespace {

constexpr auto kCommonUniformSize = 116;

struct PointCloudUboTail {
    float markerSize;                          // 116–119
    float antialiasingEnabled;                 // 120–123
    float antialiasingFeather;                 // 124–127
    float valueMin[2];                         // 128–135, split-precision (high, low)
    float valueMax[2];                         // 136–143, split-precision (high, low)
    float stride;                              // 144–147
    int shapeType;                             // 148–151
    float markerStrokeWidth;                   // 152–155
    float markerFilled;                        // 156–159
    float valueLogScale;                       // 160–163
    float opacity;                             // 164–167
    int valuePrecise;                          // 168–171
    float splitPrecisionOne;                   // 172–175, always 1.0, see split_precision.glsl
    Internal::ItemOpacityUniforms itemOpacity; // 176–703
    Internal::GlowUniforms glow;               // 704–735
};

constexpr auto kPointCloudUboSize = kCommonUniformSize + static_cast<int>(sizeof(PointCloudUboTail));

static_assert(sizeof(PointCloudUboTail) == 620);
static_assert(kPointCloudUboSize == 736);

int compareValues(const float left, const float right)
{
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

class PointCloudShader : public QSGMaterialShader {
public:
    PointCloudShader()
    {
        setShaderFileName(VertexStage, QString::fromLatin1(":/qaccelplot/shaders/point_cloud.vert.qsb"));
        setShaderFileName(FragmentStage, QString::fromLatin1(":/qaccelplot/shaders/point_cloud.frag.qsb"));
    }

    bool updateUniformData(RenderState& state, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        auto* buffer = state.uniformData();
        if (!buffer || buffer->size() < kPointCloudUboSize) {
            return false;
        }

        const auto* material = static_cast<const PointCloudMaterial*>(newMaterial);
        if (!DataTextureMaterial::writeCommonUniforms(buffer->data(), static_cast<int>(buffer->size()), state.combinedMatrix(), material)) {
            return false;
        }

        auto tail = PointCloudUboTail{};
        tail.markerSize = material->markerSize;
        tail.antialiasingEnabled = material->antialiasingEnabled;
        tail.antialiasingFeather = material->antialiasingFeather;
        tail.valueMin[0] = material->valueMin.x();
        tail.valueMin[1] = material->valueMin.y();
        tail.valueMax[0] = material->valueMax.x();
        tail.valueMax[1] = material->valueMax.y();
        tail.stride = material->stride;
        tail.shapeType = material->shapeType;
        tail.markerStrokeWidth = material->markerStrokeWidth;
        tail.markerFilled = material->markerFilled;
        tail.valueLogScale = material->valueLogScale;
        tail.opacity = state.opacity();
        tail.valuePrecise = material->valuePrecise ? 1 : 0;
        tail.splitPrecisionOne = 1.0F;
        tail.itemOpacity = Internal::itemOpacityUniforms(material->itemFade, material->itemTrail);
        tail.glow = Internal::glowUniforms(material->glow);
        std::memcpy(buffer->data() + kCommonUniformSize, &tail, sizeof(tail));
        return true;
    }

    void updateSampledImage(
        RenderState& state, const int binding, QSGTexture** texture, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        auto* material = static_cast<PointCloudMaterial*>(newMaterial);
        if (binding == 1) {
            DataTextureMaterial::commitTexture(state, binding, texture, material->dataTexture.get());
        } else if (binding == 2) {
            material->colorMap.commit(state, texture);
        }
    }
};

} // namespace

PointCloudMaterial::PointCloudMaterial() = default;

QSGMaterialType* PointCloudMaterial::type() const
{
    static QSGMaterialType type;
    return &type;
}

QSGMaterialShader* PointCloudMaterial::createShader(QSGRendererInterface::RenderMode) const
{
    return new PointCloudShader;
}

int PointCloudMaterial::compareExtra(const QSGMaterial* other) const
{
    const auto* material = static_cast<const PointCloudMaterial*>(other);
    const auto fields = {
        compareValues(markerSize, material->markerSize),
        compareValues(antialiasingEnabled, material->antialiasingEnabled),
        compareValues(antialiasingFeather, material->antialiasingFeather),
        compareValues(valueMin.x(), material->valueMin.x()),
        compareValues(valueMin.y(), material->valueMin.y()),
        compareValues(valueMax.x(), material->valueMax.x()),
        compareValues(valueMax.y(), material->valueMax.y()),
        compareValues(stride, material->stride),
        compareValues(markerStrokeWidth, material->markerStrokeWidth),
        compareValues(markerFilled, material->markerFilled),
        compareValues(valueLogScale, material->valueLogScale),
    };
    for (const auto result : fields) {
        if (result != 0) {
            return result;
        }
    }
    if (valuePrecise != material->valuePrecise) {
        return valuePrecise ? 1 : -1;
    }
    if (shapeType != material->shapeType) {
        return shapeType < material->shapeType ? -1 : 1;
    }
    const auto colorMapKey = colorMap.comparisonKey();
    const auto otherColorMapKey = material->colorMap.comparisonKey();
    if (colorMapKey != otherColorMapKey) {
        return colorMapKey < otherColorMapKey ? -1 : 1;
    }
    return 0;
}

} // namespace QAccelPlot
