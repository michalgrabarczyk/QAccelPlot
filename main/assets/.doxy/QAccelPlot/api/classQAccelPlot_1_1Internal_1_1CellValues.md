








# Class QAccelPlot::Internal::CellValues



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**CellValues**](classQAccelPlot_1_1Internal_1_1CellValues.md)



_Cell values stored as floats or as doubles._ [More...](#detailed-description)

* `#include <CellValues.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**append**](#function-append-12) (const float \* values, std::size\_t count) <br>_Adds_ _count_ _float__values_ _at the end. Stored doubles stay doubles._ |
|  void | [**append**](#function-append-22) (const double \* values, std::size\_t count) <br>_Adds_ _count_ _double__values_ _at the end. Stored floats become doubles._ |
|  void | [**assign**](#function-assign-12) (std::vector&lt; float &gt; && values) <br>_Replaces the values with float_ _values_ _, moved without copying._ |
|  void | [**assign**](#function-assign-22) (std::vector&lt; double &gt; && values) <br>_Replaces the values with double_ _values_ _, moved without copying._ |
|  double | [**at**](#function-at) (std::size\_t index) noexcept const<br>_Returns the value at_ _index_ _, which must be below_`size()` _, widened to double._ |
|  const double \* | [**doubles**](#function-doubles) () noexcept const<br>_Returns the double values, or_ `nullptr` _while the values are floats._ |
|  void | [**dropFront**](#function-dropfront) (std::size\_t count) <br>_Removes the first_ _count_ _values._ |
|  const float \* | [**floats**](#function-floats) () noexcept const<br>_Returns the float values, or_ `nullptr` _while the values are doubles._ |
|  int | [**floatsPerValue**](#function-floatspervalue) () noexcept const<br>_Returns the floats each value takes in a GPU texture: 2 for split-precision doubles, else 1._  |
|  bool | [**isDouble**](#function-isdouble) () noexcept const<br>_Returns whether the values are doubles._  |
|  std::size\_t | [**size**](#function-size) () noexcept const<br>_Returns the number of stored values._  |
|  void | [**truncate**](#function-truncate) (std::size\_t count) <br>_Removes the values after the first_ _count_ _._ |




























## Detailed Description


Holds exactly one of the two buffers; assigning one releases the other. 


    
## Public Functions Documentation





### function append {#function-append-12}

_Adds_ _count_ _float__values_ _at the end. Stored doubles stay doubles._
```C++
void QAccelPlot::Internal::CellValues::append (
    const float * values,
    std::size_t count
) 
```




<hr>




### function append {#function-append-22}

_Adds_ _count_ _double__values_ _at the end. Stored floats become doubles._
```C++
void QAccelPlot::Internal::CellValues::append (
    const double * values,
    std::size_t count
) 
```




<hr>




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




### function dropFront {#function-dropfront}

_Removes the first_ _count_ _values._
```C++
void QAccelPlot::Internal::CellValues::dropFront (
    std::size_t count
) 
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




### function truncate {#function-truncate}

_Removes the values after the first_ _count_ _._
```C++
void QAccelPlot::Internal::CellValues::truncate (
    std::size_t count
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/CellValues.hpp`

