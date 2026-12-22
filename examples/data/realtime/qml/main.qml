//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import QAccelPlot as QAccelPlot
Window {
    readonly property QtObject colorPalette: QAccelPlot.Colors.dark

    width: 900
    height: 600
    visible: true
    title: "QAccelPlot Realtime"
    color: colorPalette.window
    Material.theme: Material.Dark
    Material.accent: colorPalette.materialAccent
    Material.foreground: colorPalette.text

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        ExampleHeader {
            title: "Realtime vibration sensor"
            subtitle: "New data points are appended to a LineCurve every frame, and its time axis scrolls with the newest 20 seconds."
            interactions: [
                "Drag the plot or click <b>Pause</b> to stop scrolling and look back up to 5 minutes",
                "Double-click the plot or click <b>Resume</b> to follow the newest data again"
            ]

            Button {
                text: plot.xAxis.autoScroll.paused ? "Resume" : "Pause"
                Material.background: colorPalette.control
                onClicked: plot.xAxis.autoScroll.paused = !plot.xAxis.autoScroll.paused
            }
        }

        QAccelPlot.Plot {
            id: plot
            Layout.fillWidth: true
            Layout.fillHeight: true
            legendVisible: false
            grid.subGridVisible: false

            xAxis: ExampleAxis {
                autoScroll.span: 20
                label.text: "Time (s)"
                ticker.tickCount: 6
            }

            yAxis: ExampleAxis {
                viewportMin: -2.5
                viewportMax: 2.5
                label.text: "Acceleration (g)"
                label.padding: 40
                layoutSize: 60
            }

            QAccelPlot.LineCurve {
                objectName: "vibrationCurve"
                xAxis: plot.xAxis
                yAxis: plot.yAxis
                // The newest 5 minutes at 200 data points per second. Older data points are dropped.
                capacity: 60000
                color: colorPalette.seriesTertiary
                lineWidth: 2.5
                antialiasingFeather: 1.25
            }
        }
    }
}
