








# Struct QAccelPlot::TickRequest



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**TickRequest**](structQAccelPlot_1_1TickRequest.md)



_The visible range of a linear axis and its tick counts, passed to_ `TickLabelFormatter::tickValues()` _._

* `#include <TickLabelFormatter.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  int | [**subtickCount**](#variable-subtickcount)   = `{0}`<br>_Number of subticks between neighboring major ticks._  |
|  int | [**tickCount**](#variable-tickcount)   = `{1}`<br>_Target number of major ticks, at least 1._  |
|  qreal | [**viewportMax**](#variable-viewportmax)   = `{0.0}`<br>_Upper bound of the visible range, above_ `viewportMin` _._ |
|  qreal | [**viewportMin**](#variable-viewportmin)   = `{0.0}`<br>_Lower bound of the visible range._  |












































## Public Attributes Documentation





### variable subtickCount {#variable-subtickcount}

_Number of subticks between neighboring major ticks._ 
```C++
int QAccelPlot::TickRequest::subtickCount;
```




<hr>




### variable tickCount {#variable-tickcount}

_Target number of major ticks, at least 1._ 
```C++
int QAccelPlot::TickRequest::tickCount;
```




<hr>




### variable viewportMax {#variable-viewportmax}

_Upper bound of the visible range, above_ `viewportMin` _._
```C++
qreal QAccelPlot::TickRequest::viewportMax;
```




<hr>




### variable viewportMin {#variable-viewportmin}

_Lower bound of the visible range._ 
```C++
qreal QAccelPlot::TickRequest::viewportMin;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/formatters/TickLabelFormatter.hpp`

