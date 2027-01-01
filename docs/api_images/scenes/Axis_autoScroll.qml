//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "xAxis.autoScroll.span unset"
        xAxis.viewportMax: 4
    }
    Sample {
        caption: "xAxis.autoScroll.span: 4"
        xAxis.viewportMax: 4
        xAxis.autoScroll.span: 4
    }
}
