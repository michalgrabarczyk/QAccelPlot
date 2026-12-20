//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>

namespace QAccelPlot {

class Colormap;

namespace Internal {

/// \brief The colors a colormap gives besides its ramp, as a material keeps them. An invalid color is unset.
struct ColormapExtremeColors {
    QColor invalid; ///< \brief Color of unmappable values; invalid leaves them to the series.
    QColor under;   ///< \brief Color of values past the colormap minimum; invalid keeps the ramp end.
    QColor over;    ///< \brief Color of values past the colormap maximum; invalid keeps the ramp end.
};

/// \brief Returns the extreme colors of \a colormap, or unset colors when \a colormap is null.
ColormapExtremeColors colormapExtremeColors(const Colormap* colormap);

/// \brief The std140 uniform members that colormap_extremes.glsl reads, at a 16-byte aligned offset.
struct ColormapExtremeUniforms {
    float invalidColor[4]; ///< \brief Color of unmappable values, not premultiplied; alpha -1 while unset.
    float underColor[4];   ///< \brief Color of values past the minimum, not premultiplied; alpha -1 while unset.
    float overColor[4];    ///< \brief Color of values past the maximum, not premultiplied; alpha -1 while unset.
};

static_assert(sizeof(ColormapExtremeUniforms) == 48);

/// \brief Returns the uniforms that draw color values in \a colors, leaving those of an unset color to the ramp or the series.
ColormapExtremeUniforms colormapExtremeUniforms(const ColormapExtremeColors& colors);

/// \brief Orders the colormap colors \a left and \a right of two materials: 0 when they draw alike, otherwise -1 or 1.
int compareColormapExtremeColors(const ColormapExtremeColors& left, const ColormapExtremeColors& right);

} // namespace Internal

} // namespace QAccelPlot
