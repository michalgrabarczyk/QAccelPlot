








# Class QAccelPlot::ColormapExtremes



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**ColormapExtremes**](classQAccelPlot_1_1ColormapExtremes.md)



[_**Colors**_](classQAccelPlot_1_1Colors.md) _that override a colormap's ramp, and the thresholds that select them, grouped as the_[_**Colormap**_](classQAccelPlot_1_1Colormap.md) __`extremes` _property, e.g._`extremes {  overColor : "red"; overThreshold : 17; underColor : "blue"; invalidColor : "gray" }` _._[More...](#detailed-description)

* `#include <ColormapExtremes.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1ColormapExtremes["QAccelPlot::ColormapExtremes"]

  external_base_classQAccelPlot_1_1ColormapExtremes_1["QObject"]
  external_base_classQAccelPlot_1_1ColormapExtremes_1 --> classQAccelPlot_1_1ColormapExtremes

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property QColor | [**invalidColor**](classQAccelPlot_1_1ColormapExtremes.md#property-invalidcolor-12)  <br>_Color of every color value the colormap cannot map: non-finite values, and values at or below zero under_ `Colormap::logScale` _. Unset by default: each series keeps its own fallback._ |
| property QML\_ANONYMOUSQColor | [**overColor**](classQAccelPlot_1_1ColormapExtremes.md#property-overcolor-12)  <br>_Color of color values on the over side: past_ `Colormap::max` _, or above_`overThreshold` _while that is set. Unset by default: such values take the ramp color._ |
| property qreal | [**overThreshold**](classQAccelPlot_1_1ColormapExtremes.md#property-overthreshold-12)  <br>_Value, in data units, above which color values take_ `overColor` _instead of the bound_`Colormap::max` _. Unset by default._ |
| property QColor | [**underColor**](classQAccelPlot_1_1ColormapExtremes.md#property-undercolor-12)  <br>_Color of color values on the under side: past_ `Colormap::min` _, or below_`underThreshold` _while that is set. Unset by default: such values take the ramp color._ |
| property qreal | [**underThreshold**](classQAccelPlot_1_1ColormapExtremes.md#property-underthreshold-12)  <br>_Value, in data units, below which color values take_ `underColor` _instead of the bound_`Colormap::min` _. Unset by default._ |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**invalidColorChanged**](classQAccelPlot_1_1ColormapExtremes.md#signal-invalidcolorchanged)  <br>_Emitted when the invalidColor property changes._  |
| signal void | [**overColorChanged**](classQAccelPlot_1_1ColormapExtremes.md#signal-overcolorchanged)  <br>_Emitted when the overColor property changes._  |
| signal void | [**overThresholdChanged**](classQAccelPlot_1_1ColormapExtremes.md#signal-overthresholdchanged)  <br>_Emitted when the overThreshold property changes._  |
| signal void | [**underColorChanged**](classQAccelPlot_1_1ColormapExtremes.md#signal-undercolorchanged)  <br>_Emitted when the underColor property changes._  |
| signal void | [**underThresholdChanged**](classQAccelPlot_1_1ColormapExtremes.md#signal-underthresholdchanged)  <br>_Emitted when the underThreshold property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ColormapExtremes**](#function-colormapextremes) (QObject \* parent=nullptr) <br>_Constructs unset extremes owned by_ _parent_ _._ |
|  QColor | [**invalidColor**](#function-invalidcolor-22) () const<br>_Returns the color of unmappable values, or an invalid color while unset._  |
|  QColor | [**overColor**](#function-overcolor-22) () const<br>_Returns the color of values on the over side, or an invalid color while unset._  |
|  qreal | [**overThreshold**](#function-overthreshold-22) () const<br>_Returns the value above which values take the over color, or NaN while unset._  |
|  void | [**resetInvalidColor**](#function-resetinvalidcolor) () <br>_Unsets the color of unmappable values, so each series uses its own fallback again._  |
|  void | [**resetOverColor**](#function-resetovercolor) () <br>_Unsets the color of values on the over side, so they take the ramp color again._  |
|  void | [**resetOverThreshold**](#function-resetoverthreshold) () <br>_Unsets the over threshold, so values past the maximum take the over color again._  |
|  void | [**resetUnderColor**](#function-resetundercolor) () <br>_Unsets the color of values on the under side, so they take the ramp color again._  |
|  void | [**resetUnderThreshold**](#function-resetunderthreshold) () <br>_Unsets the under threshold, so values past the minimum take the under color again._  |
|  void | [**setInvalidColor**](#function-setinvalidcolor) (const QColor & color) <br>_Sets the color of unmappable values to_ _color_ _. An invalid color unsets it._ |
|  void | [**setOverColor**](#function-setovercolor) (const QColor & color) <br>_Sets the color of values on the over side to_ _color_ _. An invalid color unsets it._ |
|  void | [**setOverThreshold**](#function-setoverthreshold) (qreal value) <br>_Sets the value above which values take the over color to_ _value_ _. NaN unsets it._ |
|  void | [**setUnderColor**](#function-setundercolor) (const QColor & color) <br>_Sets the color of values on the under side to_ _color_ _. An invalid color unsets it._ |
|  void | [**setUnderThreshold**](#function-setunderthreshold) (qreal value) <br>_Sets the value below which values take the under color to_ _value_ _. NaN unsets it._ |
|  QColor | [**underColor**](#function-undercolor-22) () const<br>_Returns the color of values on the under side, or an invalid color while unset._  |
|  qreal | [**underThreshold**](#function-underthreshold-22) () const<br>_Returns the value below which values take the under color, or NaN while unset._  |




























## Detailed Description


Each member is unset by default and independent of the others. A color value takes:
* `invalidColor` when the colormap cannot map it;
* otherwise `underColor` when it lies on the under side, then `overColor` when it lies on the over side;
* otherwise the ramp color, clamped to the ends of the ramp.




A color without its threshold uses the bound on its side. The ramp position decides: past `Colormap::max` (above 1) is the over side, past `Colormap::min` (below 0) the under side, and a value exactly at a bound takes the ramp color. This follows the bounds as named, so with `min` above `max`, values above `min` lie on the under side. An unset bound resolves from the data, so no color value lies past it and its color never shows.


A set threshold replaces the bound on its side. Values strictly above `overThreshold` lie on the over side, and values strictly below `underThreshold` on the under side, even inside the value range. A value exactly at a threshold takes the ramp color, as does a value past a bound but not past the threshold: it clamps to that end of the ramp. Thresholds compare values numerically, whatever the direction of the value range, and stay put while `min` and `max` change, such as when a `ColorBar` is dragged. When `underThreshold` lies above `overThreshold`, a value past both takes `underColor`. A threshold without its color changes nothing.


Under `Colormap::logScale`, values at or below zero take `invalidColor` whatever the thresholds. Thresholds compare values, not their logarithms, so an `underThreshold` at or below zero matches no mappable value, and an `overThreshold` there matches every one.


`Colormap::reversed` flips only the ramp's colors and moves neither side. `HeatmapSeries`, `PointCloud`, and `BarSeries` honor these colors; a hover color still wins over them, and a translucent color blends with what lies underneath. Heatmaps and point clouds compare double values with the bounds and thresholds exactly; bars compare them at float precision, see `BarSeries`. `GradientFill` and `GradientStroke` ignore these colors, and a `ColorBar` doesn't show them.




**See also:** [**Colormap**](classQAccelPlot_1_1Colormap.md) 



    
## Public Properties Documentation





### property invalidColor {#property-invalidcolor-12}

_Color of every color value the colormap cannot map: non-finite values, and values at or below zero under_ `Colormap::logScale` _. Unset by default: each series keeps its own fallback._
```C++
QColor QAccelPlot::ColormapExtremes::invalidColor;
```



While unset, a `HeatmapSeries` leaves such cells transparent, a `PointCloud` draws such points in its `color`, and a `BarSeries` keeps `color` or the bar's category color. Unmappable values never count toward an unset bound. Reads an invalid color while unset; assign `undefined` to unset it. 


        

<hr>




### property overColor {#property-overcolor-12}

_Color of color values on the over side: past_ `Colormap::max` _, or above_`overThreshold` _while that is set. Unset by default: such values take the ramp color._
```C++
QML_ANONYMOUSQColor QAccelPlot::ColormapExtremes::overColor;
```



Reads an invalid color while unset; assign `undefined` to unset it. 


        

<hr>




### property overThreshold {#property-overthreshold-12}

_Value, in data units, above which color values take_ `overColor` _instead of the bound_`Colormap::max` _. Unset by default._
```C++
qreal QAccelPlot::ColormapExtremes::overThreshold;
```



Reads NaN while unset; assign `undefined` to unset it. 


        

<hr>




### property underColor {#property-undercolor-12}

_Color of color values on the under side: past_ `Colormap::min` _, or below_`underThreshold` _while that is set. Unset by default: such values take the ramp color._
```C++
QColor QAccelPlot::ColormapExtremes::underColor;
```



Reads an invalid color while unset; assign `undefined` to unset it. 


        

<hr>




### property underThreshold {#property-underthreshold-12}

_Value, in data units, below which color values take_ `underColor` _instead of the bound_`Colormap::min` _. Unset by default._
```C++
qreal QAccelPlot::ColormapExtremes::underThreshold;
```



Reads NaN while unset; assign `undefined` to unset it. 


        

<hr>
## Public Signals Documentation





### signal invalidColorChanged {#signal-invalidcolorchanged}

_Emitted when the invalidColor property changes._ 
```C++
void QAccelPlot::ColormapExtremes::invalidColorChanged;
```




<hr>




### signal overColorChanged {#signal-overcolorchanged}

_Emitted when the overColor property changes._ 
```C++
void QAccelPlot::ColormapExtremes::overColorChanged;
```




<hr>




### signal overThresholdChanged {#signal-overthresholdchanged}

_Emitted when the overThreshold property changes._ 
```C++
void QAccelPlot::ColormapExtremes::overThresholdChanged;
```




<hr>




### signal underColorChanged {#signal-undercolorchanged}

_Emitted when the underColor property changes._ 
```C++
void QAccelPlot::ColormapExtremes::underColorChanged;
```




<hr>




### signal underThresholdChanged {#signal-underthresholdchanged}

_Emitted when the underThreshold property changes._ 
```C++
void QAccelPlot::ColormapExtremes::underThresholdChanged;
```




<hr>
## Public Functions Documentation





### function ColormapExtremes {#function-colormapextremes}

_Constructs unset extremes owned by_ _parent_ _._
```C++
explicit QAccelPlot::ColormapExtremes::ColormapExtremes (
    QObject * parent=nullptr
) 
```




<hr>




### function invalidColor {#function-invalidcolor-22}

_Returns the color of unmappable values, or an invalid color while unset._ 
```C++
QColor QAccelPlot::ColormapExtremes::invalidColor () const
```




<hr>




### function overColor {#function-overcolor-22}

_Returns the color of values on the over side, or an invalid color while unset._ 
```C++
QColor QAccelPlot::ColormapExtremes::overColor () const
```




<hr>




### function overThreshold {#function-overthreshold-22}

_Returns the value above which values take the over color, or NaN while unset._ 
```C++
qreal QAccelPlot::ColormapExtremes::overThreshold () const
```




<hr>




### function resetInvalidColor {#function-resetinvalidcolor}

_Unsets the color of unmappable values, so each series uses its own fallback again._ 
```C++
void QAccelPlot::ColormapExtremes::resetInvalidColor () 
```




<hr>




### function resetOverColor {#function-resetovercolor}

_Unsets the color of values on the over side, so they take the ramp color again._ 
```C++
void QAccelPlot::ColormapExtremes::resetOverColor () 
```




<hr>




### function resetOverThreshold {#function-resetoverthreshold}

_Unsets the over threshold, so values past the maximum take the over color again._ 
```C++
void QAccelPlot::ColormapExtremes::resetOverThreshold () 
```




<hr>




### function resetUnderColor {#function-resetundercolor}

_Unsets the color of values on the under side, so they take the ramp color again._ 
```C++
void QAccelPlot::ColormapExtremes::resetUnderColor () 
```




<hr>




### function resetUnderThreshold {#function-resetunderthreshold}

_Unsets the under threshold, so values past the minimum take the under color again._ 
```C++
void QAccelPlot::ColormapExtremes::resetUnderThreshold () 
```




<hr>




### function setInvalidColor {#function-setinvalidcolor}

_Sets the color of unmappable values to_ _color_ _. An invalid color unsets it._
```C++
void QAccelPlot::ColormapExtremes::setInvalidColor (
    const QColor & color
) 
```




<hr>




### function setOverColor {#function-setovercolor}

_Sets the color of values on the over side to_ _color_ _. An invalid color unsets it._
```C++
void QAccelPlot::ColormapExtremes::setOverColor (
    const QColor & color
) 
```




<hr>




### function setOverThreshold {#function-setoverthreshold}

_Sets the value above which values take the over color to_ _value_ _. NaN unsets it._
```C++
void QAccelPlot::ColormapExtremes::setOverThreshold (
    qreal value
) 
```




<hr>




### function setUnderColor {#function-setundercolor}

_Sets the color of values on the under side to_ _color_ _. An invalid color unsets it._
```C++
void QAccelPlot::ColormapExtremes::setUnderColor (
    const QColor & color
) 
```




<hr>




### function setUnderThreshold {#function-setunderthreshold}

_Sets the value below which values take the under color to_ _value_ _. NaN unsets it._
```C++
void QAccelPlot::ColormapExtremes::setUnderThreshold (
    qreal value
) 
```




<hr>




### function underColor {#function-undercolor-22}

_Returns the color of values on the under side, or an invalid color while unset._ 
```C++
QColor QAccelPlot::ColormapExtremes::underColor () const
```




<hr>




### function underThreshold {#function-underthreshold-22}

_Returns the value below which values take the under color, or NaN while unset._ 
```C++
qreal QAccelPlot::ColormapExtremes::underThreshold () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/effects/ColormapExtremes.hpp`

