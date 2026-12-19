//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/ColormapColorUniforms.hpp"

namespace QAccelPlot::Internal {

ColormapColorUniforms colormapColorUniforms(const QColor& invalidColor)
{
    auto uniforms = ColormapColorUniforms{};
    if (!invalidColor.isValid()) {
        uniforms.invalidColor[3] = -1.0f;
        return uniforms;
    }
    uniforms.invalidColor[0] = static_cast<float>(invalidColor.redF());
    uniforms.invalidColor[1] = static_cast<float>(invalidColor.greenF());
    uniforms.invalidColor[2] = static_cast<float>(invalidColor.blueF());
    uniforms.invalidColor[3] = static_cast<float>(invalidColor.alphaF());
    return uniforms;
}

} // namespace QAccelPlot::Internal
