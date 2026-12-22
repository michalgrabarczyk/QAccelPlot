








# Struct QAccelPlot::Internal::HeatmapScroll



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**HeatmapScroll**](structQAccelPlot_1_1Internal_1_1HeatmapScroll.md)



_Edges of a heatmap grid that scrolls: it moves by whole cells as rows or columns are appended and dropped._ [More...](#detailed-description)

* `#include <HeatmapGrid.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  double | [**anchor**](#variable-anchor)   = `{0.0}`<br>_Position of the outer edge of cell_ `anchorCell` _._ |
|  qint64 | [**anchorCell**](#variable-anchorcell)   = `{0}`<br>_Number of the cell at_ `anchor` _._ |
|  Qt::Orientation | [**direction**](#variable-direction)   = `{Qt::Horizontal}`<br>`Qt::Horizontal` _for appended columns,_`Qt::Vertical` _for appended rows._ |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  double | [**edge**](#function-edge) (qint64 cell, double cellSpan) const<br>_Returns the position of the edge at which cell number_ _cell_ _starts, with cells of__cellSpan_ _._ |




























## Detailed Description


Every edge is computed from one fixed edge and a number of cells, so rounding errors don't add up over a long stream. 


    
## Public Attributes Documentation





### variable anchor {#variable-anchor}

_Position of the outer edge of cell_ `anchorCell` _._
```C++
double QAccelPlot::Internal::HeatmapScroll::anchor;
```




<hr>




### variable anchorCell {#variable-anchorcell}

_Number of the cell at_ `anchor` _._
```C++
qint64 QAccelPlot::Internal::HeatmapScroll::anchorCell;
```




<hr>




### variable direction {#variable-direction}

`Qt::Horizontal` _for appended columns,_`Qt::Vertical` _for appended rows._
```C++
Qt::Orientation QAccelPlot::Internal::HeatmapScroll::direction;
```




<hr>
## Public Functions Documentation





### function edge {#function-edge}

_Returns the position of the edge at which cell number_ _cell_ _starts, with cells of__cellSpan_ _._
```C++
double QAccelPlot::Internal::HeatmapScroll::edge (
    qint64 cell,
    double cellSpan
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/HeatmapGrid.hpp`

