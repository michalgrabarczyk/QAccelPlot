//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Split-precision values: a double carried as vec2(high, low), split by
// QAccelPlot::Internal::splitPrecision(). A float value is vec2(value, 0.0).
// Include after math_utils.glsl and colormap_extremes.glsl.

// Returns a - b with the high and low parts subtracted separately, so differences far
// below the float spacing of the high parts survive. one must be a uniform holding 1.0.
// Multiplying the exact high-part difference by it keeps fast-math compilers from
// reassociating the sum, such as Metal when the shader compiler drops precise (Qt 6.2).
float splitPrecisionDifference(vec2 a, vec2 b, float one) {
    precise float difference = (a.x - b.x) * one + (a.y - b.y);
    return difference;
}

// Returns the ramp position of value between minimum and maximum, as colormapPastBound() and
// colormapRampPosition() give it. The sides come from exact split-precision differences, so a value
// just past a bound lies past it. one is the uniform 1.0 of splitPrecisionDifference().
float splitPrecisionPosition(vec2 value, vec2 minimum, vec2 maximum, float one) {
    float range = splitPrecisionDifference(maximum, minimum, one);
    float fromMinimum = splitPrecisionDifference(value, minimum, one);
    float position;
    if (colormapPastBound(fromMinimum, splitPrecisionDifference(value, maximum, one), range, position)) {
        return position;
    }
    return colormapRampPosition(fromMinimum, range);
}

// Sets t to the logarithmic ramp position of value between minimum and maximum. The sides come
// from exact split-precision differences, as in splitPrecisionPosition(); the position inside the
// range uses the high parts only. Returns false, with t at 0, when value or a bound is at or below
// zero, where the logarithm is undefined.
bool splitPrecisionLogPosition(vec2 value, vec2 minimum, vec2 maximum, float one, out float t) {
    t = 0.0;
    if (!(value.x > 0.0 && minimum.x > 0.0 && maximum.x > 0.0)) {
        return false;
    }
    float fromMinimum = splitPrecisionDifference(value, minimum, one);
    float fromMaximum = splitPrecisionDifference(value, maximum, one);
    if (colormapPastBound(fromMinimum, fromMaximum, splitPrecisionDifference(maximum, minimum, one), t)) {
        return true;
    }
    float lo = safeLog10(minimum.x);
    t = colormapRampPosition(safeLog10(value.x) - lo, safeLog10(maximum.x) - lo);
    return true;
}
