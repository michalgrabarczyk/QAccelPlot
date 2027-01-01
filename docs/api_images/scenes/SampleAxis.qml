//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.Axis {
    layoutSize: orientation === Qt.Horizontal ? 28 : 40
    ticker.subtickCount: 1
    ticker.tickLabelFont.pixelSize: 11
    ticker.tickLabelColor: QAccelPlot.Colors.dark.axisTickLabel
    label.font.pixelSize: 12
    label.color: QAccelPlot.Colors.dark.axisLabel
}
