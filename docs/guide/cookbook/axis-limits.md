---
description: "Keep a QAccelPlot axis' viewport range inside limits, so panning and zooming out never show space beyond the data, and stop zooming in at a smallest span: fixed bounds, binding to heatmap grid edges or to dataMin and dataMax, minSpan, and the aspect ratio lock."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Axis limits

[`limits`][axis-limits] keeps an axis' viewport range inside a lower and an
upper bound. Each bound is optional:

```qml
xAxis: QAccelPlot.Axis {
    viewportMin: 0; viewportMax: 60
    // No negative time; the axis stays free to the right.
    limits.lowerBound: 0
    label.text: "Time (s)"
}
```

- Panning stops at a bound and keeps the span. Zooming out stops when the
  viewport range spans the limits.
- A viewport range that crosses a bound keeps its span and is shifted inside.
  One wider than the limits becomes the limits.
- A wheel zoom near a bound zooms at full speed and shifts the range inside,
  so the data point under the cursor may move.
- The limits apply to every change of the viewport range: gestures on the
  axis and in the plot area, [rectangle zoom](rectangle-zoom.md), a
  double-click, `viewportMin`, `viewportMax`, `setViewportRange()`,
  `rescaleToData()`, `rescaleAllAxes()`, and `autoRescale`.
  [`interactions`](multiple-axes.md#limit-interactions-per-axis) doesn't
  affect them.
- A viewport range set from code is kept inside the limits once control
  returns to the event loop, so the order of the assignments doesn't matter.
  It is kept inside again whenever a bound changes.
- Each axis has its own limits; `y2Axis` is limited independently of `yAxis`.

| Bounds | Effect |
| --- | --- |
| Unset (default) | No limit at that end; the bound reads NaN. Assign `undefined` to unset a bound. |
| Equal | The viewport range is pinned to the range `rescaleToData()` shows for that value. |
| `lowerBound` above `upperBound` | Both are ignored, with a warning, until they are valid again. |
| At or below zero on a log axis | That bound is ignored while the axis uses a log scale. |

Bounds limit values, whatever the axis direction: a reversed viewport range
keeps its direction.

From C++, set a bound on the [`AxisLimits`][axis-limits-class] object:

```cpp
axis->limits()->setLowerBound(0.0);
axis->limits()->resetUpperBound();
```

## Keep the view on a heatmap

Bind the limits to the heatmap's grid edges, so the view never leaves the
image:

```qml
QAccelPlot.Plot {
    id: plot
    xAxis: QAccelPlot.Axis {
        viewportMin: 0; viewportMax: 4
        limits.lowerBound: scan.xMin
        limits.upperBound: scan.xMax
    }
    yAxis: QAccelPlot.Axis {
        viewportMin: 0; viewportMax: 2
        limits.lowerBound: scan.yMin
        limits.upperBound: scan.yMax
    }

    QAccelPlot.HeatmapSeries {
        id: scan
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        xMin: 0; xMax: 4
        yMin: 0; yMax: 2
    }
}
```

The same binding works for any series edge, such as the first and last time
of a curve.

## Follow the data

Bind the limits to the axis' [`dataMin`][data-min] and [`dataMax`][data-max]
to follow the data of every series on the axis:

```qml
yAxis: QAccelPlot.Axis {
    id: yAxis
    limits.lowerBound: yAxis.dataMin
    limits.upperBound: yAxis.dataMax
}
```

- The binding reads the data range after every data update, so each update
  [scans the data](../performance.md#data-ranges-are-computed-on-demand)
  unless it passes its data ranges with the data.
- Flat data gives equal bounds, which pin the view to the range a rescale
  shows.
- Mix a fixed bound with one that follows the data, such as
  `limits.lowerBound: 0` and `limits.upperBound: yAxis.dataMax`.

## Stop zooming in

[`limits.minSpan`][min-span] is the smallest span, in data units, the
viewport range may zoom in to:

```qml
xAxis: QAccelPlot.Axis {
    // The sensor resolves 0.01 V.
    limits.minSpan: 0.01
}
```

- A viewport range narrower than `minSpan` is widened to it: around the data
  point under the cursor on a wheel zoom, around the rectangle's center on a
  rectangle zoom, and around the center of the requested range otherwise. The
  wheel step that crosses `minSpan` lands on it.
- It applies to the same changes as the bounds, once control returns to the
  event loop and again whenever `minSpan` changes.
- The widened range is then shifted inside the bounds. When `minSpan` exceeds
  the span between the bounds, or equal bounds pin the view, the view becomes
  the limits; the bounds win.
- Unset by default, reading NaN; assign `undefined` to unset it. `0` has no
  effect. A negative or infinite value is ignored with a warning.
- On a log axis, `minSpan` is still max minus min in data units, and the range
  widens around its center in log space. Panning a view at `minSpan` toward
  smaller values may widen it.

To stop at a few cells of a heatmap, bind `minSpan` to the cell size:

```qml
xAxis: QAccelPlot.Axis {
    limits.minSpan: scan.columns > 0 ? 8 * (scan.xMax - scan.xMin) / scan.columns : undefined
}
yAxis: QAccelPlot.Axis {
    limits.minSpan: scan.rows > 0 ? 8 * (scan.yMax - scan.yMin) / scan.rows : undefined
}
```

## With the aspect ratio lock

With an [aspect ratio lock](aspect-ratio.md), the limits win, and the lock
keeps its ratio:

- The locked group fits inside every axis' limits. A resize, a rescale, or a
  rectangle zoom gives the largest viewport ranges with the ratio that fit
  inside the limits, centered on what was requested.
- Zooming out stops when the first axis in the group spans its limits. When
  the plot area and the limits have different shapes, the other axis shows
  only part of its limits; pan to see the rest.
- Zooming in stops when the first axis in the group reaches its `minSpan`,
  and the data point under the cursor stays put on both axes. Where that would
  push another axis past its limits, the limits win, and an axis may end
  narrower than its `minSpan`.
- Panning stays per axis.

Complete source: [`examples/plot_types/heatmap`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/heatmap) (Microscope page)

[axis-limits]: ../api/classQAccelPlot_1_1Axis.md#property-limits-12
[axis-limits-class]: ../api/classQAccelPlot_1_1AxisLimits.md
[min-span]: ../api/classQAccelPlot_1_1AxisLimits.md#property-minspan-12
[data-min]: ../api/classQAccelPlot_1_1Axis.md#property-datamin-12
[data-max]: ../api/classQAccelPlot_1_1Axis.md#property-datamax-12
