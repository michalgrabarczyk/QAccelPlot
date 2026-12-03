//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

#include <QtGlobal>

namespace QAccelPlot::Internal {

/// \brief Returns \a range shifted by \a fraction of its span; a positive \a fraction moves it toward \c max.
///
/// \a range may be reversed, as a viewport range on a reversed axis. With \a logarithmic set, the
/// shift is applied in \c log10 space, so both bounds are scaled by the same ratio. A range that is
/// not positive is shifted linearly instead. Returns \a range unchanged when a bound would leave
/// the range of a double or both bounds would round to the same value.
[[nodiscard]] Range pannedRange(const Range& range, qreal fraction, bool logarithmic);

/// \brief Returns \a range with its span multiplied by \a factor, keeping the value at \a anchorRatio in place.
///
/// \a anchorRatio is a position inside the range: 0 at \c min and 1 at \c max. With \a logarithmic
/// set, the span is measured in \c log10 space. A range that is not positive is zoomed linearly
/// instead. Returns \a range unchanged when a bound would leave the range of a double: it would not
/// be finite, or in \c log10 space it would reach zero. Also returns \a range unchanged when a
/// zoom-in would shrink the span below 1e-12 of the larger bound, where double precision would
/// soon collapse the bounds and keep a zoom-out from moving them.
[[nodiscard]] Range zoomedRange(const Range& range, qreal factor, qreal anchorRatio, bool logarithmic);

/// \brief Returns the span multiplier for mouse-wheel zoom with a \a zoomScaleFactor in (0, 1).
///
/// Zooming in multiplies the span by the factor and zooming out by its reciprocal. A factor of 0
/// or below counts as 0.01 and a factor of 1 or above as 0.99, so a step always zooms and never
/// collapses the range. Fractional step counts scale partial wheel notches proportionally.
[[nodiscard]] qreal wheelZoomFactor(qreal zoomScaleFactor, bool zoomingIn, qreal steps = 1.0);

} // namespace QAccelPlot::Internal
