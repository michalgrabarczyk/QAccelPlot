








# Struct QAccelPlot::HeatmapSeries::Edges



[**ClassList**](annotated.md) **>** [**Edges**](structQAccelPlot_1_1HeatmapSeries_1_1Edges.md)



[_**Grid**_](classQAccelPlot_1_1Grid.md) _edges. In_`edges_` _an unset edge is NaN;_`resolvedEdges()` _resolves it._
























## Public Attributes

| Type | Name |
| ---: | :--- |
|  qreal | [**xMax**](#variable-xmax)  <br> |
|  qreal | [**xMin**](#variable-xmin)  <br> |
|  qreal | [**yMax**](#variable-ymax)  <br> |
|  qreal | [**yMin**](#variable-ymin)  <br> |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  qreal | [**end**](#function-end) (Qt::Orientation orientation) const<br>_Returns the edge at which the last cell along_ _orientation_ _ends._ |
|  bool | [**isFinite**](#function-isfinite) () const<br>_Returns whether all four edges are finite._  |
|  qreal | [**start**](#function-start) (Qt::Orientation orientation) const<br>_Returns the edge at which cell 0 along_ _orientation_ _starts._ |




























## Public Attributes Documentation





### variable xMax {#variable-xmax}

```C++
qreal QAccelPlot::HeatmapSeries::Edges::xMax;
```




<hr>




### variable xMin {#variable-xmin}

```C++
qreal QAccelPlot::HeatmapSeries::Edges::xMin;
```




<hr>




### variable yMax {#variable-ymax}

```C++
qreal QAccelPlot::HeatmapSeries::Edges::yMax;
```




<hr>




### variable yMin {#variable-ymin}

```C++
qreal QAccelPlot::HeatmapSeries::Edges::yMin;
```




<hr>
## Public Functions Documentation





### function end {#function-end}

_Returns the edge at which the last cell along_ _orientation_ _ends._
```C++
qreal Edges::end (
    Qt::Orientation orientation
) const
```




<hr>




### function isFinite {#function-isfinite}

_Returns whether all four edges are finite._ 
```C++
bool Edges::isFinite () const
```




<hr>




### function start {#function-start}

_Returns the edge at which cell 0 along_ _orientation_ _starts._
```C++
qreal Edges::start (
    Qt::Orientation orientation
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/HeatmapSeries.hpp`

