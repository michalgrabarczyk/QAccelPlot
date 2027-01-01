//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "yAxis.autoRescale: false"
        yAxis.viewportMax: 60
    }
    Sample {
        caption: "yAxis.autoRescale: true"
        yAxis.viewportMax: 60
        yAxis.autoRescale: true
    }
}
