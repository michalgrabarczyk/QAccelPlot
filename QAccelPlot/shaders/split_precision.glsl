//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Split-precision values: a double carried as vec2(high, low), split by
// QAccelPlot::Internal::splitPrecision(). A float value is vec2(value, 0.0).

// Returns a - b with the high and low parts subtracted separately, so differences far
// below the float spacing of the high parts survive. precise stops compilers from
// reassociating the sum.
float splitPrecisionDifference(vec2 a, vec2 b) {
    precise float difference = (a.x - b.x) + (a.y - b.y);
    return difference;
}

// Returns the position of value between minimum and maximum, clamped to [0, 1], or 0
// when the bounds are equal.
float splitPrecisionPosition(vec2 value, vec2 minimum, vec2 maximum) {
    float range = splitPrecisionDifference(maximum, minimum);
    return abs(range) > 0.0 ? clamp(splitPrecisionDifference(value, minimum) / range, 0.0, 1.0) : 0.0;
}
