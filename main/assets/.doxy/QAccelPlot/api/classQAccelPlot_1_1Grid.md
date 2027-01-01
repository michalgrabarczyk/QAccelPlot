








# Class QAccelPlot::Grid



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Grid**](classQAccelPlot_1_1Grid.md)



_Appearance of the plot grid, grouped as the_ `PlotView` __`grid` _property._[More...](#detailed-description)

* `#include <Grid.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1Grid["QAccelPlot::Grid"]

  external_base_classQAccelPlot_1_1Grid_1["QObject"]
  external_base_classQAccelPlot_1_1Grid_1 --> classQAccelPlot_1_1Grid

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property QColor | [**gridColor**](classQAccelPlot_1_1Grid.md#property-gridcolor-12)  <br>_Color of the major grid lines. Default:_ `Colors.dark.grid` _._ |
| property bool | [**gridHorizontalLinesVisible**](classQAccelPlot_1_1Grid.md#property-gridhorizontallinesvisible-12)  <br>_Whether horizontal major grid lines are drawn while_ `gridVisible` _is_`true` _. Default:_`true` _._ |
| property QML\_ANONYMOUSqreal | [**gridLineWidth**](classQAccelPlot_1_1Grid.md#property-gridlinewidth-12)  <br>_Width in pixels of the major grid lines. Default: 2._  |
| property bool | [**gridVerticalLinesVisible**](classQAccelPlot_1_1Grid.md#property-gridverticallinesvisible-12)  <br>_Whether vertical major grid lines are drawn while_ `gridVisible` _is_`true` _. Default:_`true` _._ |
| property bool | [**gridVisible**](classQAccelPlot_1_1Grid.md#property-gridvisible-12)  <br>_Whether major grid lines are visible. Default:_ `true` _._ |
| property [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md) \* | [**horizontalZeroLine**](classQAccelPlot_1_1Grid.md#property-horizontalzeroline-12)  <br>_Read-only constant: style of the line at Y = 0. Off by default._  |
| property QColor | [**subGridColor**](classQAccelPlot_1_1Grid.md#property-subgridcolor-12)  <br>_Color of the sub-grid lines. Default:_ `Colors.dark.subGrid` _._ |
| property bool | [**subGridHorizontalLinesVisible**](classQAccelPlot_1_1Grid.md#property-subgridhorizontallinesvisible-12)  <br>_Whether horizontal sub-grid lines are drawn while_ `subGridVisible` _is_`true` _. Default:_`true` _._ |
| property qreal | [**subGridLineWidth**](classQAccelPlot_1_1Grid.md#property-subgridlinewidth-12)  <br>_Width in pixels of the sub-grid lines. Default: 1._  |
| property bool | [**subGridVerticalLinesVisible**](classQAccelPlot_1_1Grid.md#property-subgridverticallinesvisible-12)  <br>_Whether vertical sub-grid lines are drawn while_ `subGridVisible` _is_`true` _. Default:_`true` _._ |
| property bool | [**subGridVisible**](classQAccelPlot_1_1Grid.md#property-subgridvisible-12)  <br>_Whether sub-grid lines are visible. Default:_ `true` _._ |
| property [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md) \* | [**verticalZeroLine**](classQAccelPlot_1_1Grid.md#property-verticalzeroline-12)  <br>_Read-only constant: style of the line at X = 0. Off by default._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**gridColorChanged**](classQAccelPlot_1_1Grid.md#signal-gridcolorchanged)  <br>_Emitted when the gridColor property changes._  |
| signal void | [**gridHorizontalLinesVisibleChanged**](classQAccelPlot_1_1Grid.md#signal-gridhorizontallinesvisiblechanged)  <br>_Emitted when the gridHorizontalLinesVisible property changes._  |
| signal void | [**gridLineWidthChanged**](classQAccelPlot_1_1Grid.md#signal-gridlinewidthchanged)  <br>_Emitted when the gridLineWidth property changes._  |
| signal void | [**gridVerticalLinesVisibleChanged**](classQAccelPlot_1_1Grid.md#signal-gridverticallinesvisiblechanged)  <br>_Emitted when the gridVerticalLinesVisible property changes._  |
| signal void | [**gridVisibleChanged**](classQAccelPlot_1_1Grid.md#signal-gridvisiblechanged)  <br>_Emitted when the gridVisible property changes._  |
| signal void | [**subGridColorChanged**](classQAccelPlot_1_1Grid.md#signal-subgridcolorchanged)  <br>_Emitted when the subGridColor property changes._  |
| signal void | [**subGridHorizontalLinesVisibleChanged**](classQAccelPlot_1_1Grid.md#signal-subgridhorizontallinesvisiblechanged)  <br>_Emitted when the subGridHorizontalLinesVisible property changes._  |
| signal void | [**subGridLineWidthChanged**](classQAccelPlot_1_1Grid.md#signal-subgridlinewidthchanged)  <br>_Emitted when the subGridLineWidth property changes._  |
| signal void | [**subGridVerticalLinesVisibleChanged**](classQAccelPlot_1_1Grid.md#signal-subgridverticallinesvisiblechanged)  <br>_Emitted when the subGridVerticalLinesVisible property changes._  |
| signal void | [**subGridVisibleChanged**](classQAccelPlot_1_1Grid.md#signal-subgridvisiblechanged)  <br>_Emitted when the subGridVisible property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Grid**](#function-grid) (QObject \* parent=nullptr) <br>_Constructs a_ [_**Grid**_](classQAccelPlot_1_1Grid.md) _with the given__parent_ _._ |
|  QColor | [**gridColor**](#function-gridcolor-22) () const<br>_Returns the major grid line color._  |
|  bool | [**gridHorizontalLinesVisible**](#function-gridhorizontallinesvisible-22) () const<br>_Returns_ `true` _if horizontal major grid lines are visible._ |
|  qreal | [**gridLineWidth**](#function-gridlinewidth-22) () const<br>_Returns the major grid line width._  |
|  bool | [**gridVerticalLinesVisible**](#function-gridverticallinesvisible-22) () const<br>_Returns_ `true` _if vertical major grid lines are visible._ |
|  bool | [**gridVisible**](#function-gridvisible-22) () const<br>_Returns_ `true` _if major grid lines are visible._ |
|  [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md) \* | [**horizontalZeroLine**](#function-horizontalzeroline-22) () const<br>_Returns the style of the line at Y = 0. Owned by the grid._  |
|  void | [**setGridColor**](#function-setgridcolor) (const QColor & c) <br>_Sets the major grid line color to_ _c_ _._ |
|  void | [**setGridHorizontalLinesVisible**](#function-setgridhorizontallinesvisible) (bool on) <br>_Sets horizontal major grid line visibility to_ _on_ _._ |
|  void | [**setGridLineWidth**](#function-setgridlinewidth) (qreal w) <br>_Sets the major grid line width to_ _w_ _._ |
|  void | [**setGridVerticalLinesVisible**](#function-setgridverticallinesvisible) (bool on) <br>_Sets vertical major grid line visibility to_ _on_ _._ |
|  void | [**setGridVisible**](#function-setgridvisible) (bool on) <br>_Sets major grid line visibility to_ _on_ _._ |
|  void | [**setSubGridColor**](#function-setsubgridcolor) (const QColor & c) <br>_Sets the sub-grid line color to_ _c_ _._ |
|  void | [**setSubGridHorizontalLinesVisible**](#function-setsubgridhorizontallinesvisible) (bool on) <br>_Sets horizontal sub-grid line visibility to_ _on_ _._ |
|  void | [**setSubGridLineWidth**](#function-setsubgridlinewidth) (qreal w) <br>_Sets the sub-grid line width to_ _w_ _._ |
|  void | [**setSubGridVerticalLinesVisible**](#function-setsubgridverticallinesvisible) (bool on) <br>_Sets vertical sub-grid line visibility to_ _on_ _._ |
|  void | [**setSubGridVisible**](#function-setsubgridvisible) (bool on) <br>_Sets sub-grid line visibility to_ _on_ _._ |
|  QColor | [**subGridColor**](#function-subgridcolor-22) () const<br>_Returns the sub-grid line color._  |
|  bool | [**subGridHorizontalLinesVisible**](#function-subgridhorizontallinesvisible-22) () const<br>_Returns_ `true` _if horizontal sub-grid lines are visible._ |
|  qreal | [**subGridLineWidth**](#function-subgridlinewidth-22) () const<br>_Returns the sub-grid line width._  |
|  bool | [**subGridVerticalLinesVisible**](#function-subgridverticallinesvisible-22) () const<br>_Returns_ `true` _if vertical sub-grid lines are visible._ |
|  bool | [**subGridVisible**](#function-subgridvisible-22) () const<br>_Returns_ `true` _if sub-grid lines are visible._ |
|  [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md) \* | [**verticalZeroLine**](#function-verticalzeroline-22) () const<br>_Returns the style of the line at X = 0. Owned by the grid._  |




























## Detailed Description


Major grid lines are drawn at the major ticks of `PlotView::xAxis` and `PlotView::yAxis`; sub-grid lines are drawn at their subticks, and with `TickPlacement.Bounds` also at the round values. Set `AxisTicker::tickValues` and `AxisTicker::subtickValues` to choose the positions.




**See also:** [**PlotView**](classQAccelPlot_1_1PlotView.md) 



    
## Public Properties Documentation





### property gridColor {#property-gridcolor-12}

_Color of the major grid lines. Default:_ `Colors.dark.grid` _._
```C++
QColor QAccelPlot::Grid::gridColor;
```




<hr>




### property gridHorizontalLinesVisible {#property-gridhorizontallinesvisible-12}

_Whether horizontal major grid lines are drawn while_ `gridVisible` _is_`true` _. Default:_`true` _._
```C++
bool QAccelPlot::Grid::gridHorizontalLinesVisible;
```




<hr>




### property gridLineWidth {#property-gridlinewidth-12}

_Width in pixels of the major grid lines. Default: 2._ 
```C++
QML_ANONYMOUSqreal QAccelPlot::Grid::gridLineWidth;
```




<hr>




### property gridVerticalLinesVisible {#property-gridverticallinesvisible-12}

_Whether vertical major grid lines are drawn while_ `gridVisible` _is_`true` _. Default:_`true` _._
```C++
bool QAccelPlot::Grid::gridVerticalLinesVisible;
```




<hr>




### property gridVisible {#property-gridvisible-12}

_Whether major grid lines are visible. Default:_ `true` _._
```C++
bool QAccelPlot::Grid::gridVisible;
```




<hr>




### property horizontalZeroLine {#property-horizontalzeroline-12}

_Read-only constant: style of the line at Y = 0. Off by default._ 
```C++
ZeroLine* QAccelPlot::Grid::horizontalZeroLine;
```




<hr>




### property subGridColor {#property-subgridcolor-12}

_Color of the sub-grid lines. Default:_ `Colors.dark.subGrid` _._
```C++
QColor QAccelPlot::Grid::subGridColor;
```




<hr>




### property subGridHorizontalLinesVisible {#property-subgridhorizontallinesvisible-12}

_Whether horizontal sub-grid lines are drawn while_ `subGridVisible` _is_`true` _. Default:_`true` _._
```C++
bool QAccelPlot::Grid::subGridHorizontalLinesVisible;
```




<hr>




### property subGridLineWidth {#property-subgridlinewidth-12}

_Width in pixels of the sub-grid lines. Default: 1._ 
```C++
qreal QAccelPlot::Grid::subGridLineWidth;
```




<hr>




### property subGridVerticalLinesVisible {#property-subgridverticallinesvisible-12}

_Whether vertical sub-grid lines are drawn while_ `subGridVisible` _is_`true` _. Default:_`true` _._
```C++
bool QAccelPlot::Grid::subGridVerticalLinesVisible;
```




<hr>




### property subGridVisible {#property-subgridvisible-12}

_Whether sub-grid lines are visible. Default:_ `true` _._
```C++
bool QAccelPlot::Grid::subGridVisible;
```




<hr>




### property verticalZeroLine {#property-verticalzeroline-12}

_Read-only constant: style of the line at X = 0. Off by default._ 
```C++
ZeroLine* QAccelPlot::Grid::verticalZeroLine;
```




<hr>
## Public Signals Documentation





### signal gridColorChanged {#signal-gridcolorchanged}

_Emitted when the gridColor property changes._ 
```C++
void QAccelPlot::Grid::gridColorChanged;
```




<hr>




### signal gridHorizontalLinesVisibleChanged {#signal-gridhorizontallinesvisiblechanged}

_Emitted when the gridHorizontalLinesVisible property changes._ 
```C++
void QAccelPlot::Grid::gridHorizontalLinesVisibleChanged;
```




<hr>




### signal gridLineWidthChanged {#signal-gridlinewidthchanged}

_Emitted when the gridLineWidth property changes._ 
```C++
void QAccelPlot::Grid::gridLineWidthChanged;
```




<hr>




### signal gridVerticalLinesVisibleChanged {#signal-gridverticallinesvisiblechanged}

_Emitted when the gridVerticalLinesVisible property changes._ 
```C++
void QAccelPlot::Grid::gridVerticalLinesVisibleChanged;
```




<hr>




### signal gridVisibleChanged {#signal-gridvisiblechanged}

_Emitted when the gridVisible property changes._ 
```C++
void QAccelPlot::Grid::gridVisibleChanged;
```




<hr>




### signal subGridColorChanged {#signal-subgridcolorchanged}

_Emitted when the subGridColor property changes._ 
```C++
void QAccelPlot::Grid::subGridColorChanged;
```




<hr>




### signal subGridHorizontalLinesVisibleChanged {#signal-subgridhorizontallinesvisiblechanged}

_Emitted when the subGridHorizontalLinesVisible property changes._ 
```C++
void QAccelPlot::Grid::subGridHorizontalLinesVisibleChanged;
```




<hr>




### signal subGridLineWidthChanged {#signal-subgridlinewidthchanged}

_Emitted when the subGridLineWidth property changes._ 
```C++
void QAccelPlot::Grid::subGridLineWidthChanged;
```




<hr>




### signal subGridVerticalLinesVisibleChanged {#signal-subgridverticallinesvisiblechanged}

_Emitted when the subGridVerticalLinesVisible property changes._ 
```C++
void QAccelPlot::Grid::subGridVerticalLinesVisibleChanged;
```




<hr>




### signal subGridVisibleChanged {#signal-subgridvisiblechanged}

_Emitted when the subGridVisible property changes._ 
```C++
void QAccelPlot::Grid::subGridVisibleChanged;
```




<hr>
## Public Functions Documentation





### function Grid {#function-grid}

_Constructs a_ [_**Grid**_](classQAccelPlot_1_1Grid.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::Grid::Grid (
    QObject * parent=nullptr
) 
```




<hr>




### function gridColor {#function-gridcolor-22}

_Returns the major grid line color._ 
```C++
QColor QAccelPlot::Grid::gridColor () const
```




<hr>




### function gridHorizontalLinesVisible {#function-gridhorizontallinesvisible-22}

_Returns_ `true` _if horizontal major grid lines are visible._
```C++
bool QAccelPlot::Grid::gridHorizontalLinesVisible () const
```




<hr>




### function gridLineWidth {#function-gridlinewidth-22}

_Returns the major grid line width._ 
```C++
qreal QAccelPlot::Grid::gridLineWidth () const
```




<hr>




### function gridVerticalLinesVisible {#function-gridverticallinesvisible-22}

_Returns_ `true` _if vertical major grid lines are visible._
```C++
bool QAccelPlot::Grid::gridVerticalLinesVisible () const
```




<hr>




### function gridVisible {#function-gridvisible-22}

_Returns_ `true` _if major grid lines are visible._
```C++
bool QAccelPlot::Grid::gridVisible () const
```




<hr>




### function horizontalZeroLine {#function-horizontalzeroline-22}

_Returns the style of the line at Y = 0. Owned by the grid._ 
```C++
ZeroLine * QAccelPlot::Grid::horizontalZeroLine () const
```




<hr>




### function setGridColor {#function-setgridcolor}

_Sets the major grid line color to_ _c_ _._
```C++
void QAccelPlot::Grid::setGridColor (
    const QColor & c
) 
```




<hr>




### function setGridHorizontalLinesVisible {#function-setgridhorizontallinesvisible}

_Sets horizontal major grid line visibility to_ _on_ _._
```C++
void QAccelPlot::Grid::setGridHorizontalLinesVisible (
    bool on
) 
```




<hr>




### function setGridLineWidth {#function-setgridlinewidth}

_Sets the major grid line width to_ _w_ _._
```C++
void QAccelPlot::Grid::setGridLineWidth (
    qreal w
) 
```




<hr>




### function setGridVerticalLinesVisible {#function-setgridverticallinesvisible}

_Sets vertical major grid line visibility to_ _on_ _._
```C++
void QAccelPlot::Grid::setGridVerticalLinesVisible (
    bool on
) 
```




<hr>




### function setGridVisible {#function-setgridvisible}

_Sets major grid line visibility to_ _on_ _._
```C++
void QAccelPlot::Grid::setGridVisible (
    bool on
) 
```




<hr>




### function setSubGridColor {#function-setsubgridcolor}

_Sets the sub-grid line color to_ _c_ _._
```C++
void QAccelPlot::Grid::setSubGridColor (
    const QColor & c
) 
```




<hr>




### function setSubGridHorizontalLinesVisible {#function-setsubgridhorizontallinesvisible}

_Sets horizontal sub-grid line visibility to_ _on_ _._
```C++
void QAccelPlot::Grid::setSubGridHorizontalLinesVisible (
    bool on
) 
```




<hr>




### function setSubGridLineWidth {#function-setsubgridlinewidth}

_Sets the sub-grid line width to_ _w_ _._
```C++
void QAccelPlot::Grid::setSubGridLineWidth (
    qreal w
) 
```




<hr>




### function setSubGridVerticalLinesVisible {#function-setsubgridverticallinesvisible}

_Sets vertical sub-grid line visibility to_ _on_ _._
```C++
void QAccelPlot::Grid::setSubGridVerticalLinesVisible (
    bool on
) 
```




<hr>




### function setSubGridVisible {#function-setsubgridvisible}

_Sets sub-grid line visibility to_ _on_ _._
```C++
void QAccelPlot::Grid::setSubGridVisible (
    bool on
) 
```




<hr>




### function subGridColor {#function-subgridcolor-22}

_Returns the sub-grid line color._ 
```C++
QColor QAccelPlot::Grid::subGridColor () const
```




<hr>




### function subGridHorizontalLinesVisible {#function-subgridhorizontallinesvisible-22}

_Returns_ `true` _if horizontal sub-grid lines are visible._
```C++
bool QAccelPlot::Grid::subGridHorizontalLinesVisible () const
```




<hr>




### function subGridLineWidth {#function-subgridlinewidth-22}

_Returns the sub-grid line width._ 
```C++
qreal QAccelPlot::Grid::subGridLineWidth () const
```




<hr>




### function subGridVerticalLinesVisible {#function-subgridverticallinesvisible-22}

_Returns_ `true` _if vertical sub-grid lines are visible._
```C++
bool QAccelPlot::Grid::subGridVerticalLinesVisible () const
```




<hr>




### function subGridVisible {#function-subgridvisible-22}

_Returns_ `true` _if sub-grid lines are visible._
```C++
bool QAccelPlot::Grid::subGridVisible () const
```




<hr>




### function verticalZeroLine {#function-verticalzeroline-22}

_Returns the style of the line at X = 0. Owned by the grid._ 
```C++
ZeroLine * QAccelPlot::Grid::verticalZeroLine () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/grid/Grid.hpp`

