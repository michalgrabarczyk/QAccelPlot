---
description: "Draw a grid of values as colored cells in QAccelPlot with HeatmapSeries: grid shape and placement, square pixels with an aspect ratio lock, colormaps and color bars, reading cells under the pointer, and streaming grids from worker threads."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Heatmaps

Use [`QAccelPlot.HeatmapSeries`][heatmap-series] for values sampled on a
regular grid, such as a field, an image, or a matrix. Each cell is colored by
its value through a [`Colormap`][colormap].

## Draw a heatmap

```qml
QAccelPlot.Plot {
    id: plot
    xAxis: QAccelPlot.Axis { viewportMin: -10; viewportMax: 10 }
    yAxis: QAccelPlot.Axis { viewportMin: -5; viewportMax: 5 }

    QAccelPlot.HeatmapSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        xMin: -10; xMax: 10
        yMin: -5; yMax: 5
        // Three columns by two rows.
        Component.onCompleted: setValues([0, 1, 2,
                                          3, 4, 5], 3)
    }
}
```

- Values are stored row by row, `columns` per row. Row 0 is at `yMin` and
  column 0 at `xMin`.
- `xMin`, `xMax`, `yMin`, and `yMax` are the outer edges of the grid, so a
  cell is `(xMax - xMin) / columns` wide. They default to index space, 0 to
  `columns` and 0 to `rows`, so column `c` spans `[c, c + 1]`; assign
  `undefined` to return an edge to it. Reversed edges flip the grid.
- The grid edges are the series' data range, so `rescaleToData()` fits the
  whole grid.
- `setValues()` sets `columns`. Do not bind `columns` while using it: when
  the binding is re-evaluated, it reshapes the grid.
- `valueAt(row, column)` reads a cell.

## Use logarithmic axes and spacing

`xSpacing` and `ySpacing` set how cells are spaced between the grid edges,
independently of the axis scale:

- `HeatmapSeries.Linear` (default): cells of equal size in data coordinates.
- `HeatmapSeries.Log`: cells of equal size in log10, each spanning the same
  ratio, such as constant-Q or octave bins.

| Spacing | Linear axis | Log axis |
|---|---|---|
| `Linear` | Equal widths | Narrower toward larger values |
| `Log` | Wider toward larger values | Equal widths |

```qml
QAccelPlot.Plot {
    id: plot
    yAxis: QAccelPlot.Axis { viewportMin: 20; viewportMax: 20000; logScale: true }

    QAccelPlot.HeatmapSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        xMin: 0; xMax: 10
        // Rows of equal frequency ratio from 20 Hz to 20 kHz.
        yMin: 20; yMax: 20000
        ySpacing: QAccelPlot.HeatmapSeries.Log
    }
}
```

- On a log axis, the parts of `Linear` cells at or below zero are not drawn,
  and the data range starts at the first cell edge above zero. A grid from
  0 Hz, such as FFT bins, keeps its first bin.
- `Log` spacing needs both edges of that dimension positive. Set them: an
  unset edge resolves to index space, which starts at 0. Otherwise the series
  draws nothing, reports no data range in that dimension, and logs a warning.

## Keep square pixels

An image in spatial coordinates, such as a microscope scan, needs one data
unit equally long on both axes. Lock the y axis to the x axis with
[`aspectAxis`][aspect-axis]:

```qml
QAccelPlot.Plot {
    id: plot
    xAxis: QAccelPlot.Axis { viewportMin: 0; viewportMax: 4 }
    yAxis: QAccelPlot.Axis {
        viewportMin: 0; viewportMax: 2
        aspectAxis: plot.xAxis
    }

    QAccelPlot.HeatmapSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        // A 4 x 2 µm scan; 512 x 256 cells are square.
        xMin: 0; xMax: 4
        yMin: 0; yMax: 2
    }
}
```

- `aspectRatio` (default 1) is pixels per data unit on the locked axis divided
  by pixels per data unit on `aspectAxis`. With 2, one y unit is twice as long
  on screen as one x unit.
- `aspectAxis` must be a perpendicular axis of the same plot. Several axes may
  lock to the same one, such as `yAxis` and `y2Axis` to `xAxis`. A chain, a
  cycle, an axis of the same orientation, or an axis of another plot is
  ignored with a warning.
- The lock compares how many data units each range covers, whatever its
  direction, so a reversed axis, such as y pointing down for an image, keeps
  its direction.
- Clearing `aspectAxis` keeps the current viewport ranges.

The plot keeps the ratio by widening, never shrinking (*contain*): whenever
the plot area's shape and the viewport ranges stop matching, it widens
whichever range is too short around its center. Everything requested stays
visible, and the plot area keeps filling the item. Contain runs after:

- a resize of the plot area;
- a viewport range set from code; ranges declared in any order give the same
  view. After `viewportMin` or `viewportMax` alone changes, such as through a
  binding, contain waits until control returns to the event loop, so the
  other bound's change is seen with it;
- a rectangle zoom: a rectangle of another shape is widened to fit, so all
  of it stays visible;
- a rescale to the data, by `rescaleToData()`, `rescaleAllAxes()`, a
  double-click, or `autoRescale` on either axis;
- a change of `aspectAxis` or `aspectRatio`.

Because contain only widens, narrowing one axis from code can be undone when
the other axis is the wider one. To zoom from code, set both ranges.

Gestures keep the ratio:

- Wheel zoom over an axis zooms that axis around the cursor, and the other
  locked axes by the same factor around their centers.
- Wheel zoom in the plot area zooms every axis around the cursor. A locked
  group zooms by the `zoomScaleFactor` of the axis it is locked to.
- Panning, in the plot area or on an axis, moves each axis on its own.

While either axis uses a log scale, including after the L key toggles it,
the lock is suspended and a warning is logged. It takes effect again once
both axes are linear.

The same lock keeps circles round in a [scatter plot](point-clouds.md) or a
[trajectory](basic-plot.md).

## Choose the colors

The series starts with its own Viridis `Colormap`, with the value range
resolved from the data. Change it in place, or assign a shared one:

```qml
QAccelPlot.HeatmapSeries {
    colormap: QAccelPlot.Colormap {
        preset: QAccelPlot.Colormap.Inferno
        min: -1
        max: 1
    }
}
```

The colormap works as for [point clouds](point-clouds.md#color-points-by-value):
presets, `reversed`, custom `stops`, fixed or data-resolved `min` and `max`,
and `logScale`. `dataValueMin` and `dataValueMax` expose the resolved
range. Nothing is drawn while `colormap` is null.

These cells are transparent:

- cells with a non-finite value, such as `NaN` for missing data;
- under a `logScale` colormap, cells with a value at or below zero.

Non-finite values do not count toward the value range. Under a `logScale`
colormap, neither do values at or below zero or subnormal values.

## Show a color bar

A [`ColorBar`][color-bar] keys a heatmap as it keys a point cloud; see
[Show a color bar](point-clouds.md#show-a-color-bar):

```qml
QAccelPlot.ColorBar {
    series: heatmap
    label.text: "Amplitude"
    interactive: true
}
```

A heatmap has no legend entry: the color bar is its key. A histogram of the
values can key it instead; see
[Use a histogram as a color bar](histograms.md#use-a-histogram-as-a-color-bar).

## Read the cell under the pointer

A [`PlotInspector`](data-inspection.md#inspector) reports the cell under the
cursor in every mode. Its row has the cell center (geometric under `Log`
spacing) as `dataPointX` and `dataPointY`, the value as `dataPointValue` and
`valueText`, and `row * columns + column` as `dataPointIndex`.
`InspectionTooltip` shows the center and the value:

```qml
QAccelPlot.PlotInspector {
    plot: plot

    QAccelPlot.InspectionTooltip {}
}
```

A cell with a non-finite value is still a match. In code,
`inspection.dataPointAtPosition()` returns the same data point for a
series-local position: pixels from the top left of the plot area.
`inspection.recordAtPosition()` and `inspection.recordAt(index)` return the
cell's record, whose `fields` are `x` and `y` (the cell center), `value`,
`row`, and `column`. While a grid edge is infinite, or not positive under
`Log` spacing, `recordAt()` returns `Inspection.Unavailable` and no position
matches a cell.

## Set data from C++

`setValues()` replaces the values and the shape together:

```cpp
// columns * rows doubles, row by row.
heatmap->setValues(std::move(values), columns, rows);
```

`setValuesF()` takes a `std::vector<float>` instead. From a worker thread,
`postValues()` and `postValuesF()` take the same arguments and queue the
handoff; see [Background data production](background-data.md).

The `PlotSeries` setters, such as `setDataF(std::move(values), count)` and
`postData()`, take one value per cell and keep `columns`, so `count` must be
a multiple of it. Setting `columns` keeps the values and recomputes `rows`.

## Limits

- Each pixel takes the color of the cell under its center. Cells are not
  interpolated.
- Double values, from `setValues()`, `setData()`, or QML, are stored as
  doubles and read back exactly. They map onto the colormap as
  split-precision values (a float high part and a float low part), so cells
  such as `1e6 + k * 1e-3` take different colors. They use twice the memory
  and GPU texture of float values from `setValuesF()` or `setDataF()`.
- A `logScale` colormap maps values at float precision.
- A grid with an infinite edge, such as `xMin: -Infinity`, draws nothing.
- A grid can have as many cells as the GPU data texture holds: about 67
  million float or 33 million double cells on a GPU with an 8192-pixel
  texture limit. A larger grid is not drawn, and a warning is logged.
- A grid of more than 16,777,216 (2^24) columns or rows is not drawn, and a
  warning is logged: the GPU locates cells in single precision.

Complete source: [`examples/plot_types/heatmap`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/heatmap)

[heatmap-series]: ../api/classQAccelPlot_1_1HeatmapSeries.md
[colormap]: ../api/classQAccelPlot_1_1Colormap.md
[color-bar]: ../api/classQAccelPlot_1_1ColorBar.md
[aspect-axis]: ../api/classQAccelPlot_1_1Axis.md#property-aspectaxis-12
