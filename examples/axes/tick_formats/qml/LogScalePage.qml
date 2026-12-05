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
    property bool logarithmic: true
    property int placementIndex: 0
    readonly property var placements: [QAccelPlot.TickPlacement.RoundValues, QAccelPlot.TickPlacement.Bounds,
        QAccelPlot.TickPlacement.RoundValuesAndBounds]

    function responseAt(frequency) {
        const logFrequency = Math.log(frequency) / Math.LN10;
        const bassLift = 2.2 * Math.exp(-Math.pow((logFrequency - Math.log(110) / Math.LN10) / 0.23, 2));
        const cabinetNotch = 4.8 * Math.exp(-Math.pow((logFrequency - Math.log(3200) / Math.LN10) / 0.13, 2));
        const highFrequencyRollOff = 10 * Math.log(1 + Math.pow(frequency / 15000, 4)) / Math.LN10;
        return -1.2 + bassLift - cabinetNotch - highFrequencyRollOff;
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Label {
                text: "A logarithmic frequency axis gives each audio decade equal space. Toggle it to see why a linear scale hides low-frequency detail."
                color: root.colorPalette.textSecondary
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }

            Switch {
                text: "Logarithmic axis"
                checked: root.logarithmic
                onToggled: root.logarithmic = checked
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
                viewportMin: 20
                viewportMax: 20000
                logScale: root.logarithmic
                label.text: "Frequency (Hz)"
                ticker.tickPlacement: root.placements[root.placementIndex]
            }

            yAxis: ExampleAxis {
                viewportMin: -18
                viewportMax: 3
                label.text: "Relative level (dB)"
                label.padding: 40
                layoutSize: 60
            }

            QAccelPlot.LineCurve {
                xAxis: plot.xAxis
                yAxis: plot.yAxis
                color: root.colorPalette.seriesTertiary
                lineWidth: 3

                Component.onCompleted: {
                    const points = [];
                    for (let sample = 0; sample <= 180; ++sample) {
                        const frequency = 20 * Math.pow(1000, sample / 180);
                        points.push(Qt.point(frequency, root.responseAt(frequency)));
                    }
                    setData(points);
                }
            }
        }
    }
}
