//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/AxisPixel.hpp"

#include "QAccelPlot/axis/Axis.hpp"

#include <cmath>
#include <limits>

namespace QAccelPlot::Internal {

qreal edgePixel(const double value, const Axis& axis, const qreal length)
{
    constexpr auto kInf = std::numeric_limits<qreal>::infinity();
    const auto belowRange = value == -kInf || (axis.logScale() && value <= 0.0);
    if (!belowRange && value != kInf) {
        return axis.coordToPixel(value, length);
    }
    // A reversed viewport range, whose viewportMin is the larger value, runs the other way.
    const auto pixelsGrowWithData
        = (axis.coordToPixel(axis.viewportMax(), length) >= axis.coordToPixel(axis.viewportMin(), length)) == (axis.viewportMax() >= axis.viewportMin());
    return pixelsGrowWithData == belowRange ? -kInf : kInf;
}

qreal finiteEdgePixel(const double value, const Axis& axis, const qreal length)
{
    const auto pixel = edgePixel(value, axis, length);
    if (std::isinf(pixel)) {
        return pixel < 0.0 ? 0.0 : length;
    }
    return pixel;
}

} // namespace QAccelPlot::Internal
