//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "baselinePadding: 0"
    }
    Sample {
        caption: "baselinePadding: 16"
        xAxis.baselinePadding: 16
        yAxis.baselinePadding: 16
        xAxis.layoutSize: 44
        yAxis.layoutSize: 56
    }
}
