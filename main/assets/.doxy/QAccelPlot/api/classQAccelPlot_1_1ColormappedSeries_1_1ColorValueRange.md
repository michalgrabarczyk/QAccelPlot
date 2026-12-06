








# Class QAccelPlot::ColormappedSeries::ColorValueRange



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) **>** [**ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md)



_Smallest and largest color value the colormap can map, which unset bounds resolve to._ [More...](#detailed-description)

* `#include <ColormappedSeries.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ColorValueRange**](#function-colorvaluerange) (bool logScale) <br>_Creates an empty range for a colormap that is logarithmic when_ _logScale_ _is set._ |
|  void | [**include**](#function-include-14) (double value) <br>_Widens the range to_ _value_ _when the colormap can map it._ |
|  void | [**include**](#function-include-24) (const float \* values, std::size\_t count, std::size\_t stride=1) <br>_Widens the range to each of_ _count_ _values,__stride_ _floats apart from__values_ _on._ |
|  void | [**include**](#function-include-34) (const double \* values, std::size\_t count, std::size\_t stride=1) <br>_Widens the range to each of_ _count_ _values,__stride_ _doubles apart from__values_ _on._ |
|  void | [**include**](#function-include-44) (const [**Internal::NumberView**](structQAccelPlot_1_1Internal_1_1NumberView.md) & values, std::size\_t count) <br>_Widens the range to the first_ _count_ _values of__values_ _._ |
|  std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; | [**range**](#function-range) () const<br>_Returns the range of the included values, or_ `std::nullopt` _when the colormap could map none._ |




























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




### function include {#function-include-14}

_Widens the range to_ _value_ _when the colormap can map it._
```C++
void QAccelPlot::ColormappedSeries::ColorValueRange::include (
    double value
) 
```




<hr>




### function include {#function-include-24}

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




### function include {#function-include-34}

_Widens the range to each of_ _count_ _values,__stride_ _doubles apart from__values_ _on._
```C++
void QAccelPlot::ColormappedSeries::ColorValueRange::include (
    const double * values,
    std::size_t count,
    std::size_t stride=1
) 
```




<hr>




### function include {#function-include-44}

_Widens the range to the first_ _count_ _values of__values_ _._
```C++
void QAccelPlot::ColormappedSeries::ColorValueRange::include (
    const Internal::NumberView & values,
    std::size_t count
) 
```




<hr>




### function range {#function-range}

_Returns the range of the included values, or_ `std::nullopt` _when the colormap could map none._
```C++
std::optional< Range > QAccelPlot::ColormappedSeries::ColorValueRange::range () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/ColormappedSeries.hpp`

