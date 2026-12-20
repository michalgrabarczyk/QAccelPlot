//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"

#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/effects/ColormapExtremes.hpp"

#include <utility>

namespace QAccelPlot::Internal {

namespace {

// Writes color, not premultiplied, to uniform; an invalid color writes alpha -1.
void writeColor(float (&uniform)[4], const QColor& color)
{
    if (!color.isValid()) {
        uniform[3] = -1.0f;
        return;
    }
    uniform[0] = static_cast<float>(color.redF());
    uniform[1] = static_cast<float>(color.greenF());
    uniform[2] = static_cast<float>(color.blueF());
    uniform[3] = static_cast<float>(color.alphaF());
}

// Orders two colors that draw alike when both are invalid.
int compareColors(const QColor& left, const QColor& right)
{
    const auto leftKey = std::pair{left.isValid(), quint64{left.rgba64()}};
    const auto rightKey = std::pair{right.isValid(), quint64{right.rgba64()}};
    if (leftKey == rightKey) {
        return 0;
    }
    return leftKey < rightKey ? -1 : 1;
}

} // namespace

ColormapExtremeColors colormapExtremeColors(const Colormap* colormap)
{
    if (colormap == nullptr) {
        return {};
    }
    const auto* extremes = colormap->extremes();
    return {extremes->invalidColor(), extremes->underColor(), extremes->overColor()};
}

ColormapExtremeUniforms colormapExtremeUniforms(const ColormapExtremeColors& colors)
{
    auto uniforms = ColormapExtremeUniforms{};
    writeColor(uniforms.invalidColor, colors.invalid);
    writeColor(uniforms.underColor, colors.under);
    writeColor(uniforms.overColor, colors.over);
    return uniforms;
}

int compareColormapExtremeColors(const ColormapExtremeColors& left, const ColormapExtremeColors& right)
{
    for (const auto result : {compareColors(left.invalid, right.invalid), compareColors(left.under, right.under), compareColors(left.over, right.over)}) {
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

} // namespace QAccelPlot::Internal
