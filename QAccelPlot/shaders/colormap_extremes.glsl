//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Colors a colormap gives besides its ramp, from Internal::ColormapExtremeUniforms, and the ramp
// positions that select them.

// Positions of color values past the bounds: the side of the value range they lie on, not how far.
const float kPastMinimumPosition = -1.0;
const float kPastMaximumPosition = 2.0;

// Sets position to kPastMinimumPosition or kPastMaximumPosition and returns true when a color value
// lies past a bound, from its differences to the bounds, fromMinimum and fromMaximum, and span, the
// maximum minus the minimum. Their signs alone decide, so a value at a bound lies inside the range
// whatever the rounding of a division. Callers compare values, not their logarithms.
bool colormapPastBound(float fromMinimum, float fromMaximum, float span, out float position) {
    position = 0.0;
    float direction = span < 0.0 ? -1.0 : 1.0;
    if (fromMinimum * direction < 0.0) {
        position = kPastMinimumPosition;
        return true;
    }
    if (fromMaximum * direction > 0.0) {
        position = kPastMaximumPosition;
        return true;
    }
    return false;
}

// Returns the ramp position of a color value inside the range: along, its distance from the minimum,
// over span, clamped to [0, 1], or 0 when span is 0. Both are in log10 under a log-scale colormap.
float colormapRampPosition(float along, float span) {
    return abs(span) > 0.0 ? clamp(along / span, 0.0, 1.0) : 0.0;
}

// Whether a colormap color uniform is set: an unset one has alpha -1.
bool extremeColorIsSet(vec4 color) {
    return color.a >= 0.0;
}

// Returns the color of a mappable color value at the unclamped ramp position t: underColor below
// 0 and overColor above 1 while they are set, otherwise rampColor, the ramp color at t clamped.
vec4 colormapPositionColor(float t, vec4 rampColor, vec4 underColor, vec4 overColor) {
    if (t < 0.0 && extremeColorIsSet(underColor)) {
        return underColor;
    }
    if (t > 1.0 && extremeColorIsSet(overColor)) {
        return overColor;
    }
    return rampColor;
}
