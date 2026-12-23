








# Struct QAccelPlot::Internal::SplitValueRangeUniforms



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**SplitValueRangeUniforms**](structQAccelPlot_1_1Internal_1_1SplitValueRangeUniforms.md)



_The std140 uniform members_ `valueMin` _and_`valueMax` _that split\_precision.glsl reads, at an 8-byte aligned offset._

* `#include <SplitValueRangeUniforms.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**valueMax**](#variable-valuemax)  <br>_Split-precision (high, low) value mapped to colormap position 1._  |
|  float | [**valueMin**](#variable-valuemin)  <br>_Split-precision (high, low) value mapped to colormap position 0._  |












































## Public Attributes Documentation





### variable valueMax {#variable-valuemax}

_Split-precision (high, low) value mapped to colormap position 1._ 
```C++
float QAccelPlot::Internal::SplitValueRangeUniforms::valueMax[2];
```




<hr>




### variable valueMin {#variable-valuemin}

_Split-precision (high, low) value mapped to colormap position 0._ 
```C++
float QAccelPlot::Internal::SplitValueRangeUniforms::valueMin[2];
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/SplitValueRangeUniforms.hpp`

