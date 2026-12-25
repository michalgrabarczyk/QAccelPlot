---
description: "Lock a QAccelPlot axis to a perpendicular axis with a fixed aspect ratio, so circles stay round while zooming: aspectAxis and aspectRatio, how the plot widens ranges to keep the ratio, gestures, and log scales."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Aspect ratio lock

Data in spatial coordinates, such as a trajectory, a map, or a microscope
image, needs one data unit equally long on both axes, so that a circle stays a
circle while zooming. Lock the y axis to the x axis with
[`aspectAxis`][aspect-axis]:

```qml
QAccelPlot.Plot {
    id: plot
    xAxis: QAccelPlot.Axis { viewportMin: -5; viewportMax: 5 }
    yAxis: QAccelPlot.Axis {
        viewportMin: -5; viewportMax: 5
        aspectAxis: plot.xAxis
    }

    QAccelPlot.LineCurve {
        name: "Trajectory (m)"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        Component.onCompleted: setData([
            Qt.point(-4, -1), Qt.point(-2, 2), Qt.point(1, 3),
            Qt.point(3, 1), Qt.point(2, -2), Qt.point(-1, -3)
        ])
    }
}
```

- [`aspectRatio`][aspect-ratio] (default 1) is pixels per data unit on the
  locked axis divided by pixels per data unit on `aspectAxis`. With 2, one y
  unit is twice as long on screen as one x unit.
- `aspectAxis` must be a perpendicular axis of the same plot. Several axes may
  lock to the same one, such as `yAxis` and `y2Axis` to `xAxis`. A chain, a
  cycle, an axis of the same orientation, or an axis of another plot is
  ignored with a warning.
- The lock compares how many data units each range covers, whatever its
  direction, so a reversed axis keeps its direction.
- Clearing `aspectAxis` keeps the current viewport ranges.

## How the plot keeps the ratio

The plot remembers the viewport range last requested for each axis and keeps
the ratio by widening whichever request is too short around its center
(*contain*). Everything requested stays visible, and the plot area keeps
filling the item. The same requests at the same size give the same view, so a
plot resized back looks as before. The exception to widening is
[axis limits](axis-limits.md#with-the-aspect-ratio-lock): with limits, the
locked group fits inside them, and its ranges shrink only where the limits
require it. Contain runs after:

- a resize of the plot area;
- a viewport range set from code; ranges declared in any order give the same
  view. Contain waits until control returns to the event loop, so a change of
  the other bound or of the other axis, such as through a binding, is seen
  with it;
- a [rectangle zoom](rectangle-zoom.md): a rectangle of another shape is
  widened to fit, so all of it stays visible;
- a rescale to the data, by `rescaleToData()`, `rescaleAllAxes()`, a
  double-click, or `autoRescale` on either axis;
- a change of `aspectAxis`, `aspectRatio`, or a bound of `limits`.

Contain waits while the plot is hidden, such as on an inactive tab, and runs
when the plot is shown.

Narrowing one axis from code has no visible effect while the request of the
other axis is the wider one. To zoom from code, set both ranges.

## Gestures

- Wheel zoom over an axis zooms that axis around the cursor, and the other
  locked axes by the same factor around their centers.
- Wheel zoom in the plot area zooms every axis around the cursor. A locked
  group zooms by the `zoomScaleFactor` of the axis it is locked to.
- Panning, in the plot area or on an axis, moves each axis on its own.
- Wheel zoom and panning scale and move the requested ranges with the view, so
  they stay in effect when the plot is resized.
- With [`Axis.interactions`](multiple-axes.md#limit-interactions-per-axis), a
  locked group zooms only when every axis in it allows `Interaction.Zoom`. A
  double-click rescales only the axes that allow `Interaction.Rescale`, and
  contain may then widen the others.

## Log scales

While either axis uses a log scale, including after the L key toggles it,
the lock is suspended and a warning is logged. It takes effect again once
both axes are linear.

For square heatmap cells, see [Keep square pixels](heatmaps.md#keep-square-pixels).

Complete source: [`examples/plot_types/heatmap`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/heatmap) (Microscope page)

[aspect-axis]: ../api/classQAccelPlot_1_1Axis.md#property-aspectaxis-12
[aspect-ratio]: ../api/classQAccelPlot_1_1Axis.md#property-aspectratio-12
