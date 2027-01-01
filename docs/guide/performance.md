---
description: "QAccelPlot performance guide — data-ingestion API comparison, streaming appends, efficient buffer strategies, worker-thread handoff, hover cost analysis, and the Performance Lab."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Performance

Typically 1–10M points can be replaced and drawn every frame at 60 FPS; above
that, frames stop being smooth. Where a plot lands in that range depends on
point count, update rate, data conversion, range scans, series count, line
style, effects, window size, graphics backend, and refresh rate. Measure a
workload that matches your application, for example in the
[Performance Lab](#performance-lab).

## Select the data path

| API | Use it when | Cost |
| --- | --- | --- |
| [`setData(points)` or `setData(xs, ys)`][set-data-points] in QML | Data originates in QML | Conversion of every data point; `Qt.point(x, y)` and separate lists are faster than `[x, y]` and `{ x, y }` |
| [`setData(xs, ys)`][set-data-vectors] in C++ | C++ data is in separate double vectors | Allocation and interleaving |
| [`setData(std::vector<double>&&, count)`][set-data-moved] | C++ data is interleaved doubles | Moved, then converted to floats for the GPU |
| [`setDataF(const float*, count)`][set-data-f-copy] | Interleaved floats stay caller-owned | One copy into a reusable buffer |
| [`setDataF(std::vector<float>&&, count)`][set-data-f-moved] | Interleaved floats, on the curve's thread | Moved, no copy |
| [`postDataF()`][post-data-f] or [`postData()`][post-data] with a float or double vector | A worker thread owns the completed buffer | Queues the moved-buffer handoff |
| [`appendData()`][append-data] or `appendDataF()` with a batch | Only new data points arrive | [In proportion to the batch](#append-to-a-curve) |

Start with [`setDataF(std::vector<float>&&, count)`][set-data-f-moved] for large
C++ data sets that change completely, and append to a curve that only grows or scrolls.

Use a [`setData()`][set-data-points] overload for Unix-epoch timestamps, large
coordinates, or small differences at a large offset. These paths keep doubles
and rebase the GPU buffer so nearby values stay distinct. The `F` APIs store
floats.

The table shows `LineCurve`. Every series has `setData()`,
`setDataF()`, `postData()`, and `postDataF()` overloads for its own record layout.

A `LineCurve` builds its own vertex buffer. Updates with the same point count
reuse it, and a growing point count writes vertices only for the added points.

## Append to a curve

Appending to a `LineCurve` costs CPU time and uploads in proportion to the new
data points, not to the whole curve:

- The upload covers the texture rows that hold new data points. A row of a large
  curve holds 4,096 data points, or 32 KB.
- A curve with a `capacity` overwrites its oldest data points on the GPU, and its
  memory use stays bounded.
- A curve without a limit reserves room on the GPU and doubles it when it runs
  out. Only that append uploads all data points.

It doesn't matter whether batches come from `appendData()` or `postAppendData()`.
The other series with `appendData()` upload all their data after each call.

Some features of a `LineCurve` still cost CPU time for every data point of the
curve on each append ([#362](https://github.com/michalgrabarczyk/QAccelPlot/issues/362)):

| Feature | Work per append |
| --- | --- |
| `DashLine` | Rewrites and uploads all vertices, also whenever the viewport moves |
| `GradientFill` | Scans all data points to rebuild the fill |
| `gaps.nanMode: NanGapMode.Connect` | Filters and uploads all data points |

Step modes, markers, gradient strokes, glow, and fade trails don't add such work.

These changes upload all data points:

- `setData()`, `replaceData()`, and a changed `capacity`
- A curve of doubles whose viewport has moved far from the origin its GPU buffer
  is relative to
- Every append in a build without the private Qt API; see
  [Select the texture upload mode](#select-the-texture-upload-mode)

## Append to a heatmap

[`appendRows()` and `appendColumns()`](cookbook/heatmaps.md#scroll-by-appending) of a
`HeatmapSeries` also upload only the texture rows that hold new cells, and with a
`capacity` they overwrite the oldest cells on the GPU. These changes upload all
cells:

- The first append in a direction
- An append that outgrows the texture, which then doubles its room
- `setValues()`
- Every append in a build without the private Qt API

## Data ranges are computed on demand

No setter scans the data for its range. After an update, a series scans its
records the first time something reads the range:

| Reader | Scans |
| --- | --- |
| [`rescaleToData()`][rescale-to-data], `rescaleAllAxes()`, a double-click | On the first call after a data update |
| An axis with [`autoRescale`][auto-rescale] or an unpaused `autoScroll` | On every data update |
| [`dataMin`][data-min] / [`dataMax`][data-max], or a binding to them | On every data update that is followed by a read |
| A `LineCurve` gradient with an unset `valueMin` or `valueMax` | On every data update of that curve |

[`appendData()`][append-data] widens a computed range without a rescan.
`replaceData()` does too, unless the replaced data point moves away from an edge
of the range. A full curve with a `capacity` drops data points, so with an increasing
X every append can shrink its X range. Reading a range then scans a small part of the
data, not all of it.

To skip the scan when the data ranges are already known, pass them with the data:

```cpp
const auto bounds = QAccelPlot::PlotSeries::DataBounds{xMin, xMax, yMin, yMax};
curve->setDataF(std::move(points), pointCount, bounds);
```

The given ranges describe that update only. A change that affects which values are
valid, such as switching an axis to a logarithmic scale, discards them. So does
dropping data points at the `capacity` of a series.

## Build buffers efficiently

- For the `F` paths, store points as interleaved floats: `[x0, y0, x1, y1, ...]`.
- Reserve or resize the vector once before filling it.
- Move the completed vector instead of copying it.
- Publish no faster than the display presents frames.
- When only some data points are new, append those instead of rebuilding the
  window, as in the
  [`realtime` example](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/realtime).

## Keep work off the UI thread

Generate data on a worker thread and hand off only completed buffers, using
[`postDataF()`][post-data-f], [`postData()`][post-data], or a queued call. Never write to a `QQuickItem` from
the worker. If producers are faster than the display, keep at most one pending
replacement. Appended batches must all arrive, so post them with
[`postAppendData()`][post-append-data]. See
[Background data production](cookbook/background-data.md).

## Optional rendering costs

### Hover interactions

Hover cost per mouse move:

| Series | Cost |
| --- | --- |
| `LineCurve` | Builds one bounding box per 512 points on the first move after a data change, then tests the segments and markers in the boxes near the cursor. Appending keeps the boxes of older points. |
| `PointCloud`, `RectangleSeries` | Tests every record, roughly 1–2 ms per million, until those scans have cost as much as a spatial index. The index is then built, and later moves test only nearby records. Data replaced every frame never builds one. |
| `BarSeries`, `ErrorBarSeries`, `CandlestickSeries` | Builds a grid on the first move after a data change, then tests nearby records. |

A `RectangleSeries` also tests every rectangle spanning more than 64 grid
cells, so many long rectangles make its lookup `O(N)`.

Set `hoverEnabled: false` to turn hover off for one series. Set the environment
variable `QACCELPLOT_HOVER_ENABLED=0` to turn it off for every series and axis,
for example in streaming-only views.

### Other rendering costs

- Markers add geometry and fragment work per visible point. Fragment work grows
  with marker size; `MarkerShape.Pixel` markers shade one pixel per point and
  suit very dense scatter plots.
- A `PointCloud`, `HeatmapSeries`, or `BarSeries` whose `Colormap` leaves `min`
  or `max` unset scans every value on each data update to resolve the range. Set
  both when the bounds of streaming values are known. Appending to a
  `HeatmapSeries` scans only the new cells.
- Gradient effects add material and domain work.
- Transitions update intermediate data while animating.
- Many series add per-node and per-material overhead at the same total point
  count.
- Larger windows and high-DPI displays add fragment work.

Changing line width, marker size, or color is cheaper than changing data, but
still schedules a redraw.

## Use a hardware backend

Curves require a hardware Qt Quick Scene Graph backend: OpenGL, OpenGL ES,
Direct3D 11/12, Vulkan, or Metal. The software backend skips curve rendering and
emits a warning. When a curve is blank or slow, check `QSG_RHI_BACKEND`,
`QT_QUICK_BACKEND`, remote-desktop sessions, and GPU drivers.

## Select the texture upload mode

Series data lives in a GPU data texture. How live updates reach it depends
on `QACCELPLOT_USE_QT_PRIVATE_API`:

| Mode | Upload | Use when |
| --- | --- | --- |
| `ON` (default when `Qt6::QuickPrivate` is found) | Updates the texture in place; appending to a `LineCurve` or `HeatmapSeries` uploads only the changed rows | Large data sets updated every frame, and streaming |
| `OFF` | `QQuickWindow::createTextureFromImage()` recreates the texture with all data | Private Qt dependencies are unacceptable for packaging |

Both modes offer the same API and draw the same plot. No private Qt types appear in
public headers or ABI. Gradient textures always use the public path.

Compare both modes with your workload, or build the
[Performance Lab](#performance-lab) once with each value.

## GPU texture limit

How many points or records a series draws, and how large an image export can
be, depend on the GPU's maximum texture size. With
`QACCELPLOT_USE_QT_PRIVATE_API=ON`, QAccelPlot asks Qt for that limit on every
backend. With `OFF`, it asks only OpenGL and OpenGL ES, and assumes 8192 on
Direct3D, Vulkan, and Metal.

The `QACCELPLOT_MAX_TEXTURE_SIZE` environment variable lowers the limit, for
example to `4096` for a Vulkan GPU in an `OFF` build, or to try capacity limits
on a desktop GPU. A value above the GPU's limit has no effect. QAccelPlot reads
the variable once, when a plot first renders.

## Performance Lab

[`examples/showcases/performance`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/showcases/performance)
streams a `LineCurve`, a `PointCloud`, a `RectangleSeries`, a `BarSeries`, and
a `HeatmapSeries`, one per tab, with options for record and series count,
ingestion API, hover, and rendering. Change one option at a time.

When the settings change, a worker thread generates a loop of up to 1 GB of
frames. It then plays the loop forward and backward, copying one frame into
each dataset, so the measurements exclude the cost of computing the data.

### Vsync

The **Vsync** switch in the **Display** section is on by default and applies
without reloading the page. `--vsync=off` turns it off at startup.

- **On** shows what users see. Each frame waits for the next refresh, so
  frame intervals are whole refreshes and FPS comes in steps: 60, 30, or 20 at
  60 Hz, or a mix such as 40, where intervals of one and two refreshes
  alternate. A LineCurve of 10M points that runs at 49 FPS with vsync off runs
  at 40 FPS with it on.
- **Off** measures headroom above the refresh rate. A frame presented without
  vsync may tear or never be displayed.

### Metrics

FPS counts only frames that show a dataset not shown before; redraws without
new data count only in **all presents**. Frame intervals below are between
frames with new data. The panel updates once per second, and percentiles cover
the last 10 s. Intervals that overlap loading, after a settings change or tab
switch, are left out; **cold cost** measures loading instead.

| Card | Meaning |
| --- | --- |
| **FPS** | Frames with new data per second, shown against the refresh rate when vsync is on |
| **Frame p99** | 99th percentile of the frame interval; the target is one refresh period |
| **GPU** | Median GPU time per frame from Qt's timestamps, against one refresh period. Needs Qt 6.6 or newer, a build with the private Qt API (`QACCELPLOT_USE_QT_PRIVATE_API=ON`, the default), and a backend that reports timestamps; n/a otherwise |

The strip below the cards shows the last 240 frame intervals, each rounded to
whole refreshes: one refresh, missed one, or a hitch of three or more.

| Group | Row | Meaning |
| --- | --- | --- |
| Smoothness | p50, p95, max | Frame interval percentiles and the longest interval |
| | 1% low | FPS over the slowest 1% of intervals |
| | hitches | Intervals of at least three times the median, per minute |
| | missed | Refreshes missed per second; n/a with vsync off |
| Frame cost | GUI | GUI thread, from the window's update request, before polish, to the end of animation. Includes applying the dataset and polish. Time blocked waiting for the render thread counts as idle |
| | sync | GUI thread blocked while the scene graph synchronizes |
| | render | Render thread CPU, from the end of sync until the frame's commands are recorded |
| | swap | Render thread, from submitting the frame to the end of the swap. Includes waiting for a free buffer and, with vsync on, for the refresh. On Direct3D 11, Qt issues the recorded commands, data uploads included, only at submit, so their driver cost counts here and render stays small |
| | dataset | Bytes per dataset |
| Data | updates | Datasets applied per second |
| | throughput | Points, rectangles, bars, or heatmap cells updated per second |
| | all presents | Every swap per second, with or without new data |
| | data copy | Worker time to copy one frame into a dataset. The worker copies the next dataset while one waits, so this limits the update rate only when it exceeds the frame time |
| | cold cost | From the start of loading to the swap of the first frame with data for the new settings |
| Headroom | GUI idle | Share of time the GUI thread spends outside the GUI and sync stages |
| | process CPU | Process CPU time over wall time; 100% is one busy core |
| | latency | Median and 95th percentile of the time from applying a dataset to the swap of the first frame that shows it. With vsync it is mostly frame queueing: about two refreshes even for a fast page. The swap is a lower bound on when the frame reaches the display |
| | input | Median time from a mouse press, move, or wheel event to the swap of the next frame |

Frame cost rows are medians per frame over the last second. A ▲ marks the
**GPU** card or a GUI, sync, or render stage more than 10% above one refresh
period, so a stage at about one refresh does not flicker with timing jitter.
**Swap** is never marked: with vsync on, it waits for the refresh and reads
about one refresh even when the GPU is nearly idle. When the GPU falls behind,
the wait grows here too; compare the **GPU** card for GPU cost.

### Benchmark mode

`--benchmark <report.json>` runs one page without input, writes a JSON report,
and exits:

```sh
QAccelPlotExamplePerformance --page heatmapSeries --count 10000000 --vsync=off --benchmark heatmap-10m.json
```

| Flag | Default | Meaning |
| --- | --- | --- |
| `--benchmark <path>` | | Report path; missing directories are created. Every other flag except `--page` and `--vsync` requires it |
| `--page <name>` | `lineCurve` | `lineCurve`, `pointCloud`, `rectangleSeries`, `barSeries`, or `heatmapSeries` |
| `--count <n>` | page default | Records across the page's series, up to the page's maximum |
| `--series <n>` | page default | Series the records are split across |
| `--ingestion <name>` | `floatMove` | `floatMove` (`setDataF()`, moved), `floatCopy` (`setDataF()`, copied), `doubleMove` (`setData()`, moved), or `floatPost` (`postDataF()`) |
| `--vsync=off` | on | Presents without vsync |
| `--warm-up-seconds <s>` | 3 | Seconds after loading ends before recording starts |
| `--run-seconds <s>` | 10 | Seconds recorded |
| `--ramp` | off | Runs the [capacity ramp](#capacity-ramp) |

The run waits for loading to end, warms up, and records the panel's one-second
snapshots. If loading starts again, the warm-up and run start over. It prints
one line to stderr and exits with status 0, or with status 1 when an option is
invalid, the page is still loading after 60 s, or the report cannot be
written.

The report holds the settings, `qtVersion`, `graphicsBackend`,
`refreshRateHz`, a `summary` of the run, and the per-second `snapshots`. Both
use the same metric keys, such as `fps`, `frameP95Ms`, `dataToScreenP50Ms`,
and `gpuMs`, with `null` where a metric is unavailable. In the summary, rates
and shares are time-weighted means; percentiles, 1% low, and hitches cover
every interval of the run; and stage, input, and copy times are medians of the
per-second values.

Close other heavy applications: a run measures the whole machine.

### Capacity ramp

`--ramp` runs each of the page's count presets, smallest first, with the
warm-up and run time each. It requires vsync on and takes no `--count`.

- A preset passes when its frame p95, rounded to the nearest whole refresh, is
  one refresh: below 25 ms at 60 Hz. Swap times jitter by a fraction of a
  millisecond, so a strict 16.7 ms limit would fail presets where every frame
  was on time. A p95 that rounds to two refreshes means at least one frame in
  twenty missed a refresh. A preset without frame intervals fails.
- The ramp stops at the first preset that fails. `ramp.largestPassingCount`
  is the largest preset that passed, or `null`; `ramp.steps` holds each
  preset's p95, result, summary, and snapshots.

### Compare two builds

Single runs drift by about 15%. `scripts/perf-lab-ab.py` runs two lab builds
in alternation, swapping which goes first every round, and prints the median
of each summary metric for both builds and the change from A to B:

```sh
python scripts/perf-lab-ab.py build-main/Release/QAccelPlotExamplePerformance.exe \
    build/Release/QAccelPlotExamplePerformance.exe --rounds 5 -- --page lineCurve --count 2000000
```

Arguments after `--` go to both builds. `--rounds` defaults to 5.
`--output-dir` sets where the reports go, by default a new temporary directory.
Both builds need benchmark mode.

[set-data-points]: api/classQAccelPlot_1_1LineCurve.md#function-setdata-19
[set-data-vectors]: api/classQAccelPlot_1_1LineCurve.md#function-setdata-59
[set-data-moved]: api/classQAccelPlot_1_1LineCurve.md#function-setdata-79
[set-data-f-copy]: api/classQAccelPlot_1_1LineCurve.md#function-setdataf-16
[set-data-f-moved]: api/classQAccelPlot_1_1LineCurve.md#function-setdataf-26
[append-data]: api/classQAccelPlot_1_1LineCurve.md#function-appenddata-12
[rescale-to-data]: api/classQAccelPlot_1_1Axis.md#function-rescaletodata
[auto-rescale]: api/classQAccelPlot_1_1Axis.md#property-autorescale-12
[post-append-data]: api/classQAccelPlot_1_1LineCurve.md#function-postappenddata
[post-data-f]: api/classQAccelPlot_1_1LineCurve.md#function-postdataf
[post-data]: api/classQAccelPlot_1_1LineCurve.md#function-postdata
[data-min]: api/classQAccelPlot_1_1Axis.md#property-datamin-12
[data-max]: api/classQAccelPlot_1_1Axis.md#property-datamax-12