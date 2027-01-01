//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "baselineWidth: 2"
    }
    Sample {
        caption: "baselineWidth: 6"
        xAxis.baselineWidth: 6
        yAxis.baselineWidth: 6
    }
}
