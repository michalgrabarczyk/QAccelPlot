//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Colors a colormap gives besides its ramp, from Internal::ColormapColorUniforms.

// Whether a colormap color uniform is set: an unset one has alpha -1.
bool colormapColorIsSet(vec4 color) {
    return color.a >= 0.0;
}

// Returns the color of a mappable color value at the unclamped ramp position t: underColor below
// 0 and overColor above 1 while they are set, otherwise rampColor, the ramp color at t clamped.
vec4 colormapPositionColor(float t, vec4 rampColor, vec4 underColor, vec4 overColor) {
    if (t < 0.0 && colormapColorIsSet(underColor)) {
        return underColor;
    }
    if (t > 1.0 && colormapColorIsSet(overColor)) {
        return overColor;
    }
    return rampColor;
}
