---
description: "Configure QAccelPlot axis tick labels — date/time formatting, categorical text labels, logarithmic scales, units with SI prefixes, tick placement, explicit tick positions, and custom JavaScript formatters."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Axis formats

Axis values remain numeric. A formatter changes only the displayed tick text.

## Date and time

Use milliseconds since the Unix epoch as X values and attach a
`QAccelPlot.DateTimeTickLabelFormatter`:

```qml
xAxis: QAccelPlot.Axis {
    viewportMin: traceStart
    viewportMax: traceEnd

    ticker.tickLabelFormatter: QAccelPlot.DateTimeTickLabelFormatter {
        dateTimeFormat: "hh:mm:ss.zzz"
    }
}
```

Supply epoch values through `setData()`, which keeps double precision; the `F`
APIs store floats. In QML, convert a `Date` with `getTime()`; the `setData()` of
`LineCurve`, `PointCloud`, `BarSeries`, and `RectangleSeries` also takes it as is.

Labels show local time, and ticks sit at round local times and dates: every 15
minutes, 6 hours, Monday, 3 months, and so on. Ticks are never closer than the
smallest unit `dateTimeFormat` shows, so with `"hh:mm"` an axis zoomed inside one
minute may have no tick in view. To follow the zoom level, choose the format in
a `tickLabel` function, which lifts this minimum. `tickStep` counts 30 days per
month and 365 per year:

```qml
ticker.tickLabelFormatter: QAccelPlot.DateTimeTickLabelFormatter {
    readonly property real day: 24 * 60 * 60 * 1000
    tickLabel: function (time, tickStep) {
        return Qt.formatDateTime(new Date(time), tickStep < day ? "d MMM hh:mm" : "d MMM yyyy")
    }
}
```

## Categories

Map integer coordinates to labels with `QAccelPlot.TextTickLabelFormatter`:

```qml
xAxis: QAccelPlot.Axis {
    viewportMin: 0
    viewportMax: 6
    ticker.tickCount: 6
    ticker.subtickCount: 0
    ticker.tickLabelFormatter: QAccelPlot.TextTickLabelFormatter {
        labels: ["Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"]
    }
}
```

The data points still use X coordinates `0` through `6`. Zoomed in, the axis
still ticks only at whole numbers, so each category is labeled once.

## Logarithmic axes

Enable a base-10 logarithmic mapping:

```qml
xAxis: QAccelPlot.Axis {
    viewportMin: 20
    viewportMax: 20000
    logScale: true
}
```

A logarithmic range is positive. A viewport bound at or below 0 moves to where
[`rescaleToData()`][rescale-to-data] would put it: 0–1000 becomes 5–1000 for
data from 5 to 1000. Without data, the range spans three decades: 1–1000.

The default `NumericTickLabelFormatter` labels each decade tick as a power of
ten, such as `10⁻³` and `10²`. Zoomed in so that no decade is visible, as in
20–80, the axis labels linear round values instead: `20`, `40`, `60`, `80`.

## Units and SI prefixes

[`QAccelPlot.UnitTickLabelFormatter`][unit-formatter] writes values in a unit
with an SI unit prefix that follows the visible range. The data stays in the
base unit:

```qml
xAxis: QAccelPlot.Axis {
    viewportMin: 0
    viewportMax: 0.004
    label.text: "Distance"

    ticker.tickLabelFormatter: QAccelPlot.UnitTickLabelFormatter {
        unit: "m"
    }
}
```

The tick labels read `0` to `4` and the axis label `Distance (mm)`. Zoomed in
to 0–0.000004, they switch to µm.

| Property | Effect |
| --- | --- |
| `unit` | Base unit symbol of the values, such as `"m"`. |
| `unitPosition` | `AxisLabel` (default): the axis label shows the prefixed unit. `TickLabels`: each tick label carries it, as in `2 mm`. |
| `prefixMode` | `LargestMagnitude` (default): the largest prefix that keeps the largest visible tick at 1 or more, shared by all tick labels. `Fixed`: `fixedPrefix` at every zoom level. `Custom`: the symbol returned by `customPrefix(min, max, ticks)`. `PerTick`: each tick label picks its own prefix and carries the unit, as in `500 mm`, `1.0 m`. |
| `allowedPrefixes` | Prefix symbols to choose from, with `""` for the bare unit. Default: every power-of-1000 prefix from `q` to `Q`, and `""`. `[]` turns prefixing off. Assign `undefined` to restore the default. |
| `decimals` | Decimal places of every tick label, counted in the prefixed unit: `2` gives `12.35 mm`. See [Decimal places](#decimal-places). |

On a logarithmic axis, a shared prefix keeps the decade ticks as powers of ten
in the prefixed unit; `PerTick` writes each decade as a plain number, such as
`1 kHz`, `10 kHz`, `100 kHz`, `1 MHz`.

The axis label combines `label.text` and the read-only `label.unitText` with
`label.unitFormat`, `"%1 (%2)"` by default: `"%1 [%2]"` paints
`Distance [mm]`. A `label.delegate` binds `label.unitText` to show the unit.
Color bars work the same way. `Axis.formatValue()`, used by tooltips, the
crosshair, and the inspector, appends the prefixed unit: `12.3 mm`.

Complete source: [`examples/axes/unit_tick_labels`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/unit_tick_labels)

## Decimal places

Tick labels get as many decimals as the tick step needs. Set `decimals` on any
formatter, including the default one, to pin them:

```qml
yAxis: QAccelPlot.Axis {
    viewportMin: 0
    viewportMax: 1
    ticker.tickLabelFormatter.decimals: 2   // 0.00, 0.20, 0.40, ...
}
```

Assign `undefined` to return to automatic decimals; `decimals` reads `-1`
meanwhile. The numeric and unit formatters honor it. Date/time and text
labels, a `tickLabel` function, powers of ten on a logarithmic axis, and the
`Axis.formatValue()` readouts of tooltips, the crosshair, and the inspector
ignore it.

## Tick placement

`ticker.tickPlacement` decides where the labeled major ticks go:

```qml
xAxis: QAccelPlot.Axis {
    ticker.tickPlacement: QAccelPlot.TickPlacement.Bounds
}
```

| Value | Ticks and major grid lines |
| --- | --- |
| `RoundValues` (default) | Round values: 1, 2, 5 × 10ⁿ steps, decades on a logarithmic axis, or round times and dates for [date-time labels](#date-and-time). |
| `Bounds` | Two bound ticks at the lower and upper viewport bound, which follow pan and zoom. No calculated subtick marks. |
| `RoundValuesAndBounds` | The round-value ticks and subticks plus the two bound ticks. |

Subgrid lines are at the subticks. With `Bounds` they are also at the round
values, so the plot can still be read between the two bounds; `subtickCount: 0`
removes them.

Bound labels resolve to a thousandth of the visible span, rounded up to a
power of ten, so close bounds such as `1000.00100` and `1000.00200` still
differ. They sit inside the axis ends; when the two overlap, the upper one is
hidden. A unit formatter picks its prefix from the bounds. On a logarithmic
axis each bound label is a plain number with at least three significant digits
of its own value, such as `0.0132`, `45.7`, and `4573`, so a low bound several
decades down is not rounded to zero.

With `RoundValuesAndBounds` on a linear axis, round labels take the decimals
of the bound labels, as in `-0.137 | 0.000 0.200 0.400 0.600 | 0.663`; a pinned
`decimals` applies to all labels. Decades on a logarithmic axis stay powers of
ten. A round tick exactly at a bound
merges into the bound tick, and a round label that would overlap a bound label
is hidden while its mark stays.

## Explicit tick positions

`ticker.tickValues` and `ticker.subtickValues` list the data-space values of
the major ticks and the subticks. Tick marks, tick labels, and grid lines all
follow them. Bound to the viewport, they keep the grid still on screen while
the range changes:

```qml
yAxis: QAccelPlot.Axis {
    readonly property real span: viewportMax - viewportMin

    autoRescale: true
    ticker.tickValues: [viewportMin, viewportMax]
    ticker.subtickValues: [1, 2, 3, 4].map(i => viewportMin + span * i / 5)
}
```

Each list works on its own:

| List | `tickValues` | `subtickValues` |
| --- | --- | --- |
| Unset (default) or `undefined` | Calculated ticks. | Calculated subticks. With `tickValues` set, they include the round values it replaces. |
| `[]` | No ticks, except the bound ticks `tickPlacement` adds. | No subticks. |
| Values | Ticks at these values, whatever `tickCount` says. | Subticks at these values, whatever `subtickCount` says. |

Values outside the viewport are skipped, so a fixed list such as
`[0, 25, 50, 75, 100]` also works on an axis that pans and zooms.

On a linear axis the labels share the decimals their values need, as in
`0.0 | 12.7 | 50.0`, up to one more than bound labels have. On a logarithmic
axis a power of ten is labeled as one, and any other value as a plain number
with at most three significant digits; while no power of ten is visible, labels
follow the linear rule, as in `1000.2 | 1000.4`. Pin [`decimals`](#decimal-places) to
keep labels bound to the viewport at a steady width.

Choose by what the ticks should follow:

- **`tickPlacement`**: round values, the viewport bounds, or both. The ticks
  need no binding, and overlapping bound labels are hidden.
- **Explicit values**: positions only the application knows, such as equal
  parts of the plot or the levels of a specification.
- **Both**: `tickPlacement` adds its bound ticks to `tickValues`, and `Bounds`
  still draws explicit ticks and subticks.

The **Fixed grid** page of
[`examples/axes/tick_formats`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/tick_formats)
shows a live chart with such a grid.

## Application-specific labels

For custom text, assign a JavaScript function to a formatter's
[`tickLabel`][tick-label] property. It runs for every tick label, so keep it
cheap:

```qml
yAxis: QAccelPlot.Axis {
    viewportMin: 18
    viewportMax: 26
    label.text: "Temperature"

    ticker.tickLabelFormatter: QAccelPlot.NumericTickLabelFormatter {
        tickLabel: function (temperature) {
            return temperature.toFixed(1) + " °C"
        }
    }
}
```

Complete source: [`examples/axes/tick_formats`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/tick_formats)

[rescale-to-data]: ../api/classQAccelPlot_1_1Axis.md#function-rescaletodata
[tick-label]: ../api/classQAccelPlot_1_1TickLabelFormatter.md#property-ticklabel-12
[unit-formatter]: ../api/classQAccelPlot_1_1UnitTickLabelFormatter.md
