








# Class QAccelPlot::AxisAutoScroll



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**AxisAutoScroll**](classQAccelPlot_1_1AxisAutoScroll.md)



_Scrolling of an axis with the newest data, grouped as the_ [_**Axis**_](classQAccelPlot_1_1Axis.md) __`autoScroll` _property, e.g._`autoScroll.span: 20` _._[More...](#detailed-description)

* `#include <AxisAutoScroll.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1AxisAutoScroll["QAccelPlot::AxisAutoScroll"]

  external_base_classQAccelPlot_1_1AxisAutoScroll_1["QObject"]
  external_base_classQAccelPlot_1_1AxisAutoScroll_1 --> classQAccelPlot_1_1AxisAutoScroll

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property bool | [**paused**](classQAccelPlot_1_1AxisAutoScroll.md#property-paused-12)  <br>_Whether the viewport stays where it is instead of following the newest data. Default:_ `false` _._ |
| property QML\_ANONYMOUSqreal | [**span**](classQAccelPlot_1_1AxisAutoScroll.md#property-span-12)  <br>_Visible span of data in data units; setting it turns scrolling on. Default: unset._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**pausedChanged**](classQAccelPlot_1_1AxisAutoScroll.md#signal-pausedchanged)  <br>_Emitted when the paused property changes._  |
| signal void | [**spanChanged**](classQAccelPlot_1_1AxisAutoScroll.md#signal-spanchanged)  <br>_Emitted when the span property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**AxisAutoScroll**](#function-axisautoscroll) (QObject \* parent=nullptr) <br>_Constructs an object with an unset span owned by_ _parent_ _._ |
|  bool | [**paused**](#function-paused-22) () const<br>_Returns whether scrolling is paused._  |
|  void | [**resetSpan**](#function-resetspan) () <br>_Unsets the span, which turns scrolling off._  |
|  void | [**setPaused**](#function-setpaused) (bool paused) <br>_Pauses or resumes scrolling._  |
|  void | [**setSpan**](#function-setspan) (qreal span) <br>_Sets the visible span to_ _span_ _; NaN unsets it and a value that is not positive and finite is rejected with a warning._ |
|  qreal | [**span**](#function-span-22) () const<br>_Returns the configured visible span, or NaN while it is unset._  |




























## Detailed Description


While `span` is set and `paused` is `false`, the viewport range ends at the newest value, the largest of the axis' data range, and moves there on every data update, whatever the series and however its data was set. It does so before the data covers a full span too. A viewport range set from code, also by `Axis::rescaleToData()`, is replaced on the next data update. A reversed viewport range stays reversed. Without data, the viewport is kept.


`Axis::rangePadding` leaves a gap after the newest value, a fraction of the visible span of data and added to it.


Panning and a rectangle zoom, also through `PlotView::zoomToRect()`, set `paused`. The mouse wheel changes the visible span of data, and the gap with it, and keeps scrolling. A double-click clears `paused` and restores `span` instead of fitting the data. While the user drags a zoom rectangle, the viewport waits.


Wins over `Axis::autoRescale`, also while paused, and logs a warning when both are set. Has no effect on an axis with a log scale, which logs a warning too. The `Axis::limits` still apply, so the viewport range may end before or after the newest value. A gap past a bound is dropped without moving the older end.




**See also:** [**Axis**](classQAccelPlot_1_1Axis.md) 



    
## Public Properties Documentation





### property paused {#property-paused-12}

_Whether the viewport stays where it is instead of following the newest data. Default:_ `false` _._
```C++
bool QAccelPlot::AxisAutoScroll::paused;
```



Clearing it moves the viewport to the newest value at once, with the visible span it had before the pause. 


        

<hr>




### property span {#property-span-12}

_Visible span of data in data units; setting it turns scrolling on. Default: unset._ 
```C++
QML_ANONYMOUSqreal QAccelPlot::AxisAutoScroll::span;
```



Not changed by zooming. Reads NaN while unset; assign `undefined` to unset it, which keeps the viewport. Zero, negative, and infinite values are rejected. 


        

<hr>
## Public Signals Documentation





### signal pausedChanged {#signal-pausedchanged}

_Emitted when the paused property changes._ 
```C++
void QAccelPlot::AxisAutoScroll::pausedChanged;
```




<hr>




### signal spanChanged {#signal-spanchanged}

_Emitted when the span property changes._ 
```C++
void QAccelPlot::AxisAutoScroll::spanChanged;
```




<hr>
## Public Functions Documentation





### function AxisAutoScroll {#function-axisautoscroll}

_Constructs an object with an unset span owned by_ _parent_ _._
```C++
explicit QAccelPlot::AxisAutoScroll::AxisAutoScroll (
    QObject * parent=nullptr
) 
```




<hr>




### function paused {#function-paused-22}

_Returns whether scrolling is paused._ 
```C++
bool QAccelPlot::AxisAutoScroll::paused () const
```




<hr>




### function resetSpan {#function-resetspan}

_Unsets the span, which turns scrolling off._ 
```C++
void QAccelPlot::AxisAutoScroll::resetSpan () 
```




<hr>




### function setPaused {#function-setpaused}

_Pauses or resumes scrolling._ 
```C++
void QAccelPlot::AxisAutoScroll::setPaused (
    bool paused
) 
```




<hr>




### function setSpan {#function-setspan}

_Sets the visible span to_ _span_ _; NaN unsets it and a value that is not positive and finite is rejected with a warning._
```C++
void QAccelPlot::AxisAutoScroll::setSpan (
    qreal span
) 
```




<hr>




### function span {#function-span-22}

_Returns the configured visible span, or NaN while it is unset._ 
```C++
qreal QAccelPlot::AxisAutoScroll::span () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/AxisAutoScroll.hpp`

