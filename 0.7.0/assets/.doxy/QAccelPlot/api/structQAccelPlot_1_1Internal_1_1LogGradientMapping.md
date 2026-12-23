








# Struct QAccelPlot::Internal::LogGradientMapping



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**LogGradientMapping**](structQAccelPlot_1_1Internal_1_1LogGradientMapping.md)



_Converts an interpolated x = log10(value / reference) to the palette coordinate scale \* (10^x - 1) + offset._ 

* `#include <GradientCoordinates.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**offset**](#variable-offset)   = `{0.0f}`<br>_Palette coordinate of the reference value._  |
|  qreal | [**reference**](#variable-reference)   = `{1.0}`<br>_Positive value that keeps x small and 10^x within float range._  |
|  float | [**scale**](#variable-scale)   = `{0.0f}`<br>_Multiplier of 10^x - 1._  |












































## Public Attributes Documentation





### variable offset {#variable-offset}

_Palette coordinate of the reference value._ 
```C++
float QAccelPlot::Internal::LogGradientMapping::offset;
```




<hr>




### variable reference {#variable-reference}

_Positive value that keeps x small and 10^x within float range._ 
```C++
qreal QAccelPlot::Internal::LogGradientMapping::reference;
```




<hr>




### variable scale {#variable-scale}

_Multiplier of 10^x - 1._ 
```C++
float QAccelPlot::Internal::LogGradientMapping::scale;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/effects/internal/GradientCoordinates.hpp`

