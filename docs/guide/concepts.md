---
description: "QAccelPlot architecture explained — how Plot, PlotView, axes, series, DataAnchor, and the Qt Scene Graph rendering pipeline work together."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Concepts and architecture

![QAccelPlot architecture](assets/architecture.svg)

## Plot and PlotView

`PlotView` is the C++ plot item. It lays out axes, converts between data and
pixel coordinates, handles pan and zoom, and collects child series.

`Plot` is the QML wrapper most applications use. It adds a `Legend`,
`legendModel`, and `legendVisible` to the full `PlotView` interface.

[`plotRect`][plot-rect] is the data area, excluding axes and padding. Use it to
place clipped overlays and custom tools.

[`padding`][padding] is the gap between each edge of the plot and the outermost
axis on that side, or the data area when the side has no visible axis. Set
[`leftPadding`][left-padding], [`topPadding`][top-padding],
[`rightPadding`][right-padding], or [`bottomPadding`][bottom-padding] to change
one side:

```qml
QAccelPlot.Plot {
    padding: 12
    // Room for a readout beside the data area.
    rightPadding: 120
}
```

The other sides follow `padding`. Assign `undefined` to a side to make it follow
`padding` again.

## Axes and ranges

An `Axis` has two related ranges:

- The **viewport range** ([`viewportMin`][viewport-min], [`viewportMax`][viewport-max]) is visible.
  A `viewportMin` above `viewportMax` reverses the axis. Panning, zooming, and
  rescaling keep that direction.
- The **data range** ([`dataMin`][data-min], [`dataMax`][data-max]) is the range reported by
  attached series.

Panning and zooming change the viewport. [`rescaleToData()`][rescale-to-data]
sets the viewport to fit the data range, and [`autoRescale`][auto-rescale]
does so on every data update. A fit leaves room beyond the smallest bar or
rectangle that starts at the plot edge, so it stays visible.
[`rangePadding`][range-padding] adds space at both ends, as a fraction of the
data range's span; see
[Follow the data range](cookbook/realtime.md#follow-the-data-range). A series reports
its data range to the axes in its [`xAxis`][series-x-axis] and
[`yAxis`][series-y-axis] properties.
The data range is
[computed on demand](performance.md#data-ranges-are-computed-on-demand).
[`limits`](api/classQAccelPlot_1_1Axis.md#property-limits-12) keep the
viewport range inside optional bounds and stop zooming in at an optional smallest
span; see [Axis limits](cookbook/axis-limits.md).

| Plot property | Side |
| --- | --- |
| [`xAxis`][plot-x-axis] | Bottom |
| [`x2Axis`][plot-x2-axis] | Top |
| [`yAxis`][plot-y-axis] | Left |
| [`y2Axis`][plot-y2-axis] | Right |
| [`extraAxes`][extra-axes] | Set by each axis's `side` |

A series uses the plot's `xAxis` and `yAxis` unless it is assigned another axis.
Assigning `null` leaves the series without an axis, so it is not drawn.

`AxisTicker` controls tick count, subticks, lengths, colors, fonts, rotation,
and label formatting. Built-in formatters cover numeric, date/time,
logarithmic, and categorical labels, and SI unit prefixes; `TickLabelFormatter`
also accepts a JavaScript callback.

## Series

`PlotSeries` holds properties shared by all series: name, axes, plot rectangle,
legend symbol, `hoverEnabled`, `hovered`, and `count`, the number of stored records. `legendEntry()` describes how a legend draws the series;
`LegendModel` lists the entries of the visible series that have one.

`LineCurve` renders lines, markers, line styles, gradients, and fills. It
accepts data from QML or C++ buffers, as doubles or as interleaved floats.

`PointCloud` renders unconnected points as markers, colored uniformly or by a
per-point value through a `Colormap`.

`HeatmapSeries` renders a uniform grid of values as cells colored through a
`Colormap`, placed by the outer edges of the grid. `PointCloud`,
`HeatmapSeries`, and `BarSeries` derive from `ColormappedSeries`, which resolves
the value range that a `ColorBar` shows.

`BandSeries` fills the area between a low and a high value at each X, such as
confidence intervals and envelopes. It stores `(x, low, high)` triples and
can draw lines along both edges.

`ErrorBarSeries` draws a capped line from a low to a high bound at each data
point, along the Y axis or, with `orientation: Qt.Horizontal`, the X axis. It
stores `(x, y, low, high)` quadruples and does not draw the values.

`CandlestickSeries` draws the open, high, low, and close of each data point as
a candle: a body over a wick, or an OHLC bar. It stores
`(x, open, high, low, close)` quintuples; a candle's width is a fraction of the
spacing between candles.

`RectangleSeries` renders many data-space rectangles in one item, such as event
spans and state timelines. Infinite edges reach the plot edge, and a
per-rectangle category selects the fill color.

`BarSeries` renders bar charts from (position, value) pairs. `barWidth`,
`barOffset`, and `baselineValue` shape the bars in the shader, and
`orientation` selects vertical or horizontal bars. Ranged bars carry their
own range as (from, to, value), e.g. the bins of a histogram.

### Hover

Only the topmost series under the mouse pointer is hovered. Every series except
`HeatmapSeries` reports `hovered`; `hoverEnabled: false` leaves hover to the
series beneath. The other hover properties depend on what the series draws:

| Series | Hovered over | `hoveredIndex` | `hoverRadius` | `hoverColor` draws |
| --- | --- | --- | --- | --- |
| `LineCurve` | The line or a marker | — | Yes | The line and markers |
| `PointCloud` | The nearest point | Yes | Yes | The hovered point |
| `ErrorBarSeries` | The nearest error bar | Yes | Yes | The hovered error bar |
| `CandlestickSeries` | The nearest candle | Yes | Yes | The hovered candle |
| `BarSeries`, `RectangleSeries` | The bar or rectangle under the pointer | Yes | — | The hovered bar or rectangle |
| `BandSeries` | The band or an edge line | — | — | — |

- `hoverRadius` is the pick distance in pixels beyond the drawn line, marker,
  point, error bar, or candle. It defaults to 6; `0` picks only the drawn mark.
- `hoverColor` is unset by default, which draws no highlight. Assign
  `undefined` to unset it again. To react to hover without a highlight, bind to
  `hovered` or `hoveredIndex`.
- `Axis` also reports `hovered` and draws its ticks and labels in `hoverColor`
  while hovered; `hoverEnabled: false` turns that off.

## Invalid data points and gaps

`LineCurve` applies one invalid-data-point contract to rendering, gradient fills,
dash patterns, transitions, auto-ranging, and hover hit testing. For the other
series, see [bands](cookbook/bands.md#invalid-data-points),
[error bars](cookbook/error-bars.md#invalid-data-points),
[candlesticks](cookbook/candlesticks.md#invalid-data-points),
[point clouds](cookbook/point-clouds.md#invalid-points), and
[bars](cookbook/bar-charts.md#invalid-bars).

A data point is **invalid** when its X or Y coordinate is `NaN` or `±Inf`, or when a
coordinate is zero or negative on a logarithmic axis. Mark missing data by
inserting a data point with a `NaN` coordinate. In the lists passed to QML
`setData()` of a `LineCurve` or `PointCloud`, `null` does the same; `undefined`
does too, but logs a warning. In `appendData()` and `replaceData()`, `null` is 0,
not a gap.

Gap rendering is configured through the curve's [`gaps`][line-curve] grouped
property. `gaps.nanMode` selects how the line and fill treat invalid data points:

```qml
QAccelPlot.LineCurve {
    gaps.nanMode: QAccelPlot.NanGapMode.Connect
}
```

| `gaps.nanMode` | Behavior |
| --- | --- |
| `NanGapMode.Break` (default) | No segment or fill is drawn to or from an invalid data point. Valid neighbors end squarely, and a valid data point isolated between two invalid data points draws no line. With a [step mode](cookbook/styling.md#step-lines), a value still holds up to the X of an invalid neighbor when that X is finite. |
| `NanGapMode.Connect` | Invalid data points are skipped and the line, fill, and hit test join the nearest valid data points. |

Despite its name, `nanMode` applies to every invalid data point, including `±Inf`
and non-positive log-axis values.

In both modes:

- **Markers** are never drawn for invalid data points.
- **Auto-ranging** judges each coordinate on its own. A data point with a valid X
  and an invalid Y still extends the X range, so a dropout keeps its timestamp.
  If a dimension has no valid coordinate, the series clears that range.
- **Dash patterns** continue across a gap; the gap contributes no dash length.
- **`MorphTransition`** shows a data point that becomes invalid as a gap
  immediately, and a data point that becomes valid jumps to its target instead of
  animating from `NaN`.
- **Hover** never reports a hit on an invalid data point or across a break.

## Automatic values

Some properties have a default that is computed instead of fixed, such as an
axis label rotation that depends on the side. Assigning `undefined`, or a
binding that evaluates to `undefined`, returns such a property to its default:

```qml
QAccelPlot.Axis {
    label.rotation: autoRotation.checked ? undefined : 45
}
```

Reading the property gives the value in effect, and its change signal fires when
that value changes. Where the value depends on the series using the object, such
as a `Colormap` shared by several series, reading gives `NaN`, an invalid color,
or `null` while the property is unset; each property documents which.

## Composition and overlays

Ordinary QML items can be placed above the grid and series. `DataAnchor` maps
one or two data coordinates to a QML item's geometry, so labels, event lines,
regions, and drag handles follow the data while panning and zooming.

For custom tools, `PlotView` provides [`dataToPixelX()`][data-to-pixel-x],
[`dataToPixelY()`][data-to-pixel-y], [`pixelToDataX()`][pixel-to-data-x],
[`pixelToDataY()`][pixel-to-data-y], and [`isInsidePlotArea()`][is-inside-plot-area].
Accepting a plot mouse event suppresses the default pan.

## Rendering and threads

QML objects and setters run on the UI thread; Qt synchronizes their state to
the Scene Graph render thread. Curve renderers keep persistent Scene Graph
nodes and use precompiled shaders for the active graphics API. The software
backend cannot run these shaders.

Produce data on a worker thread if needed, but never mutate UI objects from it.
Use [`LineCurve::postDataF()`][post-data-f] or a queued call. See
[Background data production](cookbook/background-data.md).

[plot-rect]: api/classQAccelPlot_1_1PlotView.md#property-plotrect-12
[padding]: api/classQAccelPlot_1_1PlotView.md#property-padding-12
[left-padding]: api/classQAccelPlot_1_1PlotView.md#property-leftpadding-12
[top-padding]: api/classQAccelPlot_1_1PlotView.md#property-toppadding-12
[right-padding]: api/classQAccelPlot_1_1PlotView.md#property-rightpadding-12
[bottom-padding]: api/classQAccelPlot_1_1PlotView.md#property-bottompadding-12
[viewport-min]: api/classQAccelPlot_1_1Axis.md#property-viewportmin-12
[viewport-max]: api/classQAccelPlot_1_1Axis.md#property-viewportmax-12
[data-min]: api/classQAccelPlot_1_1Axis.md#property-datamin-12
[data-max]: api/classQAccelPlot_1_1Axis.md#property-datamax-12
[rescale-to-data]: api/classQAccelPlot_1_1Axis.md#function-rescaletodata
[auto-rescale]: api/classQAccelPlot_1_1Axis.md#property-autorescale-12
[range-padding]: api/classQAccelPlot_1_1Axis.md#property-rangepadding-12
[series-x-axis]: api/classQAccelPlot_1_1PlotSeries.md#property-xaxis-12
[series-y-axis]: api/classQAccelPlot_1_1PlotSeries.md#property-yaxis-12
[plot-x-axis]: api/classQAccelPlot_1_1PlotView.md#property-xaxis-12
[plot-y-axis]: api/classQAccelPlot_1_1PlotView.md#property-yaxis-12
[plot-x2-axis]: api/classQAccelPlot_1_1PlotView.md#property-x2axis-12
[plot-y2-axis]: api/classQAccelPlot_1_1PlotView.md#property-y2axis-12
[extra-axes]: api/classQAccelPlot_1_1PlotView.md#property-extraaxes-12
[data-to-pixel-x]: api/classQAccelPlot_1_1PlotView.md#function-datatopixelx
[data-to-pixel-y]: api/classQAccelPlot_1_1PlotView.md#function-datatopixely
[pixel-to-data-x]: api/classQAccelPlot_1_1PlotView.md#function-pixeltodatax
[pixel-to-data-y]: api/classQAccelPlot_1_1PlotView.md#function-pixeltodatay
[is-inside-plot-area]: api/classQAccelPlot_1_1PlotView.md#function-isinsideplotarea
[post-data-f]: api/classQAccelPlot_1_1LineCurve.md#function-postdataf
[line-curve]: api/classQAccelPlot_1_1LineCurve.md
