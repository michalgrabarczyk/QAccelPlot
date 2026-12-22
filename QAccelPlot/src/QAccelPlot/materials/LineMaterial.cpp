//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/LineMaterial.hpp"

#include "QAccelPlot/materials/internal/GlowUniforms.hpp"
#include "QAccelPlot/materials/internal/ItemOpacityUniforms.hpp"

#include <QByteArray>
#include <QMatrix4x4>
#include <QSGMaterialShader>

#include <algorithm>
#include <cstring>

namespace QAccelPlot {

// NOTE: line.vert has a different UBO layout from CommonUbo — lineWidth sits at
// offset 104 (before logScaleX), so we define a dedicated struct here instead of
// reusing DataTextureMaterial::writeCommonUniforms().
struct LineUbo {
    float matrix[16];                          // 0–63
    float color[4];                            // 64–79
    float domainMin[2];                        // 80–87
    float domainMax[2];                        // 88–95
    float viewportSize[2];                     // 96–103
    float lineWidth;                           // 104–107
    float logScaleX;                           // 108–111
    float logScaleY;                           // 112–115
    float useVertexColor;                      // 116–119
    float pointCount;                          // 120–123
    float antialiasingEnabled;                 // 124–127
    float antialiasingFeather;                 // 128–131
    float dashPeriod;                          // 132–135
    float dashOffset;                          // 136–139
    int dashPatternSize;                       // 140–143
    float dashPattern[8];                      // 144–175
    float opacity;                             // 176–179
    float stepMode;                            // 180–183
    float ringStart;                           // 184–187
    float padding;                             // 188–191
    Internal::ItemOpacityUniforms itemOpacity; // 192–719
    Internal::GlowUniforms glow;               // 720–751
};

static_assert(sizeof(LineUbo) == 752);

class LineShader : public QSGMaterialShader {
public:
    explicit LineShader(const QString& vertexShaderFileName)
    {
        setShaderFileName(VertexStage, vertexShaderFileName);
        setShaderFileName(FragmentStage, QString::fromLatin1(":/qaccelplot/shaders/line.frag.qsb"));
    }

    bool updateUniformData(RenderState& state, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        QByteArray* buf = state.uniformData();
        if (!buf || buf->size() < static_cast<int>(sizeof(LineUbo))) {
            return false;
        }

        const auto* mat = static_cast<const LineMaterial*>(newMaterial);

        auto ubo = LineUbo{};
        const auto m = state.combinedMatrix();
        memcpy(ubo.matrix, m.constData(), sizeof(ubo.matrix));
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
        ubo.lineWidth = mat->lineWidth;
        ubo.logScaleX = mat->logScaleX;
        ubo.logScaleY = mat->logScaleY;
        ubo.useVertexColor = mat->useVertexColor;
        ubo.pointCount = mat->pointCount;
        ubo.antialiasingEnabled = mat->antialiasingEnabled;
        ubo.antialiasingFeather = mat->antialiasingFeather;
        ubo.dashPeriod = mat->dashPeriod;
        ubo.dashOffset = mat->dashOffset;
        ubo.dashPatternSize = mat->dashPatternSize;
        memcpy(ubo.dashPattern, mat->dashPattern, sizeof(ubo.dashPattern));
        ubo.opacity = state.opacity();
        ubo.stepMode = mat->stepMode;
        ubo.ringStart = mat->ringStart;
        ubo.itemOpacity = Internal::itemOpacityUniforms(mat->itemFade, mat->itemTrail);
        ubo.glow = Internal::glowUniforms(mat->glow);
        memcpy(buf->data(), &ubo, sizeof(ubo));
        return true;
    }

    void updateSampledImage(RenderState& state, int binding, QSGTexture** texture, QSGMaterial* newMaterial, [[maybe_unused]] QSGMaterial* oldMaterial) override
    {
        if (binding == 1) {
            auto* mat = static_cast<LineMaterial*>(newMaterial);
            DataTextureMaterial::commitTexture(state, binding, texture, mat->dataTexture.get());
        }
    }
};

LineMaterial::LineMaterial(const bool dashed)
    : dashed_(dashed)
{
}

bool LineMaterial::dashed() const
{
    return dashed_;
}

QSGMaterialType* LineMaterial::type() const
{
    static QSGMaterialType solidType;
    static QSGMaterialType dashedType;
    return dashed_ ? &dashedType : &solidType;
}

QSGMaterialShader* LineMaterial::createShader(QSGRendererInterface::RenderMode) const
{
    return createLineShader(QString::fromLatin1(dashed_ ? ":/qaccelplot/shaders/line_dashed.vert.qsb" : ":/qaccelplot/shaders/line.vert.qsb"));
}

QSGMaterialShader* LineMaterial::createLineShader(const QString& vertexShaderFileName)
{
    return new LineShader(vertexShaderFileName);
}

int LineMaterial::compareExtra(const QSGMaterial* other) const
{
    const auto* m = static_cast<const LineMaterial*>(other);
    if (lineWidth != m->lineWidth) {
        return lineWidth < m->lineWidth ? -1 : 1;
    }
    if (pointCount != m->pointCount) {
        return pointCount < m->pointCount ? -1 : 1;
    }
    if (antialiasingEnabled != m->antialiasingEnabled) {
        return antialiasingEnabled < m->antialiasingEnabled ? -1 : 1;
    }
    if (antialiasingFeather != m->antialiasingFeather) {
        return antialiasingFeather < m->antialiasingFeather ? -1 : 1;
    }
    if (dashPatternSize != m->dashPatternSize) {
        return dashPatternSize < m->dashPatternSize ? -1 : 1;
    }
    if (dashPeriod != m->dashPeriod) {
        return dashPeriod < m->dashPeriod ? -1 : 1;
    }
    if (dashOffset != m->dashOffset) {
        return dashOffset < m->dashOffset ? -1 : 1;
    }
    if (stepMode != m->stepMode) {
        return stepMode < m->stepMode ? -1 : 1;
    }
    if (ringStart != m->ringStart) {
        return ringStart < m->ringStart ? -1 : 1;
    }
    const auto activePatternSize = std::clamp(dashPatternSize, 0, 8);
    for (auto index = int{0}; index < activePatternSize; ++index) {
        if (dashPattern[index] != m->dashPattern[index]) {
            return dashPattern[index] < m->dashPattern[index] ? -1 : 1;
        }
    }
    return 0;
}

} // namespace QAccelPlot
