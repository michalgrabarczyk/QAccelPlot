//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "Default"
    }
    Sample {
        caption: 'baselineColor: "orange"'
        xAxis.baselineColor: "orange"
        yAxis.baselineColor: "orange"
    }
}
