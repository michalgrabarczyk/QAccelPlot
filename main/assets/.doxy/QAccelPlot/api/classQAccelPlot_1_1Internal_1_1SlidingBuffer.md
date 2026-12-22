








# Class QAccelPlot::Internal::SlidingBuffer

**template &lt;typename T&gt;**



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**SlidingBuffer**](classQAccelPlot_1_1Internal_1_1SlidingBuffer.md)



_Contiguous buffer of numbers that grows at its end and drops elements from its front._ [More...](#detailed-description)

* `#include <SlidingBuffer.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**assign**](#function-assign) (std::vector&lt; T &gt; && values) <br>_Replaces the elements with those moved from_ _values_ _._ |
|  void | [**clear**](#function-clear) () noexcept<br>_Removes all elements, keeping the allocation._  |
|  T \* | [**data**](#function-data-12) () noexcept<br>_Returns a pointer to the first element._  |
|  const T \* | [**data**](#function-data-22) () noexcept const<br>_Returns a pointer to the first element._  |
|  void | [**dropFront**](#function-dropfront) (std::size\_t count) <br>_Removes the first_ _count_ _elements._ |
|  bool | [**empty**](#function-empty) () noexcept const<br>_Returns whether there are no elements._  |
|  T \* | [**extend**](#function-extend) (std::size\_t count) <br>_Adds_ _count_ _elements at the end and returns a pointer to the first of them, to be overwritten._ |
|  void | [**resetSize**](#function-resetsize) (std::size\_t size) <br>_Resizes the buffer to_ _size_ _elements for overwriting; their values are unspecified._ |
|  std::size\_t | [**size**](#function-size) () noexcept const<br>_Returns the number of elements._  |
|  void | [**truncate**](#function-truncate) (std::size\_t count) <br>_Removes the elements after the first_ _count_ _._ |




























## Detailed Description


Holds a bounded history: the elements slide through a vector of up to about twice their number and move back to its start only once as many were dropped as are left. Appending and dropping an element therefore takes amortized constant time, however many elements the buffer holds. 


    
## Public Functions Documentation





### function assign {#function-assign}

_Replaces the elements with those moved from_ _values_ _._
```C++
void QAccelPlot::Internal::SlidingBuffer::assign (
    std::vector< T > && values
) 
```




<hr>




### function clear {#function-clear}

_Removes all elements, keeping the allocation._ 
```C++
void QAccelPlot::Internal::SlidingBuffer::clear () noexcept
```




<hr>




### function data {#function-data-12}

_Returns a pointer to the first element._ 
```C++
T * QAccelPlot::Internal::SlidingBuffer::data () noexcept
```




<hr>




### function data {#function-data-22}

_Returns a pointer to the first element._ 
```C++
const T * QAccelPlot::Internal::SlidingBuffer::data () noexcept const
```




<hr>




### function dropFront {#function-dropfront}

_Removes the first_ _count_ _elements._
```C++
void QAccelPlot::Internal::SlidingBuffer::dropFront (
    std::size_t count
) 
```




<hr>




### function empty {#function-empty}

_Returns whether there are no elements._ 
```C++
bool QAccelPlot::Internal::SlidingBuffer::empty () noexcept const
```




<hr>




### function extend {#function-extend}

_Adds_ _count_ _elements at the end and returns a pointer to the first of them, to be overwritten._
```C++
T * QAccelPlot::Internal::SlidingBuffer::extend (
    std::size_t count
) 
```




<hr>




### function resetSize {#function-resetsize}

_Resizes the buffer to_ _size_ _elements for overwriting; their values are unspecified._
```C++
void QAccelPlot::Internal::SlidingBuffer::resetSize (
    std::size_t size
) 
```




<hr>




### function size {#function-size}

_Returns the number of elements._ 
```C++
std::size_t QAccelPlot::Internal::SlidingBuffer::size () noexcept const
```




<hr>




### function truncate {#function-truncate}

_Removes the elements after the first_ _count_ _._
```C++
void QAccelPlot::Internal::SlidingBuffer::truncate (
    std::size_t count
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/SlidingBuffer.hpp`

