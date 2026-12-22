//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) out vec2 v_uv;                  // +-1 is markerSize; the quad extends further with antialiasing
layout(location = 1) out float v_gradientCoordinate; // unclamped gradient coordinate of the marker
layout(location = 2) out float v_itemOpacity;

layout(std140, binding = 0) uniform buf {
    mat4  matrix;              //   0-63
    vec4  color;               //  64-79
    vec2  domainMin;           //  80-87
    vec2  domainMax;           //  88-95
    vec2  viewportSize;        //  96-103
    float logScaleX;           // 104-107
    float logScaleY;           // 108-111
    float useVertexColor;      // 112-115: 1.0 = gradient color
    float markerSize;          // 116-119
    float antialiasingEnabled; // 120-123
    float antialiasingFeather; // 124-127
    int   shapeType;           // 128-131
    float markerStrokeWidth;   // 132-135
    float markerFilled;        // 136-139
    float gradientDirection;   // 140-143: 0.0 = horizontal, 1.0 = vertical
    float gradientValueMin;    // 144-147
    float gradientValueMax;    // 148-151
    float opacity;             // 152-155: inherited item opacity
    int   pointCount;          // 156-159
    int   ringStart;           // 160-163
    vec4 itemFadeGroups[28]; // item opacity, see item_opacity.glsl
    vec4 itemFadeTrail;
    vec4 itemFadeTrailEasing[4];
    vec4 glowColor;         // Glow effect, see glow.glsl
    vec4 glowParams;
} ubuf;

layout(binding = 1) uniform sampler2D dataSampler;

#include "data_texture.glsl"
#include "math_utils.glsl"
#include "point_shapes.glsl"
#include "glow.glsl"
#define MARKER_RECORD(index) ringRecord(index, ubuf.ringStart, ubuf.pointCount)
#include "marker_vertex.glsl"
#include "item_opacity.glsl"

void main() {
    // Vertices past the last point are reserved for appended points, which the data texture may not hold yet.
    if (gl_VertexIndex / 6 >= ubuf.pointCount) {
        v_uv = vec2(0.0);
        v_gradientCoordinate = 0.0;
        v_itemOpacity = 0.0;
        gl_Position = kCulledClipPosition;
        return;
    }
    MarkerVertex marker = computeMarkerVertex(2);
    v_itemOpacity = itemOpacity(marker.index);
    v_uv = marker.uv;
    gl_Position = marker.position;

    // Same palette coordinate as gradient_line.vert: horizontal runs left to right,
    // while vertical position 0 is the top (largest Y value).
    float gradientValue = ubuf.gradientDirection < 0.5 ? marker.dataPosition.x : marker.dataPosition.y;
    float gradientRange = nonZeroGradientRange(ubuf.gradientValueMin, ubuf.gradientValueMax);
    float normalizedGradient = (gradientValue - ubuf.gradientValueMin) / gradientRange;
    v_gradientCoordinate = ubuf.gradientDirection < 0.5 ? normalizedGradient : 1.0 - normalizedGradient;
}
