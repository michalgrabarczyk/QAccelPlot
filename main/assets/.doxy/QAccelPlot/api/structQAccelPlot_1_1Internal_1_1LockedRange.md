








# Struct QAccelPlot::Internal::LockedRange



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**LockedRange**](structQAccelPlot_1_1Internal_1_1LockedRange.md)



_A viewport range of a locked axis with the pixel length it is drawn on._ 

* `#include <AspectLock.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  qreal | [**fixedRatio**](#variable-fixedratio)   = `{kCenterRatio}`<br>_Position along_ `range` _, 0 at_`min` _and 1 at_`max` _, of the value that stays put when it is resized; the center by default._ |
|  qreal | [**length**](#variable-length)  <br>_Pixel length of the axis in the plot area._  |
|  [**EffectiveLimits**](classQAccelPlot_1_1Internal_1_1EffectiveLimits.md) | [**limits**](#variable-limits)  <br>_Limits the range must stay inside; unlimited by default._  |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**range**](#variable-range)  <br>_Viewport range; may be reversed._  |
|  qreal | [**ratio**](#variable-ratio)   = `{1.0}`<br>_Pixels per data unit on this axis divided by those on the anchor; unused for the anchor._  |












































## Public Attributes Documentation





### variable fixedRatio {#variable-fixedratio}

_Position along_ `range` _, 0 at_`min` _and 1 at_`max` _, of the value that stays put when it is resized; the center by default._
```C++
qreal QAccelPlot::Internal::LockedRange::fixedRatio;
```




<hr>




### variable length {#variable-length}

_Pixel length of the axis in the plot area._ 
```C++
qreal QAccelPlot::Internal::LockedRange::length;
```




<hr>




### variable limits {#variable-limits}

_Limits the range must stay inside; unlimited by default._ 
```C++
EffectiveLimits QAccelPlot::Internal::LockedRange::limits;
```




<hr>




### variable range {#variable-range}

_Viewport range; may be reversed._ 
```C++
Range QAccelPlot::Internal::LockedRange::range;
```




<hr>




### variable ratio {#variable-ratio}

_Pixels per data unit on this axis divided by those on the anchor; unused for the anchor._ 
```C++
qreal QAccelPlot::Internal::LockedRange::ratio;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/internal/AspectLock.hpp`

