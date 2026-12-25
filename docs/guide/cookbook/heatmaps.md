---
description: "Draw a grid of values as colored cells in QAccelPlot with HeatmapSeries: grid shape and placement, square pixels, colormaps and color bars, reading cells under the pointer, selecting cells, scrolling by appending rows or columns, and setting data from worker threads."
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
  `viewportMin` above `viewportMax`. The lock and rescales keep that direction.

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

### Highlight clipped values

A value past `max` or `min` takes the color at that end of the ramp, so it
looks like an ordinary value. To make values past a limit stand out, give the
colormap's `extremes` a threshold and a color for that side. This marks the
clipped pixels of a microscope image, while a color bar can still pan and zoom
`min` and `max`:

```qml
QAccelPlot.HeatmapSeries {
    colormap: QAccelPlot.Colormap {
        preset: QAccelPlot.Colormap.Grayscale
        min: 0
        max: 4095
        extremes {
            underColor: "blue"; underThreshold: 200
            overColor: "red"; overThreshold: 3900
        }
    }
}
```

- Values strictly above `overThreshold` take `overColor`, and values strictly
  below `underThreshold` take `underColor`, even inside the range.
- Without its threshold, a color applies past the bound on its side: `max`
  for `overColor`, `min` for `underColor`. An unset bound resolves from the
  data, so its color then never shows.
- Each member is independent; assigning `undefined` unsets it.
- [Point clouds](point-clouds.md#color-points-by-value) and
  [bar series](bar-charts.md#color-bars-by-value) sharing the colormap use
  these colors too.

[`ColormapExtremes`][colormap-extremes] gives the rules for reversed ranges,
overlapping thresholds, and log scale.

[colormap-extremes]: ../api/classQAccelPlot_1_1ColormapExtremes.md

### Show missing values

A colormap cannot map a non-finite value, such as `NaN` for a failed
measurement, nor, under `logScale`, a value at or below zero. Such cells are
transparent, so they look like the plot area around the grid. Set the
colormap's `extremes.invalidColor` to draw them in a color of their own:

```qml
QAccelPlot.HeatmapSeries {
    colormap: QAccelPlot.Colormap {
        extremes.invalidColor: "magenta"
    }
}
```

- A translucent color blends with what lies under the heatmap.
- Assigning `undefined` makes these cells transparent again.
- Every series that shares the colormap draws its unmappable values in
  `extremes.invalidColor`: [point clouds](point-clouds.md#color-points-by-value) and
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

## Select cells

Attach a [`HeatmapCellSelection`][cell-selection] to a heatmap through
`series`:

```qml
QAccelPlot.HeatmapCellSelection {
    series: heatmap
    onSelectionChanged: console.log(count, "cells selected")
}
```

A series takes one selection; attaching a second one logs a warning and leaves
it detached. Assign `null` to `series` to detach it.

### Gestures

| Gesture | Effect |
|---|---|
| Click a cell | Selects just that cell |
| Click the only selected cell, or the plot area outside the grid | Clears the selection |
| Ctrl+click a cell | Adds the cell or removes it |
| Shift+drag | Selects the block of cells between the pressed and the current cell, replacing the selection |
| Shift+Ctrl+drag | Adds the block to the selection |

- `button` sets the mouse button, `toggleModifiers` the click modifiers
  (default `Qt.ControlModifier`), and `dragModifiers` the drag modifiers
  (default `Qt.ShiftModifier`). The modifiers must match exactly; a drag with
  both sets held adds the block.
- A plain press that moves more than a few pixels pans the plot, and
  Ctrl+drag still zooms to a rectangle; see [Rectangle zoom](rectangle-zoom.md).
- A block snaps to cell edges. The series draws it while dragging; the
  selection changes on release. `selecting` is true during the drag.
- `enabled: false` turns the gestures off, cancels a drag in progress, and
  keeps the selection.
- A [`SelectionTool`](data-inspection.md#selection) on the same button and
  modifiers competes for the gesture. Give one of them other modifiers.
- Cells are found as for hover, so log axes, `Log` spacing, and reversed axes
  work.

### Read and change the selection

Cells are addressed as `(row, column)`, the order of `valueAt()`:

- `selectedCells` lists the selected cells, row by row, as objects with `row`
  and `column` fields. `count` is their number.
- `isSelected(row, column)` checks one cell.
- `select(row, column)` and `deselect(row, column)` change one cell.
  `selectBlock(row0, column0, row1, column1)` adds a block; the corners may
  come in any order and are clamped to the grid.
- `clearSelection()` deselects all cells.
- In C++, `setMask()` replaces the selection with one byte per cell, row by
  row, nonzero where selected, and `mask()` reads it.

`selectionChanged()` is emitted once per gesture or call that changes the
selection, never for one that does not.

```qml
QAccelPlot.HeatmapCellSelection {
    id: selection
    series: heatmap
}

Label {
    // The mean value of the selected cells.
    text: {
        let sum = 0;
        for (const cell of selection.selectedCells)
            sum += heatmap.valueAt(cell.row, cell.column);
        return selection.count > 0 ? (sum / selection.count).toFixed(2) : "";
    }
}
```

The selection survives value updates that keep `columns` and `rows`,
including posted ones, and changes of the grid edges and spacing. Values or
`columns` that change the shape, `clearData()`, a change of `series`, and the
destruction of the series clear it.

While a heatmap [scrolls](#scroll-by-appending), a selected cell stays selected
under its new row and column until it is dropped, and appended cells are not
selected. `selectionChanged()` is then emitted once per append that moves or
drops selected cells. A drag keeps the cell it started on and is canceled when
that cell is dropped.

### Style the selection

While any cell is selected, the series draws:

| Property | Default | Drawn |
|---|---|---|
| `border.color`, `border.width` | `Colors.dark.selectionBorder`, 1 | Outline of the selected region, inside its boundary cells |
| `fillColor` | `Colors.dark.selectionFill` | Mixed over the selected cells |
| `unselectedFillColor` | transparent | Mixed over the other cells, for example to dim them |

```qml
QAccelPlot.HeatmapCellSelection {
    series: heatmap
    border.color: "white"
    border.width: 2
    unselectedFillColor: Qt.rgba(0, 0, 0, 0.4)
}
```

Assigning `undefined` to `fillColor` or `unselectedFillColor` restores its
default. `border` is a grouped [`Border`](../api/classQAccelPlot_1_1Border.md):
set its `color` and `width` back explicitly.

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

## Scroll by appending

For a spectrogram or a waterfall plot, append the new cells instead of setting
the whole grid again. Usually only the new cells are uploaded; see
[Append to a heatmap](../performance.md#append-to-a-heatmap).

```qml
QAccelPlot.Plot {
    id: plot
    // Shows the last 20 s; the heatmap keeps 60 s.
    xAxis: QAccelPlot.Axis { autoScroll.span: 20 }
    yAxis: QAccelPlot.Axis { viewportMin: 0; viewportMax: 1000 }

    QAccelPlot.HeatmapSeries {
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        xMin: 0
        cellSpan: 0.05 // Each column covers 0.05 s.
        capacity: 1200
        yMin: 0; yMax: 1000
    }
}
```

```cpp
// One spectrum of doubles, from the lowest frequency up.
heatmap->appendColumns(spectrum, 1);
```

The function called sets the scroll direction:

| Time runs along | Use | Order of the values | New cells go after |
| --- | --- | --- | --- |
| X | `appendColumns()` | Column by column, each from row 0 up | `xMax` |
| Y | `appendRows()` | Row by row, as for `setValues()` | `yMax` |

`appendColumnsF()` and `appendRowsF()` take floats. From a worker thread, use
`postAppendColumns()`, `postAppendRows()`, or their `F` versions. Posted calls
run in the order one thread posts them, so `postValues()` can replace the
history between appends.

- `capacity` is the largest number of rows or columns kept in the scroll
  direction. A full grid drops its oldest ones, so index 0 is always the oldest
  kept. The default, 0, keeps all.
- `cellSpan` is the span of one row or column in data units. Without it, a
  filled grid keeps the span its cells had, and an empty one uses 1.
- Set the start edge, here `xMin`, once. Both edges in the scroll direction then
  move by themselves, and bindings on them stay in place.
- The first batch sets the number of rows or columns in the other direction.
  Later batches must match it; others are rejected with a warning.
- Every batch continues where the last one ended. Append `NaN` cells for a
  period without data, so that later cells stay at their time.
- `Log` spacing isn't supported in the scroll direction.

### Scroll the axis

[`autoScroll.span`](realtime.md#scroll-and-pause) on the axis of the scroll
direction keeps the newest cells in view. The viewport ends at the grid's end
edge, or at the newest value of another series on the axis. A curve on the same
axis lines up when `xMin` and `cellSpan` use its time units.

### Show time relative to now

For an axis fixed at, for example, -10 to 0 seconds, leave `autoScroll` unset and
move the end edge back after each append. In one call on the UI thread, no frame
shows the grid in between:

```cpp
heatmap->appendRowsF(spectra, rowCount);
heatmap->setYMax(0.0); // Moves the whole grid.
```

The spectrogram of the
[Vibration Monitoring example](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/showcases/vibration_monitoring)
works this way.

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
- Where cells are narrower on screen than a cell selection's `border.width`,
  the outline can miss an unselected cell between selected ones.

Complete source: [`examples/plot_types/heatmap`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/heatmap)

[heatmap-series]: ../api/classQAccelPlot_1_1HeatmapSeries.md
[colormap]: ../api/classQAccelPlot_1_1Colormap.md
[color-bar]: ../api/classQAccelPlot_1_1ColorBar.md
[cell-selection]: ../api/classQAccelPlot_1_1HeatmapCellSelection.md
[aspect-axis]: ../api/classQAccelPlot_1_1Axis.md#property-aspectaxis-12
