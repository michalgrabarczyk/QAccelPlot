








# Struct QAccelPlot::Internal::CalendarTickParams



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**CalendarTickParams**](structQAccelPlot_1_1Internal_1_1CalendarTickParams.md)



_Inputs that place calendar ticks._ 

* `#include <CalendarTicks.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  qreal | [**minimumStep**](#variable-minimumstep)   = `{0.0}`<br>_Smallest major tick step, in milliseconds._  |
|  int | [**subtickCount**](#variable-subtickcount)   = `{0}`<br>_Number of subticks between neighboring major ticks._  |
|  int | [**tickCount**](#variable-tickcount)   = `{1}`<br>_Target number of major ticks, at least 1._  |
|  QTimeZone | [**timeZone**](#variable-timezone)  <br>_Time zone whose clock and calendar the ticks follow._  |
|  qreal | [**viewportHigh**](#variable-viewporthigh)   = `{0.0}`<br>_Upper bound of the visible range, above_ `viewportLow` _._ |
|  qreal | [**viewportLow**](#variable-viewportlow)   = `{0.0}`<br>_Lower bound of the visible range, in milliseconds since the Unix epoch._  |












































## Public Attributes Documentation





### variable minimumStep {#variable-minimumstep}

_Smallest major tick step, in milliseconds._ 
```C++
qreal QAccelPlot::Internal::CalendarTickParams::minimumStep;
```




<hr>




### variable subtickCount {#variable-subtickcount}

_Number of subticks between neighboring major ticks._ 
```C++
int QAccelPlot::Internal::CalendarTickParams::subtickCount;
```




<hr>




### variable tickCount {#variable-tickcount}

_Target number of major ticks, at least 1._ 
```C++
int QAccelPlot::Internal::CalendarTickParams::tickCount;
```




<hr>




### variable timeZone {#variable-timezone}

_Time zone whose clock and calendar the ticks follow._ 
```C++
QTimeZone QAccelPlot::Internal::CalendarTickParams::timeZone;
```




<hr>




### variable viewportHigh {#variable-viewporthigh}

_Upper bound of the visible range, above_ `viewportLow` _._
```C++
qreal QAccelPlot::Internal::CalendarTickParams::viewportHigh;
```




<hr>




### variable viewportLow {#variable-viewportlow}

_Lower bound of the visible range, in milliseconds since the Unix epoch._ 
```C++
qreal QAccelPlot::Internal::CalendarTickParams::viewportLow;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/formatters/internal/CalendarTicks.hpp`

