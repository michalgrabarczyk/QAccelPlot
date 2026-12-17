//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
import QtQuick
import QtQuick.Layouts

// Three headline cards, then a compact box with the frame interval strip and four groups of
// rows. Shows the root's metrics, which FrameMetricsReporter sets once per second; a dash
// before the first report and "n/a" for a metric the snapshot leaves unset.
ColumnLayout {
    id: panel

    required property var window
    required property var colorPalette
    readonly property var metrics: window.metrics
    readonly property bool reported: metrics.fps !== undefined
    readonly property real refreshMs: 1000 / window.refreshRateHz
    // A stage is flagged only when its median exceeds the refresh period by this factor, so a
    // stage at about one refresh does not flicker between flagged and not with timing jitter.
    readonly property real bottleneckTolerance: 1.1

    // Formats value with format, or returns the placeholder for a missing value.
    function shown(value, format) {
        if (!reported) {
            return "-";
        }
        return value === undefined || value === null ? "n/a" : format(value);
    }

    function decimals(value) {
        return value < 100 ? value.toFixed(1) : value.toFixed(0);
    }

    function ms(value) {
        return shown(value, v => decimals(v) + " ms");
    }

    function percent(value) {
        return shown(value, v => Math.round(v * 100) + "%");
    }

    function rate(value, unit) {
        return shown(value, v => (v < 10 ? v.toFixed(1) : v.toFixed(0)) + unit);
    }

    function bytes(value) {
        return shown(value, v => v >= 1e9 ? decimals(v / 1e9) + " GB" : v >= 1e6 ? decimals(v / 1e6) + " MB" : v >= 1e3 ? decimals(v / 1e3) + " KB" : v + " B");
    }

    // Whether a stage's median clearly exceeds one refresh period, which makes it the bottleneck.
    function overBudget(value) {
        return reported && value !== undefined && value !== null && value > bottleneckTolerance * refreshMs;
    }

    spacing: 8

    component MetricCard: Rectangle {
        id: card

        required property string label
        required property string value
        property string unit: ""
        required property string detail
        property bool flagged: false

        // Equal shares of the row, whatever the text widths.
        Layout.fillWidth: true
        Layout.preferredWidth: 1
        Layout.preferredHeight: 70
        color: panel.colorPalette.control
        border.color: panel.colorPalette.outline
        radius: 4

        Column {
            anchors.centerIn: parent
            spacing: 2

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: card.label
                color: panel.colorPalette.textSecondary
                font.bold: true
                font.pixelSize: 11
            }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: 4

                Text {
                    id: valueText
                    text: (card.flagged ? "▲ " : "") + card.value
                    color: card.flagged ? panel.colorPalette.statusError : panel.colorPalette.text
                    font.bold: true
                    font.pixelSize: 22
                }

                Text {
                    anchors.baseline: valueText.baseline
                    text: card.unit
                    color: panel.colorPalette.textSecondary
                    font.bold: true
                    font.pixelSize: 11
                }
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: card.detail
                color: panel.colorPalette.textMuted
                font.pixelSize: 10
            }
        }
    }

    component GroupHeading: Text {
        color: panel.colorPalette.textMuted
        font.bold: true
        font.pixelSize: 10
        Layout.fillWidth: true
    }

    component MetricRow: RowLayout {
        id: row

        required property string label
        required property string value
        property bool flagged: false

        spacing: 4
        Layout.fillWidth: true

        Text {
            text: row.label
            color: panel.colorPalette.textMuted
            font.pixelSize: 11
            Layout.fillWidth: true
        }

        Text {
            text: (row.flagged ? "\u25B2 " : "") + row.value
            color: row.flagged ? panel.colorPalette.statusError : panel.colorPalette.textSecondary
            font.bold: true
            font.pixelSize: 11
        }
    }

    component KeySwatch: Row {
        id: swatch

        required property string label
        required property color swatchColor

        spacing: 4

        Rectangle {
            anchors.verticalCenter: parent.verticalCenter
            width: 8
            height: 8
            radius: 1
            color: swatch.swatchColor
        }

        Text {
            text: swatch.label
            color: panel.colorPalette.textMuted
            font.pixelSize: 10
        }
    }

    RowLayout {
        spacing: 8
        Layout.fillWidth: true

        MetricCard {
            label: "FPS"
            value: panel.shown(panel.metrics.fps, v => Math.round(v).toString())
            unit: panel.reported && panel.window.vsync ? "/ " + Math.round(panel.window.refreshRateHz) : ""
            detail: "frames with new data / s"
        }

        MetricCard {
            label: "FRAME p99"
            value: panel.shown(panel.metrics.frameP99Ms, v => panel.decimals(v))
            unit: panel.reported && panel.metrics.frameP99Ms !== undefined ? "ms" : ""
            detail: "target " + panel.refreshMs.toFixed(1) + " ms"
        }

        MetricCard {
            label: "GPU"
            value: panel.shown(panel.metrics.gpuMs, v => panel.decimals(v))
            unit: panel.reported && panel.metrics.gpuMs !== undefined && panel.metrics.gpuMs !== null ? "ms" : ""
            detail: panel.reported && (panel.metrics.gpuMs === undefined || panel.metrics.gpuMs === null) ? "needs Qt 6.6+ and the private Qt API" : "median frame time, budget " + panel.refreshMs.toFixed(1) + " ms"
            flagged: panel.overBudget(panel.metrics.gpuMs)
        }
    }

    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: box.implicitHeight + 16
        color: panel.colorPalette.control
        border.color: panel.colorPalette.outline
        radius: 4

        ColumnLayout {
            id: box

            anchors.fill: parent
            anchors.margins: 8
            spacing: 4

            RowLayout {
                spacing: 12
                Layout.fillWidth: true

                Text {
                    text: "FRAME INTERVALS \u00B7 LAST " + panel.window.stripLength
                    color: panel.colorPalette.textSecondary
                    font.bold: true
                    font.pixelSize: 10
                    Layout.fillWidth: true
                }

                KeySwatch {
                    label: "1 refresh"
                    swatchColor: panel.colorPalette.statusGood
                }

                KeySwatch {
                    label: "missed 1"
                    swatchColor: panel.colorPalette.statusWarning
                }

                KeySwatch {
                    label: "hitch"
                    swatchColor: panel.colorPalette.statusError
                }
            }

            // One bar per interval between frames with new data, scaled so six refreshes fill
            // the height, with a line at one refresh. Redrawn once per report.
            Canvas {
                id: strip

                readonly property var intervals: panel.metrics.stripMs || []
                readonly property var pacing: panel.metrics.stripPacing || []

                Layout.fillWidth: true
                Layout.preferredHeight: 46
                onIntervalsChanged: requestPaint()
                onWidthChanged: requestPaint()
                onPaint: {
                    const context = getContext("2d");
                    context.reset();
                    const top = 6 * panel.refreshMs;
                    const barWidth = width / panel.window.stripLength;
                    const colors = [panel.colorPalette.statusGood, panel.colorPalette.statusWarning, panel.colorPalette.statusError];
                    for (let index = 0; index < intervals.length; ++index) {
                        const barHeight = Math.max(1, height * Math.min(intervals[index], top) / top);
                        context.fillStyle = colors[pacing[index]];
                        context.fillRect(index * barWidth, height - barHeight, Math.max(1, barWidth - 0.6), barHeight);
                    }
                    context.fillStyle = panel.colorPalette.tick;
                    context.globalAlpha = 0.6;
                    context.fillRect(0, Math.round(height * (1 - 1 / 6)), width, 1);
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: panel.colorPalette.outline
            }

            GridLayout {
                columns: 4
                columnSpacing: 16
                rowSpacing: 0
                Layout.fillWidth: true

                ColumnLayout {
                    spacing: 0
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.alignment: Qt.AlignTop

                    GroupHeading {
                        text: "SMOOTHNESS"
                    }
                    MetricRow {
                        label: "p50"
                        value: panel.ms(panel.metrics.frameP50Ms)
                    }
                    MetricRow {
                        label: "p95"
                        value: panel.ms(panel.metrics.frameP95Ms)
                    }
                    MetricRow {
                        label: "max"
                        value: panel.ms(panel.metrics.frameMaxMs)
                    }
                    MetricRow {
                        label: "1% low"
                        value: panel.shown(panel.metrics.onePercentLowFps, v => Math.round(v) + " FPS")
                    }
                    MetricRow {
                        label: "hitches"
                        value: panel.rate(panel.metrics.hitchesPerMinute, "/min")
                    }
                    MetricRow {
                        label: "missed"
                        value: panel.rate(panel.metrics.missedRefreshesPerSecond, "/s")
                    }
                }

                ColumnLayout {
                    spacing: 0
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.alignment: Qt.AlignTop

                    GroupHeading {
                        text: "FRAME COST"
                    }
                    MetricRow {
                        label: "GUI"
                        value: panel.ms(panel.metrics.guiMs)
                        flagged: panel.overBudget(panel.metrics.guiMs)
                    }
                    MetricRow {
                        label: "sync"
                        value: panel.ms(panel.metrics.syncMs)
                        flagged: panel.overBudget(panel.metrics.syncMs)
                    }
                    MetricRow {
                        label: "render"
                        value: panel.ms(panel.metrics.renderMs)
                        flagged: panel.overBudget(panel.metrics.renderMs)
                    }
                    // Never flagged: with vsync, the swap waits for the refresh by design.
                    MetricRow {
                        label: "swap"
                        value: panel.ms(panel.metrics.swapMs)
                    }
                    MetricRow {
                        label: "dataset"
                        value: panel.bytes(panel.metrics.datasetBytes)
                    }
                }

                ColumnLayout {
                    spacing: 0
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.alignment: Qt.AlignTop

                    GroupHeading {
                        text: "DATA"
                    }
                    MetricRow {
                        label: "updates"
                        value: panel.shown(panel.metrics.updateRate, v => Math.round(v) + " Hz")
                    }
                    MetricRow {
                        label: "throughput"
                        value: panel.shown(panel.metrics.updateRate, v => (panel.window.activeCount * v / 1000000).toFixed(1) + " M/s")
                    }
                    MetricRow {
                        label: "all presents"
                        value: panel.shown(panel.metrics.allPresentsFps, v => Math.round(v) + " FPS")
                    }
                    MetricRow {
                        label: "data copy"
                        value: panel.ms(panel.metrics.dataCopyMs)
                    }
                    MetricRow {
                        label: "cold cost"
                        value: panel.ms(panel.metrics.coldCostMs)
                    }
                }

                ColumnLayout {
                    spacing: 0
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.alignment: Qt.AlignTop

                    GroupHeading {
                        text: "HEADROOM"
                    }
                    MetricRow {
                        label: "GUI idle"
                        value: panel.percent(panel.metrics.guiIdle)
                    }
                    MetricRow {
                        label: "process CPU"
                        value: panel.percent(panel.metrics.processCpu)
                    }
                    // Data to screen, median and 95th percentile.
                    MetricRow {
                        label: "latency"
                        value: panel.shown(panel.metrics.dataToScreenP50Ms, v => panel.decimals(v) + " / " + panel.shown(panel.metrics.dataToScreenP95Ms, w => panel.decimals(w)) + " ms")
                    }
                    MetricRow {
                        label: "input"
                        value: panel.ms(panel.metrics.inputToScreenMs)
                    }
                }
            }
        }
    }
}
