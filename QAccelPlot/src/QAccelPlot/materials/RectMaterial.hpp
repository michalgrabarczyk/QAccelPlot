//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/DataTextureMaterial.hpp"

#include <QSGGeometry>

namespace QAccelPlot {

/// \brief QSGMaterial for rectangle series rendering, extending DataTextureMaterial with a rect-count uniform.
class RectMaterial : public DataTextureMaterial {
public:
    /// \brief Constructs a RectMaterial with default uniform values.
    RectMaterial();

    /// \brief Returns the unique material type identifier for this class.
    QSGMaterialType* type() const override;
    /// \brief Creates and returns the rectangle shader program.
    QSGMaterialShader* createShader(QSGRendererInterface::RenderMode) const override;

    /// \brief Returns the vertex attribute set: \c {float id, float corner, uchar4 color, uchar4 borderColor} (16 bytes).
    ///
    /// The vertex colors apply where \c useVertexColor is set; otherwise \c color and \c borderColor do.
    static const QSGGeometry::AttributeSet& attributeSet();

    float rectCount{0.0f};              ///< \brief Number of rectangles in the data texture (used to index the sampler).
    QVector2D minimumSize{0.0f, 0.0f};  ///< \brief Minimum drawn rectangle width and height in pixels.
    float borderWidth{0.0f};            ///< \brief Outline width in pixels, drawn inside each rectangle.
    QColor borderColor{Qt::black};      ///< \brief Outline color.
    QColor hoverColor{Qt::transparent}; ///< \brief Fill color of the highlighted rectangle.
    float hoveredIndex{-1.0f};          ///< \brief Index of the highlighted rectangle, or -1 for none.
    float antialiasing{0.0f};           ///< \brief 1.0 to smooth the rectangle and outline edges.

protected:
    /// \brief Compares the rectangle-specific uniforms after the base-class comparison succeeds.
    int compareExtra(const QSGMaterial* other) const override;
};

} // namespace QAccelPlot
