//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

// Background and row of Sample items of one API image.
Rectangle {
    default property alias samples: row.data

    width: 680
    height: 220
    color: QAccelPlot.Colors.dark.window

    Row {
        id: row
        anchors.fill: parent
        anchors.margins: 10
        spacing: 16
    }
}
