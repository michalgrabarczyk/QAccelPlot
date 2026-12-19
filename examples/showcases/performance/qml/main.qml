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

    property bool metricsEnabled: true
    // Whether the window presents in step with the display's refresh. Set at startup from the
    // command line; DisplayController applies changes to the window.
    property bool vsync: true
    // Created from components, so resetting a page can replace its settings with a fresh object.
    property QtObject lineCurveSettings: lineCurveDefaults.createObject(window)
    property QtObject pointCloudSettings: pointCloudDefaults.createObject(window)
    property QtObject rectangleSeriesSettings: rectangleSeriesDefaults.createObject(window)
    property QtObject barSeriesSettings: barSeriesDefaults.createObject(window)
    property QtObject heatmapSeriesSettings: heatmapSeriesDefaults.createObject(window)
    // The latest metric snapshot, set once per second by FrameMetricsReporter; empty before the
    // first one and in screenshot mode.
    property var metrics: ({})
    // Number of intervals the frame strip shows; set at startup to FrameMetricsRecorder::kStripLength.
    required property int stripLength
    // The refresh rate of the window's screen, set by FrameMetricsReporter.
    property real refreshRateHz: 60
    // Set while the visible page waits for data generated for its current settings.
    property bool loading: true
    readonly property string activePage: pages.currentName
    readonly property QtObject activeSettings: activePage === "pointCloud" ? pointCloudSettings : activePage === "rectangleSeries" ? rectangleSeriesSettings : activePage === "barSeries" ? barSeriesSettings : activePage === "heatmapSeries" ? heatmapSeriesSettings : lineCurveSettings
    readonly property int activeCount: activeSettings.count
    readonly property QtObject colorPalette: QAccelPlot.Colors.dark

    function resetActiveSettings() {
        const previous = activeSettings;
        if (activePage === "pointCloud") {
            pointCloudSettings = pointCloudDefaults.createObject(window);
        } else if (activePage === "rectangleSeries") {
            rectangleSeriesSettings = rectangleSeriesDefaults.createObject(window);
        } else if (activePage === "barSeries") {
            barSeriesSettings = barSeriesDefaults.createObject(window);
        } else if (activePage === "heatmapSeries") {
            heatmapSeriesSettings = heatmapSeriesDefaults.createObject(window);
        } else {
            lineCurveSettings = lineCurveDefaults.createObject(window);
        }
        previous.destroy();
    }

    width: 1400
    height: 900
    visible: true
    title: "QAccelPlot Performance Lab"
    color: colorPalette.window
    Material.theme: Material.Dark
    Material.accent: colorPalette.materialAccent
    Material.foreground: colorPalette.text

    Component {
        id: lineCurveDefaults

        LineCurveSettings {}
    }

    Component {
        id: pointCloudDefaults

        PointCloudSettings {}
    }

    Component {
        id: rectangleSeriesDefaults

        RectangleSeriesSettings {}
    }

    Component {
        id: barSeriesDefaults

        BarSeriesSettings {}
    }

    Component {
        id: heatmapSeriesDefaults

        HeatmapSeriesSettings {}
    }

    FrameDriver {
        running: true
        targetWindow: window
    }

    // Changing text or pressing a control adds and removes scene graph nodes, and that makes the
    // window's renderer re-upload every series. The control panel, the header, and the metrics
    // render in layers, each with a renderer of its own.
    RowLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        ControlPanel {
            Layout.preferredWidth: 300
            Layout.fillHeight: true
            layer.enabled: true
            window: window
            colorPalette: window.colorPalette
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 10

            ExampleHeader {
                layer.enabled: true
                title: window.activeCount.toLocaleString(Qt.locale("en_US"), "f", 0) + " live " + window.activeSettings.noun
                subtitle: "FPS counts frames that show new data. Vsync " + (window.vsync ? "on" : "off") + ", " + Math.round(window.refreshRateHz) + " Hz display."
            }

            MetricsPanel {
                layer.enabled: true
                Layout.fillWidth: true
                window: window
                colorPalette: window.colorPalette
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                ExamplePages {
                    id: pages
                    anchors.fill: parent
                    tabBackground: plainTabBackground
                    tabs: [
                        { name: "lineCurve", title: "LineCurve" },
                        { name: "pointCloud", title: "PointCloud" },
                        { name: "rectangleSeries", title: "RectangleSeries" },
                        { name: "barSeries", title: "BarSeries" },
                        { name: "heatmapSeries", title: "HeatmapSeries" }
                    ]

                    LineCurvePage {
                        settings: window.lineCurveSettings
                    }
                    PointCloudPage {
                        settings: window.pointCloudSettings
                    }
                    RectangleSeriesPage {
                        settings: window.rectangleSeriesSettings
                    }
                    BarSeriesPage {
                        settings: window.barSeriesSettings
                    }
                    HeatmapSeriesPage {
                        settings: window.heatmapSeriesSettings
                    }
                }

                // Covers the page while it waits for data generated for its current settings. The
                // cover is created and destroyed in a layer: hiding or showing an item, even in a
                // layer, would make the window's renderer re-upload every series.
                Item {
                    x: pages.pageArea.x
                    y: pages.pageArea.y
                    width: pages.pageArea.width
                    height: pages.pageArea.height
                    layer.enabled: true

                    Loader {
                        anchors.fill: parent
                        active: window.loading
                        sourceComponent: loadingCover
                    }
                }

                // Replaces the Material ripple, whose hover adds scene nodes, which re-uploads every
                // series, and animates them on the render thread, which without vsync draws
                // thousands of frames per second. Both colors are opaque: a transparent Rectangle
                // removes its node.
                Component {
                    id: plainTabBackground

                    Rectangle {
                        readonly property Item button: parent

                        implicitHeight: button.Material.touchTarget
                        color: button.hovered || button.down ? Qt.tint(button.Material.backgroundColor, button.Material.rippleColor) : button.Material.backgroundColor
                    }
                }

                Component {
                    id: loadingCover

                    Rectangle {
                        color: Qt.rgba(window.colorPalette.window.r, window.colorPalette.window.g, window.colorPalette.window.b, 0.75)

                        Column {
                            anchors.centerIn: parent
                            spacing: 12

                            BusyIndicator {
                                anchors.horizontalCenter: parent.horizontalCenter
                            }

                            Label {
                                text: "Generating " + window.activeCount.toLocaleString(Qt.locale("en_US"), "f", 0) + " " + window.activeSettings.noun
                                color: window.colorPalette.textSecondary
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                        }
                    }
                }
            }
        }
    }
}
