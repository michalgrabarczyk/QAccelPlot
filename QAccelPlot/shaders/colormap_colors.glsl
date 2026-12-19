//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Colors a colormap gives besides its ramp, from Internal::ColormapColorUniforms.

// Whether a colormap color uniform is set: an unset one has alpha -1.
bool colormapColorIsSet(vec4 color) {
    return color.a >= 0.0;
}

// Kinds of color value a colormapped series passes from its vertex to its fragment shader.
const float kNoValue = 0.0;         // the series has no color values: its own color applies
const float kMappableValue = 1.0;   // the value takes its color from the ramp
const float kUnmappableValue = 2.0; // the colormap cannot map the value, see colormapColorIsSet()
