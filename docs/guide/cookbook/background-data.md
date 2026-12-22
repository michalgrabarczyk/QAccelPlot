---
description: "Produce QAccelPlot data on a background thread and safely hand off buffers to the UI thread using postDataF, postAppendData, a lock-free queue, and one-batch patterns."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Background data production

Produce large or expensive buffers off the UI thread and hand over only
completed buffers.

## Simplest handoff

[`LineCurve::postDataF()`][post-data-f] can be called from any thread. It moves
the buffer into a queued call that runs [`setDataF()`][set-data-f] on the
curve's thread:

```cpp
void Producer::publish(QAccelPlot::LineCurve* curve)
{
    auto points = buildInterleavedPoints();
    const auto count = static_cast<int>(points.size() / 2);
    curve->postDataF(std::move(points), count);
}
```

For a double buffer, [`postData()`][post-data] runs `setData()` instead.

## Append from a worker

When the worker produces only new data points,
[`postAppendDataF()`][post-append-data-f] or [`postAppendData()`][post-append-data]
adds a batch to the curve instead of replacing its data. A thread that must not
wait or allocate pushes data points into a `LockFreeQueue`; see
[Real-time scrolling data](realtime.md#read-from-a-lock-free-queue).

## One-batch handoff

For high-rate updates that replace all data, keep one pending batch. The worker
prepares the next batch and waits until the UI thread has consumed the previous
one. Once per frame, the UI thread moves the pending batch into the curve. This
bounds memory and skips frames that could never be displayed.

```cpp
DataBatch batch;
if (worker.tryConsume(batch)) {
    curve->setDataF(std::move(batch.points), batch.pointCount);
}
```

If the worker already knows the data ranges, add them to the batch and pass them
as `DataBounds` to skip the
[range scan](../performance.md#data-ranges-are-computed-on-demand) on the UI
thread.

The performance showcase also builds the vertex cache on the worker. Adopt that
only after profiling the simpler handoff.

Complete source: [`examples/showcases/performance`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/showcases/performance)

[post-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-postdataf
[post-data]: ../api/classQAccelPlot_1_1LineCurve.md#function-postdata
[post-append-data]: ../api/classQAccelPlot_1_1LineCurve.md#function-postappenddata
[post-append-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-postappenddataf
[set-data-f]: ../api/classQAccelPlot_1_1LineCurve.md#function-setdataf-26
