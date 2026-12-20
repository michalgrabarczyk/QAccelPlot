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

// Sets position to kUnderPosition or kOverPosition and returns true when value takes underColor or
// overColor, as colormapExtremePosition() decides from exact split-precision differences to the
// bounds and the thresholds, so a value just past one lies past it. one is the uniform 1.0 of
// splitPrecisionDifference().
bool splitPrecisionExtremePosition(vec2 value, vec2 minimum, vec2 maximum, float one, out float position) {
    return colormapExtremePosition(splitPrecisionDifference(value, minimum, one),
                                   splitPrecisionDifference(value, maximum, one),
                                   splitPrecisionDifference(maximum, minimum, one),
                                   splitPrecisionDifference(value, ubuf.underThreshold.xy, one),
                                   splitPrecisionDifference(value, ubuf.overThreshold.xy, one), position);
}

// Returns the position of value between minimum and maximum: kUnderPosition or kOverPosition as
// splitPrecisionExtremePosition() gives it, otherwise its ramp position from split-precision
// differences.
float splitPrecisionPosition(vec2 value, vec2 minimum, vec2 maximum, float one) {
    float position;
    if (splitPrecisionExtremePosition(value, minimum, maximum, one, position)) {
        return position;
    }
    return colormapRampPosition(splitPrecisionDifference(value, minimum, one), splitPrecisionDifference(maximum, minimum, one));
}

// Sets t to the logarithmic position of value between minimum and maximum: kUnderPosition or
// kOverPosition as splitPrecisionExtremePosition() gives it, otherwise its ramp position from the
// high parts only. Returns false, with t at 0, when value or a bound is at or below zero, where the
// logarithm is undefined.
bool splitPrecisionLogPosition(vec2 value, vec2 minimum, vec2 maximum, float one, out float t) {
    t = 0.0;
    if (!(value.x > 0.0 && minimum.x > 0.0 && maximum.x > 0.0)) {
        return false;
    }
    if (splitPrecisionExtremePosition(value, minimum, maximum, one, t)) {
        return true;
    }
    float lo = safeLog10(minimum.x);
    t = colormapRampPosition(safeLog10(value.x) - lo, safeLog10(maximum.x) - lo);
    return true;
}
