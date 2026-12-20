//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/DataTextureMaterial.hpp"
#include "QAccelPlot/materials/GradientTexture.hpp"
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"

namespace QAccelPlot {

/// \brief QSGMaterial for \c PointCloud rendering.
///
/// Point positions (and optional per-point values) are read from the inherited data texture
/// with \c stride floats per point. In value-color mode (\c useVertexColor == 1) the vertex
/// shader places each value on \c colorMap, at split precision when \c splitValues; a value the
/// colormap cannot map, or that lies past its range or a threshold, takes a color of \c extremes when set.
///
/// \par UBO layout (std140), after the shared 116-byte prefix
/// - 116–119 float markerSize
/// - 120–123 float antialiasingEnabled
/// - 124–127 float antialiasingFeather
/// - 128–143 Internal::SplitValueRangeUniforms valueRange (valueMin, valueMax: split-precision high, low)
/// - 144–147 float stride
/// - 148–151 int   shapeType
/// - 152–155 float markerStrokeWidth
/// - 156–159 float markerFilled
/// - 160–163 float valueLogScale
/// - 164–167 float opacity (inherited item opacity from the render state)
/// - 168–175 Internal::SplitPrecisionUniforms splitPrecision (splitValues, splitPrecisionOne, see split_precision.glsl)
/// - 176–703 Internal::ItemOpacityUniforms itemOpacity (item fade groups and trail, see item_opacity.glsl)
/// - 704–735 Internal::GlowUniforms glow (glowColor, glowParams, see glow.glsl)
/// - 736–751 vec4  hoverColor
/// - 752–831 Internal::ColormapExtremeUniforms extremes (colors and thresholds, see colormap_extremes.glsl)
/// - 832–835 float hoveredIndex
class PointCloudMaterial : public DataTextureMaterial {
public:
    /// \brief Constructs a PointCloudMaterial with default uniform values.
    PointCloudMaterial();

    /// \brief Returns the unique material type identifier for this class.
    QSGMaterialType* type() const override;
    /// \brief Creates and returns the point cloud shader program.
    QSGMaterialShader* createShader(QSGRendererInterface::RenderMode) const override;

    float markerSize{3.0f};                     ///< \brief Marker radius in pixels.
    float antialiasingEnabled{1.0f};            ///< \brief 1.0 when GPU anti-aliasing is active.
    float antialiasingFeather{1.0f};            ///< \brief Anti-aliasing feather width in pixels.
    QVector2D valueMin{0.0f, 0.0f};             ///< \brief Split-precision (high, low) value mapped to colormap position 0.
    QVector2D valueMax{1.0f, 0.0f};             ///< \brief Split-precision (high, low) value mapped to colormap position 1.
    float stride{2.0f};                         ///< \brief Floats per point in the data texture: 2 (x, y), 3 (x, y, value), or 4 (x, y, high, low).
    int shapeType{0};                           ///< \brief Marker shape: \c MarkerShape value minus one (0 = Circle).
    float markerStrokeWidth{1.0f};              ///< \brief Outline width in pixels for hollow markers.
    float markerFilled{1.0f};                   ///< \brief 1.0 for filled markers, 0.0 for hollow outlines.
    float valueLogScale{0.0f};                  ///< \brief 1.0 to place values on the ramp in log10 of their high parts instead of linearly.
    bool splitValues{false};                    ///< \brief True when each value takes a high and a low float in the data texture.
    QColor hoverColor{Qt::transparent};         ///< \brief Color of the highlighted point.
    Internal::ColormapExtremeSettings extremes; ///< \brief Colormap extremes; an unset invalid color leaves unmappable points in the uniform color.
    float hoveredIndex{-1.0f};                  ///< \brief Index of the highlighted point, or -1 for none.
    GradientTexture colorMap;                   ///< \brief Colormap lookup texture sampled at binding 2.

protected:
    /// \brief Compares point-cloud-specific uniforms and the colormap texture identity.
    int compareExtra(const QSGMaterial* other) const override;
};

} // namespace QAccelPlot
