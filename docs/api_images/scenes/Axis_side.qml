//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    height: 260

    Sample {
        xAxis.label.text: "side: Axis.Bottom"
        yAxis.label.text: "side: Axis.Left"
        xAxis.layoutSize: 50
        yAxis.layoutSize: 60
        yAxis.label.padding: 38
        plot.x2Axis: SampleAxis {
            layoutSize: 50
            viewportMax: 10
            label.text: "side: Axis.Top"
        }
        plot.y2Axis: SampleAxis {
            layoutSize: 60
            viewportMax: 100
            label.text: "side: Axis.Right"
            label.padding: 38
        }
    }
}
