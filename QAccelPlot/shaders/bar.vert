//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) in float barId;
layout(location = 1) in float corner; // 0-5: which vertex of the two-triangle quad
layout(location = 2) in float categorySlot; // CategoryTable::slot(), 0 for the series colors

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
// 1 for each stroked edge: left, right, top, bottom.
layout(location = 7) flat out vec4 v_edgeMask;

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
    float useVertexColor; // 152-155: 1 when category slots take colors from categoryColorSampler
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
    float edges;          // 216-219: stroked edges, BarSeries::Edges bits
    vec4 itemFadeGroups[28]; // item opacity, see item_opacity.glsl
    vec4 itemFadeTrail;
    vec4 itemFadeTrailEasing[4];
    vec4 glowColor;         // Glow effect, see glow.glsl
    vec4 glowParams;
    vec4 invalidColor;      // not premultiplied; alpha -1 while unset, see extremeColorIsSet()
    vec4 underColor;        // the same for sources past valueMin
    vec4 overColor;         // the same for sources past valueMax
    vec4 underThreshold;    // (high, low, 1 while set, 0), shifted like valueMin; see extremeThresholdIsSet()
    vec4 overThreshold;     // the same for the over threshold
} ubuf;

layout(binding = 1) uniform sampler2D dataSampler;
layout(binding = 2) uniform sampler2D colorMapSampler;
layout(binding = 3) uniform sampler2D categoryColorSampler;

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

// Reads the origin-relative float bit pattern `bits` as a color value. Returns false when the
// colormap cannot map it: a non-finite value, or under log scale one at or below zero.
bool colorValue(uint bits, out float value) {
    value = uintBitsToFloat(bits) + ubuf.valueOrigin;
    return isFiniteBits(bits) && (ubuf.valueLogScale < 0.5 || value > 0.0);
}

// Reads the color value of bar `index` by its color source. A ranged bar's position is the middle
// of its edges as the colormap places them: geometric under log scale. Returns false when the
// colormap cannot map the source.
bool barColorValue(int index, out float value) {
    int stride = ubuf.ranged > 0.5 ? 3 : 2;
    int base = index * stride;
    if (ubuf.colorSource < 1.5) {
        return colorValue(fetchFloatBits(base + stride - 1), value);
    }
    if (!colorValue(fetchFloatBits(base), value)) {
        return false;
    }
    if (ubuf.ranged > 0.5) {
        float end;
        if (!colorValue(fetchFloatBits(base + 1), end)) {
            return false;
        }
        // Halves and roots first, so the middle of two large edges stays finite.
        value = ubuf.valueLogScale > 0.5 ? sqrt(value) * sqrt(end) : 0.5 * value + 0.5 * end;
    }
    return true;
}

// Places bar `index` on the colormap: kUnderPosition or kOverPosition when it takes the under or
// over color, otherwise its ramp position. Returns false when the colormap cannot map the source.
bool barColormapPosition(int index, out float position) {
    position = 0.0;
    float lo = ubuf.valueMin;
    float hi = ubuf.valueMax;
    bool logScale = ubuf.valueLogScale > 0.5;
    float value;
    if ((logScale && (lo <= 0.0 || hi <= 0.0)) || !barColorValue(index, value)) {
        return false;
    }
    float fromUnderThreshold = (value - ubuf.underThreshold.x) - ubuf.underThreshold.y;
    float fromOverThreshold = (value - ubuf.overThreshold.x) - ubuf.overThreshold.y;
    if (colormapExtremePosition(value - lo, value - hi, hi - lo, fromUnderThreshold, fromOverThreshold, position)) {
        return true;
    }
    if (logScale) {
        float logLo = safeLog10(lo);
        position = colormapRampPosition(safeLog10(value) - logLo, safeLog10(hi) - logLo);
    } else {
        position = colormapRampPosition(value - lo, hi - lo);
    }
    return true;
}

// Returns the fill color of bar `index`: the hover color, its colormap color, or the rectangle color.
vec4 barFillColor(int index, int slot) {
    if (index == int(ubuf.hoveredIndex) || ubuf.colorSource < 0.5) {
        return rectFillColor(index, slot);
    }
    float t;
    if (!barColormapPosition(index, t)) {
        // Unmappable bars keep the rectangle color while the colormap has no invalid color.
        return extremeColorIsSet(ubuf.invalidColor) ? ubuf.invalidColor : rectFillColor(index, slot);
    }
    // Sources past the range or a threshold take the under and over colors or the ramp.
    vec4 rampColor = textureLod(colorMapSampler, vec2(clamp(t, 0.0, 1.0), 0.5), 0.0);
    return colormapPositionColor(t, rampColor);
}

// BarSeries::Edge bits
const uint kValueEdge = 1u;
const uint kBaseEdge = 2u;
const uint kSides = 4u;

// Returns 1 for each edge the border strokes (left, right, top, bottom) of a bar whose value
// edge lies at pixel `valuePixel` and baseline edge at `basePixel` along its value axis.
vec4 barEdgeMask(float valuePixel, float basePixel) {
    uint edges = uint(ubuf.edges + 0.5);
    float valueEnd = (edges & kValueEdge) != 0u ? 1.0 : 0.0;
    float baseEnd = (edges & kBaseEdge) != 0u ? 1.0 : 0.0;
    float sides = (edges & kSides) != 0u ? 1.0 : 0.0;
    // The ends at the lower and the higher pixel coordinate of the value axis.
    vec2 ends = valuePixel < basePixel ? vec2(valueEnd, baseEnd) : vec2(baseEnd, valueEnd);
    return ubuf.horizontal > 0.5 ? vec4(ends, sides, sides) : vec4(sides, sides, ends);
}

void main() {
    int index = int(barId);
    int slot = int(categorySlot);
    v_color = barFillColor(index, slot);
    v_borderColor = rectBorderColor(slot);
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
        v_edgeMask = vec4(0.0);
        return;
    }
    uint baselineBits = floatBitsToUint(ubuf.baseline);
    AxisMapping mapping = axisMapping(ubuf.domainMin, ubuf.domainMax, ubuf.viewportSize, bvec2(ubuf.logScaleX > 0.5, ubuf.logScaleY > 0.5));
    int valueAxis = ubuf.horizontal > 0.5 ? 0 : 1;
    v_edgeMask = barEdgeMask(axisPixel(mapping, valueBits, valueAxis), axisPixel(mapping, baselineBits, valueAxis));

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
