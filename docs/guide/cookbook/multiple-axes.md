---
description: "Add secondary and extra axes to a QAccelPlot chart for multiple units or sampling domains sharing a single plot area."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Multiple axes

Each series chooses its own X and Y axes, so several units or sampling domains
can share one plot area.

## Axis layout size

Each axis reserves 50 pixels by default. `layoutSize` sets the height of a
horizontal axis or the width of a vertical axis:

```qml
yAxis: QAccelPlot.Axis {
    layoutSize: 90
    label.text: "Temperature"
}

xAxis: QAccelPlot.Axis {
    layoutSize: 70
    label.text: "Time"
}
```

`layoutSize` does not grow with label text, fonts, or formatters. Choose a value
that fits the tick labels and axis label.

## Secondary axes

[`x2Axis`][x2-axis] is placed at the top and [`y2Axis`][y2-axis] on the right.
A series uses them only when assigned to it; the default is the plot's `xAxis`
and `yAxis`.

```qml
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.Plot {
    id: plot

    xAxis: QAccelPlot.Axis {}
    yAxis: QAccelPlot.Axis {}
    y2Axis: QAccelPlot.Axis {
        viewportMin: 0
        viewportMax: 100
        label.text: "Load (%)"
    }

    QAccelPlot.LineCurve {}

    QAccelPlot.LineCurve {
        yAxis: plot.y2Axis
    }
}
```

## Extra axes

Use [`extraAxes`](../api/classQAccelPlot_1_1PlotView.md#property-extraaxes-12)
for more than two axes in one orientation. Set `side`, which also sets the
orientation. The axes on each side are laid out in declaration order: `Bottom`
axes (the default) stack below the primary X axis, `Top`, `Left`, and `Right`
axes stack from that edge of the plot inward.

```qml
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.Plot {
    id: plot

    xAxis: QAccelPlot.Axis {
        viewportMin: 0
        viewportMax: 10
        label.text: "Slow time (s)"
    }

    yAxis: QAccelPlot.Axis {}

    extraAxes: [
        QAccelPlot.Axis {
            id: fastAxis
            orientation: Qt.Horizontal
            side: QAccelPlot.Axis.Bottom
            viewportMin: 0
            viewportMax: 0.5
            label.text: "Fast time (s)"
        }
    ]

    QAccelPlot.LineCurve {
        xAxis: fastAxis
        yAxis: plot.yAxis
    }
}
```

Complete source: [`examples/axes/multiple_axes`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/multiple_axes)

## Limit interactions per axis

[`interactions`][axis-interactions] picks the mouse gestures that may change an
axis's viewport range. It takes `Interaction` flags and defaults to
`Interaction.All`:

| Flag | Gesture |
| --- | --- |
| `Interaction.Pan` | Left drag on the axis or in the plot area |
| `Interaction.Zoom` | Wheel over the axis or the plot area, and [rectangle zoom](rectangle-zoom.md) |
| `Interaction.Rescale` | Double-click on the axis or in the plot area |

```qml
import QAccelPlot as QAccelPlot

QAccelPlot.Plot {
    // Never moved by the mouse.
    xAxis: QAccelPlot.Axis {
        interactions: QAccelPlot.Interaction.None
    }
    // Pans and zooms, but a double-click keeps the range.
    yAxis: QAccelPlot.Axis {
        interactions: QAccelPlot.Interaction.All & ~QAccelPlot.Interaction.Rescale
    }
}
```

- A gesture in the plot area changes only the attached axes that allow it.
- A gesture on an axis that doesn't allow it changes no range; the plot area
  doesn't take it over. `Axis.doubleClicked` is still emitted.
- A wheel step that changes no viewport range passes through the plot, so a
  `Flickable` around it scrolls. This happens over an axis without
  `Interaction.Zoom`, in the plot area when no axis allows it, and once the
  [limits](axis-limits.md) stop every axis the wheel would zoom. During a
  rectangle selection, the plot takes every wheel step.
- A rectangle selection zooms only the axes with `Interaction.Zoom` and spans
  the full plot area in the other orientation. With no such axis, the
  selection gesture pans instead. [`zoomToRect()`][zoom-to-rect] also zooms
  only the axes with `Interaction.Zoom`.
- An [aspect-locked](aspect-ratio.md) group zooms as one unit, by the wheel
  or a rectangle selection, only when every axis in it allows
  `Interaction.Zoom`. Panning stays per axis. After a double-click rescales
  the axes that allow it, the lock may widen any axis in the group.
- Setting ranges from code ignores the flags: `viewportMin`, `viewportMax`,
  `setViewportRange()`, `rescaleToData()`, `rescaleAllAxes()`, `autoRescale`,
  and the aspect lock's widening change every axis.
- The flags don't affect [axis limits](axis-limits.md): every change of a
  viewport range stays inside its axis' limits.
- `ColorBar.interactions` takes the same flags but defaults to
  `Interaction.None`; see [Show a color bar](point-clouds.md#show-a-color-bar).

Complete source: [`examples/showcases/vibration_monitoring`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/showcases/vibration_monitoring)

[x2-axis]: ../api/classQAccelPlot_1_1PlotView.md#property-x2axis-12
[y2-axis]: ../api/classQAccelPlot_1_1PlotView.md#property-y2axis-12
[axis-interactions]: ../api/classQAccelPlot_1_1Axis.md#property-interactions-12
[zoom-to-rect]: ../api/classQAccelPlot_1_1PlotView.md#function-zoomtorect
