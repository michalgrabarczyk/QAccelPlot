---
description: "Draw a grid of values as colored cells in QAccelPlot with HeatmapSeries: grid shape and placement, square pixels, colormaps and color bars, reading cells under the pointer, and streaming grids from worker threads."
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

- Cells are square only when the grid has as many columns per data unit as
  rows: 512 columns over 4 µm and 256 rows over 2 µm.
- For an image stored top row first, reverse the y axis by setting
  `viewportMin` above `viewportMax`. The lock keeps that direction.

For how the plot keeps the ratio while zooming, resizing, and rescaling, see
[Aspect ratio lock](aspect-ratio.md). To keep the view on the image, bind the
axis limits to the grid edges; see
[Keep the view on a heatmap](axis-limits.md#keep-the-view-on-a-heatmap). To
stop zooming in at a few cells, see [Stop zooming in](axis-limits.md#stop-zooming-in).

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

### Highlight values past the range

A value past `max` or `min` takes the color at the nearer end of the ramp, so
it looks like an ordinary value. To make such values stand out, fix the bound
and give the colormap's `extremes` an `over` or `under` color, like
matplotlib's over and under colors. This marks the clipped pixels of a
microscope image:

```qml
QAccelPlot.HeatmapSeries {
    colormap: QAccelPlot.Colormap {
        preset: QAccelPlot.Colormap.Grayscale
        min: 200
        max: 3900
        extremes { over: "red"; under: "blue" }
    }
}
```

- `over` colors values past `max` and `under` values past `min`. A value
  exactly at a bound takes the ramp color.
- Each color is independent: with only `over` set, values past `min` still
  take the ramp end.
- An unset bound resolves from the data, so no value lies past it and its
  color never shows. A fixed `max` alone makes `over` work while `under`
  never shows.
- The colors follow the bounds as named: with `min` above `max`, values past
  `max` still take `over`. `reversed` flips only the ramp's colors and leaves
  them on the same values.
- Under `logScale`, `under` covers values between zero and `min`; values at or
  below zero can't be mapped and take `invalid`, see below.
- A translucent color blends with what lies under the heatmap.
- Assigning `undefined` to a color unsets it; it reads back as an invalid color
  while unset.
- Every series that shares the colormap uses these colors:
  [point clouds](point-clouds.md#color-points-by-value) and
  [bar series](bar-charts.md#color-bars-by-value) too, where `hoverColor`
  still marks the hovered point or bar. `GradientFill` and `GradientStroke`
  use only the ramp and ignore them, and a `ColorBar` doesn't show them.

### Show missing values

A colormap cannot map a non-finite value, such as `NaN` for a failed
measurement, nor, under `logScale`, a value at or below zero. Such cells are
transparent, so they look like the plot area around the grid. Set the
colormap's `extremes.invalid` to draw them in a color of their own, like
matplotlib's bad color:

```qml
QAccelPlot.HeatmapSeries {
    colormap: QAccelPlot.Colormap {
        extremes.invalid: "magenta"
    }
}
```

- A translucent color blends with what lies under the heatmap.
- Assigning `undefined` makes these cells transparent again.
- Every series that shares the colormap draws its unmappable values in
  `extremes.invalid`: [point clouds](point-clouds.md#color-points-by-value) and
  [bar series](bar-charts.md#color-bars-by-value) too, in place of their own
  colors.
- Pixels outside the grid stay transparent.

Unmappable values do not count toward the value range. Under a `logScale`
colormap, neither do subnormal values.

## Show a color bar

A [`ColorBar`][color-bar] keys a heatmap as it keys a point cloud; see
[Show a color bar](point-clouds.md#show-a-color-bar):

```qml
QAccelPlot.ColorBar {
    series: heatmap
    label.text: "Amplitude"
    interactions: QAccelPlot.Interaction.All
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
`postDataF()`, take one value per cell and keep `columns`, so `count` must be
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
