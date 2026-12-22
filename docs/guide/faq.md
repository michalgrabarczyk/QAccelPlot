---
description: "Frequently asked questions about QAccelPlot licensing, performance, threading, and Qt compatibility."
---

<!--
SPDX-FileCopyrightText: 2026 Michal Grabarczyk
SPDX-License-Identifier: MIT
-->

# FAQ

## How many data points can QAccelPlot handle?

About 1–10M data points updated and drawn every frame at 60 FPS, depending on
the GPU, series type, and styling. Above that, frames stop being smooth.
Throughput drops with more series, markers, gradients, transitions, larger
windows, and slower GPUs. Run the
[Performance Lab](performance.md#performance-lab) to see what your hardware
does.

## What is the fastest way to supply data?

Move an interleaved float buffer with
[`setDataF(std::vector<float>&&, int)`](api/classQAccelPlot_1_1LineCurve.md#function-setdataf-26).
When only some data points are new, append them with
[`appendDataF()`](api/classQAccelPlot_1_1LineCurve.md#function-appenddataf) instead.
See [Select the data path](performance.md#select-the-data-path).

## Is QAccelPlot thread-safe?

No. Access QML objects and properties, including `setDataF()`, on the UI
thread. Produce data on any thread and hand it off through
[`postDataF()`](api/classQAccelPlot_1_1LineCurve.md#function-postdataf),
[`postData()`](api/classQAccelPlot_1_1LineCurve.md#function-postdata),
[`postAppendData()`](api/classQAccelPlot_1_1LineCurve.md#function-postappenddata), a
[`LockFreeQueue`](api/classQAccelPlot_1_1LockFreeQueue.md), or a queued call.
See [Background data production](cookbook/background-data.md).

## Which Qt versions are supported?

Qt 6.2 or newer with Core, Gui, Quick, and ShaderTools. `QuickPrivate` is
optional; see
[texture upload modes](performance.md#select-the-texture-upload-mode).

## What graphics backends does QAccelPlot support?

OpenGL, OpenGL ES, Direct3D 11/12, Vulkan, and Metal. The software backend
cannot run the curve shaders; see
[The axes appear but the curve is blank](troubleshooting.md#the-axes-appear-but-the-curve-is-blank).

## Does QAccelPlot work with Qt Widgets?

Only through `QQuickWidget`. There is no `QWidget`-based API.

## What license does QAccelPlot use?

The [MIT License](https://github.com/michalgrabarczyk/QAccelPlot/blob/main/LICENSE),
including for proprietary and closed-source applications. Qt is licensed
separately.
