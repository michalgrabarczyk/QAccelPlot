








# Class QAccelPlot::Internal::BlockRanges



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**BlockRanges**](classQAccelPlot_1_1Internal_1_1BlockRanges.md)



[_**Ranges**_](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) _of a sliding history of data points, kept per block so that a few new or dropped data points need no full scan._[More...](#detailed-description)

* `#include <BlockRanges.hpp>`

















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**Ranges**](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) <br>[_**Ranges**_](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) _in both dimensions; a dimension without a valid coordinate has none._ |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::function&lt; [**Ranges**](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md)(qint64 first, qint64 last)&gt; | [**Scan**](#typedef-scan)  <br>_Function that returns the ranges of data points [_ _first_ _,__last_ _)._ |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**changed**](#function-changed) (qint64 number) <br>_Discards the block of data point_ _number_ _, which changed._ |
|  void | [**clear**](#function-clear) () <br>_Discards all blocks._  |
|  [**Ranges**](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) | [**ranges**](#function-ranges) (qint64 first, qint64 last, const [**Scan**](classQAccelPlot_1_1Internal_1_1BlockRanges.md#typedef-scan) & scan) <br>_Returns the ranges of the history [_ _first_ _,__last_ _), scanning with__scan_ _what no block holds yet._ |




























## Detailed Description


Data points are numbered from the first one ever stored, so their numbers stay the same while the oldest ones are dropped. Only the data points at both ends of the history, outside whole blocks, are scanned anew. 


    
## Public Types Documentation





### typedef Scan {#typedef-scan}

_Function that returns the ranges of data points [_ _first_ _,__last_ _)._
```C++
using QAccelPlot::Internal::BlockRanges::Scan =  std::function<Ranges(qint64 first, qint64 last)>;
```




<hr>
## Public Functions Documentation





### function changed {#function-changed}

_Discards the block of data point_ _number_ _, which changed._
```C++
void QAccelPlot::Internal::BlockRanges::changed (
    qint64 number
) 
```




<hr>




### function clear {#function-clear}

_Discards all blocks._ 
```C++
void QAccelPlot::Internal::BlockRanges::clear () 
```




<hr>




### function ranges {#function-ranges}

_Returns the ranges of the history [_ _first_ _,__last_ _), scanning with__scan_ _what no block holds yet._
```C++
Ranges QAccelPlot::Internal::BlockRanges::ranges (
    qint64 first,
    qint64 last,
    const Scan & scan
) 
```



Neither end moves back from one call to the next, unless [**clear()**](classQAccelPlot_1_1Internal_1_1BlockRanges.md#function-clear) was called between them. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/BlockRanges.hpp`

