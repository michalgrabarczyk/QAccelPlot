//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QAccelPlot as QAccelPlot
Item {
    id: root
    required property var colorPalette
    readonly property real sampleSeconds: 0.05
    readonly property real windowSeconds: 30
    property real time: 0

    // Values that divide the visible range of an axis into equal parts.
    function dividers(axis, partCount) {
        const span = axis.viewportMax - axis.viewportMin;
        const values = [];
        for (let i = 1; i < partCount; ++i) {
            values.push(axis.viewportMin + span * i / partCount);
        }
        return values;
    }

    // Advances the time by one sample: a slow swing, longer than the window, under pump ripple.
    function nextReading() {
        time += sampleSeconds;
        return Qt.point(time, 240 + 60 * Math.sin(time * 0.12) + 6 * Math.sin(time * 1.9) + 2 * Math.sin(time * 7.3));
    }

    Component.onCompleted: {
        // Start with a full window of history.
        const readings = [];
        while (time < windowSeconds) {
            readings.push(nextReading());
        }
        pressureCurve.setData(readings);
    }

    Timer {
        interval: root.sampleSeconds * 1000
        repeat: true
        running: root.visible
        onTriggered: {
            const reading = root.nextReading();
            pressureCurve.appendData(reading.x, reading.y);
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Label {
            text: "Tick and subtick values bound to the viewport bounds keep every grid line in place. Only the labels and the data move."
            color: root.colorPalette.textSecondary
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        QAccelPlot.Plot {
            id: plot
            Layout.fillWidth: true
            Layout.fillHeight: true
            legendVisible: false

            xAxis: ExampleAxis {
                id: timeAxis
                autoScroll.span: root.windowSeconds
                label.text: "Time (s)"
                ticker.tickValues: [viewportMin, viewportMax]
                ticker.subtickValues: root.dividers(timeAxis, 6)
                ticker.tickLabelFormatter.decimals: 1
            }

            yAxis: ExampleAxis {
                id: pressureAxis
                autoRescale: true
                // The next data point would undo a drag or a zoom.
                interactions: QAccelPlot.Interaction.None
                label.text: "Pressure (kPa)"
                label.padding: 40
                layoutSize: 60
                ticker.tickValues: [viewportMin, viewportMax]
                ticker.subtickValues: root.dividers(pressureAxis, 5)
                ticker.tickLabelFormatter.decimals: 1
            }

            QAccelPlot.LineCurve {
                id: pressureCurve
                xAxis: plot.xAxis
                yAxis: plot.yAxis
                color: root.colorPalette.seriesPrimary
                lineWidth: 2
                // One data point more than the window shows, so the curve reaches its left edge.
                capacity: Math.round(root.windowSeconds / root.sampleSeconds) + 1
            }
        }
    }
}
