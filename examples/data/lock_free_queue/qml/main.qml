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
    id: root

    readonly property QtObject colorPalette: QAccelPlot.Colors.dark
    // Set from C++.
    property int refusedCount: 0

    // Keeps the UI thread busy, as a slow operation in an application would.
    function blockUi(milliseconds) {
        const end = Date.now() + milliseconds;
        while (Date.now() < end) {
        }
    }

    width: 900
    height: 600
    visible: true
    title: "QAccelPlot Lock-Free Queue"
    color: colorPalette.window
    Material.theme: Material.Dark
    Material.accent: colorPalette.materialAccent
    Material.foreground: colorPalette.text

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        ExampleHeader {
            title: "Lock-free queue"
            subtitle: "A simulated device callback pushes samples into a LockFreeQueue, which a LineCurve reads every frame."
            interactions: [
                "Click <b>Block UI for 1 s</b> to overflow the queue, which holds half a second; a straight line crosses the lost samples",
                "Drag the plot to stop scrolling and look back up to 30 seconds",
                "Double-click the plot to follow the newest data again"
            ]

            Label {
                text: "Refused samples: " + root.refusedCount
                color: root.colorPalette.textSecondary
            }

            Button {
                text: "Block UI for 1 s"
                Material.background: root.colorPalette.control
                onClicked: root.blockUi(1000)
            }
        }

        QAccelPlot.Plot {
            id: plot
            Layout.fillWidth: true
            Layout.fillHeight: true
            legendVisible: false
            grid.subGridVisible: false

            xAxis: ExampleAxis {
                autoScroll.span: 2
                label.text: "Time (s)"
            }

            yAxis: ExampleAxis {
                viewportMin: -1
                viewportMax: 1
                label.text: "Amplitude"
                label.padding: 40
                layoutSize: 60
            }

            QAccelPlot.LineCurve {
                objectName: "signalCurve"
                xAxis: plot.xAxis
                yAxis: plot.yAxis
                // The newest 30 seconds at 4096 samples per second. Older samples are dropped.
                capacity: 122880
                color: root.colorPalette.seriesTertiary
                lineWidth: 1.5
            }
        }
    }
}
