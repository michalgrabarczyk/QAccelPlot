//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    component LabeledSample: Sample {
        property int alignment

        xAxis.label.text: "Time (s)"
        xAxis.label.alignment: alignment
        xAxis.layoutSize: 50
        yAxis.label.text: "Level (%)"
        yAxis.label.alignment: alignment
        yAxis.label.padding: 38
        yAxis.layoutSize: 60
    }

    LabeledSample {
        caption: "label.alignment: Axis.Start"
        alignment: QAccelPlot.Axis.Start
    }
    LabeledSample {
        caption: "label.alignment: Axis.Center"
        alignment: QAccelPlot.Axis.Center
    }
    LabeledSample {
        caption: "label.alignment: Axis.End"
        alignment: QAccelPlot.Axis.End
    }
}
