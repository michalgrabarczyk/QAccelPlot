








# Class QAccelPlot::PlotRectangleZoom



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**PlotRectangleZoom**](classQAccelPlot_1_1PlotRectangleZoom.md)



_Rectangle zoom configuration and selection state exposed by_ [_**PlotView**_](classQAccelPlot_1_1PlotView.md) _._

* `#include <PlotRectangleZoom.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1PlotRectangleZoom["QAccelPlot::PlotRectangleZoom"]

  external_base_classQAccelPlot_1_1PlotRectangleZoom_1["QObject"]
  external_base_classQAccelPlot_1_1PlotRectangleZoom_1 --> classQAccelPlot_1_1PlotRectangleZoom

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property bool | [**active**](classQAccelPlot_1_1PlotRectangleZoom.md#property-active-12)  <br>_Whether a rectangle selection is in progress._  |
| property [**Border**](classQAccelPlot_1_1Border.md) \* | [**border**](classQAccelPlot_1_1PlotRectangleZoom.md#property-border-12)  <br>_Selection outline inside the rectangle's edges. Default: Colors.dark.rectangleZoomBorder, width 1._  |
| property QML\_ANONYMOUSbool | [**enabled**](classQAccelPlot_1_1PlotRectangleZoom.md#property-enabled-12)  <br>_Enables rectangle selection with the left mouse button. Default: false._  |
| property QColor | [**fillColor**](classQAccelPlot_1_1PlotRectangleZoom.md#property-fillcolor-12)  <br>_Selection fill color. Default: Colors.dark.rectangleZoomFill._  |
| property qreal | [**minimumSize**](classQAccelPlot_1_1PlotRectangleZoom.md#property-minimumsize-12)  <br>_Minimum selection width and height in logical pixels. Default: 6; clamped to zero or greater._  |
| property Qt::KeyboardModifiers | [**modifiers**](classQAccelPlot_1_1PlotRectangleZoom.md#property-modifiers-12)  <br>_Required Qt::KeyboardModifiers for starting selection. Default: Qt::ControlModifier._  |
| property QRectF | [**selectionRect**](classQAccelPlot_1_1PlotRectangleZoom.md#property-selectionrect-12)  <br>_Selection rectangle in the plot's coordinates, in logical pixels; empty when inactive._  |
| property bool | [**visible**](classQAccelPlot_1_1PlotRectangleZoom.md#property-visible)  <br>_Draws the selection with_ `fillColor` _and_`border` _. Default: true._ |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**activeChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-activechanged)  <br>_Emitted when selection starts or ends._  |
| signal void | [**enabledChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-enabledchanged)  <br>_Emitted when enabled changes._  |
| signal void | [**fillColorChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-fillcolorchanged)  <br>_Emitted when fillColor changes._  |
| signal void | [**minimumSizeChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-minimumsizechanged)  <br>_Emitted when minimumSize changes._  |
| signal void | [**modifiersChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-modifierschanged)  <br>_Emitted when modifiers changes._  |
| signal void | [**selectionRectChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-selectionrectchanged)  <br>_Emitted when the selection rectangle changes._  |
| signal void | [**visibleChanged**](classQAccelPlot_1_1PlotRectangleZoom.md#signal-visiblechanged)  <br>_Emitted when visible changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**PlotRectangleZoom**](#function-plotrectanglezoom) (QObject \* parent=nullptr) <br>_Constructs configuration owned by the given parent._  |
|  bool | [**active**](#function-active-22) () const<br>_Returns whether selection is in progress._  |
|  [**Border**](classQAccelPlot_1_1Border.md) \* | [**border**](#function-border-22) () const<br>_Returns the selection outline settings. The object is owned by this configuration._  |
|  bool | [**enabled**](#function-enabled-22) () const<br>_Returns whether rectangle selection is enabled._  |
|  QColor | [**fillColor**](#function-fillcolor-22) () const<br>_Returns the selection fill color._  |
|  bool | [**isVisible**](#function-isvisible) () const<br>_Returns whether the plot draws the selection._  |
|  qreal | [**minimumSize**](#function-minimumsize-22) () const<br>_Returns the minimum selection width and height in logical pixels._  |
|  Qt::KeyboardModifiers | [**modifiers**](#function-modifiers-22) () const<br>_Returns the required keyboard modifiers._  |
|  QRectF | [**selectionRect**](#function-selectionrect-22) () const<br>_Returns the current selection rectangle in the plot's coordinates._  |
|  void | [**setEnabled**](#function-setenabled) (bool value) <br>_Enables or disables rectangle selection; changing this setting cancels an active selection._  |
|  void | [**setFillColor**](#function-setfillcolor) (const QColor & value) <br>_Sets the selection fill color._  |
|  void | [**setMinimumSize**](#function-setminimumsize) (qreal value) <br>_Sets the minimum size, clamping negative values to zero and ignoring nonfinite values._  |
|  void | [**setModifiers**](#function-setmodifiers) (Qt::KeyboardModifiers value) <br>_Sets the exact keyboard modifiers required at press time; Qt::NoModifier allows unmodified dragging._  |
|  void | [**setVisible**](#function-setvisible) (bool value) <br>_Shows or hides the drawn selection without affecting zooming._  |




























## Public Properties Documentation





### property active {#property-active-12}

_Whether a rectangle selection is in progress._ 
```C++
bool QAccelPlot::PlotRectangleZoom::active;
```




<hr>




### property border {#property-border-12}

_Selection outline inside the rectangle's edges. Default: Colors.dark.rectangleZoomBorder, width 1._ 
```C++
Border* QAccelPlot::PlotRectangleZoom::border;
```




<hr>




### property enabled {#property-enabled-12}

_Enables rectangle selection with the left mouse button. Default: false._ 
```C++
QML_ANONYMOUSbool QAccelPlot::PlotRectangleZoom::enabled;
```



A selection zooms only the axes whose `interactions` include `Interaction.Zoom`, and an aspect-locked group only when all its axes do. No selection starts when no attached axis zooms, and the press pans the plot instead. 


        

<hr>




### property fillColor {#property-fillcolor-12}

_Selection fill color. Default: Colors.dark.rectangleZoomFill._ 
```C++
QColor QAccelPlot::PlotRectangleZoom::fillColor;
```




<hr>




### property minimumSize {#property-minimumsize-12}

_Minimum selection width and height in logical pixels. Default: 6; clamped to zero or greater._ 
```C++
qreal QAccelPlot::PlotRectangleZoom::minimumSize;
```



Only the sizes in orientations with a zooming axis are checked. 


        

<hr>




### property modifiers {#property-modifiers-12}

_Required Qt::KeyboardModifiers for starting selection. Default: Qt::ControlModifier._ 
```C++
Qt::KeyboardModifiers QAccelPlot::PlotRectangleZoom::modifiers;
```




<hr>




### property selectionRect {#property-selectionrect-12}

_Selection rectangle in the plot's coordinates, in logical pixels; empty when inactive._ 
```C++
QRectF QAccelPlot::PlotRectangleZoom::selectionRect;
```



When only the axes of one orientation zoom, it spans the full plot area in the other orientation. The plot's `overlay` shares these coordinates, so an item there can bind to it directly. 


        

<hr>




### property visible {#property-visible}

_Draws the selection with_ `fillColor` _and_`border` _. Default: true._
```C++
bool QAccelPlot::PlotRectangleZoom::visible;
```



Zooming works either way. Set it to false to draw `selectionRect` with your own item. 


        

<hr>
## Public Signals Documentation





### signal activeChanged {#signal-activechanged}

_Emitted when selection starts or ends._ 
```C++
void QAccelPlot::PlotRectangleZoom::activeChanged;
```




<hr>




### signal enabledChanged {#signal-enabledchanged}

_Emitted when enabled changes._ 
```C++
void QAccelPlot::PlotRectangleZoom::enabledChanged;
```




<hr>




### signal fillColorChanged {#signal-fillcolorchanged}

_Emitted when fillColor changes._ 
```C++
void QAccelPlot::PlotRectangleZoom::fillColorChanged;
```




<hr>




### signal minimumSizeChanged {#signal-minimumsizechanged}

_Emitted when minimumSize changes._ 
```C++
void QAccelPlot::PlotRectangleZoom::minimumSizeChanged;
```




<hr>




### signal modifiersChanged {#signal-modifierschanged}

_Emitted when modifiers changes._ 
```C++
void QAccelPlot::PlotRectangleZoom::modifiersChanged;
```




<hr>




### signal selectionRectChanged {#signal-selectionrectchanged}

_Emitted when the selection rectangle changes._ 
```C++
void QAccelPlot::PlotRectangleZoom::selectionRectChanged;
```




<hr>




### signal visibleChanged {#signal-visiblechanged}

_Emitted when visible changes._ 
```C++
void QAccelPlot::PlotRectangleZoom::visibleChanged;
```




<hr>
## Public Functions Documentation





### function PlotRectangleZoom {#function-plotrectanglezoom}

_Constructs configuration owned by the given parent._ 
```C++
explicit QAccelPlot::PlotRectangleZoom::PlotRectangleZoom (
    QObject * parent=nullptr
) 
```




<hr>




### function active {#function-active-22}

_Returns whether selection is in progress._ 
```C++
bool QAccelPlot::PlotRectangleZoom::active () const
```




<hr>




### function border {#function-border-22}

_Returns the selection outline settings. The object is owned by this configuration._ 
```C++
Border * QAccelPlot::PlotRectangleZoom::border () const
```




<hr>




### function enabled {#function-enabled-22}

_Returns whether rectangle selection is enabled._ 
```C++
bool QAccelPlot::PlotRectangleZoom::enabled () const
```




<hr>




### function fillColor {#function-fillcolor-22}

_Returns the selection fill color._ 
```C++
QColor QAccelPlot::PlotRectangleZoom::fillColor () const
```




<hr>




### function isVisible {#function-isvisible}

_Returns whether the plot draws the selection._ 
```C++
bool QAccelPlot::PlotRectangleZoom::isVisible () const
```




<hr>




### function minimumSize {#function-minimumsize-22}

_Returns the minimum selection width and height in logical pixels._ 
```C++
qreal QAccelPlot::PlotRectangleZoom::minimumSize () const
```




<hr>




### function modifiers {#function-modifiers-22}

_Returns the required keyboard modifiers._ 
```C++
Qt::KeyboardModifiers QAccelPlot::PlotRectangleZoom::modifiers () const
```




<hr>




### function selectionRect {#function-selectionrect-22}

_Returns the current selection rectangle in the plot's coordinates._ 
```C++
QRectF QAccelPlot::PlotRectangleZoom::selectionRect () const
```




<hr>




### function setEnabled {#function-setenabled}

_Enables or disables rectangle selection; changing this setting cancels an active selection._ 
```C++
void QAccelPlot::PlotRectangleZoom::setEnabled (
    bool value
) 
```




<hr>




### function setFillColor {#function-setfillcolor}

_Sets the selection fill color._ 
```C++
void QAccelPlot::PlotRectangleZoom::setFillColor (
    const QColor & value
) 
```




<hr>




### function setMinimumSize {#function-setminimumsize}

_Sets the minimum size, clamping negative values to zero and ignoring nonfinite values._ 
```C++
void QAccelPlot::PlotRectangleZoom::setMinimumSize (
    qreal value
) 
```




<hr>




### function setModifiers {#function-setmodifiers}

_Sets the exact keyboard modifiers required at press time; Qt::NoModifier allows unmodified dragging._ 
```C++
void QAccelPlot::PlotRectangleZoom::setModifiers (
    Qt::KeyboardModifiers value
) 
```




<hr>




### function setVisible {#function-setvisible}

_Shows or hides the drawn selection without affecting zooming._ 
```C++
void QAccelPlot::PlotRectangleZoom::setVisible (
    bool value
) 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/PlotRectangleZoom.hpp`

