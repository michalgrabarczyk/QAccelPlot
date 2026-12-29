








# Struct QAccelPlot::PlotSeries::DataRanges



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**PlotSeries**](classQAccelPlot_1_1PlotSeries.md) **>** [**DataRanges**](structQAccelPlot_1_1PlotSeries_1_1DataRanges.md)



_Ranges of a series in both dimensions._ [More...](#detailed-description)

* `#include <PlotSeries.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; | [**x**](#variable-x)  <br>[_**Range**_](structQAccelPlot_1_1Range.md) _reported to the horizontal axis._ |
|  [**Internal::FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) | [**xRoom**](#variable-xroom)   = `{}`<br>_Ends of_ `x` _that_`fitRoom()` _returns._ |
|  std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; | [**y**](#variable-y)  <br>[_**Range**_](structQAccelPlot_1_1Range.md) _reported to the vertical axis._ |
|  [**Internal::FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) | [**yRoom**](#variable-yroom)   = `{}`<br>_Ends of_ `y` _that_`fitRoom()` _returns._ |












































## Detailed Description


A dimension without a valid coordinate is unset; a range that is not finite or is reversed counts as unset. 


    
## Public Attributes Documentation





### variable x {#variable-x}

[_**Range**_](structQAccelPlot_1_1Range.md) _reported to the horizontal axis._
```C++
std::optional<Range> QAccelPlot::PlotSeries::DataRanges::x;
```




<hr>




### variable xRoom {#variable-xroom}

_Ends of_ `x` _that_`fitRoom()` _returns._
```C++
Internal::FitRoom QAccelPlot::PlotSeries::DataRanges::xRoom;
```




<hr>




### variable y {#variable-y}

[_**Range**_](structQAccelPlot_1_1Range.md) _reported to the vertical axis._
```C++
std::optional<Range> QAccelPlot::PlotSeries::DataRanges::y;
```




<hr>




### variable yRoom {#variable-yroom}

_Ends of_ `y` _that_`fitRoom()` _returns._
```C++
Internal::FitRoom QAccelPlot::PlotSeries::DataRanges::yRoom;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/PlotSeries.hpp`

