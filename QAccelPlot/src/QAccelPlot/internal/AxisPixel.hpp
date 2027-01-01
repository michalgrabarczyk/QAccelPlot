//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot {
class Axis;
}

namespace QAccelPlot::Internal {

/// \brief Maps \a value on \a axis to item pixels along an item side \a length pixels long.
///
/// An out-of-domain value, infinite or non-positive on a log axis, maps to infinity on the side of
/// the values beyond it, as axis_pixel.glsl extends it past the plot edge. \c Axis::coordToPixel()
/// maps a non-positive value to pixel 0 instead, which on a vertical axis is the edge of the largest values.
[[nodiscard]] qreal edgePixel(double value, const Axis& axis, qreal length);

/// \brief Maps \a value like \c edgePixel(), but places an out-of-domain value at the plot edge, 0 or \a length.
///
/// A value the axis can place may still lie outside the plot area. NaN stays NaN while the
/// axis has a valid viewport range; without one, \c Axis::coordToPixel() returns 0 for it.
[[nodiscard]] qreal finiteEdgePixel(double value, const Axis& axis, qreal length);

} // namespace QAccelPlot::Internal
