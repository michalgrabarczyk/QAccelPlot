








# Struct QAccelPlot::TickSet



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**TickSet**](structQAccelPlot_1_1TickSet.md)



_The visible major ticks of one axis viewport, passed to_ `TickLabelFormatter::formatTicks()` _._

* `#include <TickLabelFormatter.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  QList&lt; bool &gt; | [**bounds**](#variable-bounds)  <br>_Whether each value is a bound tick, at a viewport bound, in the same order as_ `values` _._ |
|  bool | [**logScale**](#variable-logscale)   = `{false}`<br>_Whether the ticks are on a logarithmic axis, whose round-value ticks sit at powers of ten._  |
|  qreal | [**step**](#variable-step)   = `{0.0}`<br>_Major tick step on a linear scale; 0 on a logarithmic axis._  |
|  QList&lt; qreal &gt; | [**values**](#variable-values)  <br>_Data-space values of the visible major ticks, in ascending order._  |
|  qreal | [**viewportMax**](#variable-viewportmax)   = `{0.0}`<br>_Upper bound of the visible range._  |
|  qreal | [**viewportMin**](#variable-viewportmin)   = `{0.0}`<br>_Lower bound of the visible range._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  bool | [**isBound**](#function-isbound) (qsizetype index) const<br>_Returns whether the value at_ _index_ _is a bound tick._ |
|  bool | [**isPowerOfTen**](#function-ispoweroften) (qsizetype index) const<br>_Returns whether the value at_ _index_ _is labeled as a power of ten: a round-value tick on a logarithmic scale._ |




























## Public Attributes Documentation





### variable bounds {#variable-bounds}

_Whether each value is a bound tick, at a viewport bound, in the same order as_ `values` _._
```C++
QList<bool> QAccelPlot::TickSet::bounds;
```



May be empty or shorter than `values`; a missing entry is a round-value tick. On a linear axis with bound ticks, all labels share one step, finer than `step:` a thousandth of the visible span, rounded up to a power of ten. On a logarithmic axis, each bound label shows at least three significant digits of its own value. 


        

<hr>




### variable logScale {#variable-logscale}

_Whether the ticks are on a logarithmic axis, whose round-value ticks sit at powers of ten._ 
```C++
bool QAccelPlot::TickSet::logScale;
```



Bound ticks, marked in `bounds`, are plain numbers on either scale. 


        

<hr>




### variable step {#variable-step}

_Major tick step on a linear scale; 0 on a logarithmic axis._ 
```C++
qreal QAccelPlot::TickSet::step;
```




<hr>




### variable values {#variable-values}

_Data-space values of the visible major ticks, in ascending order._ 
```C++
QList<qreal> QAccelPlot::TickSet::values;
```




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




### function isPowerOfTen {#function-ispoweroften}

_Returns whether the value at_ _index_ _is labeled as a power of ten: a round-value tick on a logarithmic scale._
```C++
bool QAccelPlot::TickSet::isPowerOfTen (
    qsizetype index
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/formatters/TickLabelFormatter.hpp`

