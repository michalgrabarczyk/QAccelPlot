//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#version 440
#extension GL_GOOGLE_include_directive : require

layout(location = 0) in vec2 v_cell;
layout(location = 1) in vec2 v_position;

layout(location = 0) out vec4 fragColor;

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
    int   splitValues; // 1 when each cell takes two texels: the high and low parts of its value
    float splitPrecisionOne; // always 1.0, see splitPrecisionDifference()
    vec4  invalidColor; // not premultiplied; alpha -1 while unset, see extremeColorIsSet()
    vec4  underColor;   // the same for values past valueMin
    vec4  overColor;    // the same for values past valueMax
    vec4  underThreshold; // split-precision (high, low, 1 while set, 0), see extremeThresholdIsSet()
    vec4  overThreshold;  // the same for the over threshold
    int   storesColumns; // 1 when the texture holds the cells column by column
    int   ringStart; // place in the ring of row 0, or of column 0 when storesColumns
    int   ringSize;  // rows or columns the texture has room for
    int   hasSelection; // 1 when selectionSampler marks at least one cell
    vec4  selectionFillColor;   // not premultiplied
    vec4  selectionBorderColor; // not premultiplied
    vec4  unselectedFillColor;  // not premultiplied
    float selectionBorderWidth; // item-local pixels; 0 draws no outline
} ubuf;

layout(binding = 1) uniform sampler2D dataSampler;
layout(binding = 2) uniform sampler2D colorMapSampler;
layout(binding = 3) uniform sampler2D selectionSampler;

#include "colormap_extremes.glsl"
#include "data_texture.glsl"
#include "math_utils.glsl"
#include "split_precision.glsl"

// Cell mappings of Internal::HeatmapShaderMapping::Mode.
const int kExponentialMapping = 1;
const int kLogarithmicMapping = 2;

// exp(x) - 1, accurate near 0 where exp(x) - 1.0 cancels.
float expMinusOne(float x) {
    if (abs(x) < 0.5) {
        return x * (1.0 + x / 2.0 * (1.0 + x / 3.0 * (1.0 + x / 4.0 * (1.0 + x / 5.0 * (1.0 + x / 6.0 * (1.0 + x / 7.0 * (1.0 + x / 8.0)))))));
    }
    return exp(x) - 1.0;
}

// log(1 + x), accurate near 0 where log(1.0 + x) cancels, through log(1 + x) = 2 atanh(x / (2 + x)).
float logOnePlus(float x) {
    if (abs(x) < 0.25) {
        float z = x / (2.0 + x);
        float z2 = z * z;
        return 2.0 * z * (1.0 + z2 * (1.0 / 3.0 + z2 * (1.0 / 5.0 + z2 * (1.0 / 7.0 + z2 / 9.0))));
    }
    return log(1.0 + x);
}

// Returns the fractional cell coordinate along one dimension at item-local pixel position p.
float cellCoordinate(int mapping, float affineCell, float p, float scale, float offset, float rate, float shift) {
    if (mapping == kExponentialMapping) {
        return offset + scale * expMinusOne(rate * p);
    }
    if (mapping == kLogarithmicMapping) {
        float ratio = shift + rate * p;
        // A value at or below zero lies in no log-spaced cell.
        return ratio > -1.0 ? offset + scale * logOnePlus(ratio) : -1.0;
    }
    return affineCell;
}

// Returns whether the cell at cellIndex is selected. The mask holds one byte per cell, four per RGBA8 texel.
bool cellIsSelected(int cellIndex) {
    int texelIndex = cellIndex / 4;
    int w = textureSize(selectionSampler, 0).x;
    vec4 texel = texelFetch(selectionSampler, ivec2(texelIndex % w, texelIndex / w), 0);
    return texel[cellIndex % 4] > 0.5 / 255.0;
}

// Returns a not premultiplied color premultiplied.
vec4 premultiplied(vec4 color) {
    return vec4(color.rgb * color.a, color.a);
}

// Returns the fractional cell coordinates at item-local pixel position, where the affine mappings give affineCell.
vec2 fractionalCellAt(vec2 position, vec2 affineCell) {
    return vec2(
        cellCoordinate(ubuf.columnMapping, affineCell.x, position.x, ubuf.cellScale.x, ubuf.cellOffset.x, ubuf.cellRate.x, ubuf.cellShift.x),
        cellCoordinate(ubuf.rowMapping, affineCell.y, position.y, ubuf.cellScale.y, ubuf.cellOffset.y, ubuf.cellRate.y, ubuf.cellShift.y));
}

// Returns the row-by-row index of the cell at fractionalCell, or -1 outside the grid.
int cellIndexAt(vec2 fractionalCell) {
    if (!floatIsFinite(fractionalCell.x) || !floatIsFinite(fractionalCell.y)) {
        return -1;
    }
    vec2 cell = floor(fractionalCell);
    if (cell.x < 0.0 || cell.y < 0.0 || cell.x >= float(ubuf.columns) || cell.y >= float(ubuf.rows)) {
        return -1;
    }
    return int(cell.y) * ubuf.columns + int(cell.x);
}

// Returns the place in the data texture of the cell with the row-by-row index cellIndex.
int storedCellIndex(int cellIndex) {
    int row = cellIndex / ubuf.columns;
    int column = cellIndex % ubuf.columns;
    return ubuf.storesColumns != 0 ? ringRecord(column, ubuf.ringStart, ubuf.ringSize) * ubuf.rows + row
                                   : ringRecord(row, ubuf.ringStart, ubuf.ringSize) * ubuf.columns + column;
}

// Returns whether the fragment of the selected cell at cellIndex lies within the outline width of an
// unselected cell or the grid edge. Looks the width away in the eight pixel directions, so the outline
// stays inside the selected cells and fills the corners on any axis direction or spacing.
bool onSelectionOutline(int cellIndex) {
    float width = ubuf.selectionBorderWidth;
    if (width <= 0.0) {
        return false;
    }
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            vec2 offset = vec2(float(dx), float(dy)) * width;
            int neighbor = cellIndexAt(fractionalCellAt(v_position + offset, v_cell + offset * ubuf.cellScale));
            if (neighbor != cellIndex && (neighbor < 0 || !cellIsSelected(neighbor))) {
                return true;
            }
        }
    }
    return false;
}

// Composites the selection style over the premultiplied cell color: fillColor over a selected
// cell, unselectedFillColor over the others, and the outline over both. Leaves color as it is
// while nothing is selected.
vec4 applySelectionStyle(vec4 color, bool selected, bool outlined) {
    if (ubuf.hasSelection == 0) {
        return color;
    }
    vec4 fill = premultiplied(selected ? ubuf.selectionFillColor : ubuf.unselectedFillColor);
    color = fill + color * (1.0 - fill.a);
    if (outlined) {
        vec4 border = premultiplied(ubuf.selectionBorderColor);
        color = border + color * (1.0 - border.a);
    }
    return color;
}

void main()
{
    int cellIndex = cellIndexAt(fractionalCellAt(v_position, v_cell));
    if (cellIndex < 0) {
        discard;
    }

    int storedIndex = storedCellIndex(cellIndex);
    bool splitValues = ubuf.splitValues != 0;
    uint highBits = fetchFloatBits(splitValues ? 2 * storedIndex : storedIndex);
    bool mappable = isFiniteBits(highBits);
    float t = 0.0;
    if (mappable) {
        vec2 value = vec2(uintBitsToFloat(highBits), splitValues ? fetchFloat(2 * storedIndex + 1) : 0.0);
        if (ubuf.valueLogScale > 0.5) {
            mappable = splitPrecisionLogPosition(value, ubuf.valueMin, ubuf.valueMax, ubuf.splitPrecisionOne, t);
        } else {
            t = splitPrecisionPosition(value, ubuf.valueMin, ubuf.valueMax, ubuf.splitPrecisionOne);
        }
    }

    bool selected = ubuf.hasSelection != 0 && cellIsSelected(cellIndex);
    // Unmappable cells, then mapped ones; values past the range or a threshold take the under and over colors or the ramp.
    vec4 color;
    if (!mappable) {
        // Unmappable cells stay transparent while the colormap has no invalid color.
        if (extremeColorIsSet(ubuf.invalidColor)) {
            color = ubuf.invalidColor;
        } else if (selected || (ubuf.hasSelection != 0 && ubuf.unselectedFillColor.a > 0.0)) {
            // The selection style still covers the cell.
            color = vec4(0.0);
        } else {
            discard;
        }
    } else {
        // An explicit level: implicit derivatives are undefined after the discards above.
        vec4 rampColor = textureLod(colorMapSampler, vec2(clamp(t, 0.0, 1.0), 0.5), 0.0);
        color = colormapPositionColor(t, rampColor);
    }
    bool outlined = selected && onSelectionOutline(cellIndex);
    fragColor = applySelectionStyle(premultiplied(color), selected, outlined) * ubuf.opacity;
}
