








# Class QAccelPlot::HeatmapCellSelection



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**HeatmapCellSelection**](classQAccelPlot_1_1HeatmapCellSelection.md)



_A selection of cells of one_ `HeatmapSeries` _, which the series draws._[More...](#detailed-description)

* `#include <HeatmapCellSelection.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1HeatmapCellSelection["QAccelPlot::HeatmapCellSelection"]

  external_base_classQAccelPlot_1_1HeatmapCellSelection_1["QObject"]
  external_base_classQAccelPlot_1_1HeatmapCellSelection_1 --> classQAccelPlot_1_1HeatmapCellSelection

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property [**Border**](classQAccelPlot_1_1Border.md) \* | [**border**](classQAccelPlot_1_1HeatmapCellSelection.md#property-border-12)  <br>_Outline of the selected region, inside its boundary cells. Default:_ `Colors.dark.selectionBorder` _, width 1._ |
| property Qt::MouseButton | [**button**](classQAccelPlot_1_1HeatmapCellSelection.md#property-button-12)  <br>_Mouse button that clicks and drags. Default: Qt.LeftButton._  |
| property int | [**count**](classQAccelPlot_1_1HeatmapCellSelection.md#property-count-12)  <br>_Read-only: number of selected cells._  |
| property Qt::KeyboardModifiers | [**dragModifiers**](classQAccelPlot_1_1HeatmapCellSelection.md#property-dragmodifiers-12)  <br>_Exact Qt::KeyboardModifiers that make a drag select a block of cells. Default: Qt.ShiftModifier._  |
| property bool | [**enabled**](classQAccelPlot_1_1HeatmapCellSelection.md#property-enabled-12)  <br>_Enables gestures; disabling cancels a drag in progress and keeps the selection. Default: true._  |
| property QColor | [**fillColor**](classQAccelPlot_1_1HeatmapCellSelection.md#property-fillcolor-12)  <br>_Color mixed over the selected cells. Default:_ `Colors.dark.selectionFill` _. Assign_`undefined` _to return to it._ |
| property QVariantList | [**selectedCells**](classQAccelPlot_1_1HeatmapCellSelection.md#property-selectedcells-12)  <br>_Read-only: the selected cells as objects with_ `row` _and_`column` _fields, row by row._ |
| property bool | [**selecting**](classQAccelPlot_1_1HeatmapCellSelection.md#property-selecting-12)  <br>_Read-only: true while a drag is selecting a block._  |
| property HeatmapSeries \* | [**series**](classQAccelPlot_1_1HeatmapCellSelection.md#property-series-12)  <br>_Heatmap whose cells are selected. Changing it clears the selection._  |
| property Qt::KeyboardModifiers | [**toggleModifiers**](classQAccelPlot_1_1HeatmapCellSelection.md#property-togglemodifiers-12)  <br>_Exact Qt::KeyboardModifiers that make a click toggle a cell. Default: Qt.ControlModifier._  |
| property QColor | [**unselectedFillColor**](classQAccelPlot_1_1HeatmapCellSelection.md#property-unselectedfillcolor-12)  <br>_Color mixed over the unselected cells while any cell is selected. Default: transparent. Assign_ `undefined` _to return to it._ |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**buttonChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-buttonchanged)  <br>_Emitted when the button property changes._  |
| signal void | [**dragModifiersChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-dragmodifierschanged)  <br>_Emitted when the dragModifiers property changes._  |
| signal void | [**enabledChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-enabledchanged)  <br>_Emitted when the enabled property changes._  |
| signal void | [**fillColorChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-fillcolorchanged)  <br>_Emitted when the fillColor property changes._  |
| signal void | [**selectingChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-selectingchanged)  <br>_Emitted when a drag starts or ends._  |
| signal void | [**selectionChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-selectionchanged)  <br>_Emitted once per call or change of the series that changes the selected cells or their rows and columns._  |
| signal void | [**seriesChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-serieschanged)  <br>_Emitted when the series property changes._  |
| signal void | [**toggleModifiersChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-togglemodifierschanged)  <br>_Emitted when the toggleModifiers property changes._  |
| signal void | [**unselectedFillColorChanged**](classQAccelPlot_1_1HeatmapCellSelection.md#signal-unselectedfillcolorchanged)  <br>_Emitted when the unselectedFillColor property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**HeatmapCellSelection**](#function-heatmapcellselection) (QObject \* parent=nullptr) <br>_Constructs a selection without a series._  |
|  [**Border**](classQAccelPlot_1_1Border.md) \* | [**border**](#function-border-22) () const<br>_Returns the outline of the selected region._  |
|  Qt::MouseButton | [**button**](#function-button-22) () const<br>_Returns the mouse button that clicks and drags._  |
|  Q\_INVOKABLE void | [**clearSelection**](#function-clearselection) () <br>_Deselects all cells._  |
|  int | [**count**](#function-count-22) () const<br>_Returns the number of selected cells._  |
|  Q\_INVOKABLE void | [**deselect**](#function-deselect) (int row, int column) <br>_Removes the cell at_ _row_ _and__column_ _from the selection._ |
|  Qt::KeyboardModifiers | [**dragModifiers**](#function-dragmodifiers-22) () const<br>_Returns the modifiers that make a drag select a block of cells._  |
|  bool | [**enabled**](#function-enabled-22) () const<br>_Returns whether gestures are enabled._  |
|  QColor | [**fillColor**](#function-fillcolor-22) () const<br>_Returns the color mixed over the selected cells._  |
|  Q\_INVOKABLE bool | [**isSelected**](#function-isselected) (int row, int column) const<br>_Returns whether the cell at_ _row_ _and__column_ _is selected; false outside the grid._ |
|  const std::vector&lt; std::uint8\_t &gt; & | [**mask**](#function-mask) () const<br>_Returns the selection as one byte per cell, row by row, nonzero where selected; empty while none is._  |
|  void | [**resetFillColor**](#function-resetfillcolor) () <br>_Restores the default fill color,_ `Colors.dark.selectionFill` _._ |
|  void | [**resetUnselectedFillColor**](#function-resetunselectedfillcolor) () <br>_Restores the default unselected fill color, transparent._  |
|  Q\_INVOKABLE void | [**select**](#function-select) (int row, int column) <br>_Adds the cell at_ _row_ _and__column_ _to the selection; ignored outside the grid._ |
|  Q\_INVOKABLE void | [**selectBlock**](#function-selectblock) (int row0, int column0, int row1, int column1) <br>_Adds the block of cells between two corner cells, inclusive, to the selection._  |
|  QVariantList | [**selectedCells**](#function-selectedcells-22) () const<br>_Returns the selected cells as maps with_ `row` _and_`column` _, row by row._ |
|  bool | [**selecting**](#function-selecting-22) () const<br>_Returns true while a drag is selecting a block._  |
|  HeatmapSeries \* | [**series**](#function-series-22) () const<br>_Returns the attached heatmap._  |
|  void | [**setButton**](#function-setbutton) (Qt::MouseButton button) <br>_Sets the mouse button that clicks and drags and cancels a gesture in progress._  |
|  void | [**setDragModifiers**](#function-setdragmodifiers) (Qt::KeyboardModifiers modifiers) <br>_Sets the exact modifiers that make a drag select a block of cells._  |
|  void | [**setEnabled**](#function-setenabled) (bool enabled) <br>_Enables or disables gestures; disabling cancels a drag in progress._  |
|  void | [**setFillColor**](#function-setfillcolor) (const QColor & color) <br>_Sets the color mixed over the selected cells to_ _color_ _; an invalid color restores the default._ |
|  void | [**setMask**](#function-setmask) (std::vector&lt; std::uint8\_t &gt; mask) <br>_Replaces the selection with_ _mask_ _, one byte per cell, row by row, nonzero where selected._ |
|  void | [**setSeries**](#function-setseries) (HeatmapSeries \* series) <br>_Attaches to_ _series_ _and clears the selection; null detaches._ |
|  void | [**setToggleModifiers**](#function-settogglemodifiers) (Qt::KeyboardModifiers modifiers) <br>_Sets the exact modifiers that make a click toggle a cell._  |
|  void | [**setUnselectedFillColor**](#function-setunselectedfillcolor) (const QColor & color) <br>_Sets the color mixed over the unselected cells to_ _color_ _; an invalid color restores the default._ |
|  Qt::KeyboardModifiers | [**toggleModifiers**](#function-togglemodifiers-22) () const<br>_Returns the modifiers that make a click toggle a cell._  |
|  QColor | [**unselectedFillColor**](#function-unselectedfillcolor-22) () const<br>_Returns the color mixed over the unselected cells while any cell is selected._  |
|   | [**~HeatmapCellSelection**](#function-heatmapcellselection) () override<br>_Detaches from the series._  |




























## Detailed Description


Attach it with `series`. A series takes one selection; attaching a second one logs a warning and leaves it detached. Cells are addressed as `(row, column)`, the order of `HeatmapSeries::valueAt()`.



```C++
QAccelPlot.HeatmapCellSelection {
    series: heatmap
    onSelectionChanged: console.log(count, "cells selected")
}
```



Gestures on the series' plot change the selection, each with one `selectionChanged()`:



* A click with `button` on a cell selects just that cell; a click on the only selected cell, or on the plot area outside the grid, clears the selection. A press that moves further is left to panning.
* A click with exactly `toggleModifiers` held adds the cell or removes it.
* A drag with exactly `dragModifiers` held selects the block of cells between the pressed and the current cell, replacing the selection; with `toggleModifiers` also held it adds the block. The series draws the block while dragging, and the selection changes on release.




Other tools on the same button and modifiers, such as a `SelectionTool` on Shift, compete for the gestures.


The selection survives value updates that keep `columns` and `rows`, and changes of the grid edges and spacing. While the series appends rows or columns, a selected cell stays selected under its new row and column until it is dropped, and a drag keeps the cell it started on; dropping that cell cancels the drag. Appended cells are not selected. Values or `columns` that change the shape, `HeatmapSeries::clearData()`, a change of `series`, and the destruction of the series clear the selection. While any cell is selected, the series mixes `fillColor` over the selected cells and `unselectedFillColor` over the others, and draws `border` on the boundary of the selected region, inside the selected cells.




**
**

Where cells are narrower on screen than the border width, the outline can miss an unselected cell between selected ones.




**See also:** [**HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) 



    
## Public Properties Documentation





### property border {#property-border-12}

_Outline of the selected region, inside its boundary cells. Default:_ `Colors.dark.selectionBorder` _, width 1._
```C++
Border* QAccelPlot::HeatmapCellSelection::border;
```




<hr>




### property button {#property-button-12}

_Mouse button that clicks and drags. Default: Qt.LeftButton._ 
```C++
Qt::MouseButton QAccelPlot::HeatmapCellSelection::button;
```




<hr>




### property count {#property-count-12}

_Read-only: number of selected cells._ 
```C++
int QAccelPlot::HeatmapCellSelection::count;
```




<hr>




### property dragModifiers {#property-dragmodifiers-12}

_Exact Qt::KeyboardModifiers that make a drag select a block of cells. Default: Qt.ShiftModifier._ 
```C++
Qt::KeyboardModifiers QAccelPlot::HeatmapCellSelection::dragModifiers;
```




<hr>




### property enabled {#property-enabled-12}

_Enables gestures; disabling cancels a drag in progress and keeps the selection. Default: true._ 
```C++
bool QAccelPlot::HeatmapCellSelection::enabled;
```




<hr>




### property fillColor {#property-fillcolor-12}

_Color mixed over the selected cells. Default:_ `Colors.dark.selectionFill` _. Assign_`undefined` _to return to it._
```C++
QColor QAccelPlot::HeatmapCellSelection::fillColor;
```




<hr>




### property selectedCells {#property-selectedcells-12}

_Read-only: the selected cells as objects with_ `row` _and_`column` _fields, row by row._
```C++
QVariantList QAccelPlot::HeatmapCellSelection::selectedCells;
```




<hr>




### property selecting {#property-selecting-12}

_Read-only: true while a drag is selecting a block._ 
```C++
bool QAccelPlot::HeatmapCellSelection::selecting;
```




<hr>




### property series {#property-series-12}

_Heatmap whose cells are selected. Changing it clears the selection._ 
```C++
HeatmapSeries* QAccelPlot::HeatmapCellSelection::series;
```




<hr>




### property toggleModifiers {#property-togglemodifiers-12}

_Exact Qt::KeyboardModifiers that make a click toggle a cell. Default: Qt.ControlModifier._ 
```C++
Qt::KeyboardModifiers QAccelPlot::HeatmapCellSelection::toggleModifiers;
```




<hr>




### property unselectedFillColor {#property-unselectedfillcolor-12}

_Color mixed over the unselected cells while any cell is selected. Default: transparent. Assign_ `undefined` _to return to it._
```C++
QColor QAccelPlot::HeatmapCellSelection::unselectedFillColor;
```




<hr>
## Public Signals Documentation





### signal buttonChanged {#signal-buttonchanged}

_Emitted when the button property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::buttonChanged;
```




<hr>




### signal dragModifiersChanged {#signal-dragmodifierschanged}

_Emitted when the dragModifiers property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::dragModifiersChanged;
```




<hr>




### signal enabledChanged {#signal-enabledchanged}

_Emitted when the enabled property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::enabledChanged;
```




<hr>




### signal fillColorChanged {#signal-fillcolorchanged}

_Emitted when the fillColor property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::fillColorChanged;
```




<hr>




### signal selectingChanged {#signal-selectingchanged}

_Emitted when a drag starts or ends._ 
```C++
void QAccelPlot::HeatmapCellSelection::selectingChanged;
```




<hr>




### signal selectionChanged {#signal-selectionchanged}

_Emitted once per call or change of the series that changes the selected cells or their rows and columns._ 
```C++
void QAccelPlot::HeatmapCellSelection::selectionChanged;
```




<hr>




### signal seriesChanged {#signal-serieschanged}

_Emitted when the series property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::seriesChanged;
```




<hr>




### signal toggleModifiersChanged {#signal-togglemodifierschanged}

_Emitted when the toggleModifiers property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::toggleModifiersChanged;
```




<hr>




### signal unselectedFillColorChanged {#signal-unselectedfillcolorchanged}

_Emitted when the unselectedFillColor property changes._ 
```C++
void QAccelPlot::HeatmapCellSelection::unselectedFillColorChanged;
```




<hr>
## Public Functions Documentation





### function HeatmapCellSelection {#function-heatmapcellselection}

_Constructs a selection without a series._ 
```C++
explicit QAccelPlot::HeatmapCellSelection::HeatmapCellSelection (
    QObject * parent=nullptr
) 
```




<hr>




### function border {#function-border-22}

_Returns the outline of the selected region._ 
```C++
Border * QAccelPlot::HeatmapCellSelection::border () const
```




<hr>




### function button {#function-button-22}

_Returns the mouse button that clicks and drags._ 
```C++
Qt::MouseButton QAccelPlot::HeatmapCellSelection::button () const
```




<hr>




### function clearSelection {#function-clearselection}

_Deselects all cells._ 
```C++
Q_INVOKABLE void QAccelPlot::HeatmapCellSelection::clearSelection () 
```




<hr>




### function count {#function-count-22}

_Returns the number of selected cells._ 
```C++
int QAccelPlot::HeatmapCellSelection::count () const
```




<hr>




### function deselect {#function-deselect}

_Removes the cell at_ _row_ _and__column_ _from the selection._
```C++
Q_INVOKABLE void QAccelPlot::HeatmapCellSelection::deselect (
    int row,
    int column
) 
```




<hr>




### function dragModifiers {#function-dragmodifiers-22}

_Returns the modifiers that make a drag select a block of cells._ 
```C++
Qt::KeyboardModifiers QAccelPlot::HeatmapCellSelection::dragModifiers () const
```




<hr>




### function enabled {#function-enabled-22}

_Returns whether gestures are enabled._ 
```C++
bool QAccelPlot::HeatmapCellSelection::enabled () const
```




<hr>




### function fillColor {#function-fillcolor-22}

_Returns the color mixed over the selected cells._ 
```C++
QColor QAccelPlot::HeatmapCellSelection::fillColor () const
```




<hr>




### function isSelected {#function-isselected}

_Returns whether the cell at_ _row_ _and__column_ _is selected; false outside the grid._
```C++
Q_INVOKABLE bool QAccelPlot::HeatmapCellSelection::isSelected (
    int row,
    int column
) const
```




<hr>




### function mask {#function-mask}

_Returns the selection as one byte per cell, row by row, nonzero where selected; empty while none is._ 
```C++
const std::vector< std::uint8_t > & QAccelPlot::HeatmapCellSelection::mask () const
```




<hr>




### function resetFillColor {#function-resetfillcolor}

_Restores the default fill color,_ `Colors.dark.selectionFill` _._
```C++
void QAccelPlot::HeatmapCellSelection::resetFillColor () 
```




<hr>




### function resetUnselectedFillColor {#function-resetunselectedfillcolor}

_Restores the default unselected fill color, transparent._ 
```C++
void QAccelPlot::HeatmapCellSelection::resetUnselectedFillColor () 
```




<hr>




### function select {#function-select}

_Adds the cell at_ _row_ _and__column_ _to the selection; ignored outside the grid._
```C++
Q_INVOKABLE void QAccelPlot::HeatmapCellSelection::select (
    int row,
    int column
) 
```




<hr>




### function selectBlock {#function-selectblock}

_Adds the block of cells between two corner cells, inclusive, to the selection._ 
```C++
Q_INVOKABLE void QAccelPlot::HeatmapCellSelection::selectBlock (
    int row0,
    int column0,
    int row1,
    int column1
) 
```



The corners may be given in any order and are clamped to the grid. 


        

<hr>




### function selectedCells {#function-selectedcells-22}

_Returns the selected cells as maps with_ `row` _and_`column` _, row by row._
```C++
QVariantList QAccelPlot::HeatmapCellSelection::selectedCells () const
```




<hr>




### function selecting {#function-selecting-22}

_Returns true while a drag is selecting a block._ 
```C++
bool QAccelPlot::HeatmapCellSelection::selecting () const
```




<hr>




### function series {#function-series-22}

_Returns the attached heatmap._ 
```C++
HeatmapSeries * QAccelPlot::HeatmapCellSelection::series () const
```




<hr>




### function setButton {#function-setbutton}

_Sets the mouse button that clicks and drags and cancels a gesture in progress._ 
```C++
void QAccelPlot::HeatmapCellSelection::setButton (
    Qt::MouseButton button
) 
```




<hr>




### function setDragModifiers {#function-setdragmodifiers}

_Sets the exact modifiers that make a drag select a block of cells._ 
```C++
void QAccelPlot::HeatmapCellSelection::setDragModifiers (
    Qt::KeyboardModifiers modifiers
) 
```




<hr>




### function setEnabled {#function-setenabled}

_Enables or disables gestures; disabling cancels a drag in progress._ 
```C++
void QAccelPlot::HeatmapCellSelection::setEnabled (
    bool enabled
) 
```




<hr>




### function setFillColor {#function-setfillcolor}

_Sets the color mixed over the selected cells to_ _color_ _; an invalid color restores the default._
```C++
void QAccelPlot::HeatmapCellSelection::setFillColor (
    const QColor & color
) 
```




<hr>




### function setMask {#function-setmask}

_Replaces the selection with_ _mask_ _, one byte per cell, row by row, nonzero where selected._
```C++
void QAccelPlot::HeatmapCellSelection::setMask (
    std::vector< std::uint8_t > mask
) 
```



The mask must hold `rows` × `columns` bytes of the series; otherwise it logs a warning and changes nothing. An empty mask clears the selection. 


        

<hr>




### function setSeries {#function-setseries}

_Attaches to_ _series_ _and clears the selection; null detaches._
```C++
void QAccelPlot::HeatmapCellSelection::setSeries (
    HeatmapSeries * series
) 
```



Logs a warning and changes nothing when _series_ already has another selection. 


        

<hr>




### function setToggleModifiers {#function-settogglemodifiers}

_Sets the exact modifiers that make a click toggle a cell._ 
```C++
void QAccelPlot::HeatmapCellSelection::setToggleModifiers (
    Qt::KeyboardModifiers modifiers
) 
```




<hr>




### function setUnselectedFillColor {#function-setunselectedfillcolor}

_Sets the color mixed over the unselected cells to_ _color_ _; an invalid color restores the default._
```C++
void QAccelPlot::HeatmapCellSelection::setUnselectedFillColor (
    const QColor & color
) 
```




<hr>




### function toggleModifiers {#function-togglemodifiers-22}

_Returns the modifiers that make a click toggle a cell._ 
```C++
Qt::KeyboardModifiers QAccelPlot::HeatmapCellSelection::toggleModifiers () const
```




<hr>




### function unselectedFillColor {#function-unselectedfillcolor-22}

_Returns the color mixed over the unselected cells while any cell is selected._ 
```C++
QColor QAccelPlot::HeatmapCellSelection::unselectedFillColor () const
```




<hr>




### function ~HeatmapCellSelection {#function-heatmapcellselection}

_Detaches from the series._ 
```C++
QAccelPlot::HeatmapCellSelection::~HeatmapCellSelection () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/inspection/HeatmapCellSelection.hpp`

