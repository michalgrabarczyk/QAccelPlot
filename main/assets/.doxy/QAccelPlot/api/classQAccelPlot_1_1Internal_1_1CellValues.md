








# Class QAccelPlot::Internal::CellValues



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**CellValues**](classQAccelPlot_1_1Internal_1_1CellValues.md)



_Cell values stored as floats or as doubles._ [More...](#detailed-description)

* `#include <CellValues.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**assign**](#function-assign-12) (std::vector&lt; float &gt; && values) <br>_Replaces the values with float_ _values_ _, moved without copying._ |
|  void | [**assign**](#function-assign-22) (std::vector&lt; double &gt; && values) <br>_Replaces the values with double_ _values_ _, moved without copying._ |
|  double | [**at**](#function-at) (std::size\_t index) noexcept const<br>_Returns the value at_ _index_ _, which must be below_`size()` _, widened to double._ |
|  const double \* | [**doubles**](#function-doubles) () noexcept const<br>_Returns the double values, or_ `nullptr` _while the values are floats._ |
|  bool | [**empty**](#function-empty) () noexcept const<br>_Returns whether no values are stored._  |
|  const float \* | [**floats**](#function-floats) () noexcept const<br>_Returns the float values, or_ `nullptr` _while the values are doubles._ |
|  int | [**floatsPerValue**](#function-floatspervalue) () noexcept const<br>_Returns the floats each value takes in a GPU texture: 2 for split-precision doubles, else 1._  |
|  bool | [**isDouble**](#function-isdouble) () noexcept const<br>_Returns whether the values are doubles._  |
|  std::size\_t | [**size**](#function-size) () noexcept const<br>_Returns the number of stored values._  |
|  [**NumberView**](structQAccelPlot_1_1Internal_1_1NumberView.md) | [**view**](#function-view) () noexcept const<br>_Returns a view over the values; only valid until the next_ `assign()` _._ |




























## Detailed Description


Holds exactly one of the two buffers; assigning one releases the other. 


    
## Public Functions Documentation





### function assign {#function-assign-12}

_Replaces the values with float_ _values_ _, moved without copying._
```C++
void QAccelPlot::Internal::CellValues::assign (
    std::vector< float > && values
) 
```




<hr>




### function assign {#function-assign-22}

_Replaces the values with double_ _values_ _, moved without copying._
```C++
void QAccelPlot::Internal::CellValues::assign (
    std::vector< double > && values
) 
```




<hr>




### function at {#function-at}

_Returns the value at_ _index_ _, which must be below_`size()` _, widened to double._
```C++
double QAccelPlot::Internal::CellValues::at (
    std::size_t index
) noexcept const
```




<hr>




### function doubles {#function-doubles}

_Returns the double values, or_ `nullptr` _while the values are floats._
```C++
const double * QAccelPlot::Internal::CellValues::doubles () noexcept const
```




<hr>




### function empty {#function-empty}

_Returns whether no values are stored._ 
```C++
bool QAccelPlot::Internal::CellValues::empty () noexcept const
```




<hr>




### function floats {#function-floats}

_Returns the float values, or_ `nullptr` _while the values are doubles._
```C++
const float * QAccelPlot::Internal::CellValues::floats () noexcept const
```




<hr>




### function floatsPerValue {#function-floatspervalue}

_Returns the floats each value takes in a GPU texture: 2 for split-precision doubles, else 1._ 
```C++
int QAccelPlot::Internal::CellValues::floatsPerValue () noexcept const
```




<hr>




### function isDouble {#function-isdouble}

_Returns whether the values are doubles._ 
```C++
bool QAccelPlot::Internal::CellValues::isDouble () noexcept const
```




<hr>




### function size {#function-size}

_Returns the number of stored values._ 
```C++
std::size_t QAccelPlot::Internal::CellValues::size () noexcept const
```




<hr>




### function view {#function-view}

_Returns a view over the values; only valid until the next_ `assign()` _._
```C++
NumberView QAccelPlot::Internal::CellValues::view () noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/CellValues.hpp`

