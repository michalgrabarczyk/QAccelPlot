//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Split-precision values: a double carried as vec2(high, low), split by
// QAccelPlot::Internal::splitPrecision(). A float value is vec2(value, 0.0).
// Include after math_utils.glsl.

// Returns a - b with the high and low parts subtracted separately, so differences far
// below the float spacing of the high parts survive. one must be a uniform holding 1.0.
// Multiplying the exact high-part difference by it keeps fast-math compilers from
// reassociating the sum, such as Metal when the shader compiler drops precise (Qt 6.2).
float splitPrecisionDifference(vec2 a, vec2 b, float one) {
    precise float difference = (a.x - b.x) * one + (a.y - b.y);
    return difference;
}

// Positions of values past the bounds: the side of the value range they lie on, not how far.
const float kPastMinimumPosition = -1.0;
const float kPastMaximumPosition = 2.0;

// Returns the position of value between minimum and maximum: kPastMinimumPosition when value lies
// past minimum, kPastMaximumPosition when it lies past maximum, and otherwise its position clamped
// to [0, 1], or 0 when the bounds are equal. The sides come from exact split-precision differences,
// so a value just past a bound lies past it and a value at a bound does not, whatever the rounding
// of the division. one is the uniform 1.0 of splitPrecisionDifference().
float splitPrecisionPosition(vec2 value, vec2 minimum, vec2 maximum, float one) {
    float range = splitPrecisionDifference(maximum, minimum, one);
    float fromMinimum = splitPrecisionDifference(value, minimum, one);
    float direction = range < 0.0 ? -1.0 : 1.0;
    if (fromMinimum * direction < 0.0) {
        return kPastMinimumPosition;
    }
    if (splitPrecisionDifference(value, maximum, one) * direction > 0.0) {
        return kPastMaximumPosition;
    }
    return abs(range) > 0.0 ? clamp(fromMinimum / range, 0.0, 1.0) : 0.0;
}

// Sets t to the logarithmic position of value between minimum and maximum, placing values past
// the bounds as splitPrecisionPosition() does. Uses the high parts only. Returns false, with t at
// 0, when value or a bound is at or below zero, where the logarithm is undefined.
bool splitPrecisionLogPosition(vec2 value, vec2 minimum, vec2 maximum, out float t) {
    t = 0.0;
    if (!(value.x > 0.0 && minimum.x > 0.0 && maximum.x > 0.0)) {
        return false;
    }
    float direction = maximum.x < minimum.x ? -1.0 : 1.0;
    if ((value.x - minimum.x) * direction < 0.0) {
        t = kPastMinimumPosition;
        return true;
    }
    if ((value.x - maximum.x) * direction > 0.0) {
        t = kPastMaximumPosition;
        return true;
    }
    float lo = safeLog10(minimum.x);
    float range = safeLog10(maximum.x) - lo;
    t = abs(range) > 0.0 ? clamp((safeLog10(value.x) - lo) / range, 0.0, 1.0) : 0.0;
    return true;
}
