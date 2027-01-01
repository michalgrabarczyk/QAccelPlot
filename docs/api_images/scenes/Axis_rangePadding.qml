//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "yAxis.rangePadding: 0"
        yAxis.autoRescale: true
    }
    Sample {
        caption: "yAxis.rangePadding: 0.2"
        yAxis.autoRescale: true
        yAxis.rangePadding: 0.2
    }
}
