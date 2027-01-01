---
description: "Render hundreds of thousands of unconnected scatter points in QAccelPlot with PointCloud: marker shapes, coloring points by value, color bars, logarithmic axes, hover picking, and streaming from worker threads."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Point clouds

Use [`QAccelPlot.PointCloud`][point-cloud] for scatter data whose points are
not connected. It draws each point as a GPU marker and scales to hundreds of
thousands of points updated every frame. A `LineCurve` with `NoLine` and
markers also draws a scatter plot, but has no per-point values and no
`hoveredIndex`.

## Draw a scatter plot

```qml
QAccelPlot.Plot {
    id: plot
    xAxis: QAccelPlot.Axis { viewportMin: -10; viewportMax: 10 }
    yAxis: QAccelPlot.Axis { viewportMin: -8; viewportMax: 8 }

    QAccelPlot.PointCloud {
        id: samples
        name: "Samples"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        color: "#8065b5ff"
        marker.shape: QAccelPlot.MarkerShape.Circle
        marker.size: 2

        Component.onCompleted: setData([Qt.point(-2, 1), Qt.point(3, 4), Qt.point(1, -3)])
    }
}
```

`marker` takes the same `shape`, `size`, `filled`, and `strokeWidth` as on a
`LineCurve`, except the shape `None`; see
[Marker shapes](styling.md#marker-shapes).

`setData()` takes the same lists as on a `LineCurve`; see
[Basic plot](basic-plot.md).

Overlapping translucent markers blend separately, so dense regions read as
density. Points are drawn in data order.

The default legend shows the marker shape and `color`.

For positions in space, such as a map, lock `yAxis` to `xAxis` so circles
stay round while zooming; see [Aspect ratio lock](aspect-ratio.md).

## Color points by value

Give each point a value and assign a [`Colormap`][colormap]:

```qml
QAccelPlot.PointCloud {
    xAxis: plot.xAxis
    yAxis: plot.yAxis
    colormap: QAccelPlot.Colormap { preset: QAccelPlot.Colormap.Viridis }
}
```

Without a colormap, or without per-point values, every point uses `color`.

The presets are `Viridis`, `Plasma`, `Inferno`, `Magma`, `Grayscale`, and
`Rainbow`; `reversed: true` runs a ramp from its last color to its first. For
a custom ramp, list `GradientStop`s in `stops`. The ramp follows bindings on
their `position` and `color`:

```qml
QAccelPlot.PointCloud {
    colormap: QAccelPlot.Colormap {
        stops: [
            GradientStop { position: 0.0; color: "#fde725" },
            GradientStop { position: 1.0; color: QAccelPlot.Colors.dark.seriesPrimary }
        ]
    }
}
```

`min` and `max` bound the value range. An unset bound is resolved from the
data, so series sharing one colormap can resolve different ranges; it reads `NaN`,
and assigning `undefined` unsets it again.
`setRange(min, max)` sets both with one update. Set `logScale: true`
when the values span decades; values at or below zero then can't be mapped
and don't count toward an unset bound.

From QML, call `setValues()` after `setData()` with one value per point. From
C++, pass values together with the positions:

```cpp
cloud->setDataF(std::move(xyInterleaved), std::move(values), pointCount);
```

`setData()` takes `std::vector<double>` positions and values. Double values,
from `setData()` or QML `setValues()`, are read back exactly and map onto the
colormap as split-precision values (a float high part and a float low part),
so points such as `1e6 + k * 1e-3` take different colors. A `logScale`
colormap maps them at float precision.

`dataValueMin` and `dataValueMax` expose the resolved bounds.

Points whose value the colormap cannot map, a non-finite value or one at or
below zero under `logScale`, use `color`. Set the colormap's
`extremes.invalidColor` to draw them in that color instead, as every series sharing
the colormap does; see [Show missing values](heatmaps.md#show-missing-values).
Points past a fixed `min` or `max` take the ramp end, or the colormap's
`extremes.underColor` and `extremes.overColor`, which can also apply past
thresholds of their own; see
[Highlight clipped values](heatmaps.md#highlight-clipped-values).

## Show a color bar

[`QAccelPlot.ColorBar`][color-bar] draws the series' colormap with ticks for
the resolved value range:

```qml
QAccelPlot.Plot {
    id: plot

    QAccelPlot.PointCloud {
        id: cloud
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        colormap: QAccelPlot.Colormap { preset: QAccelPlot.Colormap.Plasma }
    }

    QAccelPlot.ColorBar {
        series: cloud
        label.text: "Intensity"
        x: plot.plotRect.left + 8
        y: plot.plotRect.top + 8
    }
}
```

- The bar is an ordinary item: position it with `x`, `y`, or anchors. It does
  not reserve layout space, and the default legend sits at the top right of
  the plot area.
- The default bar is vertical, with its minimum at the bottom.
  `orientation: Qt.Horizontal` puts the minimum on the left.
- Set `height` on a vertical bar, or `width` on a horizontal one, to change its
  length. Raise `tickLabelWidth` when the labels of a vertical bar are clipped.
- `ticker` configures the ticks, as on `Axis.ticker`.
- `label` takes `alignment`, `rotation`, `offset`, `padding`, and `delegate`
  as on [`Axis.label`](axis-labels.md). `padding` is measured from the strip's
  outer edge, and the delegate's `parent` is the bar.
- `interactions: QAccelPlot.Interaction.All` lets the user pan the range with
  a left drag (`Interaction.Pan`), zoom it with the wheel (`Interaction.Zoom`),
  and resolve it from the data again with a double-click
  (`Interaction.Rescale`). The default, `Interaction.None`, leaves these
  gestures to the plot below. With any other value, the bar takes every drag
  and double-click on it, and the ones it doesn't allow do nothing. It takes
  only the wheel steps that zoom the range, and leaves the others to the items
  below and around it. The gestures set the colormap's `min` and `max`, so
  leave both unbound.
- `hovered` is `true` while the mouse pointer is over the bar, whatever
  `interactions` allows. The bar draws no highlight itself; bind
  `border.color` to `hovered` for one. A bar that takes hover hides it from
  the plot beneath, so set `hoverEnabled: false` on a bar over the plot area
  to keep series hover and hover inspection working there.

## Stream point data

From a worker thread, hand over complete frames with `postDataF()`, or
`postData()` for doubles, which moves the buffers:

```cpp
// Worker thread
cloud->postDataF(std::move(xy), std::move(values), pointCount);
```

Post no faster than frames are presented; see
[Background data production](background-data.md).

## Animate data changes

Set `enterTransition`, `updateTransition`, and `exitTransition`, as for a
[`LineCurve`](styling.md#animated-data-changes).

- `MorphTransition` moves each kept point to the new position of the same
  index. Values change with it when the old and the new points both have them,
  so the colors blend through the colormap.
- `GrowTransition` raises points from Y = 0, the low edge of the viewport on a
  log Y axis, or from its `baseline`.
- `DrawTransition` shows the points one after another.
- A staggered transition follows the point order. Sort the points, for example
  by X, to sweep across the plot.
- `count`, `pointAt()`, `valueAt()`, the data and value ranges, and inspection
  use the new data from the start of the animation. Hover picks the points as
  drawn.
- `setValues()` animates too. Called after `setData()`, it keeps that
  animation, with the points in their new colors.
- `clearData()` runs the exit transition.

## Invalid points

Non-finite coordinates, and non-positive ones on a logarithmic axis, are not
drawn, not picked, and do not contribute to axis data ranges. They stay in
storage, so indices are stable.

## Hover

`hoveredIndex` is the index of the valid point nearest to the mouse pointer
within `hoverRadius` pixels (default 6) of its marker, or `-1`. Set `hoverColor`
to draw the hovered point in that color, over `color` and the colormap; it is
unset by default. Combine `hoveredIndex` with `pointAt()`, `valueAt()`, and a
`QAccelPlot.DataAnchor` to show a tooltip. Here, `overlay` is a
[clipped layer over the plot area](annotations.md#attach-qml-items-to-data):

```qml
QAccelPlot.DataAnchor {
    readonly property point hovered: samples.hoveredIndex >= 0 ? samples.pointAt(samples.hoveredIndex) : Qt.point(0, 0)
    visible: samples.hoveredIndex >= 0
    xAxis: plot.xAxis
    yAxis: plot.yAxis
    plotRect: Qt.rect(0, 0, overlay.width, overlay.height)
    dataX1: hovered.x
    dataY1: hovered.y
    dataX2: hovered.x
    dataY2: hovered.y

    Text { text: "#" + samples.hoveredIndex }
}
```

Only positions near a point count as inside the series, so stacked series
underneath still receive hover events elsewhere. `pointIndexAt(position)`
applies the hover test to any position in the series item, such as a click,
and returns the index or -1. For the lookup cost, see
[Hover interactions](../performance.md#hover-interactions).

## Limits

- `setData()` keeps doubles and uploads positions relative to an origin near
  the data, so values far from zero such as epoch timestamps stay precise.
  `setDataF()` stores floats.
- The number of drawable points is bounded by the GPU's maximum texture size:
  on a GPU with an 8192-pixel texture limit, about 33 million points without
  values, 22 million with float values, or 16 million with double values, and
  twice that with a 16384-pixel limit. Extra points are not drawn, and a
  warning is logged once. A cloud with double values over the limit draws
  nothing.

Complete source: [`examples/plot_types/point_cloud`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/point_cloud)

[point-cloud]: ../api/classQAccelPlot_1_1PointCloud.md
[colormap]: ../api/classQAccelPlot_1_1Colormap.md
[color-bar]: ../api/classQAccelPlot_1_1ColorBar.md
