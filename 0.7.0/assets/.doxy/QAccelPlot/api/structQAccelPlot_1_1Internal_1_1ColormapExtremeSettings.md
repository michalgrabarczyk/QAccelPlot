








# Struct QAccelPlot::Internal::ColormapExtremeSettings



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md)



_The colors a colormap gives besides its ramp and their thresholds, as a material keeps them._ 

* `#include <ColormapExtremeUniforms.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  QColor | [**invalidColor**](#variable-invalidcolor)  <br>_Color of unmappable values; invalid leaves them to the series._  |
|  QColor | [**overColor**](#variable-overcolor)  <br>_Color of values on the over side; invalid keeps the ramp._  |
|  std::optional&lt; QVector2D &gt; | [**overThreshold**](#variable-overthreshold)  <br>_Split-precision (high, low) over threshold relative to the value origin; empty while unset._  |
|  QColor | [**underColor**](#variable-undercolor)  <br>_Color of values on the under side; invalid keeps the ramp._  |
|  std::optional&lt; QVector2D &gt; | [**underThreshold**](#variable-underthreshold)  <br>_Split-precision (high, low) under threshold relative to the value origin; empty while unset._  |












































## Public Attributes Documentation





### variable invalidColor {#variable-invalidcolor}

_Color of unmappable values; invalid leaves them to the series._ 
```C++
QColor QAccelPlot::Internal::ColormapExtremeSettings::invalidColor;
```




<hr>




### variable overColor {#variable-overcolor}

_Color of values on the over side; invalid keeps the ramp._ 
```C++
QColor QAccelPlot::Internal::ColormapExtremeSettings::overColor;
```




<hr>




### variable overThreshold {#variable-overthreshold}

_Split-precision (high, low) over threshold relative to the value origin; empty while unset._ 
```C++
std::optional<QVector2D> QAccelPlot::Internal::ColormapExtremeSettings::overThreshold;
```




<hr>




### variable underColor {#variable-undercolor}

_Color of values on the under side; invalid keeps the ramp._ 
```C++
QColor QAccelPlot::Internal::ColormapExtremeSettings::underColor;
```




<hr>




### variable underThreshold {#variable-underthreshold}

_Split-precision (high, low) under threshold relative to the value origin; empty while unset._ 
```C++
std::optional<QVector2D> QAccelPlot::Internal::ColormapExtremeSettings::underThreshold;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp`

