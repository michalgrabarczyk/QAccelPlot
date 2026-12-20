








# Struct QAccelPlot::Internal::ColormapExtremeUniforms



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**ColormapExtremeUniforms**](structQAccelPlot_1_1Internal_1_1ColormapExtremeUniforms.md)



_The std140 uniform members that colormap\_extremes.glsl reads, at a 16-byte aligned offset._ 

* `#include <ColormapExtremeUniforms.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**invalidColor**](#variable-invalidcolor)  <br>_Color of unmappable values, not premultiplied; alpha -1 while unset._  |
|  float | [**overColor**](#variable-overcolor)  <br>_Color of values on the over side, not premultiplied; alpha -1 while unset._  |
|  float | [**overThreshold**](#variable-overthreshold)  <br>_(high, low, 1, 0) of the over threshold, or all 0 while unset._  |
|  float | [**underColor**](#variable-undercolor)  <br>_Color of values on the under side, not premultiplied; alpha -1 while unset._  |
|  float | [**underThreshold**](#variable-underthreshold)  <br>_(high, low, 1, 0) of the under threshold, or all 0 while unset._  |












































## Public Attributes Documentation





### variable invalidColor {#variable-invalidcolor}

_Color of unmappable values, not premultiplied; alpha -1 while unset._ 
```C++
float QAccelPlot::Internal::ColormapExtremeUniforms::invalidColor[4];
```




<hr>




### variable overColor {#variable-overcolor}

_Color of values on the over side, not premultiplied; alpha -1 while unset._ 
```C++
float QAccelPlot::Internal::ColormapExtremeUniforms::overColor[4];
```




<hr>




### variable overThreshold {#variable-overthreshold}

_(high, low, 1, 0) of the over threshold, or all 0 while unset._ 
```C++
float QAccelPlot::Internal::ColormapExtremeUniforms::overThreshold[4];
```




<hr>




### variable underColor {#variable-undercolor}

_Color of values on the under side, not premultiplied; alpha -1 while unset._ 
```C++
float QAccelPlot::Internal::ColormapExtremeUniforms::underColor[4];
```




<hr>




### variable underThreshold {#variable-underthreshold}

_(high, low, 1, 0) of the under threshold, or all 0 while unset._ 
```C++
float QAccelPlot::Internal::ColormapExtremeUniforms::underThreshold[4];
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp`

