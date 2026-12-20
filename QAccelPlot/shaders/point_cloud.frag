//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) in vec2 v_uv;     // +-1 is markerSize; the quad extends further with antialiasing
layout(location = 1) in float v_colorT;
layout(location = 2) in float v_valueKind;
layout(location = 3) in float v_itemOpacity;
layout(location = 4) in float v_hovered;

layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4  matrix;
    vec4  color;
    vec2  domainMin;
    vec2  domainMax;
    vec2  viewportSize;
    float logScaleX;
    float logScaleY;
    float useVertexColor;
    float markerSize;
    float antialiasingEnabled;
    float antialiasingFeather;
    vec2  valueMin;
    vec2  valueMax;
    float stride;
    int   shapeType;
    float markerStrokeWidth;
    float markerFilled;
    float valueLogScale;
    float opacity;
    int   splitValues;
    float splitPrecisionOne;
    vec4 itemFadeGroups[28]; // item opacity, see item_opacity.glsl
    vec4 itemFadeTrail;
    vec4 itemFadeTrailEasing[4];
    vec4 glowColor;         // Glow effect, see glow.glsl
    vec4 glowParams;
    vec4  hoverColor;
    vec4  invalidColor;
    vec4  underColor;
    vec4  overColor;
    vec4  underThreshold;
    vec4  overThreshold;
    float hoveredIndex;
} ubuf;

layout(binding = 2) uniform sampler2D colorMapSampler;

#include "colormap_extremes.glsl"
#include "point_cloud_values.glsl"
#include "point_shapes.glsl"
#include "glow.glsl"

void main() {
    float alpha;
    // Distance outside what the marker draws, where a glow draws its halo.
    float distancePx = 0.0;
    if (ubuf.shapeType == kPixel) {
        // point_cloud.vert sizes the quad to exactly one pixel.
        alpha = 1.0;
    } else {
        bool antialiasing = ubuf.antialiasingEnabled > 0.5 && ubuf.antialiasingFeather > 0.0;
        bool filled = ubuf.markerFilled >= 0.5;
        float shapeDistancePx = shapeSDF(v_uv, ubuf.shapeType, ubuf.markerSize) * ubuf.markerSize;
        distancePx = markerDrawnDistance(shapeDistancePx, ubuf.shapeType, antialiasing, ubuf.markerStrokeWidth, filled);
        alpha = markerAlpha(distancePx, ubuf.shapeType, antialiasing, ubuf.antialiasingFeather,
                            ubuf.markerStrokeWidth, filled);
    }
    bool glow = ubuf.shapeType != kPixel && glowActive(ubuf.glowParams.xy);

    if (alpha <= 0.0 && !glow) {
        discard;
    }

    // Sample the colormap unconditionally (keeps the sampler live on every backend),
    // then pick it only for points with a mappable value.
    vec4 mapped = texture(colorMapSampler, vec2(clamp(v_colorT, 0.0, 1.0), 0.5));

    // One case per kind of point value. Values past the range or a threshold take the under and over colors or the ramp.
    vec4 c;
    if (v_valueKind > kUnmappableValue - 0.5) {
        // Unmappable values keep the uniform color while the colormap has no invalid color.
        c = extremeColorIsSet(ubuf.invalidColor) ? ubuf.invalidColor : ubuf.color;
    } else if (v_valueKind > kMappableValue - 0.5) {
        c = colormapPositionColor(v_colorT, mapped);
    } else {
        c = ubuf.color;
    }
    c = mix(c, ubuf.hoverColor, step(0.5, v_hovered));
    float opacity = c.a * ubuf.opacity * v_itemOpacity;
    fragColor = withGlow(vec4(c.rgb * alpha, alpha), distancePx, ubuf.glowColor, glow ? ubuf.glowParams.xy : vec2(0.0), opacity);
}
