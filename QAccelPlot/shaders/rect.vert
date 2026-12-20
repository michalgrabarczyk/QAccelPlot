//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) in float rectId;
layout(location = 1) in float corner; // 0-5: which vertex of the two-triangle quad
layout(location = 2) in float categorySlot; // CategoryTable::slot(), 0 for the series colors

layout(location = 0) out vec4 v_color;
// Pixel distances to the left, right, top, and bottom edges, for the outline and antialiasing.
layout(location = 1) out vec4 v_edgeDistance;
// The outline settings pass through varyings, so only this stage declares ubuf: shader
// compilers trim unused trailing block members per stage, and OpenGL rejects blocks that differ.
layout(location = 2) out vec4 v_borderColor;
layout(location = 3) out float v_borderWidth;
layout(location = 4) flat out float v_antialiasing;
// Glow halo color and (radius, intensity, opacity), see glow.glsl; a zero radius draws none.
// The opacity scales the rectangle and its halo together.
layout(location = 5) flat out vec4 v_glowColor;
layout(location = 6) flat out vec3 v_glowParams;
// 1 for each stroked edge: left, right, top, bottom. Rectangles stroke all four.
layout(location = 7) flat out vec4 v_edgeMask;

// Must match RectUbo in materials/internal/RectUniforms.hpp.
layout(std140, binding = 0) uniform buf {
    mat4 matrix;          //   0-63
    vec4 color;           //  64-79
    vec4 borderColor;     //  80-95
    vec4 hoverColor;      //  96-111
    vec2 domainMin;       // 112-119
    vec2 domainMax;       // 120-127
    vec2 viewportSize;    // 128-135
    vec2 minimumSize;     // 136-143: minimum drawn width and height in pixels
    float logScaleX;      // 144-147
    float logScaleY;      // 148-151
    float useVertexColor; // 152-155: 1 when category slots take colors from categoryColorSampler
    float rectCount;      // 156-159
    float opacity;        // 160-163: inherited item opacity
    float borderWidth;    // 164-167: outline width in pixels
    float hoveredIndex;   // 168-171: -1 when no rectangle is highlighted
    float antialiasing;   // 172-175: 1 to smooth the edges
} ubuf;

layout(binding = 1) uniform sampler2D dataSampler;
layout(binding = 2) uniform sampler2D categoryColorSampler;

#include "data_texture.glsl"
#include "math_utils.glsl"
#include "rect_geometry.glsl"

void main() {
    int index = int(rectId);
    int slot = int(categorySlot);
    v_color = rectFillColor(index, slot);
    v_borderColor = rectBorderColor(slot);
    v_borderWidth = ubuf.borderWidth;
    v_antialiasing = ubuf.antialiasing;
    v_glowColor = vec4(0.0);
    v_glowParams = vec3(0.0, 0.0, ubuf.opacity);
    v_edgeMask = vec4(1.0);

    int base = index * 4;
    uint x1Bits = fetchFloatBits(base);
    uint y1Bits = fetchFloatBits(base + 1);
    uint x2Bits = fetchFloatBits(base + 2);
    uint y2Bits = fetchFloatBits(base + 3);
    if (isNaNBits(x1Bits) || isNaNBits(y1Bits) || isNaNBits(x2Bits) || isNaNBits(y2Bits)) {
        gl_Position = kCulledClipPosition;
        v_edgeDistance = vec4(0.0);
        return;
    }

    vec2 xs;
    vec2 ys;
    rectPixelSpans(x1Bits, y1Bits, x2Bits, y2Bits, xs, ys);
    vec2 p_local = rectVertex(xs, ys, int(corner), 0.0, v_edgeDistance);
    gl_Position = ubuf.matrix * vec4(p_local, 0.0, 1.0);
}
