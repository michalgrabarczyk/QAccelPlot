//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QVector2D>

namespace QAccelPlot::Internal {

/// \brief The std140 uniform members \c valueMin and \c valueMax that split_precision.glsl reads, at an 8-byte aligned offset.
struct SplitValueRangeUniforms {
    float valueMin[2]; ///< \brief Split-precision (high, low) value mapped to colormap position 0.
    float valueMax[2]; ///< \brief Split-precision (high, low) value mapped to colormap position 1.
};

static_assert(sizeof(SplitValueRangeUniforms) == 16);

/// \brief The std140 uniform members \c valuePrecise and \c splitPrecisionOne, at a 4-byte aligned offset.
struct SplitPrecisionUniforms {
    int valuePrecise;        ///< \brief 1 when each value takes a high and a low float, 0 for one float.
    float splitPrecisionOne; ///< \brief Always 1.0, see split_precision.glsl.
};

static_assert(sizeof(SplitPrecisionUniforms) == 8);

/// \brief Returns the uniforms that map the split-precision (high, low) values \a min and \a max to the colormap ends.
SplitValueRangeUniforms splitValueRangeUniforms(const QVector2D& min, const QVector2D& max);

/// \brief Returns the uniforms that read each value as a high and a low float when \a valuePrecise.
SplitPrecisionUniforms splitPrecisionUniforms(bool valuePrecise);

} // namespace QAccelPlot::Internal
