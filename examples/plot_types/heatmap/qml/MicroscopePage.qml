//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QAccelPlot as QAccelPlot

ColumnLayout {
    id: root

    required property var colorPalette
    required property int preset
    required property bool reversed
    required property bool highlightClipping

    // Heights below the floor or above the saturation level count as clipped while highlightClipping is on.
    readonly property real detectorFloor: 1
    readonly property real saturationLevel: 17
    readonly property color failedColor: "magenta"
    readonly property color belowFloorColor: "blue"
    readonly property color saturatedColor: "red"

    spacing: 6

    // A swatch and a caption for a color that the color bar does not show.
    component ColorKey: RowLayout {
        property alias color: swatch.color
        property alias text: caption.text

        spacing: 6

        Rectangle {
            id: swatch
            implicitWidth: 12
            implicitHeight: 12
            border.color: root.colorPalette.plotBorder
        }
        Label {
            id: caption
            color: root.colorPalette.textSecondary
        }
    }

    QAccelPlot.Plot {
        id: scanPlot
        Layout.fillWidth: true
        Layout.fillHeight: true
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
                min: 0
                max: 20
                extremes {
                    // Highlighting clipping colors the pixels below the detector floor blue and
                    // those above the saturation level red, as the microscopy HiLo table does. The
                    // thresholds don't move the range, so the color bar still pans and zooms it.
                    underColor: root.highlightClipping ? root.belowFloorColor : undefined
                    underThreshold: root.highlightClipping ? root.detectorFloor : undefined
                    overColor: root.highlightClipping ? root.saturatedColor : undefined
                    overThreshold: root.highlightClipping ? root.saturationLevel : undefined
                    // Failed pixels are NaN: show them in magenta, not as holes in the scan.
                    invalidColor: root.failedColor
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

    RowLayout {
        spacing: 16
        Layout.alignment: Qt.AlignHCenter

        ColorKey {
            color: root.failedColor
            text: "Failed pixel (NaN): the probe lost the surface"
        }
        ColorKey {
            visible: root.highlightClipping
            color: root.belowFloorColor
            text: "Below the " + root.detectorFloor + " nm detector floor"
        }
        ColorKey {
            visible: root.highlightClipping
            color: root.saturatedColor
            text: "Saturated above " + root.saturationLevel + " nm"
        }
    }
}
