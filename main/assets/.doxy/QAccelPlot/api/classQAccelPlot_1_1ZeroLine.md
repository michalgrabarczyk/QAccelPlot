








# Class QAccelPlot::ZeroLine



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md)



_Style of the line at Y = 0 or X = 0, exposed as the_ `Grid.horizontalZeroLine` _and_`Grid.verticalZeroLine` _grouped properties._[More...](#detailed-description)

* `#include <ZeroLine.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1ZeroLine["QAccelPlot::ZeroLine"]

  external_base_classQAccelPlot_1_1ZeroLine_1["QObject"]
  external_base_classQAccelPlot_1_1ZeroLine_1 --> classQAccelPlot_1_1ZeroLine

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property QColor | [**color**](classQAccelPlot_1_1ZeroLine.md#property-color-12)  <br>_Color of the zero line. Default:_ `Colors.dark.zeroLine` _._ |
| property QML\_ANONYMOUSbool | [**visible**](classQAccelPlot_1_1ZeroLine.md#property-visible-12)  <br>_Whether the zero line is drawn. Default:_ `false` _._ |
| property qreal | [**width**](classQAccelPlot_1_1ZeroLine.md#property-width-12)  <br>_Width in pixels of the zero line, clamped to at least 0. A width of 0 hides the zero line and the grid line it replaces. Default: 2._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**colorChanged**](classQAccelPlot_1_1ZeroLine.md#signal-colorchanged)  <br>_Emitted when the color property changes._  |
| signal void | [**visibleChanged**](classQAccelPlot_1_1ZeroLine.md#signal-visiblechanged)  <br>_Emitted when the visible property changes._  |
| signal void | [**widthChanged**](classQAccelPlot_1_1ZeroLine.md#signal-widthchanged)  <br>_Emitted when the width property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ZeroLine**](#function-zeroline) (QObject \* parent=nullptr) <br>_Constructs a_ [_**ZeroLine**_](classQAccelPlot_1_1ZeroLine.md) _with the given__parent_ _._ |
|  QColor | [**color**](#function-color-22) () const<br>_Returns the zero line color._  |
|  void | [**setColor**](#function-setcolor) (const QColor & color) <br>_Sets the zero line color to_ _color_ _._ |
|  void | [**setVisible**](#function-setvisible) (bool on) <br>_Sets whether the zero line is drawn to_ _on_ _._ |
|  void | [**setWidth**](#function-setwidth) (qreal width) <br>_Sets the zero line width to_ _width_ _pixels. Negative values are clamped to 0._ |
|  bool | [**visible**](#function-visible-22) () const<br>_Returns_ `true` _if the zero line is drawn._ |
|  qreal | [**width**](#function-width-22) () const<br>_Returns the zero line width in pixels._  |




























## Detailed Description


A zero line replaces the grid line at 0 and is drawn above the other grid lines and below the plot border and the series. It is drawn whenever 0 is in the axis' viewport range, bounds included, even without a tick there or with the grid hidden. A logarithmic axis has none.




**See also:** [**Grid**](classQAccelPlot_1_1Grid.md) 



    
## Public Properties Documentation





### property color {#property-color-12}

_Color of the zero line. Default:_ `Colors.dark.zeroLine` _._
```C++
QColor QAccelPlot::ZeroLine::color;
```




<hr>




### property visible {#property-visible-12}

_Whether the zero line is drawn. Default:_ `false` _._
```C++
QML_ANONYMOUSbool QAccelPlot::ZeroLine::visible;
```




<hr>




### property width {#property-width-12}

_Width in pixels of the zero line, clamped to at least 0. A width of 0 hides the zero line and the grid line it replaces. Default: 2._ 
```C++
qreal QAccelPlot::ZeroLine::width;
```




<hr>
## Public Signals Documentation





### signal colorChanged {#signal-colorchanged}

_Emitted when the color property changes._ 
```C++
void QAccelPlot::ZeroLine::colorChanged;
```




<hr>




### signal visibleChanged {#signal-visiblechanged}

_Emitted when the visible property changes._ 
```C++
void QAccelPlot::ZeroLine::visibleChanged;
```




<hr>




### signal widthChanged {#signal-widthchanged}

_Emitted when the width property changes._ 
```C++
void QAccelPlot::ZeroLine::widthChanged;
```




<hr>
## Public Functions Documentation





### function ZeroLine {#function-zeroline}

_Constructs a_ [_**ZeroLine**_](classQAccelPlot_1_1ZeroLine.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::ZeroLine::ZeroLine (
    QObject * parent=nullptr
) 
```




<hr>




### function color {#function-color-22}

_Returns the zero line color._ 
```C++
QColor QAccelPlot::ZeroLine::color () const
```




<hr>




### function setColor {#function-setcolor}

_Sets the zero line color to_ _color_ _._
```C++
void QAccelPlot::ZeroLine::setColor (
    const QColor & color
) 
```




<hr>




### function setVisible {#function-setvisible}

_Sets whether the zero line is drawn to_ _on_ _._
```C++
void QAccelPlot::ZeroLine::setVisible (
    bool on
) 
```




<hr>




### function setWidth {#function-setwidth}

_Sets the zero line width to_ _width_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::ZeroLine::setWidth (
    qreal width
) 
```




<hr>




### function visible {#function-visible-22}

_Returns_ `true` _if the zero line is drawn._
```C++
bool QAccelPlot::ZeroLine::visible () const
```




<hr>




### function width {#function-width-22}

_Returns the zero line width in pixels._ 
```C++
qreal QAccelPlot::ZeroLine::width () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/grid/ZeroLine.hpp`

