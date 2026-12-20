//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QAccelPlot as QAccelPlot

Item {
    id: root

    required property var colorPalette
    required property int preset
    required property bool reversed
    required property bool highlightClipping

    QAccelPlot.Plot {
        id: scanPlot
        anchors.fill: parent
        border.color: colorPalette.plotBorder
        border.width: 2
        legendVisible: false

        xAxis: ExampleAxis {
            viewportMin: 0
            viewportMax: 4
            limits.lowerBound: scan.xMin
            limits.upperBound: scan.xMax
            // Zooming in stops at 8 pixels of the scan.
            limits.minSpan: scan.columns > 0 ? 8 * (scan.xMax - scan.xMin) / scan.columns : undefined
            label.text: "x (µm)"
        }

        // A micrometer is as long on y as on x, so pixels stay square and particles round.
        yAxis: ExampleAxis {
            viewportMin: 0
            viewportMax: 2
            aspectAxis: scanPlot.xAxis
            limits.lowerBound: scan.yMin
            limits.upperBound: scan.yMax
            limits.minSpan: scan.rows > 0 ? 8 * (scan.yMax - scan.yMin) / scan.rows : undefined
            label.text: "y (µm)"
        }

        // Filled from C++ with setValuesF(): a 4 x 2 µm scan, 512 columns by 256 rows.
        QAccelPlot.HeatmapSeries {
            id: scan
            objectName: "microscopeHeatmap"
            name: "Height (nm)"
            xAxis: scanPlot.xAxis
            yAxis: scanPlot.yAxis
            xMin: 0
            xMax: 4
            yMin: 0
            yMax: 2
            colormap: QAccelPlot.Colormap {
                preset: root.preset
                reversed: root.reversed
                // Highlighting clipping fixes the range at the detector floor and saturation level
                // and colors the pixels past them blue and red, as the microscopy HiLo table does.
                min: root.highlightClipping ? 1 : 0
                max: root.highlightClipping ? 17 : 20
                extremes {
                    under: root.highlightClipping ? "blue" : undefined
                    over: root.highlightClipping ? "red" : undefined
                    // Failed pixels are NaN: show them in magenta, not as holes in the scan.
                    invalid: "magenta"
                }
            }
        }

        HeatmapColorBar {
            id: colorBar
            colorPalette: root.colorPalette
            plot: scanPlot
            heatmap: scan
            barLabel: "Height (nm)"
        }

        // Reports the pixel under the pointer: its center and its height.
        QAccelPlot.PlotInspector {
            plot: scanPlot
            enabled: !colorBar.barHovered

            QAccelPlot.InspectionTooltip {}
        }
    }
}
