








# Struct QAccelPlot::Internal::SplitPrecisionValue



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**SplitPrecisionValue**](structQAccelPlot_1_1Internal_1_1SplitPrecisionValue.md)



_A double carried to the GPU as two floats,_ `high` _+_`low` _._[More...](#detailed-description)

* `#include <SplitPrecision.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**high**](#variable-high)   = `{0.0f}`<br>_The value rounded to float._  |
|  float | [**low**](#variable-low)   = `{0.0f}`<br>_The remainder of the value minus_ `high` _, rounded to float._ |












































## Detailed Description


shaders/split\_precision.glsl subtracts two of them part by part, which resolves differences far below the float spacing of `high`. 


    
## Public Attributes Documentation





### variable high {#variable-high}

_The value rounded to float._ 
```C++
float QAccelPlot::Internal::SplitPrecisionValue::high;
```




<hr>




### variable low {#variable-low}

_The remainder of the value minus_ `high` _, rounded to float._
```C++
float QAccelPlot::Internal::SplitPrecisionValue::low;
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/SplitPrecision.hpp`

