---
description: "Build a real-time scrolling QAccelPlot chart with stable axis ranges, frame-synced updates, and efficient data handoff."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Real-time scrolling data

Keep the viewport fixed and replace the visible buffer once per frame.

## Declare a stable viewport

```qml
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.Plot {
    id: plot

    xAxis: QAccelPlot.Axis {
        viewportMin: -20
        viewportMax: 0
        label.text: "Time before present (s)"
    }

    yAxis: QAccelPlot.Axis {
        viewportMin: -2.5
        viewportMax: 2.5
        label.text: "Acceleration (g)"
    }

    QAccelPlot.LineCurve {
        objectName: "vibrationCurve"
        xAxis: plot.xAxis
        yAxis: plot.yAxis
        lineWidth: 2.5
    }
}
```

## Update every frame

Pass each new buffer to [`setDataF()`][set-data-f]:

```cpp
curve->setDataF(std::move(points), pointCount);
```

A rescale fits the data points of the current frame. To fit the nominal window
instead, pass its bounds with the data. This also skips the
[range scan](../performance.md#data-ranges-are-computed-on-demand):

```cpp
constexpr auto bounds = QAccelPlot::PlotSeries::DataBounds{-20.0, 0.0, -2.5, 2.5};
curve->setDataF(std::move(points), pointCount, bounds);
```

If buffer generation is expensive, move it to a worker thread; see
[Background data production](background-data.md).

## Follow the data range

To fit an axis to the data instead of fixing its viewport, set
[`autoRescale`][auto-rescale]. The viewport is refitted on every data update,
including each [`appendData()`][append-data] call:

```qml
yAxis: QAccelPlot.Axis {
    autoRescale: true
}
```

- The fit is exact, as with [`rescaleToData()`][rescale-to-data].
- A panned or zoomed viewport is replaced on the next update. Set
  `autoRescale` to `false` while the user navigates.
- Appending only extends the data range. To let it shrink, set the curve's
  `capacity`, which drops the oldest data points, or replace the buffer with
  [`setDataF()`][set-data-f].
- `replaceData(index, …)` changes one data point, such as a live sample that
  is still being updated. The range can shrink only when that data point
  moves away from its edge.
- Each update scans the data for its range, unless it appends, replaces a
  data point without moving it away from the edge of the range, or passes
  bounds.
- When the last series on the axis is cleared, the viewport is kept.

## Show dropouts as gaps

Write `NaN` for lost or invalid data points instead of repeating or dropping them.
The curve breaks there, and the gap is excluded from auto-ranging and hover:

```cpp
const auto value = packet.valid ? packet.value : std::numeric_limits<float>::quiet_NaN();
points[index * 2] = timestamp;
points[index * 2 + 1] = value;
```

To draw across dropouts instead, set
`gaps.nanMode: QAccelPlot.NanGapMode.Connect`. See
[Invalid data points and gaps](../concepts.md#invalid-data-points-and-gaps).

Complete sources:

- [`examples/data/realtime`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/realtime)
- [`examples/data/missing_data`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/missing_data)

[set-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-setdataf-26
[auto-rescale]: ../api/classQAccelPlot_1_1Axis.md#property-autorescale-12
[append-data]: ../api/classQAccelPlot_1_1LineCurve.md#function-appenddata-12
[rescale-to-data]: ../api/classQAccelPlot_1_1Axis.md#function-rescaletodata
