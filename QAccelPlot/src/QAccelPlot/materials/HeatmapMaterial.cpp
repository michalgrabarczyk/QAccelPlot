//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/HeatmapMaterial.hpp"

#include "QAccelPlot/materials/DataTextureMaterial.hpp"
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"
#include "QAccelPlot/materials/internal/SplitValueRangeUniforms.hpp"

#include <QByteArray>
#include <QSGMaterialShader>
#include <QSGTexture>

#include <cstring>

namespace QAccelPlot {

namespace {

struct HeatmapUbo {
    float matrix[16];                                // 0–63
    float cellScale[2];                              // 64–71
    float cellOffset[2];                             // 72–79
    float cellRate[2];                               // 80–87
    float cellShift[2];                              // 88–95
    Internal::SplitValueRangeUniforms valueRange;    // 96–111
    float valueLogScale;                             // 112–115
    float opacity;                                   // 116–119
    int columns;                                     // 120–123
    int rows;                                        // 124–127
    int columnMapping;                               // 128–131
    int rowMapping;                                  // 132–135
    Internal::SplitPrecisionUniforms splitPrecision; // 136–143
    Internal::ColormapExtremeUniforms extremes;      // 144–223
    int storesColumns;                               // 224–227
    int ringStart;                                   // 228–231
    int ringSize;                                    // 232–235
    int hasSelection;                                // 236–239
    float selectionFillColor[4];                     // 240–255
    float selectionBorderColor[4];                   // 256–271
    float unselectedFillColor[4];                    // 272–287
    float selectionBorderWidth;                      // 288–291
};

static_assert(sizeof(HeatmapUbo) == 292);

constexpr auto kValuesBinding = 1;
constexpr auto kColorMapBinding = 2;
constexpr auto kSelectionBinding = 3;

template <typename T> int compareValues(const T left, const T right)
{
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

qint64 textureKey(const DataTexture& texture)
{
    const auto* sampled = texture.texture();
    return sampled ? sampled->comparisonKey() : qint64{};
}

// Commits the pending upload of \a data and binds it; leaves \a texture unchanged before the first upload.
void commitDataTexture(QSGMaterialShader::RenderState& state, QSGTexture** texture, const DataTexture& data)
{
    auto* sampled = data.texture();
    if (!sampled) {
        return;
    }
    auto* rhi = state.rhi();
    auto* resourceUpdateBatch = state.resourceUpdateBatch();
    if (!rhi || !resourceUpdateBatch) {
        *texture = nullptr;
        return;
    }
    sampled->commitTextureOperations(rhi, resourceUpdateBatch);
    *texture = sampled;
}

// Writes \a color, not premultiplied, to the four floats of \a uniform.
void copyColor(const QColor& color, float (&uniform)[4])
{
    uniform[0] = color.redF();
    uniform[1] = color.greenF();
    uniform[2] = color.blueF();
    uniform[3] = color.alphaF();
}

class HeatmapShader : public QSGMaterialShader {
public:
    HeatmapShader()
    {
        setShaderFileName(VertexStage, QString::fromLatin1(":/qaccelplot/shaders/heatmap.vert.qsb"));
        setShaderFileName(FragmentStage, QString::fromLatin1(":/qaccelplot/shaders/heatmap.frag.qsb"));
    }

    bool updateUniformData(RenderState& state, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        auto* buffer = state.uniformData();
        if (!buffer || buffer->size() < static_cast<qsizetype>(sizeof(HeatmapUbo))) {
            return false;
        }

        const auto* material = static_cast<const HeatmapMaterial*>(newMaterial);
        auto ubo = HeatmapUbo{};
        std::memcpy(ubo.matrix, state.combinedMatrix().constData(), sizeof(ubo.matrix));
        ubo.cellScale[0] = material->cellScale.x();
        ubo.cellScale[1] = material->cellScale.y();
        ubo.cellOffset[0] = material->cellOffset.x();
        ubo.cellOffset[1] = material->cellOffset.y();
        ubo.cellRate[0] = material->cellRate.x();
        ubo.cellRate[1] = material->cellRate.y();
        ubo.cellShift[0] = material->cellShift.x();
        ubo.cellShift[1] = material->cellShift.y();
        ubo.valueRange = Internal::splitValueRangeUniforms(material->valueMin, material->valueMax);
        ubo.valueLogScale = material->valueLogScale;
        ubo.opacity = state.opacity();
        ubo.columns = material->columns;
        ubo.rows = material->rows;
        ubo.columnMapping = material->columnMapping;
        ubo.rowMapping = material->rowMapping;
        ubo.splitPrecision = Internal::splitPrecisionUniforms(material->splitValues);
        ubo.extremes = Internal::colormapExtremeUniforms(material->extremes);
        ubo.storesColumns = material->storesColumns ? 1 : 0;
        ubo.ringStart = material->ringStart;
        ubo.ringSize = material->ringSize;
        copyColor(material->selectionFillColor, ubo.selectionFillColor);
        ubo.hasSelection = material->hasSelection ? 1 : 0;
        ubo.selectionBorderWidth = static_cast<float>(material->selectionBorderWidth);
        copyColor(material->selectionBorderColor, ubo.selectionBorderColor);
        copyColor(material->unselectedFillColor, ubo.unselectedFillColor);
        std::memcpy(buffer->data(), &ubo, sizeof(ubo));
        return true;
    }

    void updateSampledImage(
        RenderState& state, const int binding, QSGTexture** texture, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        auto* material = static_cast<HeatmapMaterial*>(newMaterial);
        if (binding == kValuesBinding) {
            DataTextureMaterial::commitTexture(state, binding, texture, &material->values);
        } else if (binding == kColorMapBinding) {
            material->colorMap.commit(state, texture);
        } else if (binding == kSelectionBinding) {
            commitDataTexture(state, texture, material->selection);
        }
    }
};

} // namespace

HeatmapMaterial::HeatmapMaterial()
{
    // A batchable node would need a batchable vertex shader variant, which the shaders are not built with.
    setFlag(QSGMaterial::Blending | QSGMaterial::RequiresFullMatrix);
}

QSGMaterialType* HeatmapMaterial::type() const
{
    static QSGMaterialType type;
    return &type;
}

QSGMaterialShader* HeatmapMaterial::createShader(QSGRendererInterface::RenderMode) const
{
    return new HeatmapShader;
}

int HeatmapMaterial::compare(const QSGMaterial* other) const
{
    const auto* material = static_cast<const HeatmapMaterial*>(other);
    const auto fields = {
        compareValues(cellScale.x(), material->cellScale.x()),
        compareValues(cellScale.y(), material->cellScale.y()),
        compareValues(cellOffset.x(), material->cellOffset.x()),
        compareValues(cellOffset.y(), material->cellOffset.y()),
        compareValues(cellRate.x(), material->cellRate.x()),
        compareValues(cellRate.y(), material->cellRate.y()),
        compareValues(cellShift.x(), material->cellShift.x()),
        compareValues(cellShift.y(), material->cellShift.y()),
        compareValues(valueMin.x(), material->valueMin.x()),
        compareValues(valueMin.y(), material->valueMin.y()),
        compareValues(valueMax.x(), material->valueMax.x()),
        compareValues(valueMax.y(), material->valueMax.y()),
        compareValues(valueLogScale, material->valueLogScale),
        compareValues(columns, material->columns),
        compareValues(rows, material->rows),
        compareValues(columnMapping, material->columnMapping),
        compareValues(rowMapping, material->rowMapping),
        compareValues(splitValues, material->splitValues),
        compareValues(hasSelection, material->hasSelection),
        compareValues(selectionFillColor.rgba64(), material->selectionFillColor.rgba64()),
        compareValues(selectionBorderWidth, material->selectionBorderWidth),
        compareValues(selectionBorderColor.rgba64(), material->selectionBorderColor.rgba64()),
        compareValues(unselectedFillColor.rgba64(), material->unselectedFillColor.rgba64()),
        Internal::compareColormapExtremeSettings(extremes, material->extremes),
        compareValues(storesColumns, material->storesColumns),
        compareValues(ringStart, material->ringStart),
        compareValues(ringSize, material->ringSize),
        compareValues(textureKey(values), textureKey(material->values)),
        compareValues(colorMap.comparisonKey(), material->colorMap.comparisonKey()),
        compareValues(textureKey(selection), textureKey(material->selection)),
    };
    for (const auto result : fields) {
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

} // namespace QAccelPlot
