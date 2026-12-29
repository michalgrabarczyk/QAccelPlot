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

    width: 1000
    height: 720
    visible: true
    title: "QAccelPlot Tick Formats"
    color: colorPalette.window
    Material.theme: Material.Dark
    Material.accent: colorPalette.materialAccent
    Material.foreground: colorPalette.text

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        ExampleHeader {
            title: "Tick formats"
            subtitle: "Numeric coordinates labeled as dates and times, powers of ten, or named categories, and a grid that stays still on live data."
            interactions: [
                "Choose a <b>Label format</b> on <b>Date and time</b>",
                "Choose a <b>Tick placement</b> on <b>Date and time</b> or <b>Logarithmic</b>",
                "Toggle <b>Logarithmic axis</b> on <b>Logarithmic</b> to compare it with a linear scale"
            ]
        }

        ExamplePages {
            tabs: [
                { name: "dateTime", title: "Date and time" },
                { name: "logarithmic", title: "Logarithmic" },
                { name: "categories", title: "Categories" },
                { name: "fixedGrid", title: "Fixed grid" }
            ]

            DateTimePage {
                colorPalette: window.colorPalette
            }
            LogScalePage {
                colorPalette: window.colorPalette
            }
            CategoryPage {
                colorPalette: window.colorPalette
            }
            FixedGridPage {
                colorPalette: window.colorPalette
            }
        }
    }
}
