








# Struct QAccelPlot::Internal::SplitPrecisionUniforms



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**SplitPrecisionUniforms**](structQAccelPlot_1_1Internal_1_1SplitPrecisionUniforms.md)



_The std140 uniform members_ `splitValues` _and_`splitPrecisionOne` _, at a 4-byte aligned offset._

* `#include <SplitValueRangeUniforms.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**splitPrecisionOne**](#variable-splitprecisionone)  <br>_Always 1.0, see split\_precision.glsl._  |
|  int | [**splitValues**](#variable-splitvalues)  <br>_1 when each value takes a high and a low float, 0 for one float._  |












































## Public Attributes Documentation





### variable splitPrecisionOne {#variable-splitprecisionone}

_Always 1.0, see split\_precision.glsl._ 
```C++
float QAccelPlot::Internal::SplitPrecisionUniforms::splitPrecisionOne;
```




<hr>




### variable splitValues {#variable-splitvalues}

_1 when each value takes a high and a low float, 0 for one float._ 
```C++
int QAccelPlot::Internal::SplitPrecisionUniforms::splitValues;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/SplitValueRangeUniforms.hpp`

