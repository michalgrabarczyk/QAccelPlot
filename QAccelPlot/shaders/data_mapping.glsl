//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Data-to-pixel mapping shared by curve vertex shaders.
// Requires: a `ubuf` uniform block with domainMin, domainMax, viewportSize,
// logScaleX and logScaleY members, followed by an include of math_utils.glsl.

// Validity weight written to both vertices of an invalid sample. Valid vertices
// write 1.0. The fragment shader discards fragments whose interpolated weight is
// negative, which removes every triangle bridging a gap except for a sliver of
// 1e-6 of the bridged distance next to the valid vertex.
const float kInvalidVertexWeight = -1.0e6;

// Returns the domain bounds in the units of the axis mapping: log10 on a log-scale dimension.
void mappedDomain(out vec2 dMin, out vec2 dMax) {
    dMin = ubuf.domainMin;
    dMax = ubuf.domainMax;
    if (ubuf.logScaleX > 0.5) {
        dMin.x = safeLog10(dMin.x);
        dMax.x = safeLog10(dMax.x);
    }
    if (ubuf.logScaleY > 0.5) {
        dMin.y = safeLog10(dMin.y);
        dMax.y = safeLog10(dMax.y);
    }
}

// Maps a valid data-space position to item-local pixel coordinates.
// Y is flipped: in Qt, y=0 is top, but in domain y increases upward.
vec2 dataToLocal(vec2 value) {
    vec2 dMin;
    vec2 dMax;
    mappedDomain(dMin, dMax);

    if (ubuf.logScaleX > 0.5) {
        value.x = safeLog10(value.x);
    }

    if (ubuf.logScaleY > 0.5) {
        value.y = safeLog10(value.y);
    }

    vec2 range = dMax - dMin;
    return vec2(
        (value.x - dMin.x) / range.x * ubuf.viewportSize.x,
        (1.0 - (value.y - dMin.y) / range.y) * ubuf.viewportSize.y
    );
}

// Maps item-local pixel coordinates back to data space, the inverse of dataToLocal().
vec2 localToData(vec2 local) {
    vec2 dMin;
    vec2 dMax;
    mappedDomain(dMin, dMax);
    vec2 fraction = vec2(local.x / ubuf.viewportSize.x, 1.0 - local.y / ubuf.viewportSize.y);
    vec2 value = dMin + fraction * (dMax - dMin);
    return vec2(ubuf.logScaleX > 0.5 ? pow(10.0, value.x) : value.x, ubuf.logScaleY > 0.5 ? pow(10.0, value.y) : value.y);
}
