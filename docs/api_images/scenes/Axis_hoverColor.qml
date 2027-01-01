//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Scene {
    Sample {
        caption: "X axis not hovered"
        xAxis.label.text: "Time (s)"
        xAxis.layoutSize: 50
    }
    Sample {
        caption: "X axis hovered"
        xAxis.objectName: "hovered"
        xAxis.label.text: "Time (s)"
        xAxis.layoutSize: 50
    }
    Sample {
        caption: 'Hovered, hoverColor: "orange"'
        xAxis.objectName: "hovered"
        xAxis.hoverColor: "orange"
        xAxis.label.text: "Time (s)"
        xAxis.layoutSize: 50
    }
}
