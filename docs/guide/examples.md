---
description: "QAccelPlot example gallery — runnable applications for streaming dashboards, every series type, styling, axes, data handling, and interaction tools."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# Example gallery

Every example is a complete application in the
[`examples/`](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples)
directory. Build them with `-DQACCELPLOT_BUILD_EXAMPLES=ON`:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DQACCELPLOT_BUILD_EXAMPLES=ON
cmake --build build --config Release
```

Each executable is named after its example, for example
`QAccelPlotExampleVibrationMonitoring`.

## Showcases

<div class="grid cards" markdown>

-   ![Vibration Monitoring](assets/examples/vibration_monitoring.webp)

    **[Vibration Monitoring](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/showcases/vibration_monitoring)**

    Condition-monitoring dashboard: eight accelerometers streaming 2M samples into scrolling
    waveforms, RMS bars, a spectrum with a bearing-fault peak, and a spectrogram.

-   ![Performance Lab](assets/examples/performance.webp)

    **[Performance Lab](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/showcases/performance)**

    Stream up to 10M points, rectangles, or bars, or 100M heatmap cells, per tab and compare the
    cost of series count, ingestion API, and rendering options.

-   ![Quickstart](assets/examples/quickstart.webp)

    **[Quickstart](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/quickstart)**

    Minimal plot setup. Recipe: [Basic static plot](cookbook/basic-plot.md).

</div>

## Plot types

<div class="grid cards" markdown>

-   ![Bar Chart](assets/examples/bar_chart.webp)

    **[Bar Chart](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/bar_chart)**

    Grouped monthly revenue with a horizontal toggle, profit bars colored and capped against a
    target baseline, and animated updates. Recipe: [Bar charts](cookbook/bar-charts.md).

-   ![Histogram](assets/examples/histogram.webp)

    **[Histogram](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/histogram)**

    Sensor noise in equal bins, and request latencies in logarithmic bins or as density in one bin
    per axis tick. Recipe: [Histograms](cookbook/histograms.md).

-   ![Bands](assets/examples/bands.webp)

    **[Bands](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/bands)**

    Forecast with nested prediction intervals, and a rolling mean ± 2σ band over a simulated
    sensor signal. Recipe: [Bands](cookbook/bands.md).

-   ![Error Bars](assets/examples/error_bars.webp)

    **[Error Bars](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/error_bars)**

    Calibration measurements with asymmetric errors, animated between samples, and error bars on
    grouped bars. Recipe: [Error bars](cookbook/error-bars.md).

-   ![Candlestick](assets/examples/candlestick.webp)

    **[Candlestick](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/candlestick)**

    Fifty thousand hourly candles with volume bars, a trading-time axis without gaps, a live last
    candle, and a candlestick or OHLC style. Recipe: [Candlesticks](cookbook/candlesticks.md).

-   ![Step Lines](assets/examples/step_lines.webp)

    **[Step Lines](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/step_lines)**

    Hourly prices drawn with each step mode, and a live heater set point held as steps over the
    measured temperature.

-   ![Parametric Curves](assets/examples/parametric_curves.webp)

    **[Parametric Curves](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/parametric_curves)**

    Spiral, Lissajous figure, spirograph, and Van der Pol phase portrait: curves that loop and
    cross themselves.

-   ![Heatmap](assets/examples/heatmap.webp)

    **[Heatmap](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/heatmap)**

    Two-source wave interference on a 400 × 300 grid, keyed by a histogram of the cells in view,
    with colormap presets and an interactive color bar. Recipe: [Heatmaps](cookbook/heatmaps.md).

-   ![Point Cloud](assets/examples/point_cloud.webp)

    **[Point Cloud](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/point_cloud)**

    200K-point scatter colored by value, with a hover tooltip, rectangle zoom, and transitions
    between datasets. Recipe: [Point clouds](cookbook/point-clouds.md).

-   ![State Timeline](assets/examples/state_timeline.webp)

    **[State Timeline](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/plot_types/state_timeline)**

    Two weeks of machine states in one `RectangleSeries`, colored by category, over full-height
    maintenance windows.

</div>

## Styling

<div class="grid cards" markdown>

-   ![Line Styles](assets/examples/line_styles.webp)

    **[Line Styles](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/styling/line_styles)**

    Dash patterns, line weights, and antialiasing. Recipe: [Styling](cookbook/styling.md).

-   ![Markers](assets/examples/markers.webp)

    **[Markers](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/styling/markers)**

    Every marker shape, filled and hollow; click one to draw a scatter plot with it.

-   ![Gradients](assets/examples/gradients.webp)

    **[Gradients](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/styling/gradients)**

    Gradient area fills and strokes with presets, direction, and baseline.

-   ![Effects](assets/examples/effects.webp)

    **[Effects](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/styling/effects)**

    Glow and fading trail on a streaming trace and a point cloud. Recipe: [Styling](cookbook/styling.md#glow-and-fading-trails).

-   ![Transitions](assets/examples/transitions.webp)

    **[Transitions](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/styling/transitions)**

    Bars that enter, update, and exit with grow, draw, and morph transitions, staggered and faded.

-   ![Theming](assets/examples/theming.webp)

    **[Theming](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/styling/theming)**

    Plot, axis, grid, legend, and series colors bound to the dark or light palette.

</div>

## Axes

<div class="grid cards" markdown>

-   ![Tick Formats](assets/examples/tick_formats.webp)

    **[Tick Formats](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/tick_formats)**

    Category, logarithmic, and date/time tick labels. Recipe: [Axis formats](cookbook/axis-formats.md).

-   ![Unit Tick Labels](assets/examples/unit_tick_labels.webp)

    **[Unit Tick Labels](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/unit_tick_labels)**

    SI unit prefixes that follow the zoom, in the axis label, on each tick label, or per tick label.
    Recipe: [Units and SI prefixes](cookbook/axis-formats.md#units-and-si-prefixes).

-   ![Axis Labels](assets/examples/axis_labels.webp)

    **[Axis Labels](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/axis_labels)**

    Axis label alignment, rotation, and padding, and custom label items. Recipe: [Axis labels](cookbook/axis-labels.md).

-   ![Multiple Axes](assets/examples/multiple_axes.webp)

    **[Multiple Axes](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/axes/multiple_axes)**

    Dual wavelength/frequency scale, multi-rate time axes, and ECG panels sharing one time axis.
    Recipe: [Multiple axes](cookbook/multiple-axes.md).

</div>

## Data

<div class="grid cards" markdown>

-   ![Realtime](assets/examples/realtime.webp)

    **[Realtime](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/realtime)**

    New data points appended every frame to a `LineCurve` with a `capacity`, on a scrolling time
    axis. Recipe: [Real-time scrolling data](cookbook/realtime.md).

-   ![Lock-Free Queue](assets/examples/lock_free_queue.webp)

    **[Lock-Free Queue](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/lock_free_queue)**

    A device callback on its own thread feeds a `LineCurve` through a `LockFreeQueue`, with a count
    of the samples a full queue refuses. Recipe:
    [Read from a lock-free queue](cookbook/realtime.md#read-from-a-lock-free-queue).

-   ![Missing Data](assets/examples/missing_data.webp)

    **[Missing Data](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/missing_data)**

    `NaN`, `±Inf`, and log-invalid data points drawn as gaps or connected.

-   ![Export](assets/examples/export.webp)

    **[Export](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/data/export)**

    Save a plot as PNG, JPEG, WebP, or TIFF at a chosen scale and background, or copy it to the
    clipboard. Recipe: [Exporting images](cookbook/export.md).

</div>

## Interaction

<div class="grid cards" markdown>

-   ![Annotations](assets/examples/annotations.webp)

    **[Annotations](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/interaction/annotations)**

    QML overlays anchored to data coordinates. Recipe: [Annotations and tools](cookbook/annotations.md).

-   ![Measurement Tools](assets/examples/measurement_tools.webp)

    **[Measurement Tools](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/interaction/measurement_tools)**

    Distance ruler, angle tool, rectangular selection, and point markers.

-   ![Data Inspection](assets/examples/data_inspection.webp)

    **[Data Inspection](https://github.com/michalgrabarczyk/QAccelPlot/tree/main/examples/interaction/data_inspection)**

    Crosshair, per-series tooltip, and region selection with statistics over one million data
    points. Recipe: [Data inspection](cookbook/data-inspection.md).

</div>
