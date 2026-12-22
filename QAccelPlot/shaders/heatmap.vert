//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440

// Item-local pixel position of a corner of the series' quad.
layout(location = 0) in vec2 position;

layout(location = 0) out vec2 v_cell;     // fractional cell coordinate (column, row) of the affine mappings
layout(location = 1) out vec2 v_position; // item-local pixel position, for the non-affine mappings

layout(std140, binding = 0) uniform buf {
    mat4  matrix;
    vec2  cellScale;
    vec2  cellOffset;
    vec2  cellRate;
    vec2  cellShift;
    vec2  valueMin; // split-precision (high, low)
    vec2  valueMax; // split-precision (high, low)
    float valueLogScale;
    float opacity;
    int   columns;
    int   rows;
    int   columnMapping;
    int   rowMapping;
    int   splitValues;
    float splitPrecisionOne;
    vec4  invalidColor;
    vec4  underColor;
    vec4  overColor;
    vec4  underThreshold;
    vec4  overThreshold;
    int   storesColumns;
    int   ringStart;
    int   ringSize;
    int   hasSelection;
    vec4  selectionFillColor;
    vec4  selectionBorderColor;
    vec4  unselectedFillColor;
    float selectionBorderWidth;
} ubuf;

void main()
{
    // An affine mapping interpolates exactly per fragment.
    v_cell = position * ubuf.cellScale + ubuf.cellOffset;
    v_position = position;
    gl_Position = ubuf.matrix * vec4(position, 0.0, 1.0);
}
