








# Struct QAccelPlot::LineCurveRenderParams



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**LineCurveRenderParams**](structQAccelPlot_1_1LineCurveRenderParams.md)



_Input parameters for_ [_**LineCurveLineRenderer::paint()**_](classQAccelPlot_1_1LineCurveLineRenderer.md#function-paint) _, assembled on the main thread._

* `#include <LineCurveLineRenderer.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**antialiasingEnabled**](#variable-antialiasingenabled)  <br>_Whether GPU-side anti-aliasing is active._  |
|  qreal | [**antialiasingFeather**](#variable-antialiasingfeather)  <br>_Anti-aliasing feather width in pixels._  |
|  QColor | [**color**](#variable-color)  <br>_Line color, the hover color while the curve is hovered._  |
|  const float \* | [**data**](#variable-data)  <br>_GPU-ready interleaved XY float data._  |
|  bool | [**dataChanged**](#variable-datachanged)  <br>_Whether the data buffer has changed since the last frame._  |
|  QVector2D | [**domainMax**](#variable-domainmax)  <br>_Maximum data-space coordinate._  |
|  QVector2D | [**domainMin**](#variable-domainmin)  <br>_Minimum data-space coordinate._  |
|  [**Internal::GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) | [**glow**](#variable-glow)   = `{}`<br>_Halo of a_ `Glow` _effect around the line._ |
|  const [**GradientFillPayload**](structQAccelPlot_1_1GradientFillPayload.md) & | [**gradientFillPayload**](#variable-gradientfillpayload)  <br>_Gradient fill parameters._  |
|  const [**GradientColorPayload**](structQAccelPlot_1_1GradientColorPayload.md) & | [**gradientPayload**](#variable-gradientpayload)  <br>_Gradient stroke parameters._  |
|  [**Internal::ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) | [**itemFade**](#variable-itemfade)   = `{}`<br>_Points a running transition fades, as indices into_ `data` _._ |
|  [**Internal::ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) | [**itemTrail**](#variable-itemtrail)   = `{}`<br>_Oldest points a_ `FadeTrail` _fades._ |
|  const [**LineStyle**](classQAccelPlot_1_1LineStyle.md) \* | [**lineStyle**](#variable-linestyle)  <br>_Active line style (dash pattern etc.)._  |
|  qreal | [**lineWidth**](#variable-linewidth)  <br>_Line width in pixels._  |
|  bool | [**logScaleX**](#variable-logscalex)  <br>_Whether the X axis uses log scale._  |
|  bool | [**logScaleY**](#variable-logscaley)  <br>_Whether the Y axis uses log scale._  |
|  int | [**pointCount**](#variable-pointcount)  <br>_Number of points in_ `data` _._ |
|  [**CurveDataView**](structQAccelPlot_1_1CurveDataView.md) | [**sourceData**](#variable-sourcedata)  <br>_Original float or double data used by CPU-side operations._  |
|  [**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) | [**stepMode**](#variable-stepmode)   = `{StepMode::None}`<br>_How the line joins consecutive data points._  |
|  [**Internal::DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md) | [**stream**](#variable-stream)   = `{}`<br>_How the data texture takes_ `data` _, counted in points; the first changed one is only read when_`dataChanged` _is set._ |
|  const std::vector&lt; char &gt; \* | [**vertexCache**](#variable-vertexcache)  <br>_Pre-built vertex buffer, or_ `nullptr` _to build on the render thread._ |
|  QVector2D | [**viewportSize**](#variable-viewportsize)  <br>_Viewport size in pixels._  |
|  QQuickWindow \* | [**window**](#variable-window)  <br>_Window providing the texture upload context._  |
|  [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**xAxis**](#variable-xaxis)  <br>_Horizontal axis._  |
|  [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**yAxis**](#variable-yaxis)  <br>_Vertical axis._  |












































## Public Attributes Documentation





### variable antialiasingEnabled {#variable-antialiasingenabled}

_Whether GPU-side anti-aliasing is active._ 
```C++
bool QAccelPlot::LineCurveRenderParams::antialiasingEnabled;
```




<hr>




### variable antialiasingFeather {#variable-antialiasingfeather}

_Anti-aliasing feather width in pixels._ 
```C++
qreal QAccelPlot::LineCurveRenderParams::antialiasingFeather;
```




<hr>




### variable color {#variable-color}

_Line color, the hover color while the curve is hovered._ 
```C++
QColor QAccelPlot::LineCurveRenderParams::color;
```




<hr>




### variable data {#variable-data}

_GPU-ready interleaved XY float data._ 
```C++
const float* QAccelPlot::LineCurveRenderParams::data;
```




<hr>




### variable dataChanged {#variable-datachanged}

_Whether the data buffer has changed since the last frame._ 
```C++
bool QAccelPlot::LineCurveRenderParams::dataChanged;
```




<hr>




### variable domainMax {#variable-domainmax}

_Maximum data-space coordinate._ 
```C++
QVector2D QAccelPlot::LineCurveRenderParams::domainMax;
```




<hr>




### variable domainMin {#variable-domainmin}

_Minimum data-space coordinate._ 
```C++
QVector2D QAccelPlot::LineCurveRenderParams::domainMin;
```




<hr>




### variable glow {#variable-glow}

_Halo of a_ `Glow` _effect around the line._
```C++
Internal::GlowStyle QAccelPlot::LineCurveRenderParams::glow;
```




<hr>




### variable gradientFillPayload {#variable-gradientfillpayload}

_Gradient fill parameters._ 
```C++
const GradientFillPayload& QAccelPlot::LineCurveRenderParams::gradientFillPayload;
```




<hr>




### variable gradientPayload {#variable-gradientpayload}

_Gradient stroke parameters._ 
```C++
const GradientColorPayload& QAccelPlot::LineCurveRenderParams::gradientPayload;
```




<hr>




### variable itemFade {#variable-itemfade}

_Points a running transition fades, as indices into_ `data` _._
```C++
Internal::ItemFade QAccelPlot::LineCurveRenderParams::itemFade;
```




<hr>




### variable itemTrail {#variable-itemtrail}

_Oldest points a_ `FadeTrail` _fades._
```C++
Internal::ItemTrail QAccelPlot::LineCurveRenderParams::itemTrail;
```




<hr>




### variable lineStyle {#variable-linestyle}

_Active line style (dash pattern etc.)._ 
```C++
const LineStyle* QAccelPlot::LineCurveRenderParams::lineStyle;
```




<hr>




### variable lineWidth {#variable-linewidth}

_Line width in pixels._ 
```C++
qreal QAccelPlot::LineCurveRenderParams::lineWidth;
```




<hr>




### variable logScaleX {#variable-logscalex}

_Whether the X axis uses log scale._ 
```C++
bool QAccelPlot::LineCurveRenderParams::logScaleX;
```




<hr>




### variable logScaleY {#variable-logscaley}

_Whether the Y axis uses log scale._ 
```C++
bool QAccelPlot::LineCurveRenderParams::logScaleY;
```




<hr>




### variable pointCount {#variable-pointcount}

_Number of points in_ `data` _._
```C++
int QAccelPlot::LineCurveRenderParams::pointCount;
```




<hr>




### variable sourceData {#variable-sourcedata}

_Original float or double data used by CPU-side operations._ 
```C++
CurveDataView QAccelPlot::LineCurveRenderParams::sourceData;
```




<hr>




### variable stepMode {#variable-stepmode}

_How the line joins consecutive data points._ 
```C++
StepMode QAccelPlot::LineCurveRenderParams::stepMode;
```




<hr>




### variable stream {#variable-stream}

_How the data texture takes_ `data` _, counted in points; the first changed one is only read when_`dataChanged` _is set._
```C++
Internal::DataTextureStream QAccelPlot::LineCurveRenderParams::stream;
```




<hr>




### variable vertexCache {#variable-vertexcache}

_Pre-built vertex buffer, or_ `nullptr` _to build on the render thread._
```C++
const std::vector<char>* QAccelPlot::LineCurveRenderParams::vertexCache;
```




<hr>




### variable viewportSize {#variable-viewportsize}

_Viewport size in pixels._ 
```C++
QVector2D QAccelPlot::LineCurveRenderParams::viewportSize;
```




<hr>




### variable window {#variable-window}

_Window providing the texture upload context._ 
```C++
QQuickWindow* QAccelPlot::LineCurveRenderParams::window;
```




<hr>




### variable xAxis {#variable-xaxis}

_Horizontal axis._ 
```C++
Axis* QAccelPlot::LineCurveRenderParams::xAxis;
```




<hr>




### variable yAxis {#variable-yaxis}

_Vertical axis._ 
```C++
Axis* QAccelPlot::LineCurveRenderParams::yAxis;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/renderers/LineCurveLineRenderer.hpp`

