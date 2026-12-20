//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) out vec2 v_uv;        // +-1 is markerSize; the quad extends further with antialiasing
layout(location = 1) out float v_colorT;   // ramp position, or kUnderPosition or kOverPosition, see colormapExtremePosition()
layout(location = 2) out float v_valueKind; // see kNoValue, kMappableValue, kUnmappableValue
layout(location = 3) out float v_itemOpacity;
layout(location = 4) out float v_hovered;  // 1.0 for the hovered point

layout(std140, binding = 0) uniform buf {
    mat4  matrix;              //   0-63
    vec4  color;               //  64-79
    vec2  domainMin;           //  80-87
    vec2  domainMax;           //  88-95
    vec2  viewportSize;        //  96-103
    float logScaleX;           // 104-107
    float logScaleY;           // 108-111
    float useVertexColor;      // 112-115: 1.0 = ValueColor mode
    float markerSize;          // 116-119
    float antialiasingEnabled; // 120-123
    float antialiasingFeather; // 124-127
    vec2  valueMin;            // 128-135: split-precision (high, low)
    vec2  valueMax;            // 136-143: split-precision (high, low)
    float stride;              // 144-147: floats per point in the data texture (2, 3, or 4)
    int   shapeType;           // 148-151
    float markerStrokeWidth;   // 152-155
    float markerFilled;        // 156-159
    float valueLogScale;       // 160-163
    float opacity;             // 164-167: inherited item opacity
    int   splitValues;         // 168-171: 1 when each value takes two floats, its high and low parts
    float splitPrecisionOne;   // 172-175: always 1.0, see splitPrecisionDifference()
    vec4 itemFadeGroups[28]; // item opacity, see item_opacity.glsl
    vec4 itemFadeTrail;
    vec4 itemFadeTrailEasing[4];
    vec4 glowColor;         // Glow effect, see glow.glsl
    vec4 glowParams;
    vec4  hoverColor;          // 736-751
    vec4  invalidColor;        // 752-767: not premultiplied; alpha -1 while unset, see extremeColorIsSet()
    vec4  underColor;          // 768-783: the same for values past valueMin
    vec4  overColor;           // 784-799: the same for values past valueMax
    vec4  underThreshold;      // 800-815: split-precision (high, low, 1 while set, 0), see extremeThresholdIsSet()
    vec4  overThreshold;       // 816-831: the same for the over threshold
    float hoveredIndex;        // 832-835: -1 for none
} ubuf;

layout(binding = 1) uniform sampler2D dataSampler;

#include "colormap_extremes.glsl"
#include "data_texture.glsl"
#include "math_utils.glsl"
#include "split_precision.glsl"
#include "point_cloud_values.glsl"
#include "point_shapes.glsl"
#include "glow.glsl"
#include "marker_vertex.glsl"
#include "item_opacity.glsl"

// Collapses every vertex of a skipped point onto one position outside clip space,
// so the billboard has zero area and is clipped away.
void discardPoint() {
    v_uv = vec2(0.0);
    v_colorT = 0.0;
    v_valueKind = kNoValue;
    v_hovered = 0.0;
    gl_Position = kCulledClipPosition;
}

void main() {
    int strideInt = int(ubuf.stride + 0.5);
    MarkerVertex marker = computeMarkerVertex(strideInt);
    v_itemOpacity = itemOpacity(marker.index);
    if (!marker.valid) {
        discardPoint();
        return;
    }

    v_valueKind = kNoValue;
    v_colorT = 0.0;
    if (ubuf.useVertexColor > 0.5 && strideInt >= 3) {
        uint valueBits = fetchFloatBits(marker.base + 2);
        bool mappable = isFiniteBits(valueBits);
        if (mappable) {
            vec2 value = vec2(uintBitsToFloat(valueBits), ubuf.splitValues != 0 ? fetchFloat(marker.base + 3) : 0.0);
            if (ubuf.valueLogScale > 0.5) {
                mappable = splitPrecisionLogPosition(value, ubuf.valueMin, ubuf.valueMax, ubuf.splitPrecisionOne, v_colorT);
            } else {
                v_colorT = splitPrecisionPosition(value, ubuf.valueMin, ubuf.valueMax, ubuf.splitPrecisionOne);
            }
        }
        v_valueKind = mappable ? kMappableValue : kUnmappableValue;
    }

    v_hovered = int(marker.index) == int(ubuf.hoveredIndex) ? 1.0 : 0.0;
    v_uv = marker.uv;
    gl_Position = marker.position;
}
