








# Class QAccelPlot::Internal::RecordHitIndex



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**RecordHitIndex**](classQAccelPlot_1_1Internal_1_1RecordHitIndex.md)



_Finds the drawn record nearest to a pixel position, for series that draw one record per data point._ [More...](#detailed-description)

* `#include <RecordHitIndex.hpp>`

















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**Query**](structQAccelPlot_1_1Internal_1_1RecordHitIndex_1_1Query.md) <br>_A record lookup around a pixel position._  |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::function&lt; std::optional&lt; qreal &gt;(int index)&gt; | [**Distance**](#typedef-distance)  <br>_Returns the pixel distance from the query position to record_ _index_ _, or nullopt when it is not drawn._ |
| typedef std::function&lt; std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt;(int index)&gt; | [**RangeAt**](#typedef-rangeat)  <br>_Returns record_ _index's_ _range along the position axis, or nullopt when it has none._ |




















## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**build**](#function-build) (int count, Qt::Orientation positionAxis, const [**RangeAt**](classQAccelPlot_1_1Internal_1_1RecordHitIndex.md#typedef-rangeat) & rangeAt) <br>_Rebuilds the ranges of_ _count_ _records along__positionAxis_ _from__rangeAt_ _._ |
|  void | [**invalidate**](#function-invalidate) () <br>_Marks the ranges out of date._  |
|  int | [**nearest**](#function-nearest) (const [**Query**](structQAccelPlot_1_1Internal_1_1RecordHitIndex_1_1Query.md) & query, const [**Axis**](classQAccelPlot_1_1Axis.md) & xAxis, const [**Axis**](classQAccelPlot_1_1Axis.md) & yAxis, const QSizeF & size, const [**Distance**](classQAccelPlot_1_1Internal_1_1RecordHitIndex.md#typedef-distance) & distance) const<br>_Returns the record of_ _query_ _nearest to its position, or -1; on a tie, the one with the highest index._ |
|  bool | [**valid**](#function-valid) () const<br>_Returns_ `true` _while the ranges are up to date._ |




























## Detailed Description


A spatial grid of the records' data ranges along their position axis narrows the candidates, and a pixel distance test picks among them. The ranges are rebuilt lazily after `invalidate()`. 


    
## Public Types Documentation





### typedef Distance {#typedef-distance}

_Returns the pixel distance from the query position to record_ _index_ _, or nullopt when it is not drawn._
```C++
using QAccelPlot::Internal::RecordHitIndex::Distance =  std::function<std::optional<qreal>(int index)>;
```




<hr>




### typedef RangeAt {#typedef-rangeat}

_Returns record_ _index's_ _range along the position axis, or nullopt when it has none._
```C++
using QAccelPlot::Internal::RecordHitIndex::RangeAt =  std::function<std::optional<Range>(int index)>;
```




<hr>
## Public Functions Documentation





### function build {#function-build}

_Rebuilds the ranges of_ _count_ _records along__positionAxis_ _from__rangeAt_ _._
```C++
void QAccelPlot::Internal::RecordHitIndex::build (
    int count,
    Qt::Orientation positionAxis,
    const RangeAt & rangeAt
) 
```



Only the position axis is indexed. Records such as candles often reach across much of the other axis, which would push them past the grid's per-rectangle cell limit into its linear scan; the pixel distance test covers that axis instead. 


        

<hr>




### function invalidate {#function-invalidate}

_Marks the ranges out of date._ 
```C++
void QAccelPlot::Internal::RecordHitIndex::invalidate () 
```




<hr>




### function nearest {#function-nearest}

_Returns the record of_ _query_ _nearest to its position, or -1; on a tie, the one with the highest index._
```C++
int QAccelPlot::Internal::RecordHitIndex::nearest (
    const Query & query,
    const Axis & xAxis,
    const Axis & yAxis,
    const QSizeF & size,
    const Distance & distance
) const
```



_xAxis_ and _yAxis_ map the position of an item of _size_ to data coordinates. 


        

<hr>




### function valid {#function-valid}

_Returns_ `true` _while the ranges are up to date._
```C++
bool QAccelPlot::Internal::RecordHitIndex::valid () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/RecordHitIndex.hpp`

