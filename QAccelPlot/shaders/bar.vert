//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) in float barId;
layout(location = 1) in float corner; // 0-5: which vertex of the two-triangle quad
layout(location = 2) in vec4 vertexColor;

// Same outputs as rect.vert, so bars share rect.frag.
layout(location = 0) out vec4 v_color;
layout(location = 1) out vec4 v_edgeDistance;
layout(location = 2) out vec4 v_borderColor;
layout(location = 3) out float v_borderWidth;
layout(location = 4) flat out float v_antialiasing;
// Glow halo color and (radius, intensity, opacity), see glow.glsl; a zero radius draws none.
// The opacity scales the rectangle and its halo together.
layout(location = 5) flat out vec4 v_glowColor;
layout(location = 6) flat out vec3 v_glowParams;

// Must match BarUbo in BarMaterial.cpp: the rect.vert block followed by the bar geometry and colormap.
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
    float useVertexColor; // 152-155
    float rectCount;      // 156-159
    float opacity;        // 160-163: inherited item opacity
    float borderWidth;    // 164-167: outline width in pixels
    float hoveredIndex;   // 168-171: -1 when no bar is highlighted
    float antialiasing;   // 172-175: 1 to smooth the edges
    float barWidth;       // 176-179: position-axis data units
    float barOffset;      // 180-183: position-axis data units
    float baseline;       // 184-187: value-axis data units, may be -Inf
    float horizontal;     // 188-191: 1 when positions lie on the Y axis
    float ranged;         // 192-195: 1 when a bar is (from, to, value) instead of (position, value)
    float colorSource;    // 196-199: 0 no colormap, 1 the value, 2 the position is mapped
    float valueMin;       // 200-203: value at colormap position 0
    float valueMax;       // 204-207: value at colormap position 1
    float valueOrigin;    // 208-211: added to the data before the log normalization
    float valueLogScale;  // 212-215: 1 to normalize in log10
    vec4 itemFadeGroups[28]; // item opacity, see item_opacity.glsl
    vec4 itemFadeTrail;
    vec4 itemFadeTrailEasing[4];
    vec4 glowColor;         // Glow effect, see glow.glsl
    vec4 glowParams;
    vec4 invalidColor;      // not premultiplied; alpha -1 while unset, see extremeColorIsSet()
    vec4 underColor;        // the same for sources past valueMin
    vec4 overColor;         // the same for sources past valueMax
} ubuf;

layout(binding = 1) uniform sampler2D dataSampler;
layout(binding = 2) uniform sampler2D colorMapSampler;

#include "colormap_extremes.glsl"
#include "data_texture.glsl"
#include "math_utils.glsl"
#include "rect_geometry.glsl"
#include "item_opacity.glsl"
#include "glow.glsl"

// Reads the range of bar `index` along the position axis and its value, as float bit patterns.
// Returns false when the bar is not drawn.
bool readBar(int index, out uint startBits, out uint endBits, out uint valueBits) {
    if (ubuf.ranged > 0.5) {
        int base = index * 3;
        startBits = fetchFloatBits(base);
        endBits = fetchFloatBits(base + 1);
        valueBits = fetchFloatBits(base + 2);
        return !isNaNBits(startBits) && !isNaNBits(endBits) && !isNaNBits(valueBits);
    }
    int base = index * 2;
    uint positionBits = fetchFloatBits(base);
    valueBits = fetchFloatBits(base + 1);
    float center = uintBitsToFloat(positionBits) + ubuf.barOffset;
    startBits = floatBitsToUint(center - 0.5 * ubuf.barWidth);
    endBits = floatBitsToUint(center + 0.5 * ubuf.barWidth);
    return isFiniteBits(positionBits) && !isNaNBits(valueBits);
}

// Bound of an unclamped colormap position, so the middle of two positions stays finite.
const float kFarColormapPosition = 1.0e30;
// Least distance from the ramp of a position past a bound.
const float kPastBoundPosition = 1.0e-6;

// Places the origin-relative float bit pattern `bits` on the colormap, unclamped: 0 at valueMin
// and 1 at valueMax. A value past a bound lies outside [0, 1] and one at a bound inside it,
// whatever the rounding of the division. Returns false when the colormap cannot map it, as for a
// non-finite value.
bool colormapPosition(uint bits, out float position) {
    position = 0.0;
    bool logScale = ubuf.valueLogScale > 0.5;
    float lo = ubuf.valueMin;
    float hi = ubuf.valueMax;
    if (!isFiniteBits(bits) || (logScale && (lo <= 0.0 || hi <= 0.0))) {
        return false;
    }
    float value = uintBitsToFloat(bits) + ubuf.valueOrigin;
    if (logScale) {
        if (value <= 0.0) {
            return false;
        }
        value = safeLog10(value);
        lo = safeLog10(lo);
        hi = safeLog10(hi);
    }
    float range = hi - lo;
    if (abs(range) > 0.0) {
        position = clamp((value - lo) / range, -kFarColormapPosition, kFarColormapPosition);
    }
    float direction = range < 0.0 ? -1.0 : 1.0;
    if ((value - lo) * direction < 0.0) {
        position = min(position, -kPastBoundPosition);
    } else if ((value - hi) * direction > 0.0) {
        position = max(position, 1.0 + kPastBoundPosition);
    } else {
        position = clamp(position, 0.0, 1.0);
    }
    return true;
}

// Places bar `index` on the colormap by its color source, unclamped. A ranged bar's position is
// the middle of its edges on the colormap. Returns false when the colormap cannot map the source.
bool barColormapPosition(int index, out float position) {
    int stride = ubuf.ranged > 0.5 ? 3 : 2;
    int base = index * stride;
    if (ubuf.colorSource < 1.5) {
        return colormapPosition(fetchFloatBits(base + stride - 1), position);
    }
    if (!colormapPosition(fetchFloatBits(base), position)) {
        return false;
    }
    if (ubuf.ranged > 0.5) {
        float end;
        if (!colormapPosition(fetchFloatBits(base + 1), end)) {
            return false;
        }
        position = 0.5 * (position + end);
    }
    return true;
}

// Returns the fill color of bar `index`: the hover color, its colormap color, or the rectangle color.
vec4 barFillColor(int index) {
    if (index == int(ubuf.hoveredIndex) || ubuf.colorSource < 0.5) {
        return rectFillColor(index, vertexColor);
    }
    float t;
    if (!barColormapPosition(index, t)) {
        // Unmappable bars keep the rectangle color while the colormap has no invalid color.
        return extremeColorIsSet(ubuf.invalidColor) ? ubuf.invalidColor : rectFillColor(index, vertexColor);
    }
    // Sources past the range take the under and over colors or the ramp ends.
    vec4 rampColor = textureLod(colorMapSampler, vec2(clamp(t, 0.0, 1.0), 0.5), 0.0);
    return colormapPositionColor(t, rampColor, ubuf.underColor, ubuf.overColor);
}

void main() {
    int index = int(barId);
    v_color = barFillColor(index);
    v_borderColor = ubuf.borderColor;
    bool glow = glowActive(ubuf.glowParams.xy);
    v_glowColor = ubuf.glowColor;
    // The bar and its halo fade together.
    v_glowParams = vec3(glow ? ubuf.glowParams.xy : vec2(0.0), ubuf.opacity * itemOpacity(barId));
    v_borderWidth = ubuf.borderWidth;
    v_antialiasing = ubuf.antialiasing;

    uint startBits;
    uint endBits;
    uint valueBits;
    if (!readBar(index, startBits, endBits, valueBits)) {
        gl_Position = kCulledClipPosition;
        v_edgeDistance = vec4(0.0);
        return;
    }
    uint baselineBits = floatBitsToUint(ubuf.baseline);

    vec2 xs;
    vec2 ys;
    if (ubuf.horizontal > 0.5) {
        rectPixelSpans(baselineBits, startBits, valueBits, endBits, xs, ys);
    } else {
        rectPixelSpans(startBits, baselineBits, endBits, valueBits, xs, ys);
    }
    vec2 p_local = rectVertex(xs, ys, int(corner), v_glowParams.x, v_edgeDistance);
    gl_Position = ubuf.matrix * vec4(p_local, 0.0, 1.0);
}
