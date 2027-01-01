








# Class QAccelPlot::DataAnchor



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**DataAnchor**](classQAccelPlot_1_1DataAnchor.md)



_A QQuickItem that tracks a data-coordinate rectangle in pixel space._ [More...](#detailed-description)

* `#include <DataAnchor.hpp>`



Inherits the following classes: QQuickItem




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1DataAnchor["QAccelPlot::DataAnchor"]

  external_base_classQAccelPlot_1_1DataAnchor_1["QQuickItem"]
  external_base_classQAccelPlot_1_1DataAnchor_1 --> classQAccelPlot_1_1DataAnchor

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property qreal | [**dataX1**](classQAccelPlot_1_1DataAnchor.md#property-datax1-12)  <br>_X data coordinate of one vertical edge of the anchor, in either order with_ `dataX2` _._ |
| property qreal | [**dataX2**](classQAccelPlot_1_1DataAnchor.md#property-datax2-12)  <br>_X data coordinate of the other vertical edge of the anchor._  |
| property qreal | [**dataY1**](classQAccelPlot_1_1DataAnchor.md#property-datay1-12)  <br>_Y data coordinate of one horizontal edge of the anchor, in either order with_ `dataY2` _._ |
| property qreal | [**dataY2**](classQAccelPlot_1_1DataAnchor.md#property-datay2-12)  <br>_Y data coordinate of the other horizontal edge of the anchor._  |
| property qreal | [**hoverRadius**](classQAccelPlot_1_1DataAnchor.md#property-hoverradius-12)  <br>_Pick distance in pixels beyond the anchor's edges, by which_ [_**contains()**_](classQAccelPlot_1_1DataAnchor.md#function-contains) _expands the hit area. Default: 6._ |
| property QRectF | [**plotRect**](classQAccelPlot_1_1DataAnchor.md#property-plotrect-12)  <br>_Plot area in the parent item's pixel coordinates; in a child of the plot, bind it to_ `PlotView::plotRect` _._ |
| property [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**xAxis**](classQAccelPlot_1_1DataAnchor.md#property-xaxis-12)  <br>_The horizontal axis used to map data X coordinates to pixel positions._  |
| property [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**yAxis**](classQAccelPlot_1_1DataAnchor.md#property-yaxis-12)  <br>_The vertical axis used to map data Y coordinates to pixel positions._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**dataX1Changed**](classQAccelPlot_1_1DataAnchor.md#signal-datax1changed)  <br>_Emitted when the dataX1 property changes._  |
| signal void | [**dataX2Changed**](classQAccelPlot_1_1DataAnchor.md#signal-datax2changed)  <br>_Emitted when the dataX2 property changes._  |
| signal void | [**dataY1Changed**](classQAccelPlot_1_1DataAnchor.md#signal-datay1changed)  <br>_Emitted when the dataY1 property changes._  |
| signal void | [**dataY2Changed**](classQAccelPlot_1_1DataAnchor.md#signal-datay2changed)  <br>_Emitted when the dataY2 property changes._  |
| signal void | [**hoverRadiusChanged**](classQAccelPlot_1_1DataAnchor.md#signal-hoverradiuschanged)  <br>_Emitted when the hoverRadius property changes._  |
| signal void | [**plotRectChanged**](classQAccelPlot_1_1DataAnchor.md#signal-plotrectchanged)  <br>_Emitted when the plotRect property changes._  |
| signal void | [**xAxisChanged**](classQAccelPlot_1_1DataAnchor.md#signal-xaxischanged)  <br>_Emitted when the xAxis property changes._  |
| signal void | [**yAxisChanged**](classQAccelPlot_1_1DataAnchor.md#signal-yaxischanged)  <br>_Emitted when the yAxis property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**DataAnchor**](#function-dataanchor) (QQuickItem \* parent=nullptr) <br>_Constructs a_ [_**DataAnchor**_](classQAccelPlot_1_1DataAnchor.md) _with the given__parent_ _._ |
|  bool | [**contains**](#function-contains) (const QPointF & point) override const<br>_Returns_ `true` _if__point_ _falls within the item's bounding rect expanded by hoverRadius on all sides._ |
|  qreal | [**dataX1**](#function-datax1-22) () const<br>_Returns the X data coordinate of the first edge._  |
|  qreal | [**dataX2**](#function-datax2-22) () const<br>_Returns the X data coordinate of the second edge._  |
|  qreal | [**dataY1**](#function-datay1-22) () const<br>_Returns the Y data coordinate of the first edge._  |
|  qreal | [**dataY2**](#function-datay2-22) () const<br>_Returns the Y data coordinate of the second edge._  |
|  qreal | [**hoverRadius**](#function-hoverradius-22) () const<br>_Returns the hover pick distance in pixels._  |
|  QRectF | [**plotRect**](#function-plotrect-22) () const<br>_Returns the plot area in the parent item's pixel coordinates._  |
|  void | [**setDataX1**](#function-setdatax1) (qreal value) <br>_Sets the X data coordinate of the first edge to_ _value_ _._ |
|  void | [**setDataX2**](#function-setdatax2) (qreal value) <br>_Sets the X data coordinate of the second edge to_ _value_ _._ |
|  void | [**setDataY1**](#function-setdatay1) (qreal value) <br>_Sets the Y data coordinate of the first edge to_ _value_ _._ |
|  void | [**setDataY2**](#function-setdatay2) (qreal value) <br>_Sets the Y data coordinate of the second edge to_ _value_ _._ |
|  void | [**setHoverRadius**](#function-sethoverradius) (qreal radius) <br>_Sets the hover pick distance to_ _radius_ _pixels._ |
|  void | [**setPlotRect**](#function-setplotrect) (const QRectF & rect) <br>_Sets the plot area to_ _rect_ _, in the parent item's pixel coordinates._ |
|  void | [**setXAxis**](#function-setxaxis) ([**Axis**](classQAccelPlot_1_1Axis.md) \* axis) <br>_Sets the horizontal axis to_ _axis_ _._ |
|  void | [**setYAxis**](#function-setyaxis) ([**Axis**](classQAccelPlot_1_1Axis.md) \* axis) <br>_Sets the vertical axis to_ _axis_ _._ |
|  [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**xAxis**](#function-xaxis-22) () const<br>_Returns the horizontal axis._  |
|  [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**yAxis**](#function-yaxis-22) () const<br>_Returns the vertical axis._  |




























## Detailed Description


Declare [**DataAnchor**](classQAccelPlot_1_1DataAnchor.md) as a child of [**PlotView**](classQAccelPlot_1_1PlotView.md) or of an item over it, set `xAxis`, `yAxis`, and `plotRect`, and nest any QML items (Rectangle, Text, HoverHandler, TapHandler …) inside it. They follow pan and zoom.




**
**


* **Point annotation**: set `dataX1` == `dataX2` and `dataY1` == `dataY2`. The item has zero size but [**contains()**](classQAccelPlot_1_1DataAnchor.md#function-contains) still responds within hoverRadius.
* **Vertical line**: set `dataX1` == `dataX2` and different Y values. The item has zero width but a non-zero height.
* **Rectangle / range band**: supply four distinct data coordinates.




On a log axis, a coordinate at or below zero lies at the plot edge of the smallest values.




**See also:** [**Axis**](classQAccelPlot_1_1Axis.md) 



    
## Public Properties Documentation





### property dataX1 {#property-datax1-12}

_X data coordinate of one vertical edge of the anchor, in either order with_ `dataX2` _._
```C++
qreal QAccelPlot::DataAnchor::dataX1;
```




<hr>




### property dataX2 {#property-datax2-12}

_X data coordinate of the other vertical edge of the anchor._ 
```C++
qreal QAccelPlot::DataAnchor::dataX2;
```




<hr>




### property dataY1 {#property-datay1-12}

_Y data coordinate of one horizontal edge of the anchor, in either order with_ `dataY2` _._
```C++
qreal QAccelPlot::DataAnchor::dataY1;
```




<hr>




### property dataY2 {#property-datay2-12}

_Y data coordinate of the other horizontal edge of the anchor._ 
```C++
qreal QAccelPlot::DataAnchor::dataY2;
```




<hr>




### property hoverRadius {#property-hoverradius-12}

_Pick distance in pixels beyond the anchor's edges, by which_ [_**contains()**_](classQAccelPlot_1_1DataAnchor.md#function-contains) _expands the hit area. Default: 6._
```C++
qreal QAccelPlot::DataAnchor::hoverRadius;
```



Lets HoverHandler and TapHandler respond on point and line anchors, which have no area of their own. 


        

<hr>




### property plotRect {#property-plotrect-12}

_Plot area in the parent item's pixel coordinates; in a child of the plot, bind it to_ `PlotView::plotRect` _._
```C++
QRectF QAccelPlot::DataAnchor::plotRect;
```




<hr>




### property xAxis {#property-xaxis-12}

_The horizontal axis used to map data X coordinates to pixel positions._ 
```C++
Axis* QAccelPlot::DataAnchor::xAxis;
```




<hr>




### property yAxis {#property-yaxis-12}

_The vertical axis used to map data Y coordinates to pixel positions._ 
```C++
Axis* QAccelPlot::DataAnchor::yAxis;
```




<hr>
## Public Signals Documentation





### signal dataX1Changed {#signal-datax1changed}

_Emitted when the dataX1 property changes._ 
```C++
void QAccelPlot::DataAnchor::dataX1Changed;
```




<hr>




### signal dataX2Changed {#signal-datax2changed}

_Emitted when the dataX2 property changes._ 
```C++
void QAccelPlot::DataAnchor::dataX2Changed;
```




<hr>




### signal dataY1Changed {#signal-datay1changed}

_Emitted when the dataY1 property changes._ 
```C++
void QAccelPlot::DataAnchor::dataY1Changed;
```




<hr>




### signal dataY2Changed {#signal-datay2changed}

_Emitted when the dataY2 property changes._ 
```C++
void QAccelPlot::DataAnchor::dataY2Changed;
```




<hr>




### signal hoverRadiusChanged {#signal-hoverradiuschanged}

_Emitted when the hoverRadius property changes._ 
```C++
void QAccelPlot::DataAnchor::hoverRadiusChanged;
```




<hr>




### signal plotRectChanged {#signal-plotrectchanged}

_Emitted when the plotRect property changes._ 
```C++
void QAccelPlot::DataAnchor::plotRectChanged;
```




<hr>




### signal xAxisChanged {#signal-xaxischanged}

_Emitted when the xAxis property changes._ 
```C++
void QAccelPlot::DataAnchor::xAxisChanged;
```




<hr>




### signal yAxisChanged {#signal-yaxischanged}

_Emitted when the yAxis property changes._ 
```C++
void QAccelPlot::DataAnchor::yAxisChanged;
```




<hr>
## Public Functions Documentation





### function DataAnchor {#function-dataanchor}

_Constructs a_ [_**DataAnchor**_](classQAccelPlot_1_1DataAnchor.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::DataAnchor::DataAnchor (
    QQuickItem * parent=nullptr
) 
```




<hr>




### function contains {#function-contains}

_Returns_ `true` _if__point_ _falls within the item's bounding rect expanded by hoverRadius on all sides._
```C++
bool QAccelPlot::DataAnchor::contains (
    const QPointF & point
) override const
```





**Parameters:**


* `point` Point in item-local coordinates. 




        

<hr>




### function dataX1 {#function-datax1-22}

_Returns the X data coordinate of the first edge._ 
```C++
qreal QAccelPlot::DataAnchor::dataX1 () const
```




<hr>




### function dataX2 {#function-datax2-22}

_Returns the X data coordinate of the second edge._ 
```C++
qreal QAccelPlot::DataAnchor::dataX2 () const
```




<hr>




### function dataY1 {#function-datay1-22}

_Returns the Y data coordinate of the first edge._ 
```C++
qreal QAccelPlot::DataAnchor::dataY1 () const
```




<hr>




### function dataY2 {#function-datay2-22}

_Returns the Y data coordinate of the second edge._ 
```C++
qreal QAccelPlot::DataAnchor::dataY2 () const
```




<hr>




### function hoverRadius {#function-hoverradius-22}

_Returns the hover pick distance in pixels._ 
```C++
qreal QAccelPlot::DataAnchor::hoverRadius () const
```




<hr>




### function plotRect {#function-plotrect-22}

_Returns the plot area in the parent item's pixel coordinates._ 
```C++
QRectF QAccelPlot::DataAnchor::plotRect () const
```




<hr>




### function setDataX1 {#function-setdatax1}

_Sets the X data coordinate of the first edge to_ _value_ _._
```C++
void QAccelPlot::DataAnchor::setDataX1 (
    qreal value
) 
```




<hr>




### function setDataX2 {#function-setdatax2}

_Sets the X data coordinate of the second edge to_ _value_ _._
```C++
void QAccelPlot::DataAnchor::setDataX2 (
    qreal value
) 
```




<hr>




### function setDataY1 {#function-setdatay1}

_Sets the Y data coordinate of the first edge to_ _value_ _._
```C++
void QAccelPlot::DataAnchor::setDataY1 (
    qreal value
) 
```




<hr>




### function setDataY2 {#function-setdatay2}

_Sets the Y data coordinate of the second edge to_ _value_ _._
```C++
void QAccelPlot::DataAnchor::setDataY2 (
    qreal value
) 
```




<hr>




### function setHoverRadius {#function-sethoverradius}

_Sets the hover pick distance to_ _radius_ _pixels._
```C++
void QAccelPlot::DataAnchor::setHoverRadius (
    qreal radius
) 
```




<hr>




### function setPlotRect {#function-setplotrect}

_Sets the plot area to_ _rect_ _, in the parent item's pixel coordinates._
```C++
void QAccelPlot::DataAnchor::setPlotRect (
    const QRectF & rect
) 
```




<hr>




### function setXAxis {#function-setxaxis}

_Sets the horizontal axis to_ _axis_ _._
```C++
void QAccelPlot::DataAnchor::setXAxis (
    Axis * axis
) 
```




<hr>




### function setYAxis {#function-setyaxis}

_Sets the vertical axis to_ _axis_ _._
```C++
void QAccelPlot::DataAnchor::setYAxis (
    Axis * axis
) 
```




<hr>




### function xAxis {#function-xaxis-22}

_Returns the horizontal axis._ 
```C++
Axis * QAccelPlot::DataAnchor::xAxis () const
```




<hr>




### function yAxis {#function-yaxis-22}

_Returns the vertical axis._ 
```C++
Axis * QAccelPlot::DataAnchor::yAxis () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/annotations/DataAnchor.hpp`

