








# Class QAccelPlot::AxisLimits



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**AxisLimits**](classQAccelPlot_1_1AxisLimits.md)



[_**Range**_](structQAccelPlot_1_1Range.md) _an axis' viewport range must stay inside, grouped as the_[_**Axis**_](classQAccelPlot_1_1Axis.md) __`limits` _property, e.g._`limits.lowerBound: 0` _._[More...](#detailed-description)

* `#include <AxisLimits.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1AxisLimits["QAccelPlot::AxisLimits"]

  external_base_classQAccelPlot_1_1AxisLimits_1["QObject"]
  external_base_classQAccelPlot_1_1AxisLimits_1 --> classQAccelPlot_1_1AxisLimits

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property QML\_ANONYMOUSqreal | [**lowerBound**](classQAccelPlot_1_1AxisLimits.md#property-lowerbound-12)  <br>_Smallest value the viewport range may show. Default: unset._  |
| property qreal | [**minSpan**](classQAccelPlot_1_1AxisLimits.md#property-minspan-12)  <br>_Smallest span the viewport range may zoom in to, in data units. Default: unset._  |
| property qreal | [**upperBound**](classQAccelPlot_1_1AxisLimits.md#property-upperbound-12)  <br>_Largest value the viewport range may show. Default: unset._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**lowerBoundChanged**](classQAccelPlot_1_1AxisLimits.md#signal-lowerboundchanged)  <br>_Emitted when the lowerBound property changes._  |
| signal void | [**minSpanChanged**](classQAccelPlot_1_1AxisLimits.md#signal-minspanchanged)  <br>_Emitted when the minSpan property changes._  |
| signal void | [**upperBoundChanged**](classQAccelPlot_1_1AxisLimits.md#signal-upperboundchanged)  <br>_Emitted when the upperBound property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**AxisLimits**](#function-axislimits) (QObject \* parent=nullptr) <br>_Constructs unset limits owned by_ _parent_ _._ |
|  bool | [**isInverted**](#function-isinverted) () const<br>_Returns whether both bounds are set and_ `lowerBound` _is above_`upperBound` _, which makes both ineffective._ |
|  bool | [**isRestrictive**](#function-isrestrictive) () const<br>_Returns whether a bound is set or_ `minSpan` _is positive, so that the limits may change a viewport range._ |
|  qreal | [**lowerBound**](#function-lowerbound-22) () const<br>_Returns the lower bound, or NaN while it is unset._  |
|  qreal | [**minSpan**](#function-minspan-22) () const<br>_Returns the smallest span, or NaN while it is unset._  |
|  void | [**resetLowerBound**](#function-resetlowerbound) () <br>_Unsets the lower bound._  |
|  void | [**resetMinSpan**](#function-resetminspan) () <br>_Unsets the smallest span._  |
|  void | [**resetUpperBound**](#function-resetupperbound) () <br>_Unsets the upper bound._  |
|  void | [**setLowerBound**](#function-setlowerbound) (qreal bound) <br>_Sets the lower bound to_ _bound_ _; NaN unsets it and an infinite value is rejected with a warning._ |
|  void | [**setMinSpan**](#function-setminspan) (qreal span) <br>_Sets the smallest span to_ _span_ _; NaN unsets it and a negative or infinite value is rejected with a warning._ |
|  void | [**setUpperBound**](#function-setupperbound) (qreal bound) <br>_Sets the upper bound to_ _bound_ _; NaN unsets it and an infinite value is rejected with a warning._ |
|  qreal | [**upperBound**](#function-upperbound-22) () const<br>_Returns the upper bound, or NaN while it is unset._  |




























## Detailed Description


Each bound is optional; an unset bound doesn't limit its end. Every change of the viewport range is kept inside the limits: panning stops at a bound keeping the span, and zooming out stops when the viewport range spans the limits. A viewport range whose span fits within the limits keeps its span and is shifted inside them; one whose span exceeds the limits becomes the limits. A viewport range set from code is kept inside the limits once control returns to the event loop, so the order of the assignments doesn't matter, and again whenever a bound changes.


Bounds limit values whatever the axis direction: a reversed viewport range keeps its direction. Equal bounds pin the viewport range to the range `Axis::rescaleToData()` shows for that value. A `lowerBound` above `upperBound` makes both ineffective, with a warning. While the axis uses a log scale, a bound at or below zero is ignored. To follow the data, bind a bound to a series' grid edges or to the axis' `dataMin` and `dataMax`; the latter scans the series' records on each data update unless their data ranges are passed with the data. With an aspect lock (`Axis::aspectAxis`), the limits win and the lock keeps its ratio: zooming out stops when the first axis in the locked group spans its limits.


`minSpan` stops zooming in: a viewport range narrower than it is widened to it around the value under the cursor on a wheel zoom and around its center otherwise, then shifted inside the bounds. It is measured in data units on a log scale too, where the range widens in `log10` space. The bounds win: when `minSpan` exceeds the span between them, or equal bounds pin the viewport range, the viewport range becomes the limits. With an aspect lock, zooming in stops when the first axis in the locked group reaches its `minSpan`, unless that would cross the bounds of another axis in the group.




**See also:** [**Axis**](classQAccelPlot_1_1Axis.md) 



    
## Public Properties Documentation





### property lowerBound {#property-lowerbound-12}

_Smallest value the viewport range may show. Default: unset._ 
```C++
QML_ANONYMOUSqreal QAccelPlot::AxisLimits::lowerBound;
```



Reads NaN while unset; assign `undefined` to unset it. Infinite values are rejected. 


        

<hr>




### property minSpan {#property-minspan-12}

_Smallest span the viewport range may zoom in to, in data units. Default: unset._ 
```C++
qreal QAccelPlot::AxisLimits::minSpan;
```



Reads NaN while unset; assign `undefined` to unset it. `0` has no effect. Negative and infinite values are rejected. 


        

<hr>




### property upperBound {#property-upperbound-12}

_Largest value the viewport range may show. Default: unset._ 
```C++
qreal QAccelPlot::AxisLimits::upperBound;
```



Reads NaN while unset; assign `undefined` to unset it. Infinite values are rejected. 


        

<hr>
## Public Signals Documentation





### signal lowerBoundChanged {#signal-lowerboundchanged}

_Emitted when the lowerBound property changes._ 
```C++
void QAccelPlot::AxisLimits::lowerBoundChanged;
```




<hr>




### signal minSpanChanged {#signal-minspanchanged}

_Emitted when the minSpan property changes._ 
```C++
void QAccelPlot::AxisLimits::minSpanChanged;
```




<hr>




### signal upperBoundChanged {#signal-upperboundchanged}

_Emitted when the upperBound property changes._ 
```C++
void QAccelPlot::AxisLimits::upperBoundChanged;
```




<hr>
## Public Functions Documentation





### function AxisLimits {#function-axislimits}

_Constructs unset limits owned by_ _parent_ _._
```C++
explicit QAccelPlot::AxisLimits::AxisLimits (
    QObject * parent=nullptr
) 
```




<hr>




### function isInverted {#function-isinverted}

_Returns whether both bounds are set and_ `lowerBound` _is above_`upperBound` _, which makes both ineffective._
```C++
bool QAccelPlot::AxisLimits::isInverted () const
```




<hr>




### function isRestrictive {#function-isrestrictive}

_Returns whether a bound is set or_ `minSpan` _is positive, so that the limits may change a viewport range._
```C++
bool QAccelPlot::AxisLimits::isRestrictive () const
```




<hr>




### function lowerBound {#function-lowerbound-22}

_Returns the lower bound, or NaN while it is unset._ 
```C++
qreal QAccelPlot::AxisLimits::lowerBound () const
```




<hr>




### function minSpan {#function-minspan-22}

_Returns the smallest span, or NaN while it is unset._ 
```C++
qreal QAccelPlot::AxisLimits::minSpan () const
```




<hr>




### function resetLowerBound {#function-resetlowerbound}

_Unsets the lower bound._ 
```C++
void QAccelPlot::AxisLimits::resetLowerBound () 
```




<hr>




### function resetMinSpan {#function-resetminspan}

_Unsets the smallest span._ 
```C++
void QAccelPlot::AxisLimits::resetMinSpan () 
```




<hr>




### function resetUpperBound {#function-resetupperbound}

_Unsets the upper bound._ 
```C++
void QAccelPlot::AxisLimits::resetUpperBound () 
```




<hr>




### function setLowerBound {#function-setlowerbound}

_Sets the lower bound to_ _bound_ _; NaN unsets it and an infinite value is rejected with a warning._
```C++
void QAccelPlot::AxisLimits::setLowerBound (
    qreal bound
) 
```




<hr>




### function setMinSpan {#function-setminspan}

_Sets the smallest span to_ _span_ _; NaN unsets it and a negative or infinite value is rejected with a warning._
```C++
void QAccelPlot::AxisLimits::setMinSpan (
    qreal span
) 
```




<hr>




### function setUpperBound {#function-setupperbound}

_Sets the upper bound to_ _bound_ _; NaN unsets it and an infinite value is rejected with a warning._
```C++
void QAccelPlot::AxisLimits::setUpperBound (
    qreal bound
) 
```




<hr>




### function upperBound {#function-upperbound-22}

_Returns the upper bound, or NaN while it is unset._ 
```C++
qreal QAccelPlot::AxisLimits::upperBound () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/AxisLimits.hpp`

