//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Colors a colormap gives besides its ramp, and the thresholds that select them, from the members
// of Internal::ColormapExtremeUniforms in ubuf: invalidColor, underColor, overColor,
// underThreshold, and overThreshold.

// Positions of color values that take underColor or overColor: the side, not how far past it.
const float kUnderPosition = -1.0;
const float kOverPosition = 2.0;

// Whether a colormap color uniform is set: an unset one has alpha -1.
bool extremeColorIsSet(vec4 color) {
    return color.a >= 0.0;
}

// Whether a threshold uniform (high, low, set, 0) is set.
bool extremeThresholdIsSet(vec4 threshold) {
    return threshold.z > 0.5;
}

// Sets position to kUnderPosition or kOverPosition and returns true when a mappable color value
// takes underColor or overColor. fromMinimum and fromMaximum are its differences to the bounds,
// span is the maximum minus the minimum, and fromUnderThreshold and fromOverThreshold are its
// differences to the thresholds. A set threshold replaces the bound on its side and compares
// numerically; an unset one leaves the bound, on the side the span's direction gives. Signs alone
// decide, so a value at a bound or threshold takes the ramp whatever the rounding of a division.
// Callers compare values, not their logarithms.
bool colormapExtremePosition(float fromMinimum, float fromMaximum, float span,
                             float fromUnderThreshold, float fromOverThreshold, out float position) {
    position = 0.0;
    float direction = span < 0.0 ? -1.0 : 1.0;
    bool under = extremeThresholdIsSet(ubuf.underThreshold) ? fromUnderThreshold < 0.0 : fromMinimum * direction < 0.0;
    bool over = extremeThresholdIsSet(ubuf.overThreshold) ? fromOverThreshold > 0.0 : fromMaximum * direction > 0.0;
    if (under && extremeColorIsSet(ubuf.underColor)) {
        position = kUnderPosition;
        return true;
    }
    if (over && extremeColorIsSet(ubuf.overColor)) {
        position = kOverPosition;
        return true;
    }
    return false;
}

// Returns the ramp position of a color value: along, its distance from the minimum, over span,
// clamped to [0, 1], or 0 when span is 0. Both are in log10 under a log-scale colormap.
float colormapRampPosition(float along, float span) {
    return abs(span) > 0.0 ? clamp(along / span, 0.0, 1.0) : 0.0;
}

// Returns the color of a mappable color value at position t, as colormapExtremePosition() or
// colormapRampPosition() gives it: underColor at kUnderPosition, overColor at kOverPosition,
// otherwise rampColor, the ramp color at t.
vec4 colormapPositionColor(float t, vec4 rampColor) {
    if (t < 0.0) {
        return ubuf.underColor;
    }
    if (t > 1.0) {
        return ubuf.overColor;
    }
    return rampColor;
}
