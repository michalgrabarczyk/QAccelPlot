---
description: "Zoom into a rectangular plot region with a mouse gesture or a custom tool."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Rectangle zoom

Rectangle zoom is disabled by default. Enable it on `Plot` or `PlotView`:

```qml
import QAccelPlot as QAccelPlot

QAccelPlot.Plot {
    rectangleZoom.enabled: true
}
```

- Ctrl + left drag (Command on macOS) selects a region; release to zoom the
  attached axes that allow `Interaction.Zoom`. See
  [Limit interactions per axis](multiple-axes.md#limit-interactions-per-axis).
- Escape cancels. Double-click rescales to the data. Ordinary left dragging pans.
- With [axis limits](axis-limits.md), a rectangle that crosses a bound keeps
  its size and is shifted inside; one larger than the limits shows the limits.
- The selection is clipped to the plot area and must be at least
  `rectangleZoom.minimumSize` logical pixels wide and high, 6 by default.
- `rectangleZoom.modifiers` must match exactly at press time; use
  `Qt.NoModifier` for unmodified dragging. A
  [`SelectionTool`](data-inspection.md#selection) uses Shift + left drag by
  default; if both are set to the same gesture, the `SelectionTool` takes it.
- `rectangleZoom.fillColor` and `border.color` default to the dark palette's
  `rectangleZoomFill` and `rectangleZoomBorder`. Bind them to `Colors.light`
  for a light theme. `border.width` is 1 by default.
- To draw the selection yourself, set `rectangleZoom.visible: false` and bind
  an item in `plot.overlay` to `rectangleZoom.selectionRect`, which is empty
  while no selection is in progress. See
  [Selection](data-inspection.md#selection) for an example.

For a custom tool, call [`zoomToRect()`][zoom-to-rect] with item-local pixels:

```qml
const applied = plot.zoomToRect(Qt.rect(left, top, width, height))
```

It works with gestures disabled and supports logarithmic and reversed axes.
It returns `false` without changing ranges if the part of the rectangle inside the
plot area is below `minimumSize`, or if no axis allows `Interaction.Zoom`.

Complete source: [`examples/plot_types/point_cloud`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/point_cloud)

[zoom-to-rect]: ../api/classQAccelPlot_1_1PlotView.md#function-zoomtorect
