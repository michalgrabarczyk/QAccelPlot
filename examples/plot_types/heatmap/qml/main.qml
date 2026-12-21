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
    id: window

    readonly property QtObject colorPalette: QAccelPlot.Colors.dark
    readonly property var presets: [
        { name: "Viridis", preset: QAccelPlot.Colormap.Viridis },
        { name: "Plasma", preset: QAccelPlot.Colormap.Plasma },
        { name: "Inferno", preset: QAccelPlot.Colormap.Inferno },
        { name: "Magma", preset: QAccelPlot.Colormap.Magma },
        { name: "Grayscale", preset: QAccelPlot.Colormap.Grayscale },
        { name: "Rainbow", preset: QAccelPlot.Colormap.Rainbow }
    ]

    width: 1200
    height: 800
    visible: true
    title: "Heatmap Example"
    color: colorPalette.window
    Material.theme: Material.Dark
    Material.accent: colorPalette.materialAccent
    Material.foreground: colorPalette.text

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 6

        ExampleHeader {
            title: "Heatmap"
            subtitle: "HeatmapSeries colors a grid of values: two-wave interference, a frequency sweep in log-spaced rows, and a microscope scan with square pixels."
            interactions: [
                "Hover a cell to read its value; on <b>Interference</b>, click, <b>Ctrl</b>+click, or <b>Shift</b>+drag to select cells",
                "Drag or wheel the color bar or the histogram to change the color range",
                "Switch to <b>Log-spaced bins</b> for rows of equal frequency ratio on a log axis",
                "Pan or zoom on <b>Microscope</b>, or check <b>Mark extremes</b> to color clipped pixels"
            ]

            Label {
                text: "Colormap"
                color: colorPalette.text
            }
            ComboBox {
                id: presetBox
                model: window.presets.map(entry => entry.name)
                Layout.preferredWidth: 140
                Material.background: colorPalette.plotArea
            }
            CheckBox {
                id: reversedBox
                text: "Reversed"
            }
            CheckBox {
                id: extremesBox
                text: "Mark extremes"
                visible: pages.currentName === "microscope"
                ToolTip.visible: hovered
                ToolTip.text: "Color heights below the detector floor blue and saturated heights red"
            }
        }

        ExamplePages {
            id: pages
            tabs: [
                { name: "interference", title: "Interference" },
                { name: "logBins", title: "Log-spaced bins" },
                { name: "microscope", title: "Microscope" }
            ]

            InterferencePage {
                colorPalette: window.colorPalette
                preset: window.presets[presetBox.currentIndex].preset
                reversed: reversedBox.checked
            }
            LogBinsPage {
                colorPalette: window.colorPalette
                preset: window.presets[presetBox.currentIndex].preset
                reversed: reversedBox.checked
            }
            MicroscopePage {
                colorPalette: window.colorPalette
                preset: window.presets[presetBox.currentIndex].preset
                reversed: reversedBox.checked
                showExtremes: extremesBox.checked
            }
        }
    }
}
