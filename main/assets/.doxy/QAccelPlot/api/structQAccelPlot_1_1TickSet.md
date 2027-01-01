








# Struct QAccelPlot::TickSet



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**TickSet**](structQAccelPlot_1_1TickSet.md)



_The visible major ticks of one axis viewport, passed to_ `TickLabelFormatter::formatTicks()` _._

* `#include <TickLabelFormatter.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  QList&lt; bool &gt; | [**bounds**](#variable-bounds)  <br>_Whether each value is a bound tick, at a viewport bound, in the same order as_ `values` _._ |
|  bool | [**explicitValues**](#variable-explicitvalues)   = `{false}`<br>_Whether the values other than bound ticks are explicit ticks instead of calculated ones._  |
|  bool | [**logScale**](#variable-logscale)   = `{false}`<br>_Whether the ticks are on a logarithmic axis, whose round-value ticks sit at powers of ten._  |
|  qreal | [**step**](#variable-step)   = `{0.0}`<br>_Step that sets the decimals of the tick labels on a linear scale; 0 with_ `logScale` _._ |
|  QList&lt; qreal &gt; | [**values**](#variable-values)  <br>_Data-space values of the visible major ticks, in ascending order._  |
|  qreal | [**viewportMax**](#variable-viewportmax)   = `{0.0}`<br>_Upper bound of the visible range._  |
|  qreal | [**viewportMin**](#variable-viewportmin)   = `{0.0}`<br>_Lower bound of the visible range._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  bool | [**isBound**](#function-isbound) (qsizetype index) const<br>_Returns whether the value at_ _index_ _is a bound tick._ |
|  bool | [**isExplicit**](#function-isexplicit) (qsizetype index) const<br>_Returns whether the value at_ _index_ _is an explicit tick, set by_`AxisTicker::tickValues` _._ |
|  bool | [**isPowerOfTen**](#function-ispoweroften) (qsizetype index) const<br>_Returns whether the value at_ _index_ _is labeled as a power of ten: a round-value tick on a logarithmic scale, or an explicit tick there whose value is a power of ten._ |




























## Public Attributes Documentation





### variable bounds {#variable-bounds}

_Whether each value is a bound tick, at a viewport bound, in the same order as_ `values` _._
```C++
QList<bool> QAccelPlot::TickSet::bounds;
```



May be empty or shorter than `values`; a missing entry is not a bound tick. On a linear axis with bound ticks, all labels share the finer of `step` and the step of the third significant digit of the visible span, such as 0.1 for a span of 10. On a logarithmic axis, each bound label shows at least three significant digits of its own value. 


        

<hr>




### variable explicitValues {#variable-explicitvalues}

_Whether the values other than bound ticks are explicit ticks instead of calculated ones._ 
```C++
bool QAccelPlot::TickSet::explicitValues;
```




<hr>




### variable logScale {#variable-logscale}

_Whether the ticks are on a logarithmic axis, whose round-value ticks sit at powers of ten._ 
```C++
bool QAccelPlot::TickSet::logScale;
```



False when the viewport of a logarithmic axis holds no power of ten: its ticks are labeled as on a linear axis. Bound ticks, marked in `bounds`, are plain numbers on either scale. Explicit ticks can have any value; see `isPowerOfTen()`. 


        

<hr>




### variable step {#variable-step}

_Step that sets the decimals of the tick labels on a linear scale; 0 with_ `logScale` _._
```C++
qreal QAccelPlot::TickSet::step;
```




* Calculated ticks: the distance between two round values.
* Explicit ticks, which may be unevenly spaced: the place of the last digit any of them needs, such as 0.1 for 12.7 and 50, or 100 for 400 and 1500. Never finer than a tenth of the step of the bound labels described in `bounds`. 0 when every visible tick is a bound tick, or none is visible. 




        

<hr>




### variable values {#variable-values}

_Data-space values of the visible major ticks, in ascending order._ 
```C++
QList<qreal> QAccelPlot::TickSet::values;
```



Empty when `AxisTicker::tickValues` is set and none of its values is visible. The formatter then still chooses the unit text and the `TickSetFormat`, for example from the visible range. 


        

<hr>




### variable viewportMax {#variable-viewportmax}

_Upper bound of the visible range._ 
```C++
qreal QAccelPlot::TickSet::viewportMax;
```




<hr>




### variable viewportMin {#variable-viewportmin}

_Lower bound of the visible range._ 
```C++
qreal QAccelPlot::TickSet::viewportMin;
```




<hr>
## Public Functions Documentation





### function isBound {#function-isbound}

_Returns whether the value at_ _index_ _is a bound tick._
```C++
bool QAccelPlot::TickSet::isBound (
    qsizetype index
) const
```




<hr>




### function isExplicit {#function-isexplicit}

_Returns whether the value at_ _index_ _is an explicit tick, set by_`AxisTicker::tickValues` _._
```C++
bool QAccelPlot::TickSet::isExplicit (
    qsizetype index
) const
```




<hr>




### function isPowerOfTen {#function-ispoweroften}

_Returns whether the value at_ _index_ _is labeled as a power of ten: a round-value tick on a logarithmic scale, or an explicit tick there whose value is a power of ten._
```C++
bool QAccelPlot::TickSet::isPowerOfTen (
    qsizetype index
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/formatters/TickLabelFormatter.hpp`

