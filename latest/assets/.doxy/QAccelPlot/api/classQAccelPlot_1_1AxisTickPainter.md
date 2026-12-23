








# Class QAccelPlot::AxisTickPainter



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**AxisTickPainter**](classQAccelPlot_1_1AxisTickPainter.md)



_Internal helper that computes and paints tick marks and labels for a single_ [_**Axis**_](classQAccelPlot_1_1Axis.md) _._[More...](#detailed-description)

* `#include <AxisTickPainter.hpp>`

















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**PaintContext**](structQAccelPlot_1_1AxisTickPainter_1_1PaintContext.md) <br>_Groups the QPainter context arguments passed into sub-painting helpers._  |
| struct | [**Params**](structQAccelPlot_1_1AxisTickPainter_1_1Params.md) <br>_All style inputs required for a single paint call, bundled to reduce parameter count._  |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::function&lt; qreal(qreal value, qreal length)&gt; | [**MapToPosition**](#typedef-maptoposition)  <br>_Function type that maps a data value to a pixel position along the axis._  |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  int | [**kMaximumSubtickCount**](#variable-kmaximumsubtickcount)   = `{100}`<br>_Largest_ `AxisTicker::subtickCount` _used for linear ticks; larger values are capped._ |
|  int | [**kMaximumTickCount**](#variable-kmaximumtickcount)   = `{500}`<br>_Largest_ `AxisTicker::tickCount` _used for linear ticks; larger values are capped._ |
















## Public Static Functions

| Type | Name |
| ---: | :--- |
|  qreal | [**computeNiceStep**](#function-computenicestep) (qreal viewportMin, qreal viewportMax, int tickCount) <br>_Returns a "nice" major tick step for the given_ _viewportMin_ _,__viewportMax_ _range and target__tickCount_ _._ |
|  [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) | [**computeTickValues**](#function-computetickvalues) (qreal viewportMin, qreal viewportMax, bool logScale, const [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) \* ticker) <br>_Returns the visible tick and subtick values for the_ _viewportMin_ _to__viewportMax_ _range, without labels._ |
|  [**AxisTicks**](structQAccelPlot_1_1AxisTicks.md) | [**computeTicks**](#function-computeticks) (qreal viewportMin, qreal viewportMax, bool logScale, const [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) \* ticker) <br>_Returns the visible ticks, subticks and formatted labels for the_ _viewportMin_ _to__viewportMax_ _range._ |
|  void | [**paintTicks**](#function-paintticks) (QPainter \* painter, const QRectF & rect, qreal axisX, qreal axisY, const [**Params**](structQAccelPlot_1_1AxisTickPainter_1_1Params.md) & params, const [**AxisTicks**](structQAccelPlot_1_1AxisTicks.md) & ticks, const [**MapToPosition**](classQAccelPlot_1_1AxisTickPainter.md#typedef-maptoposition) & mapToPosition) <br>_Paints_ _ticks_ _and their labels onto__painter_ _, placing them according to__params_ _and__mapToPosition_ _._ |
|  QSizeF | [**rotatedTickLabelSize**](#function-rotatedticklabelsize) (const QFontMetricsF & metrics, const QString & label, qreal rotation) <br>_Returns the size of the box_ `paintTicks()` _lays out for__label_ _rotated by__rotation_ _degrees._ |
|  QSizeF | [**tickLabelSize**](#function-ticklabelsize) (const QFontMetricsF & metrics, const QString & label) <br>_Returns the size of the rectangle_ `paintTicks()` _lays out for__label_ _, measured with__metrics_ _._ |


























## Detailed Description


Tick computation and painting are split: `computeTicks()` formats labels and must run on the formatter's (GUI) thread, while `paintTicks()` only draws precomputed ticks and is safe to call from `Axis::paint()` on the render thread. `computeTickValues()` is the single source of tick positions, shared with `GridNode` so grid lines stay aligned with the tick marks. 


    
## Public Types Documentation





### typedef MapToPosition {#typedef-maptoposition}

_Function type that maps a data value to a pixel position along the axis._ 
```C++
using QAccelPlot::AxisTickPainter::MapToPosition =  std::function<qreal(qreal value, qreal length)>;
```




<hr>
## Public Static Attributes Documentation





### variable kMaximumSubtickCount {#variable-kmaximumsubtickcount}

_Largest_ `AxisTicker::subtickCount` _used for linear ticks; larger values are capped._
```C++
int QAccelPlot::AxisTickPainter::kMaximumSubtickCount;
```




<hr>




### variable kMaximumTickCount {#variable-kmaximumtickcount}

_Largest_ `AxisTicker::tickCount` _used for linear ticks; larger values are capped._
```C++
int QAccelPlot::AxisTickPainter::kMaximumTickCount;
```




<hr>
## Public Static Functions Documentation





### function computeNiceStep {#function-computenicestep}

_Returns a "nice" major tick step for the given_ _viewportMin_ _,__viewportMax_ _range and target__tickCount_ _._
```C++
static qreal QAccelPlot::AxisTickPainter::computeNiceStep (
    qreal viewportMin,
    qreal viewportMax,
    int tickCount
) 
```




<hr>




### function computeTickValues {#function-computetickvalues}

_Returns the visible tick and subtick values for the_ _viewportMin_ _to__viewportMax_ _range, without labels._
```C++
static AxisTickValues QAccelPlot::AxisTickPainter::computeTickValues (
    qreal viewportMin,
    qreal viewportMax,
    bool logScale,
    const AxisTicker * ticker
) 
```



Uses log-scale placement, a major tick at each power of ten, when _logScale_ is set and both bounds are positive. A log range that holds no power of ten gets linear placement instead, so it still has labeled ticks. Does not format labels, so it is safe on the render thread. A linear step never goes below the formatter's `TickLabelFormatter::minimumTickStep()`, and the tick and subtick counts are capped at `kMaximumTickCount` and `kMaximumSubtickCount`. Empty when _ticker_ is null or has no major ticks, and for a collapsed or nonfinite viewport. 


        

<hr>




### function computeTicks {#function-computeticks}

_Returns the visible ticks, subticks and formatted labels for the_ _viewportMin_ _to__viewportMax_ _range._
```C++
static AxisTicks QAccelPlot::AxisTickPainter::computeTicks (
    qreal viewportMin,
    qreal viewportMax,
    bool logScale,
    const AxisTicker * ticker
) 
```



Places ticks as `computeTickValues()` does. Labels are produced by _ticker's_ formatter from the whole set of visible major ticks, together with the axis-wide unit text. The formatter may invoke a QML/JS callback, so this must be called on the formatter's thread. 


        

<hr>




### function paintTicks {#function-paintticks}

_Paints_ _ticks_ _and their labels onto__painter_ _, placing them according to__params_ _and__mapToPosition_ _._
```C++
static void QAccelPlot::AxisTickPainter::paintTicks (
    QPainter * painter,
    const QRectF & rect,
    qreal axisX,
    qreal axisY,
    const Params & params,
    const AxisTicks & ticks,
    const MapToPosition & mapToPosition
) 
```




<hr>




### function rotatedTickLabelSize {#function-rotatedticklabelsize}

_Returns the size of the box_ `paintTicks()` _lays out for__label_ _rotated by__rotation_ _degrees._
```C++
static QSizeF QAccelPlot::AxisTickPainter::rotatedTickLabelSize (
    const QFontMetricsF & metrics,
    const QString & label,
    qreal rotation
) 
```



Measured with _metrics_. Equals `tickLabelSize()` when _rotation_ is zero. Rotated labels skip the minimum label height that keeps unrotated labels on a common baseline. 


        

<hr>




### function tickLabelSize {#function-ticklabelsize}

_Returns the size of the rectangle_ `paintTicks()` _lays out for__label_ _, measured with__metrics_ _._
```C++
static QSizeF QAccelPlot::AxisTickPainter::tickLabelSize (
    const QFontMetricsF & metrics,
    const QString & label
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/AxisTickPainter.hpp`

