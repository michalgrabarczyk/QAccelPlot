//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QVector2D>

#include <optional>

namespace QAccelPlot {

class Colormap;

namespace Internal {

/// \brief The colors a colormap gives besides its ramp and their thresholds, as a material keeps them.
struct ColormapExtremeSettings {
    QColor invalidColor; ///< \brief Color of unmappable values; invalid leaves them to the series.
    QColor underColor;   ///< \brief Color of values on the under side; invalid keeps the ramp.
    QColor overColor;    ///< \brief Color of values on the over side; invalid keeps the ramp.
    /// \brief Split-precision (high, low) under threshold relative to the value origin; empty while unset.
    std::optional<QVector2D> underThreshold;
    /// \brief Split-precision (high, low) over threshold relative to the value origin; empty while unset.
    std::optional<QVector2D> overThreshold;
};

/// \brief Returns the extreme settings of \a colormap, with its thresholds less \a origin, or unset
/// settings when \a colormap is null.
ColormapExtremeSettings colormapExtremeSettings(const Colormap* colormap, double origin = 0.0);

/// \brief The std140 uniform members that colormap_extremes.glsl reads, at a 16-byte aligned offset.
struct ColormapExtremeUniforms {
    float invalidColor[4];   ///< \brief Color of unmappable values, not premultiplied; alpha -1 while unset.
    float underColor[4];     ///< \brief Color of values on the under side, not premultiplied; alpha -1 while unset.
    float overColor[4];      ///< \brief Color of values on the over side, not premultiplied; alpha -1 while unset.
    float underThreshold[4]; ///< \brief (high, low, 1, 0) of the under threshold, or all 0 while unset.
    float overThreshold[4];  ///< \brief (high, low, 1, 0) of the over threshold, or all 0 while unset.
};

static_assert(sizeof(ColormapExtremeUniforms) == 80);

/// \brief Returns the uniforms that draw color values by \a settings.
ColormapExtremeUniforms colormapExtremeUniforms(const ColormapExtremeSettings& settings);

/// \brief Orders the extreme settings \a left and \a right of two materials: 0 when they draw alike, otherwise -1 or 1.
int compareColormapExtremeSettings(const ColormapExtremeSettings& left, const ColormapExtremeSettings& right);

} // namespace Internal

} // namespace QAccelPlot
