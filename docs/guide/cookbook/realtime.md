---
description: "Build a real-time scrolling QAccelPlot chart: append new data points, bound the history, scroll the axis, and read from worker threads or a lock-free queue."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Real-time scrolling data

Append only the new data points, bound the history with `capacity`, and let the
X axis scroll with `autoScroll`.

## Declare the plot

```qml
import QtQuick
import QAccelPlot as QAccelPlot

QAccelPlot.Plot {
    id: plot

    xAxis: QAccelPlot.Axis {
        autoScroll.span: 20
        label.text: "Time (s)"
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
        capacity: 60000
        lineWidth: 2.5
    }
}
```

[`capacity`][capacity] is the largest number of data points the curve keeps, here
5 minutes at 200 data points per second. A full curve drops its oldest data
points, so index 0 is always the oldest one kept. The default, 0, keeps all.

## Append new data points

Pass the data points that arrived since the last call as one batch of interleaved
XY values:

```cpp
const auto points = std::vector<double>{x0, y0, x1, y1};
curve->appendData(points, 2);
```

Each batch notifies and repaints once, so one batch per frame is cheaper than one
call per data point. The thread that has the data decides which function to use:

| Data arrives | Use |
| --- | --- |
| On the UI thread | [`appendData()`][append-data] |
| On a worker thread, in batches | [`postAppendData()`][post-append-data], which moves the buffer to the UI thread |
| On a thread that must not wait or allocate, such as a driver or audio callback | A [`LockFreeQueue`](#read-from-a-lock-free-queue) |

[`appendDataF()`][append-data-f] and [`postAppendDataF()`][post-append-data-f] take
floats, which use less memory. Keep doubles for timestamps with a large offset,
such as Unix-epoch times.

To append once per frame, connect to `QQuickWindow::afterAnimating`, as the
example does. See [Append to a curve](../performance.md#append-to-a-curve) for
the cost.

## Read from a lock-free queue

Create a [`LockFreeQueue`][lock-free-queue] with two values per item, X and Y, and
share it with the curve:

```cpp
auto queue = std::make_shared<QAccelPlot::LockFreeQueue<double>>(65536, 2);
curve->setInputQueue(queue);

// On the producer thread, with interleaved XY values:
const auto accepted = queue->tryPush(values, count);
```

- `tryPush()` never waits, locks, or allocates. Only one thread may push.
- The curve takes all waiting data points once per frame. While none arrive, it
  checks the queue on a timer and doesn't repaint.
- A full queue refuses new data points: `tryPush()` returns how many it accepted,
  and `refusedCount()` counts the others. Choose a size that covers the longest
  time the UI thread may be busy. The curve connects across the lost data points.
- A `LockFreeQueue<float>` uses less memory, but its X values hold only 2^24
  evenly spaced steps from zero, about 6 minutes at 48 kHz.

## Scroll and pause

The viewport ends at the newest value of any series on the axis, also before a full
[`autoScroll.span`][auto-scroll-class] of data exists.

- Panning and [rectangle zoom](rectangle-zoom.md) set `autoScroll.paused`. Data
  still arrives, but a curve with a `capacity` keeps dropping its oldest data points.
- The mouse wheel changes the visible span and keeps scrolling.
- A double-click resumes with the configured span.
- An axis with a log scale doesn't scroll.

Set `autoScroll.paused` from your own controls:

```qml
Button {
    text: plot.xAxis.autoScroll.paused ? "Resume" : "Pause"
    onClicked: plot.xAxis.autoScroll.paused = !plot.xAxis.autoScroll.paused
}
```

## Follow the data range

To fit the Y axis to the data instead of fixing its viewport, set
[`autoRescale`][auto-rescale]. The viewport is refitted on every data update,
including each append:

```qml
yAxis: QAccelPlot.Axis {
    autoRescale: true
}
```

- The fit is exact, as with [`rescaleToData()`][rescale-to-data].
- A panned or zoomed viewport is replaced on the next update. Set
  `autoRescale` to `false` while the user navigates.
- The fit covers all data points kept, not only the visible ones. Without a
  `capacity`, appending only extends the data range.
- An axis can't combine it with `autoScroll.span`, which wins and logs a warning.
- `replaceData(index, …)` changes one data point, such as a live sample that
  is still being updated. The range can shrink only when that data point
  moves away from its edge.
- Replacing the data scans it for its range, unless you pass
  [its bounds](../performance.md#data-ranges-are-computed-on-demand). Appending
  doesn't scan it again.
- When the last series on the axis is cleared, the viewport is kept.

## Replace the whole window

A source that delivers a complete window each time, such as a sweep or a
spectrum, replaces the data with [`setDataF()`][set-data-f]:

```cpp
curve->setDataF(std::move(points), pointCount);
```

If building the buffer is expensive, move it to a worker thread; see
[Background data production](background-data.md).

## Show dropouts as gaps

Write `NaN` for lost or invalid data points instead of repeating or dropping them.
The curve breaks there, and the gap is excluded from auto-ranging and hover:

```cpp
const auto value = packet.valid ? packet.value : std::numeric_limits<double>::quiet_NaN();
points.push_back(timestamp);
points.push_back(value);
```

To draw across dropouts instead, set
`gaps.nanMode: QAccelPlot.NanGapMode.Connect`. See
[Invalid data points and gaps](../concepts.md#invalid-data-points-and-gaps).

Complete sources:

- [`examples/data/realtime`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/realtime)
- [`examples/data/lock_free_queue`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/lock_free_queue)
- [`examples/data/missing_data`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/missing_data)

[set-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-setdataf-26
[capacity]: ../api/classQAccelPlot_1_1LineCurve.md#property-capacity-12
[append-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-appenddataf
[post-append-data]: ../api/classQAccelPlot_1_1LineCurve.md#function-postappenddata
[post-append-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-postappenddataf
[lock-free-queue]: ../api/classQAccelPlot_1_1LockFreeQueue.md
[auto-scroll-class]: ../api/classQAccelPlot_1_1AxisAutoScroll.md
[auto-rescale]: ../api/classQAccelPlot_1_1Axis.md#property-autorescale-12
[append-data]: ../api/classQAccelPlot_1_1LineCurve.md#function-appenddata-12
[rescale-to-data]: ../api/classQAccelPlot_1_1Axis.md#function-rescaletodata
