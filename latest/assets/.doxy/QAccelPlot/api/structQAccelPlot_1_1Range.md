








# Struct QAccelPlot::Range



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Range**](structQAccelPlot_1_1Range.md)



_Interval of values along one dimension, from_ `min` _to_`max` _._[More...](#detailed-description)

* `#include <Range.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  double | [**max**](#variable-max)  <br>_Value at the end of the range; the largest unless the range is reversed._  |
|  double | [**min**](#variable-min)  <br>_Value at the start of the range; the smallest unless the range is reversed._  |












































## Detailed Description


A range is reversed when `min` is above `max`, as the viewport range of a reversed axis. Where a range comes from decides whether it can be reversed: a data range never is. 


    
## Public Attributes Documentation





### variable max {#variable-max}

_Value at the end of the range; the largest unless the range is reversed._ 
```C++
double QAccelPlot::Range::max;
```




<hr>




### variable min {#variable-min}

_Value at the start of the range; the smallest unless the range is reversed._ 
```C++
double QAccelPlot::Range::min;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/Range.hpp`

