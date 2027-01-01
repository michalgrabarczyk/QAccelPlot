//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

// One plot under the setting it shows. The scene's row shares its width among its samples.
// The aliases are valid, but qmllint cannot resolve the QAccelPlot types, see .qmllint.ini.
// qmllint disable unresolved-alias
Item {
    id: root

    property string caption
    property alias plot: plot
    property alias xAxis: plot.xAxis
    property alias yAxis: plot.yAxis
    // Points of the curve, as Qt.point values.
    property var points: {
        const list = [];
        for (let i = 0; i <= 200; ++i) {
            const x = i / 20;
            list.push(Qt.point(x, 50 + 45 * Math.exp(-x / 4) * Math.cos(2.5 * x)));
        }
        return list;
    }

    width: (parent.width - parent.spacing * (parent.children.length - 1)) / parent.children.length
    height: parent.height

    Text {
        id: captionText
        width: parent.width
        height: root.caption ? implicitHeight + 6 : 0
        text: root.caption
        color: QAccelPlot.Colors.dark.text
        font.family: "Consolas"
        font.pixelSize: 12
        horizontalAlignment: Text.AlignHCenter
    }

    QAccelPlot.Plot {
        id: plot
        anchors.fill: parent
        anchors.topMargin: captionText.height
        legendVisible: false
        padding: 10
        grid.subGridVisible: false

        xAxis: SampleAxis {
            viewportMax: 10
        }
        yAxis: SampleAxis {
            viewportMax: 100
        }

        QAccelPlot.LineCurve {
            color: QAccelPlot.Colors.dark.seriesPrimary
            lineWidth: 2
            Component.onCompleted: setData(root.points)
        }
    }
}
