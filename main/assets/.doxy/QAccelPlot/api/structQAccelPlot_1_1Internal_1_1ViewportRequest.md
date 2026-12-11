








# Struct QAccelPlot::Internal::ViewportRequest



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**ViewportRequest**](structQAccelPlot_1_1Internal_1_1ViewportRequest.md)



_A viewport range to set on an axis._ 

* `#include <AspectLock.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  QPointer&lt; [**Axis**](classQAccelPlot_1_1Axis.md) &gt; | [**axis**](#variable-axis)  <br>_The axis to update; null once it is destroyed._  |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**range**](#variable-range)  <br>_The requested viewport range; may be reversed._  |












































## Public Attributes Documentation





### variable axis {#variable-axis}

_The axis to update; null once it is destroyed._ 
```C++
QPointer<Axis> QAccelPlot::Internal::ViewportRequest::axis;
```




<hr>




### variable range {#variable-range}

_The requested viewport range; may be reversed._ 
```C++
Range QAccelPlot::Internal::ViewportRequest::range;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/internal/AspectLock.hpp`

