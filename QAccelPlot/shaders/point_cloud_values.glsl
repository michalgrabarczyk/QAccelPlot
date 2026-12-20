//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Kinds of color value point_cloud.vert passes to point_cloud.frag.

const float kNoValue = 0.0;         // the points have no color values: the uniform color applies
const float kMappableValue = 1.0;   // the value takes its color from the ramp
const float kUnmappableValue = 2.0; // the colormap cannot map the value, see colormapColorIsSet()
