








# Struct QAccelPlot::Internal::NumberView



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**NumberView**](structQAccelPlot_1_1Internal_1_1NumberView.md)



_Read-only strided view over numbers stored as doubles or as floats; at most one pointer is set._ [More...](#detailed-description)

* `#include <NumberView.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  const double \* | [**doubles**](#variable-doubles)   = `{nullptr}`<br>_Numbers stored as doubles, or_ `nullptr` _._ |
|  const float \* | [**floats**](#variable-floats)   = `{nullptr}`<br>_Numbers stored as floats, or_ `nullptr` _when_`doubles` _is set._ |
|  int | [**stride**](#variable-stride)   = `{1}`<br>_Elements between consecutive numbers in the set buffer._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  double | [**at**](#function-at) (int index, int offset=0) noexcept const<br>_Returns element_ _offset_ _of number__index_ _widened to double, or NaN when empty; no bounds check._ |
|  bool | [**empty**](#function-empty) () noexcept const<br>_Returns whether neither pointer is set._  |




























## Detailed Description


The pointers refer to buffers the view does not own. 


    
## Public Attributes Documentation





### variable doubles {#variable-doubles}

_Numbers stored as doubles, or_ `nullptr` _._
```C++
const double* QAccelPlot::Internal::NumberView::doubles;
```




<hr>




### variable floats {#variable-floats}

_Numbers stored as floats, or_ `nullptr` _when_`doubles` _is set._
```C++
const float* QAccelPlot::Internal::NumberView::floats;
```




<hr>




### variable stride {#variable-stride}

_Elements between consecutive numbers in the set buffer._ 
```C++
int QAccelPlot::Internal::NumberView::stride;
```




<hr>
## Public Functions Documentation





### function at {#function-at}

_Returns element_ _offset_ _of number__index_ _widened to double, or NaN when empty; no bounds check._
```C++
double QAccelPlot::Internal::NumberView::at (
    int index,
    int offset=0
) noexcept const
```




<hr>




### function empty {#function-empty}

_Returns whether neither pointer is set._ 
```C++
bool QAccelPlot::Internal::NumberView::empty () noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/internal/NumberView.hpp`

