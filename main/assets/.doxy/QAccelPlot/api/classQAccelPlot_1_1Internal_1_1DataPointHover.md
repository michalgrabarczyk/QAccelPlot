








# Class QAccelPlot::Internal::DataPointHover



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**DataPointHover**](classQAccelPlot_1_1Internal_1_1DataPointHover.md)



_The hovered data point of a series that highlights single data points, and its hover color._ [More...](#detailed-description)

* `#include <DataPointHover.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**DataPointHover**](#function-datapointhover) ([**PlotSeries**](classQAccelPlot_1_1PlotSeries.md) & series, std::function&lt; void()&gt; indexChanged, const QColor & color={}) <br>_Creates the hover state of_ _series_ _, with no hovered data point and__color_ _as its hover color._ |
|  QColor | [**color**](#function-color) () const<br>_Returns the hover color._  |
|  int | [**index**](#function-index) () const<br>_Returns the index of the hovered data point, or -1 when none is hovered._  |
|  void | [**keepWithin**](#function-keepwithin) (int count) <br>_Clears the hovered data point when a data change leaves the series with only_ _count_ _data points._ |
|  bool | [**setColor**](#function-setcolor) (const QColor & color) <br>_Sets the hover color to_ _color_ _and repaints the series. Returns whether the color changed._ |
|  void | [**setIndex**](#function-setindex) (int index) <br>_Sets the hovered data point to_ _index_ _, or to none when__index_ _is -1._ |
|  QColor | [**shaderColor**](#function-shadercolor) () const<br>_Returns the color the shader draws the hovered data point with: the hover color, or transparent when it is invalid._  |
|  float | [**shaderIndex**](#function-shaderindex) () const<br>_Returns the index the shader highlights: the hovered index, or -1 when the hover color is invalid._  |




























## Detailed Description


Owns the hover rules such series share. Setting the index updates the series' `hovered` property, reports the change, and repaints the series when the change shows, that is when the hover color is valid. An invalid hover color highlights no data point. 


    
## Public Functions Documentation





### function DataPointHover {#function-datapointhover}

_Creates the hover state of_ _series_ _, with no hovered data point and__color_ _as its hover color._
```C++
QAccelPlot::Internal::DataPointHover::DataPointHover (
    PlotSeries & series,
    std::function< void()> indexChanged,
    const QColor & color={}
) 
```



_indexChanged_ runs after every change of the index; the series emits its `hoveredIndexChanged()` there. 


        

<hr>




### function color {#function-color}

_Returns the hover color._ 
```C++
QColor QAccelPlot::Internal::DataPointHover::color () const
```




<hr>




### function index {#function-index}

_Returns the index of the hovered data point, or -1 when none is hovered._ 
```C++
int QAccelPlot::Internal::DataPointHover::index () const
```




<hr>




### function keepWithin {#function-keepwithin}

_Clears the hovered data point when a data change leaves the series with only_ _count_ _data points._
```C++
void QAccelPlot::Internal::DataPointHover::keepWithin (
    int count
) 
```




<hr>




### function setColor {#function-setcolor}

_Sets the hover color to_ _color_ _and repaints the series. Returns whether the color changed._
```C++
bool QAccelPlot::Internal::DataPointHover::setColor (
    const QColor & color
) 
```




<hr>




### function setIndex {#function-setindex}

_Sets the hovered data point to_ _index_ _, or to none when__index_ _is -1._
```C++
void QAccelPlot::Internal::DataPointHover::setIndex (
    int index
) 
```




<hr>




### function shaderColor {#function-shadercolor}

_Returns the color the shader draws the hovered data point with: the hover color, or transparent when it is invalid._ 
```C++
QColor QAccelPlot::Internal::DataPointHover::shaderColor () const
```




<hr>




### function shaderIndex {#function-shaderindex}

_Returns the index the shader highlights: the hovered index, or -1 when the hover color is invalid._ 
```C++
float QAccelPlot::Internal::DataPointHover::shaderIndex () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/DataPointHover.hpp`

