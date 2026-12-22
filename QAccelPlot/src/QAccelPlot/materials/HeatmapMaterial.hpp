//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/DataTexture.hpp"
#include "QAccelPlot/materials/GradientTexture.hpp"
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"

#include <QColor>
#include <QSGMaterial>
#include <QVector2D>

namespace QAccelPlot {

/// \brief Material that colors each fragment by the value of the heatmap cell under it.
///
/// Item-local pixels map to fractional cell coordinates per dimension, by the formula that
/// \c columnMapping and \c rowMapping select from \c Internal::HeatmapShaderMapping::Mode. The
/// fragment shader reads the cell value from \c values and looks up its color in \c colorMap, or
/// takes a color of \c extremes when the colormap cannot map the value or it lies past the range or a threshold.
/// While \c hasSelection is true, it mixes \c selectionFillColor over the cells that \c selection marks
/// and \c unselectedFillColor over the others, and draws a \c selectionBorderWidth wide outline in
/// \c selectionBorderColor inside the selected cells along the boundary of the selected region.
class HeatmapMaterial : public QSGMaterial {
public:
    /// \brief Constructs a HeatmapMaterial with blending enabled and batching disabled.
    HeatmapMaterial();

    /// \brief Returns the unique material type identifier for this class.
    QSGMaterialType* type() const override;
    /// \brief Creates and returns the heatmap shader program.
    QSGMaterialShader* createShader(QSGRendererInterface::RenderMode) const override;
    /// \brief Compares the uniforms and the texture identities.
    int compare(const QSGMaterial* other) const override;

    QVector2D cellScale{1.0f, 1.0f};            ///< \brief Factor of the cell mapping along X and Y.
    QVector2D cellOffset{0.0f, 0.0f};           ///< \brief Offset of the cell mapping along X and Y.
    QVector2D cellRate{0.0f, 0.0f};             ///< \brief Per-pixel rate of the non-affine cell mappings along X and Y.
    QVector2D cellShift{0.0f, 0.0f};            ///< \brief \c log1p argument at pixel 0 of the logarithmic cell mappings along X and Y.
    QVector2D valueMin{0.0f, 0.0f};             ///< \brief Split-precision (high, low) value mapped to colormap position 0.
    QVector2D valueMax{1.0f, 0.0f};             ///< \brief Split-precision (high, low) value mapped to colormap position 1.
    float valueLogScale{0.0f};                  ///< \brief 1.0 to place values on the ramp in log10 of their high parts instead of linearly.
    int columns{0};                             ///< \brief Cells per row.
    int rows{0};                                ///< \brief Number of rows.
    int columnMapping{0};                       ///< \brief \c Internal::HeatmapShaderMapping::Mode along X.
    int rowMapping{0};                          ///< \brief \c Internal::HeatmapShaderMapping::Mode along Y.
    bool splitValues{false};                    ///< \brief True when \c values holds split-precision pairs, false for one float per cell.
    bool hasSelection{false};                   ///< \brief True when \c selection marks at least one cell; false skips the selection style.
    QColor selectionFillColor;                  ///< \brief Color mixed over the selected cells.
    QColor unselectedFillColor;                 ///< \brief Color mixed over the unselected cells.
    QColor selectionBorderColor;                ///< \brief Color of the selected region's outline.
    qreal selectionBorderWidth{0.0};            ///< \brief Width of the selected region's outline in item pixels; 0 draws none.
    Internal::ColormapExtremeSettings extremes; ///< \brief Colormap extremes; an unset invalid color leaves unmappable cells transparent.
    bool storesColumns{false};                  ///< \brief True when \c values holds the cells column by column, false for row by row.
    int ringStart{0};                           ///< \brief Place in the ring of row 0, or of column 0 when \c storesColumns.
    int ringSize{1};                            ///< \brief Rows or columns that \c values has room for; after the last place comes the first.
    DataTexture values;                         ///< \brief Cell values, sampled at binding 1; a high and a low texel per cell when \c splitValues.
    GradientTexture colorMap;                   ///< \brief Colormap lookup texture sampled at binding 2.
    DataTexture selection;                      ///< \brief Selection mask sampled at binding 3: one byte per cell, row by row, nonzero where selected.
};

} // namespace QAccelPlot
