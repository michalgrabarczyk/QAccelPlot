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
    readonly property var monthNames: ["Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"]
    readonly property var regionNames: ["North", "South", "West"]
    readonly property var regionColors: [colorPalette.seriesPrimary, colorPalette.seriesSecondary, colorPalette.seriesTertiary]
    readonly property var yearNames: ["2024", "2025"]
    property int year: 0
    // Monthly revenue in thousands of dollars: per year, one list per region.
    readonly property var revenue: [[
            [62, 58, 71, 80, 86, 95, 102, 98, 88, 79, 90, 118],
            [45, 49, 55, 61, 66, 72, 75, 77, 70, 64, 69, 84],
            [30, 34, 41, 47, 58, 69, 81, 85, 72, 55, 48, 60]
        ], [
            [70, 74, 69, 92, 105, 111, 96, 120, 131, 117, 108, 142],
            [52, 47, 60, 58, 73, 80, 91, 86, 78, 83, 95, 101],
            [41, 39, 52, 66, 61, 74, 70, 93, 99, 80, 67, 76]
        ]]
    // Monthly profit in thousands of dollars, one list per year.
    readonly property var profit: [[12, 8, -4, 15, 20, -9, 5, 18, -2, 10, 25, 31], [9, 14, 6, -7, 22, 17, -11, 3, 28, 13, -5, 24]]
    readonly property bool horizontal: horizontalCheck.checked
    readonly property real groupWidth: groupWidthSlider.value
    readonly property var barTransition: [morphTransition, drawTransition, null][transitionBox.currentIndex]
    readonly property var profitBorder: profitBorderBox.model[profitBorderBox.currentIndex]
    readonly property bool valueCaps: profitBorder.caps

    width: 1200
    height: 800
    visible: true
    title: "Bar Chart Example"
    color: colorPalette.window
    Material.theme: Material.Dark
    Material.accent: colorPalette.materialAccent
    Material.foreground: colorPalette.text

    // Value caps pair a translucent fill with an opaque cap in the same color.
    function capFill(color) {
        return valueCaps ? Qt.rgba(color.r, color.g, color.b, 0.35) : color;
    }

    // The category of a profit bar tells whether it meets the target.
    function profitCategory(value) {
        return value >= targetSlider.value ? "Meets target" : "Below target";
    }

    function updateProfitBars() {
        profitBars.setData(profit[year].map((value, month) => ({
                        position: month,
                        value: value,
                        category: profitCategory(value)
                    })));
    }

    onYearChanged: updateProfitBars()

    QAccelPlot.MorphTransition {
        id: morphTransition
        duration: 600
        easing.type: Easing.InOutCubic
    }

    QAccelPlot.DrawTransition {
        id: drawTransition
        duration: 600
    }

    QAccelPlot.TextTickLabelFormatter {
        id: monthLabels
        labels: window.monthNames
    }

    QAccelPlot.NumericTickLabelFormatter {
        id: revenueLabels
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 6

        ExampleHeader {
            title: "Bar chart"
            subtitle: "Grouped revenue bars, and profit bars colored and capped against a target."
            interactions: [
                "Click <b>Show 2025</b> to animate the bars to the other year with the chosen transition",
                "Hover a profit bar to read it",
                "Drag <b>Profit target</b> to recolor the profit bars against it",
                "Pick a <b>Profit border</b>, check <b>Horizontal</b> or <b>Outlines</b>, or drag <b>Group width</b>"
            ]
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Button {
                text: "Show " + window.yearNames[1 - window.year]
                Material.background: colorPalette.plotArea
                onClicked: window.year = 1 - window.year
            }

            ComboBox {
                id: transitionBox
                model: ["Morph", "Draw", "No transition"]
                Layout.preferredWidth: 150
                Material.background: colorPalette.plotArea
            }

            CheckBox {
                id: horizontalCheck
                text: "Horizontal"
            }

            CheckBox {
                id: outlineCheck
                text: "Outlines"
            }

            Label {
                text: "Profit border"
                color: colorPalette.text
            }
            ComboBox {
                id: profitBorderBox
                textRole: "text"
                model: [
                    { text: "None", edges: QAccelPlot.BarSeries.AllEdges, width: 0, caps: false },
                    { text: "Outline", edges: QAccelPlot.BarSeries.AllEdges, width: 1, caps: false },
                    { text: "Value caps", edges: QAccelPlot.BarSeries.ValueEdge, width: 3, caps: true }
                ]
                currentIndex: 2
                Layout.preferredWidth: 130
                Material.background: colorPalette.plotArea
            }

            Label {
                text: "Group width " + groupWidthSlider.value.toFixed(2)
                color: colorPalette.text
            }
            Slider {
                id: groupWidthSlider
                from: 0.3
                to: 1
                value: 0.8
                Layout.preferredWidth: 120
            }

            Label {
                id: targetLabel
                text: "Profit target " + targetSlider.value.toFixed(0) + " k$"
                color: colorPalette.text
                // Sized for the widest value, so the slider doesn't move as the digit count changes.
                Layout.preferredWidth: widestTargetText.advanceWidth

                TextMetrics {
                    id: widestTargetText
                    font: targetLabel.font
                    text: "Profit target " + targetSlider.from.toFixed(0) + " k$"
                }
            }
            Slider {
                id: targetSlider
                from: -10
                to: 20
                stepSize: 1
                value: 0
                Layout.preferredWidth: 120
                // The bars keep their values, so only their categories are replaced.
                onValueChanged: profitBars.setDataPointCategories(window.profit[window.year].map(window.profitCategory))
            }
        }

        QAccelPlot.Plot {
            id: revenuePlot
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: 3
            border.color: colorPalette.plotBorder
            border.width: 2
            grid.subGridVisible: false

            // The month axis is X for vertical bars and Y for horizontal ones.
            xAxis: ExampleAxis {
                viewportMin: window.horizontal ? 0 : -0.5
                viewportMax: window.horizontal ? 160 : 11.5
                label.text: window.horizontal ? "Revenue (k$)" : "Month"
                ticker.tickCount: window.horizontal ? 9 : 12
                ticker.subtickCount: window.horizontal ? 4 : 0
                ticker.tickLabelFormatter: window.horizontal ? revenueLabels : monthLabels
            }

            yAxis: ExampleAxis {
                viewportMin: window.horizontal ? -0.5 : 0
                viewportMax: window.horizontal ? 11.5 : 160
                layoutSize: 70
                label.text: window.horizontal ? "Month" : "Revenue (k$)"
                label.padding: 50
                ticker.tickCount: window.horizontal ? 12 : 9
                ticker.subtickCount: window.horizontal ? 0 : 4
                ticker.tickLabelFormatter: window.horizontal ? monthLabels : revenueLabels
            }

            Repeater {
                model: window.regionNames

                QAccelPlot.BarSeries {
                    id: regionBars

                    required property int index
                    required property string modelData

                    name: modelData
                    updateTransition: window.barTransition
                    xAxis: revenuePlot.xAxis
                    yAxis: revenuePlot.yAxis
                    orientation: window.horizontal ? Qt.Horizontal : Qt.Vertical
                    color: window.regionColors[index]
                    barWidth: window.groupWidth / window.regionNames.length
                    barOffset: (index - (window.regionNames.length - 1) / 2) * barWidth
                    border.width: outlineCheck.checked ? 1 : 0
                    border.color: colorPalette.plotArea

                    Component.onCompleted: setData(window.revenue[window.year][index])

                    Connections {
                        target: window

                        function onYearChanged() {
                            regionBars.setData(window.revenue[window.year][regionBars.index]);
                        }
                    }
                }
            }
        }

        QAccelPlot.Plot {
            id: profitPlot
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: 2
            border.color: colorPalette.plotBorder
            border.width: 2
            legendVisible: false
            grid.subGridVisible: false

            xAxis: ExampleAxis {
                viewportMin: -0.5
                viewportMax: 11.5
                label.text: "Month"
                ticker.tickCount: 12
                ticker.subtickCount: 0
                ticker.tickLabelFormatter: QAccelPlot.TextTickLabelFormatter {
                    labels: window.monthNames
                }
            }

            yAxis: ExampleAxis {
                viewportMin: -15
                viewportMax: 35
                layoutSize: 70
                label.text: "Profit (k$)"
                label.padding: 50
            }

            QAccelPlot.BarSeries {
                id: profitBars
                objectName: "profitBars"
                xAxis: profitPlot.xAxis
                yAxis: profitPlot.yAxis
                baselineValue: targetSlider.value
                categories: [
                    QAccelPlot.Category {
                        value: 0
                        name: "Meets target"
                        color: window.capFill(colorPalette.statusGood)
                        borderColor: window.valueCaps ? colorPalette.statusGood : undefined
                    },
                    QAccelPlot.Category {
                        value: 1
                        name: "Below target"
                        color: window.capFill(colorPalette.statusError)
                        borderColor: window.valueCaps ? colorPalette.statusError : undefined
                    }
                ]
                updateTransition: window.barTransition
                hoverColor: colorPalette.text
                border.width: window.profitBorder.width
                // The caps sit on the value end, so they flip ends for bars below the target.
                border.edges: window.profitBorder.edges
                border.color: colorPalette.plotArea

                Component.onCompleted: window.updateProfitBars()
            }

            HoverHandler {
                id: profitHover
            }

            Rectangle {
                id: tooltip

                readonly property var hovered: profitBars.hoveredIndex >= 0 ? profitBars.barAt(profitBars.hoveredIndex) : null

                visible: hovered !== null
                x: Math.max(profitPlot.plotRect.left + 4, Math.min(profitHover.point.position.x + 14, profitPlot.plotRect.right - width - 4))
                y: Math.max(profitPlot.plotRect.top + 4, Math.min(profitHover.point.position.y - height - 10, profitPlot.plotRect.bottom - height - 4))
                z: 2
                width: tooltipText.implicitWidth + 12
                height: tooltipText.implicitHeight + 8
                radius: 3
                color: colorPalette.tooltipBackground

                Text {
                    id: tooltipText
                    anchors.centerIn: parent
                    color: colorPalette.tooltipText
                    font.pixelSize: 11
                    text: {
                        const bar = tooltip.hovered;
                        if (!bar) {
                            return "";
                        }
                        const difference = bar.value - profitBars.baselineValue;
                        return window.monthNames[bar.position] + ": " + bar.value + " k$ (" + (difference >= 0 ? "+" : "") + difference + " vs. target)";
                    }
                }
            }
        }
    }
}
