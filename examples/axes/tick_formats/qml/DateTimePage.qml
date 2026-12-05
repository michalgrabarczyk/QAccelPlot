//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import QAccelPlot as QAccelPlot
Item {
    id: root
    required property var colorPalette
    property int formatIndex: 0
    readonly property var formats: ["hh:mm:ss", "mm:ss", "hh:mm:ss.zzz"]
    property int placementIndex: 0
    readonly property var placements: [QAccelPlot.TickPlacement.RoundValues, QAccelPlot.TickPlacement.Bounds,
        QAccelPlot.TickPlacement.RoundValuesAndBounds]
    readonly property real traceStart: new Date(2026, 8, 10, 9, 30, 0, 0).getTime()
    readonly property real traceEnd: traceStart + 60000

    function responseTimeAt(seconds) {
        const backgroundVariation = 5 * Math.sin(seconds * 0.42) + 2.5 * Math.sin(seconds * 1.7);
        const cacheMissBurst = 48 * Math.exp(-Math.pow((seconds - 18) / 2.2, 2));
        const deploymentBurst = 34 * Math.exp(-Math.pow((seconds - 44) / 3.1, 2));
        return 34 + backgroundVariation + cacheMissBurst + deploymentBurst;
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Label {
                text: "Raw X values are milliseconds since the Unix epoch. DateTimeTickLabelFormatter turns them into readable clock labels."
                color: root.colorPalette.textSecondary
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }

            Label {
                text: "Label format"
                color: root.colorPalette.text
            }
            ComboBox {
                model: ["Hours, minutes, seconds", "Minutes and seconds", "With milliseconds"]
                currentIndex: root.formatIndex
                Layout.preferredWidth: 190
                Material.background: root.colorPalette.plotArea
                onActivated: root.formatIndex = currentIndex
            }

            Label {
                text: "Tick placement"
                color: root.colorPalette.text
            }
            ComboBox {
                model: ["Round values", "Bounds", "Round values and bounds"]
                currentIndex: root.placementIndex
                Layout.preferredWidth: 200
                Material.background: root.colorPalette.plotArea
                onActivated: root.placementIndex = currentIndex
            }
        }

        QAccelPlot.Plot {
            id: plot
            Layout.fillWidth: true
            Layout.fillHeight: true
            legendVisible: false
            grid.subGridVisible: false

            xAxis: ExampleAxis {
                viewportMin: root.traceStart
                viewportMax: root.traceEnd
                label.text: "Trace time"
                ticker.tickCount: 6
                ticker.tickPlacement: root.placements[root.placementIndex]
                ticker.tickLabelFormatter: QAccelPlot.DateTimeTickLabelFormatter {
                    dateTimeFormat: root.formats[root.formatIndex]
                }
            }

            yAxis: ExampleAxis {
                viewportMin: 20
                viewportMax: 95
                label.text: "Response time (ms)"
                ticker.tickPlacement: root.placements[root.placementIndex]
                label.padding: 40
                layoutSize: 60
            }

            QAccelPlot.LineCurve {
                xAxis: plot.xAxis
                yAxis: plot.yAxis
                color: root.colorPalette.seriesPrimary
                lineWidth: 3

                Component.onCompleted: {
                    const points = [];
                    for (let sample = 0; sample <= 120; ++sample) {
                        const seconds = sample * 0.5;
                        points.push(Qt.point(root.traceStart + seconds * 1000, root.responseTimeAt(seconds)));
                    }
                    setData(points);
                }
            }
        }
    }
}
