---
description: "Draw bar charts in QAccelPlot with BarSeries: vertical and horizontal bars, grouped bars, custom baselines, colors by category or through a colormap, hover, animated updates, and C++ data paths."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Bar charts

Use [`QAccelPlot.BarSeries`][bar-series] for bar charts. Each bar is a
(position, value) pair. Changing `barWidth`, `barOffset`, or `baselineValue`
does not re-upload the data.

## Draw bars

```qml
QAccelPlot.Plot {
    id: plot
    xAxis: QAccelPlot.Axis { viewportMin: -0.5; viewportMax: 3.5 }
    yAxis: QAccelPlot.Axis { viewportMin: 0; viewportMax: 10 }

    QAccelPlot.BarSeries {
        name: "Sales"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        Component.onCompleted: setData([4, 7, 5, 9])
    }
}
```

`setData()` takes numbers, placed at positions 0, 1, 2, …, or objects with
`position`, `value`, and an optional `category`:

```qml
setData([{ position: 2020, value: 4 }, { position: 2021, value: 7 }])
```

A `Date` is read as milliseconds since the Unix epoch. `barWidth` is then in
milliseconds too, so set it along with the dates:

```qml
QAccelPlot.BarSeries {
    barWidth: 0.8 * 24 * 60 * 60 * 1000 // 0.8 of a day
    Component.onCompleted: setData([
        { position: new Date(2026, 0, 1), value: 4 },
        { position: new Date(2026, 0, 2), value: 7 }
    ])
}
```

[Date and time](axis-formats.md#date-and-time) shows how to label the axis.

`replaceData(index, position, value)` replaces one bar in place, for example
the latest bar of a live feed. It keeps the bar's category; pass a fourth
`category` argument to change it. Ranged bars cannot be replaced this way.

| Property | Default | Effect |
| --- | --- | --- |
| `barWidth` | 0.8 | Bar width in position-axis data units |
| `barOffset` | 0 | Shift of every bar along the position axis |
| `baselineValue` | 0 | Value the bars start from |
| `minimumWidth` | 1 | Minimum drawn width in pixels |
| `orientation` | `Qt.Vertical` | `Qt.Horizontal` puts positions on the Y axis |

Values below `baselineValue` extend the bar the other way. Set
`baselineValue: -Infinity` to start the bars at the plot edge. On a
logarithmic value axis, a baseline at or below zero also starts at the plot
edge. Fitting the axis to the data then leaves room below the smallest bar: a
decade on a logarithmic axis, otherwise a tenth of the data range's span.

For category labels, use a [`TextTickLabelFormatter`](axis-formats.md) on the
position axis.

## Group bars

Use one series per group member. Split the group width between them and
offset each by its index:

```qml
Repeater {
    model: ["North", "South", "West"]

    QAccelPlot.BarSeries {
        required property int index
        required property string modelData

        name: modelData
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        barWidth: 0.8 / 3
        barOffset: (index - 1) * barWidth
        Component.onCompleted: setData(revenue[index])
    }
}
```

## Give bars their own range

A ranged bar spans from `from` to `to` along the position axis instead of
being centered on a position:

```qml
setData([{ from: 0, to: 1, value: 4 }, { from: 1, to: 5, value: 7 }])
```

`barWidth` and `barOffset` do not apply to ranged bars. A series holds either
ranged bars or position bars: when any object has `from` or `to`, all of them
are ranged. [Histograms](histograms.md) are drawn this way.

## Color bars by category

List the categories in `categories` as `Category` objects and give each bar a
`category`:

```qml
QAccelPlot.BarSeries {
    categories: [
        QAccelPlot.Category { value: 0; name: "Profit"; color: "#4ade80" },
        QAccelPlot.Category { value: 1; name: "Loss"; color: "#f87171" }
    ]
    Component.onCompleted: setData(profit.map((value, month) => ({
        position: month,
        value: value,
        category: value >= 0 ? "Profit" : "Loss"
    })))
}
```

- Each `Category` has an integer `value` and an optional `name`, `color`, and
  [`borderColor`](#outline-bars).
- A bar's `category` is a `value` or, in QML, a `name`. Names resolve when the
  data is set; an unknown name or a non-whole number is ignored with a warning.
- Bars without a category, or whose category has no color or is not listed,
  use `color`.
- `setDataPointCategories()` replaces the bars' categories without changing
  the data.
- The legend shows one row per category.

## Outline bars

`border.width` and `border.color` outline the bars. `border.edges` picks the
edges to stroke, named relative to each bar so they fit both orientations and
bars on either side of `baselineValue`:

| `border.edges` | Strokes |
| --- | --- |
| `BarSeries.AllEdges` (default) | Every edge |
| `BarSeries.ValueEdge` | The end at the bar's value: the top of a vertical bar above `baselineValue`, the bottom of one below it |
| `BarSeries.BaseEdge` | The end at `baselineValue` |
| `BarSeries.Sides` | The two edges along the bar |

Combine flags with `|`, as in `BarSeries.ValueEdge | BarSeries.Sides`. A
category's `borderColor` replaces `border.color` for its bars, so one series
can draw translucent bars with an opaque cap at each value:

```qml
QAccelPlot.BarSeries {
    border.width: 3
    border.edges: QAccelPlot.BarSeries.ValueEdge
    categories: [
        QAccelPlot.Category { value: 0; name: "Profit"; color: Qt.rgba(0.29, 0.87, 0.5, 0.35); borderColor: "#4ade80" },
        QAccelPlot.Category { value: 1; name: "Loss"; color: Qt.rgba(0.97, 0.44, 0.44, 0.35); borderColor: "#f87171" }
    ]
}
```

- The stroke lies inside the bar, so a cap's outer edge is at the value. A bar
  stroked at only one end keeps the full stroke width at that end up to its
  length, with or without `Sides`.
- `borderColor` colors only the stroke, also when a colormap fills the bars.
  Assign `undefined` to fall back to `border.color`.
- `border.width` applies to every category; `hoverColor` recolors the fill
  only.

## Color bars by value

Assign a [`Colormap`][colormap] to color each bar from `colorSource`:

```qml
QAccelPlot.BarSeries {
    colorSource: QAccelPlot.BarSeries.Position
    colormap: QAccelPlot.Colormap {
        preset: QAccelPlot.Colormap.Viridis
        min: 0
        max: 10
    }
}
```

| `colorSource` | Mapped to a color |
| --- | --- |
| `BarSeries.Value` (default) | The bar's value |
| `BarSeries.Position` | The bar's position; for a ranged bar, the middle of its edges as the colormap places them |

- The colormap overrides `color` and the category colors, and the legend shows
  one row for the series; `hoverColor` still marks the hovered bar.
- `min` and `max` work as for [point clouds](point-clouds.md#color-points-by-value).
  An unset bound resolves from the data, and ranged bars contribute both edges.
  `dataValueMin` and `dataValueMax` expose the resolved range.
- Values outside the range take the color at its nearer end, or the
  colormap's `extremes.overColor` and `extremes.underColor`, which can also
  apply past thresholds of their own; see
  [Highlight clipped values](heatmaps.md#highlight-clipped-values).
- `barOffset` does not move a bar's position on the colormap.
- A bar whose color source the colormap cannot map, a non-finite value or,
  under `logScale: true`, one at or below zero, keeps `color` or its category
  color and doesn't count toward an unset bound. Set the colormap's
  `extremes.invalidColor` to draw such bars in that color instead; see
  [Show missing values](heatmaps.md#show-missing-values).
- A [`ColorBar`](point-clouds.md#show-a-color-bar) keys the series. To key a
  heatmap with a histogram of its values instead, see
  [Use a histogram as a color bar](histograms.md#use-a-histogram-as-a-color-bar).

## Hover

`hoveredIndex` is the bar under the mouse pointer, or -1. `barAt(index)`
returns its `position`, `value`, `category`, and `categoryName`; a ranged bar has `from` and
`to` instead of `position`. Set `hoverColor` to highlight it; it is unset by
default, which draws no highlight.
`minimumWidth` also widens the hover area.
`barIndexAt(position)` returns the bar at any position in the series item, such
as a click, or -1.

## Animate data changes

Set `enterTransition`, `updateTransition`, and `exitTransition`, as for a
[`LineCurve`](styling.md#animated-data-changes).

- `GrowTransition` grows added bars from `baselineValue`, and shrinks removed
  bars to it. When the value axis cannot place the baseline (infinite, or at or
  below 0 on a log axis), they grow from the edge the bars are drawn from.
- `MorphTransition` moves each kept bar to its new position and value.
- `DrawTransition` shows the bars one after another.
- Bars that change between ranged and (position, value) all enter.
- `count`, `barAt()`, the data ranges, hover, and inspection use the new data
  from the start of the animation.
- `replaceData()` shows the new bar at once; `clearData()` runs the exit
  transition.
- While a transition is enabled, the float paths store doubles.

## Feed data from C++

Pass a vector of interleaved `(position, value)` pairs to `setData()`:

```cpp
// Three bars: 4 at position 0, 7 at position 1, 5 at position 2.
auto data = std::vector<double>{0.0, 4.0, 1.0, 7.0, 2.0, 5.0};
bars->setData(std::move(data), 3);
```

`setData()` keeps doubles and uploads them relative to an origin near the
data, so large positions such as epoch timestamps stay precise.

Ranged bars are interleaved `(from, to, value)` triples passed to
`setRangedData()`, or to `postRangedData()` from a worker thread.

For the highest throughput, use `setDataF()`, or `postDataF()` from a worker
thread; see the
[Performance guide](../performance.md).

## Invalid bars

A bar with a NaN or infinite position, or a NaN value, is not drawn. An
infinite value reaches the plot edge. In a QML list, a coordinate that is
neither a number nor a `Date` counts as NaN and logs a warning.

Complete source: [`examples/plot_types/bar_chart`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/bar_chart)

[bar-series]: ../api/classQAccelPlot_1_1BarSeries.md
[colormap]: ../api/classQAccelPlot_1_1Colormap.md
