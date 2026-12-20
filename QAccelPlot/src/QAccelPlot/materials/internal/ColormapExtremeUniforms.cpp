//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"

#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/effects/ColormapExtremes.hpp"
#include "QAccelPlot/internal/SplitPrecision.hpp"

#include <cmath>
#include <tuple>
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

// Writes threshold as (high, low, 1, 0), or zeros while it is unset.
void writeThreshold(float (&uniform)[4], const std::optional<QVector2D>& threshold)
{
    if (!threshold) {
        return;
    }
    uniform[0] = threshold->x();
    uniform[1] = threshold->y();
    uniform[2] = 1.0f;
}

// Returns threshold less origin as split-precision uniform, or nothing while it is NaN.
std::optional<QVector2D> thresholdUniform(const double threshold, const double origin)
{
    if (std::isnan(threshold)) {
        return std::nullopt;
    }
    return splitPrecisionUniform(threshold - origin);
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

// Orders two thresholds; unset ones draw alike.
int compareThresholds(const std::optional<QVector2D>& left, const std::optional<QVector2D>& right)
{
    const auto key = [](const std::optional<QVector2D>& threshold) {
        return threshold ? std::tuple{true, threshold->x(), threshold->y()} : std::tuple{false, 0.0f, 0.0f};
    };
    const auto leftKey = key(left);
    const auto rightKey = key(right);
    if (leftKey == rightKey) {
        return 0;
    }
    return leftKey < rightKey ? -1 : 1;
}

} // namespace

ColormapExtremeSettings colormapExtremeSettings(const Colormap* colormap, const double origin)
{
    if (colormap == nullptr) {
        return {};
    }
    const auto* extremes = colormap->extremes();
    return {extremes->invalidColor(), extremes->underColor(), extremes->overColor(), thresholdUniform(extremes->underThreshold(), origin),
        thresholdUniform(extremes->overThreshold(), origin)};
}

ColormapExtremeUniforms colormapExtremeUniforms(const ColormapExtremeSettings& settings)
{
    auto uniforms = ColormapExtremeUniforms{};
    writeColor(uniforms.invalidColor, settings.invalidColor);
    writeColor(uniforms.underColor, settings.underColor);
    writeColor(uniforms.overColor, settings.overColor);
    writeThreshold(uniforms.underThreshold, settings.underThreshold);
    writeThreshold(uniforms.overThreshold, settings.overThreshold);
    return uniforms;
}

int compareColormapExtremeSettings(const ColormapExtremeSettings& left, const ColormapExtremeSettings& right)
{
    const auto results = {
        compareColors(left.invalidColor, right.invalidColor),
        compareColors(left.underColor, right.underColor),
        compareColors(left.overColor, right.overColor),
        compareThresholds(left.underThreshold, right.underThreshold),
        compareThresholds(left.overThreshold, right.overThreshold),
    };
    for (const auto result : results) {
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

} // namespace QAccelPlot::Internal
