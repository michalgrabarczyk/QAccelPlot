








# Struct QAccelPlot::AxisTickValues



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md)



_The visible tick and subtick values for one axis viewport, without labels._ [More...](#detailed-description)

* `#include <AxisTickValues.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**hasBoundTicks**](#variable-hasboundticks)   = `{false}`<br>_Whether the first and last major ticks are bound ticks._  |
|  bool | [**hasExplicitTicks**](#variable-hasexplicitticks)   = `{false}`<br>_Whether the major ticks other than bound ticks are explicit ticks._  |
|  bool | [**logScale**](#variable-logscale)   = `{false}`<br>_Whether the major ticks are labeled as on a logarithmic scale; round values are then at powers of ten._  |
|  QList&lt; qreal &gt; | [**majorValues**](#variable-majorvalues)  <br>_Data-space values of the visible major ticks, in ascending order._  |
|  qreal | [**step**](#variable-step)   = `{0.0}`<br>_Step of the round values; 0 with_ `logScale` _._ |
|  QList&lt; qreal &gt; | [**subtickValues**](#variable-subtickvalues)  <br>_Data-space values of the visible subticks, in ascending order._  |












































## Detailed Description


Built by `AxisTickPainter::computeTickValues()`. [**Grid**](classQAccelPlot_1_1Grid.md) lines and tick marks are both placed from it. 


    
## Public Attributes Documentation





### variable hasBoundTicks {#variable-hasboundticks}

_Whether the first and last major ticks are bound ticks._ 
```C++
bool QAccelPlot::AxisTickValues::hasBoundTicks;
```




<hr>




### variable hasExplicitTicks {#variable-hasexplicitticks}

_Whether the major ticks other than bound ticks are explicit ticks._ 
```C++
bool QAccelPlot::AxisTickValues::hasExplicitTicks;
```




<hr>




### variable logScale {#variable-logscale}

_Whether the major ticks are labeled as on a logarithmic scale; round values are then at powers of ten._ 
```C++
bool QAccelPlot::AxisTickValues::logScale;
```



False on a logarithmic scale whose viewport holds no power of ten: round values are then placed as on a linear scale, and explicit ticks and bound ticks are labeled as on one. 


        

<hr>




### variable majorValues {#variable-majorvalues}

_Data-space values of the visible major ticks, in ascending order._ 
```C++
QList<qreal> QAccelPlot::AxisTickValues::majorValues;
```




<hr>




### variable step {#variable-step}

_Step of the round values; 0 with_ `logScale` _._
```C++
qreal QAccelPlot::AxisTickValues::step;
```




<hr>




### variable subtickValues {#variable-subtickvalues}

_Data-space values of the visible subticks, in ascending order._ 
```C++
QList<qreal> QAccelPlot::AxisTickValues::subtickValues;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/AxisTickValues.hpp`

