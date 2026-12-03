








# Class QAccelPlot::RangeAccumulator



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**RangeAccumulator**](classQAccelPlot_1_1RangeAccumulator.md)



_Collects values into the_ `Range` _that covers them._[More...](#detailed-description)

* `#include <Range.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**RangeAccumulator**](#function-rangeaccumulator-12) () = default<br>_Creates an empty accumulator._  |
|   | [**RangeAccumulator**](#function-rangeaccumulator-22) (const std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; & initial) <br>_Creates an accumulator holding_ _initial_ _;_`std::nullopt` _makes it empty._ |
|  void | [**include**](#function-include-12) (double value) <br>_Widens the range to include_ _value_ _; NaN leaves it unchanged._ |
|  void | [**include**](#function-include-22) (const std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; & other) <br>_Widens the range to cover_ _other_ _;_`std::nullopt` _leaves it unchanged._ |
|  std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; | [**range**](#function-range) () const<br>_Returns the range of the values included so far, never reversed, or_ `std::nullopt` _when there are none._ |




























## Detailed Description


Starts empty, or from an existing range. NaN is ignored; deciding which other values are valid, such as non-positive ones on a log axis, is left to the caller. 


    
## Public Functions Documentation





### function RangeAccumulator {#function-rangeaccumulator-12}

_Creates an empty accumulator._ 
```C++
QAccelPlot::RangeAccumulator::RangeAccumulator () = default
```




<hr>




### function RangeAccumulator {#function-rangeaccumulator-22}

_Creates an accumulator holding_ _initial_ _;_`std::nullopt` _makes it empty._
```C++
inline explicit QAccelPlot::RangeAccumulator::RangeAccumulator (
    const std::optional< Range > & initial
) 
```




<hr>




### function include {#function-include-12}

_Widens the range to include_ _value_ _; NaN leaves it unchanged._
```C++
inline void QAccelPlot::RangeAccumulator::include (
    double value
) 
```




<hr>




### function include {#function-include-22}

_Widens the range to cover_ _other_ _;_`std::nullopt` _leaves it unchanged._
```C++
inline void QAccelPlot::RangeAccumulator::include (
    const std::optional< Range > & other
) 
```




<hr>




### function range {#function-range}

_Returns the range of the values included so far, never reversed, or_ `std::nullopt` _when there are none._
```C++
inline std::optional< Range > QAccelPlot::RangeAccumulator::range () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/Range.hpp`

