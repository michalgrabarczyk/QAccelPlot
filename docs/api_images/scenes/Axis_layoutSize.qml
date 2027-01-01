//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "yAxis.layoutSize: 40"
    }
    Sample {
        caption: "yAxis.layoutSize: 100"
        yAxis.layoutSize: 100
    }
}
