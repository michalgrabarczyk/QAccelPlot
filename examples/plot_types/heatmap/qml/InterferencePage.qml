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

    // Shared by the heatmap and the histogram. The histogram's amplitude axis sets its range, so
    // panning or zooming that axis recolors both.
    readonly property QAccelPlot.Colormap colormap: QAccelPlot.Colormap {
        preset: root.preset
        reversed: root.reversed
        min: histogram.yAxis.viewportMin
        max: histogram.yAxis.viewportMax
    }

    spacing: 6

    RowLayout {
        Layout.fillWidth: true
        Layout.fillHeight: true
        spacing: 6

        QAccelPlot.Plot {
            id: wavePlot
            Layout.fillWidth: true
            Layout.fillHeight: true
            border.color: colorPalette.plotBorder
            border.width: 2
            legendVisible: false

            xAxis: ExampleAxis {
                viewportMin: -10
                viewportMax: 10
                label.text: "x (m)"
            }

            yAxis: ExampleAxis {
                viewportMin: -7.5
                viewportMax: 7.5
                label.text: "y (m)"
            }

            // Filled from C++ with setValuesF(), 400 columns by 300 rows.
            QAccelPlot.HeatmapSeries {
                id: interference
                objectName: "interferenceHeatmap"
                name: "Amplitude"
                xAxis: wavePlot.xAxis
                yAxis: wavePlot.yAxis
                xMin: -10
                xMax: 10
                yMin: -7.5
                yMax: 7.5
                colormap: root.colormap
            }

            // Click, Ctrl+click, and Shift+drag select cells; the others are dimmed while any is selected.
            QAccelPlot.HeatmapCellSelection {
                id: selection
                series: interference
                unselectedFillColor: Qt.rgba(0, 0, 0, 0.4)
            }

            // Reports the cell under the pointer: its center and its value.
            QAccelPlot.PlotInspector {
                plot: wavePlot

                QAccelPlot.InspectionTooltip {}
            }
        }

        // Counts the cells in view of the heatmap, recounted from C++ as it pans and zooms.
        AmplitudeHistogram {
            id: histogram
            Layout.preferredWidth: 240
            Layout.fillHeight: true
            colorPalette: root.colorPalette
            colormap: root.colormap
        }
    }

    // Reads out the selection: the one selected cell, or the mean of several.
    Label {
        Layout.alignment: Qt.AlignHCenter
        color: root.colorPalette.textSecondary
        text: {
            const cells = selection.selectedCells;
            if (cells.length === 0)
                return "No cells selected";
            if (cells.length === 1) {
                const cell = cells[0];
                const value = interference.valueAt(cell.row, cell.column);
                return `Row ${cell.row}, column ${cell.column}: amplitude ${value.toFixed(2)}`;
            }
            let sum = 0;
            for (const cell of cells)
                sum += interference.valueAt(cell.row, cell.column);
            return `${cells.length} cells selected, mean amplitude ${(sum / cells.length).toFixed(2)}`;
        }
    }
}
