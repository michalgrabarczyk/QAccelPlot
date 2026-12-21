








# Class QAccelPlot::BarBorder



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**BarBorder**](classQAccelPlot_1_1BarBorder.md)



_The_ `border` _grouped property of_`BarSeries :` _outline color, width, and which bar edges it strokes._[More...](#detailed-description)

* `#include <BarBorder.hpp>`



Inherits the following classes: [QAccelPlot::Border](classQAccelPlot_1_1Border.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1BarBorder["QAccelPlot::BarBorder"]

  classQAccelPlot_1_1Border["QAccelPlot::Border"]
  classQAccelPlot_1_1Border --> classQAccelPlot_1_1BarBorder
  click classQAccelPlot_1_1Border "../classQAccelPlot_1_1Border/" "Open QAccelPlot::Border"

  external_base_classQAccelPlot_1_1Border_1["QObject"]
  external_base_classQAccelPlot_1_1Border_1 --> classQAccelPlot_1_1Border

```




































## Public Properties

| Type | Name |
| ---: | :--- |
| property QML\_ANONYMOUSBarSeries::Edges | [**edges**](classQAccelPlot_1_1BarBorder.md#property-edges-12)  <br>_Bar edges the outline strokes. Default:_ `BarSeries.AllEdges` _._ |


## Public Properties inherited from QAccelPlot::Border

See [QAccelPlot::Border](classQAccelPlot_1_1Border.md)

| Type | Name |
| ---: | :--- |
| property QML\_ANONYMOUSQColor | [**color**](classQAccelPlot_1_1Border.md#property-color-12)  <br>_Outline color._  |
| property qreal | [**width**](classQAccelPlot_1_1Border.md#property-width-12)  <br>_Outline width in pixels, clamped to at least 0. 0 draws no outline._  |






## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**edgesChanged**](classQAccelPlot_1_1BarBorder.md#signal-edgeschanged)  <br>_Emitted when the edges property changes._  |


## Public Signals inherited from QAccelPlot::Border

See [QAccelPlot::Border](classQAccelPlot_1_1Border.md)

| Type | Name |
| ---: | :--- |
| signal void | [**colorChanged**](classQAccelPlot_1_1Border.md#signal-colorchanged)  <br>_Emitted when the color property changes._  |
| signal void | [**widthChanged**](classQAccelPlot_1_1Border.md#signal-widthchanged)  <br>_Emitted when the width property changes._  |






## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**BarBorder**](#function-barborder) (const QColor & color, qreal width, QObject \* parent=nullptr) <br>_Constructs a border with the given default_ _color_ _and__width_ _that strokes all edges, owned by__parent_ _._ |
|  BarSeries::Edges | [**edges**](#function-edges-22) () const<br>_Returns the bar edges the outline strokes._  |
|  void | [**setEdges**](#function-setedges) (BarSeries::Edges edges) <br>_Sets the bar edges the outline strokes to_ _edges_ _._ |


## Public Functions inherited from QAccelPlot::Border

See [QAccelPlot::Border](classQAccelPlot_1_1Border.md)

| Type | Name |
| ---: | :--- |
|   | [**Border**](classQAccelPlot_1_1Border.md#function-border) (const QColor & color, qreal width, QObject \* parent=nullptr) <br>_Constructs a border with the given default_ _color_ _and__width_ _, owned by__parent_ _._ |
|  QColor | [**color**](classQAccelPlot_1_1Border.md#function-color-22) () const<br>_Returns the outline color._  |
|  void | [**setColor**](classQAccelPlot_1_1Border.md#function-setcolor) (const QColor & color) <br>_Sets the outline color to_ _color_ _._ |
|  void | [**setWidth**](classQAccelPlot_1_1Border.md#function-setwidth) (qreal width) <br>_Sets the outline width to_ _width_ _pixels. Negative values are clamped to 0._ |
|  qreal | [**width**](classQAccelPlot_1_1Border.md#function-width-22) () const<br>_Returns the outline width in pixels._  |






















































## Detailed Description


`edges` names the edges relative to each bar, so one setting fits both orientations and bars on either side of `BarSeries::baselineValue :` `BarSeries.ValueEdge` is the top of a vertical bar above the baseline and the bottom of one below it, and for a horizontal bar the ends lie along the X axis.



```C++
QAccelPlot.BarSeries {
    border.width: 2
    border.edges: QAccelPlot.BarSeries.ValueEdge
}
```



The outline lies inside the bar. Where a bar is too small for the outline at both ends or both sides, the outline narrows so at least 1 px of fill stays visible. Ends and sides are fitted separately: a bar stroked at only one end keeps the full stroke width at that end up to the bar's length, whether or not `BarSeries.Sides` is set. 


    
## Public Properties Documentation





### property edges {#property-edges-12}

_Bar edges the outline strokes. Default:_ `BarSeries.AllEdges` _._
```C++
QML_ANONYMOUSBarSeries::Edges QAccelPlot::BarBorder::edges;
```



`BarSeries.ValueEdge` is the end of each bar at its value, `BarSeries.BaseEdge` the end at `baselineValue`, and `BarSeries.Sides` the two edges along the bar. Combine flags with ``\|, as in `BarSeries.ValueEdge | BarSeries.Sides`. 


        

<hr>
## Public Signals Documentation





### signal edgesChanged {#signal-edgeschanged}

_Emitted when the edges property changes._ 
```C++
void QAccelPlot::BarBorder::edgesChanged;
```




<hr>
## Public Functions Documentation





### function BarBorder {#function-barborder}

_Constructs a border with the given default_ _color_ _and__width_ _that strokes all edges, owned by__parent_ _._
```C++
explicit QAccelPlot::BarBorder::BarBorder (
    const QColor & color,
    qreal width,
    QObject * parent=nullptr
) 
```




<hr>




### function edges {#function-edges-22}

_Returns the bar edges the outline strokes._ 
```C++
BarSeries::Edges QAccelPlot::BarBorder::edges () const
```




<hr>




### function setEdges {#function-setedges}

_Sets the bar edges the outline strokes to_ _edges_ _._
```C++
void QAccelPlot::BarBorder::setEdges (
    BarSeries::Edges edges
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/BarBorder.hpp`

