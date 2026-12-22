//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/DataTextureMaterial.hpp"

namespace QAccelPlot {

/// \brief QSGMaterial for line rendering, extending DataTextureMaterial with line-specific uniforms.
///
/// Supplies line width, point count, anti-aliasing parameters, and dash pattern data
/// to the line shaders (std140 offsets 104–183 in the UBO; 176–179 holds the inherited item opacity).
class LineMaterial : public DataTextureMaterial {
public:
    /// \brief Constructs a LineMaterial with default uniform values, for dashed vertices (\c DashedLineVertex) when \a dashed.
    explicit LineMaterial(bool dashed = false);

    /// \brief Returns whether the material draws dashed vertices, which carry arc lengths.
    bool dashed() const;

    /// \brief Returns the unique material type identifier for this subclass and vertex layout.
    QSGMaterialType* type() const override;
    /// \brief Creates and returns the line shader program.
    QSGMaterialShader* createShader(QSGRendererInterface::RenderMode) const override;

    float lineWidth{1.0f};           ///< \brief Rendered line width in pixels.
    float pointCount{0.0f};          ///< \brief Number of data points (used to index the data texture).
    float antialiasingEnabled{1.0f}; ///< \brief 1.0 when GPU anti-aliasing is active.
    float antialiasingFeather{1.0f}; ///< \brief Anti-aliasing feather width in pixels.

    // Dash line uniforms (std140 offsets 132–175 in the UBO).
    float dashPeriod{0.0f}; ///< \brief Length of one dash cycle in pixels, covering \c dashPattern twice when it is odd-length.
    float dashOffset{0.0f}; ///< \brief Phase offset into the dash pattern.
    int dashPatternSize{0}; ///< \brief Number of valid entries in \c dashPattern.
    float dashPattern[8]{}; ///< \brief Alternating dash/gap lengths (up to 8 entries).

    /// \brief Data texture record of the first data point (std140 offset 184 in the UBO).
    ///
    /// The \c pointCount records form a ring: the data points continue at record 0 after the last one.
    float ringStart{0.0f};
    float stepMode{0.0f}; ///< \brief \c StepMode of the line, as a float (std140 offset 180 in the UBO).

protected:
    /// \brief Returns the line shader program with vertex stage \a vertexShaderFileName and the line fragment stage.
    ///
    /// The vertex stage must declare the same uniform block as \c line.vert.
    static QSGMaterialShader* createLineShader(const QString& vertexShaderFileName);
    /// \brief Compares line-specific uniform fields after the base-class comparison succeeds.
    int compareExtra(const QSGMaterial* other) const override;

private:
    bool dashed_;
};

} // namespace QAccelPlot
