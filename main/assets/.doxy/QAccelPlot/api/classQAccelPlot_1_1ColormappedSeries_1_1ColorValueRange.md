








# Class QAccelPlot::ColormappedSeries::ColorValueRange



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) **>** [**ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md)



_Smallest and largest color value the colormap can map, which unset bounds resolve to._ [More...](#detailed-description)

* `#include <ColormappedSeries.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ColorValueRange**](#function-colorvaluerange) (bool logScale) <br>_Creates an empty range for a colormap that is logarithmic when_ _logScale_ _is set._ |
|  void | [**include**](#function-include-12) (double value) <br>_Widens the range to_ _value_ _when the colormap can map it._ |
|  void | [**include**](#function-include-22) (const float \* values, std::size\_t count, std::size\_t stride=1) <br>_Widens the range to each of_ _count_ _values,__stride_ _floats apart from__values_ _on._ |
|  bool | [**isEmpty**](#function-isempty) () const<br>_Returns whether no value was included that the colormap can map._  |
|  double | [**max**](#function-max) () const<br>_Returns the largest included value; only meaningful while not_ `isEmpty()` _._ |
|  double | [**min**](#function-min) () const<br>_Returns the smallest included value; only meaningful while not_ `isEmpty()` _._ |




























## Detailed Description


`include()` drops a value the colormap cannot map: a non-finite one, and under `Colormap::logScale` one below the smallest positive normal float. The shaders take the logarithm in single precision, and GPUs without subnormal support read subnormals as zero. 


    
## Public Functions Documentation





### function ColorValueRange {#function-colorvaluerange}

_Creates an empty range for a colormap that is logarithmic when_ _logScale_ _is set._
```C++
explicit QAccelPlot::ColormappedSeries::ColorValueRange::ColorValueRange (
    bool logScale
) 
```




<hr>




### function include {#function-include-12}

_Widens the range to_ _value_ _when the colormap can map it._
```C++
void QAccelPlot::ColormappedSeries::ColorValueRange::include (
    double value
) 
```




<hr>




### function include {#function-include-22}

_Widens the range to each of_ _count_ _values,__stride_ _floats apart from__values_ _on._
```C++
void QAccelPlot::ColormappedSeries::ColorValueRange::include (
    const float * values,
    std::size_t count,
    std::size_t stride=1
) 
```



Use it for values stored in one array: it scans them without a call per value. 


        

<hr>




### function isEmpty {#function-isempty}

_Returns whether no value was included that the colormap can map._ 
```C++
bool QAccelPlot::ColormappedSeries::ColorValueRange::isEmpty () const
```




<hr>




### function max {#function-max}

_Returns the largest included value; only meaningful while not_ `isEmpty()` _._
```C++
double QAccelPlot::ColormappedSeries::ColorValueRange::max () const
```




<hr>




### function min {#function-min}

_Returns the smallest included value; only meaningful while not_ `isEmpty()` _._
```C++
double QAccelPlot::ColormappedSeries::ColorValueRange::min () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/ColormappedSeries.hpp`

