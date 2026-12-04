//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/SplitValueRangeUniforms.hpp"

namespace QAccelPlot::Internal {

SplitValueRangeUniforms splitValueRangeUniforms(const QVector2D& min, const QVector2D& max)
{
    auto uniforms = SplitValueRangeUniforms{};
    uniforms.valueMin[0] = min.x();
    uniforms.valueMin[1] = min.y();
    uniforms.valueMax[0] = max.x();
    uniforms.valueMax[1] = max.y();
    return uniforms;
}

SplitPrecisionUniforms splitPrecisionUniforms(const bool valuePrecise)
{
    auto uniforms = SplitPrecisionUniforms{};
    uniforms.valuePrecise = valuePrecise ? 1 : 0;
    uniforms.splitPrecisionOne = 1.0F;
    return uniforms;
}

} // namespace QAccelPlot::Internal
