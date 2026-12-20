//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>

namespace QAccelPlot::Internal {

/// \brief The std140 uniform member \c invalidColor that colormap_colors.glsl reads, at a 16-byte aligned offset.
struct ColormapColorUniforms {
    float invalidColor[4]; ///< \brief Color of unmappable values, not premultiplied; alpha -1 while unset.
};

static_assert(sizeof(ColormapColorUniforms) == 16);

/// \brief Returns the uniforms that draw unmappable color values in \a invalidColor, or leave them to the series while it is invalid.
ColormapColorUniforms colormapColorUniforms(const QColor& invalidColor);

/// \brief Orders the invalid colors \a left and \a right of two materials: 0 when they draw alike, otherwise -1 or 1.
int compareInvalidColors(const QColor& left, const QColor& right);

} // namespace QAccelPlot::Internal
