//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/PointCloudMaterial.hpp"

#include "QAccelPlot/materials/internal/ColormapColorUniforms.hpp"
#include "QAccelPlot/materials/internal/GlowUniforms.hpp"
#include "QAccelPlot/materials/internal/ItemOpacityUniforms.hpp"
#include "QAccelPlot/materials/internal/SplitValueRangeUniforms.hpp"

#include <QByteArray>
#include <QSGMaterialShader>

#include <cstddef>
#include <cstring>

namespace QAccelPlot {

namespace {

constexpr auto kCommonUniformSize = 116;

struct PointCloudUboTail {
    float markerSize;                                // 116–119
    float antialiasingEnabled;                       // 120–123
    float antialiasingFeather;                       // 124–127
    Internal::SplitValueRangeUniforms valueRange;    // 128–143
    float stride;                                    // 144–147
    int shapeType;                                   // 148–151
    float markerStrokeWidth;                         // 152–155
    float markerFilled;                              // 156–159
    float valueLogScale;                             // 160–163
    float opacity;                                   // 164–167
    Internal::SplitPrecisionUniforms splitPrecision; // 168–175
    Internal::ItemOpacityUniforms itemOpacity;       // 176–703
    Internal::GlowUniforms glow;                     // 704–735
    float hoverColor[4];                             // 736–751
    Internal::ColormapColorUniforms colormapColors;  // 752–767
    float hoveredIndex;                              // 768–771
};

constexpr auto kPointCloudUboSize = kCommonUniformSize + static_cast<int>(sizeof(PointCloudUboTail));

static_assert(sizeof(PointCloudUboTail) == 656);
static_assert(offsetof(PointCloudUboTail, hoverColor) + kCommonUniformSize == 736);
static_assert(offsetof(PointCloudUboTail, colormapColors) + kCommonUniformSize == 752);
static_assert(kPointCloudUboSize == 772);

template <typename T> int compareValues(const T left, const T right)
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
        tail.valueRange = Internal::splitValueRangeUniforms(material->valueMin, material->valueMax);
        tail.stride = material->stride;
        tail.shapeType = material->shapeType;
        tail.markerStrokeWidth = material->markerStrokeWidth;
        tail.markerFilled = material->markerFilled;
        tail.valueLogScale = material->valueLogScale;
        tail.opacity = state.opacity();
        tail.splitPrecision = Internal::splitPrecisionUniforms(material->splitValues);
        tail.itemOpacity = Internal::itemOpacityUniforms(material->itemFade, material->itemTrail);
        tail.glow = Internal::glowUniforms(material->glow);
        tail.hoverColor[0] = static_cast<float>(material->hoverColor.redF());
        tail.hoverColor[1] = static_cast<float>(material->hoverColor.greenF());
        tail.hoverColor[2] = static_cast<float>(material->hoverColor.blueF());
        tail.hoverColor[3] = static_cast<float>(material->hoverColor.alphaF());
        tail.colormapColors = Internal::colormapColorUniforms(material->invalidColor);
        tail.hoveredIndex = material->hoveredIndex;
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
        compareValues(splitValues, material->splitValues),
        compareValues(hoveredIndex, material->hoveredIndex),
        compareValues(hoverColor.rgba(), material->hoverColor.rgba()),
        compareValues(invalidColor.rgba64(), material->invalidColor.rgba64()),
        compareValues(invalidColor.isValid(), material->invalidColor.isValid()),
    };
    for (const auto result : fields) {
        if (result != 0) {
            return result;
        }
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
