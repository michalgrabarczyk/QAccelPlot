//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Colors a colormap gives besides its ramp, from Internal::ColormapColorUniforms.

// Whether a colormap color uniform is set: an unset one has alpha -1.
bool colormapColorIsSet(vec4 color) {
    return color.a >= 0.0;
}
