//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Dash test shared by the line fragment shaders. `pattern` holds `size` alternating dash and gap
// lengths in pixels, matching QAccelPlot::DashParameters. Like SVG stroke-dasharray, an odd-length
// pattern repeats once more to make it even, so `period` spans both repeats.

// Returns true when `arcLength` pixels along the line, shifted by `offset`, falls in a gap.
bool inDashGap(float arcLength, float offset, float period, int size, vec4 pattern[2]) {
    if (size <= 0 || period <= 0.0) {
        return false;
    }
    float t = mod(arcLength + offset, period);
    int count = size % 2 == 1 ? size * 2 : size;
    float cursor = 0.0;
    for (int i = 0; i < count; ++i) {
        int index = i % size;
        cursor += pattern[index / 4][index % 4];
        if (t < cursor) {
            return i % 2 == 1;
        }
    }
    return false;
}
