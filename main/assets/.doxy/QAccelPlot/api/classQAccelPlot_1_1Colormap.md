








# Class QAccelPlot::Colormap



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Colormap**](classQAccelPlot_1_1Colormap.md)



_Maps data values to colors: a color ramp plus the rule that places a value on it._ [More...](#detailed-description)

* `#include <Colormap.hpp>`



Inherits the following classes: QObject,  QQmlParserStatus




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1Colormap["QAccelPlot::Colormap"]

  external_base_classQAccelPlot_1_1Colormap_1["QObject"]
  external_base_classQAccelPlot_1_1Colormap_1 --> classQAccelPlot_1_1Colormap
  external_base_classQAccelPlot_1_1Colormap_2["QQmlParserStatus"]
  external_base_classQAccelPlot_1_1Colormap_2 --> classQAccelPlot_1_1Colormap

```












## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**Preset**](#enum-preset)  <br>_Built-in color ramps._  |












## Public Properties

| Type | Name |
| ---: | :--- |
| property QColor | [**invalidColor**](classQAccelPlot_1_1Colormap.md#property-invalidcolor-12)  <br>_Color of every color value the colormap cannot map: non-finite values, and values at or below zero under_ `logScale` _. Unset by default: each series keeps its own fallback._ |
| property bool | [**logScale**](classQAccelPlot_1_1Colormap.md#property-logscale-12)  <br>_Whether values are placed on the ramp in log10 instead of linearly. Default:_ `false` _._ |
| property qreal | [**max**](classQAccelPlot_1_1Colormap.md#property-max-12)  <br>_Value at ramp position 1. Unset by default: each series resolves it from its data._  |
| property qreal | [**min**](classQAccelPlot_1_1Colormap.md#property-min-12)  <br>_Value at ramp position 0. Unset by default: each series resolves it from its data._  |
| property [**Preset**](classQAccelPlot_1_1Colormap.md#enum-preset) | [**preset**](classQAccelPlot_1_1Colormap.md#property-preset-12)  <br>_Built-in color ramp. Ignored when_ `stops` _is non-empty. Default:_`Viridis` _._ |
| property bool | [**reversed**](classQAccelPlot_1_1Colormap.md#property-reversed-12)  <br>_Whether the ramp runs from its last color to its first. Applies to_ `preset` _and_`stops` _alike. Default:_`false` _._ |
| property QQmlListProperty&lt; QObject &gt; | [**stops**](classQAccelPlot_1_1Colormap.md#property-stops-12)  <br>_Custom ramp as a list of objects with_ `position` _and_`color` _, such as_`GradientStop` _. Overrides_`preset` _when non-empty. Stops are read again once the component is complete. The ramp follows changes to a stop that notifies them, to a_`GradientStop` _inside a_`Gradient` _, and to a_`GradientStop` _declared in this list._ |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**colormapChanged**](classQAccelPlot_1_1Colormap.md#signal-colormapchanged)  <br>_Emitted when the ramp, its bounds,_ `logScale` _, or_`invalidColor` _changes._ |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Colormap**](#function-colormap) (QObject \* parent=nullptr) <br>_Constructs a_ [_**Colormap**_](classQAccelPlot_1_1Colormap.md) _with the given__parent_ _._ |
|  QColor | [**invalidColor**](#function-invalidcolor-22) () const<br>_Returns the color of unmappable values, or an invalid color while unset._  |
|  bool | [**logScale**](#function-logscale-22) () const<br>_Returns_ `true` _when values are placed on the ramp in log10._ |
|  qreal | [**max**](#function-max-22) () const<br>_Returns the fixed upper bound, or NaN when it is resolved from the data._  |
|  qreal | [**min**](#function-min-22) () const<br>_Returns the fixed lower bound, or NaN when it is resolved from the data._  |
|  [**Preset**](classQAccelPlot_1_1Colormap.md#enum-preset) | [**preset**](#function-preset-22) () const<br>_Returns the built-in ramp._  |
|  void | [**resetInvalidColor**](#function-resetinvalidcolor) () <br>_Unsets the color of unmappable values, so each series uses its own fallback again._  |
|  void | [**resetMax**](#function-resetmax) () <br>_Unsets the upper bound, so it is resolved from the data again._  |
|  void | [**resetMin**](#function-resetmin) () <br>_Unsets the lower bound, so it is resolved from the data again._  |
|  const std::vector&lt; [**GradientStopData**](structQAccelPlot_1_1GradientStopData.md) &gt; & | [**resolvedStops**](#function-resolvedstops) () const<br>_Returns the resolved ramp stops, in position order and covering [0, 1]._  |
|  bool | [**reversed**](#function-reversed-22) () const<br>_Returns whether the ramp is reversed._  |
|  void | [**setInvalidColor**](#function-setinvalidcolor) (const QColor & color) <br>_Sets the color of unmappable values to_ _color_ _. An invalid color unsets it._ |
|  void | [**setLogScale**](#function-setlogscale) (bool on) <br>_Sets log-scale placement to_ _on_ _._ |
|  void | [**setMax**](#function-setmax) (qreal value) <br>_Sets the fixed upper bound to_ _value_ _. NaN resolves it from the data._ |
|  void | [**setMin**](#function-setmin) (qreal value) <br>_Sets the fixed lower bound to_ _value_ _. NaN resolves it from the data._ |
|  void | [**setPreset**](#function-setpreset) ([**Preset**](classQAccelPlot_1_1Colormap.md#enum-preset) preset) <br>_Sets the built-in ramp to_ _preset_ _._ |
|  Q\_INVOKABLE void | [**setRange**](#function-setrange) (qreal min, qreal max) <br>_Sets both bounds to_ _min_ _and__max_ _with a single_`colormapChanged()` _. NaN unsets a bound._ |
|  void | [**setReversed**](#function-setreversed) (bool reversed) <br>_Sets whether the ramp is reversed to_ _reversed_ _._ |
|  QQmlListProperty&lt; QObject &gt; | [**stops**](#function-stops-22) () <br>_Returns the custom ramp stops, empty when the preset supplies the ramp._  |
























## Protected Functions

| Type | Name |
| ---: | :--- |
|  void | [**classBegin**](#function-classbegin) () override<br>_Does nothing; part of_ `QQmlParserStatus` _._ |
|  void | [**componentComplete**](#function-componentcomplete) () override<br>_Reads the stops again after their bindings are evaluated._  |




## Detailed Description


A colormap has no geometry. It is a one-dimensional ramp addressed by a normalized coordinate in [0, 1], and `logScale` decides how a value reaches that coordinate. Series that color by value, such as `PointCloud` and `HeatmapSeries`, index the ramp with each value. Effects that paint a ramp across the plot, such as `GradientFill` and `GradientStroke`, supply the coordinate from a position instead and own that geometry themselves, so they use only the ramp.


The ramp comes from `preset`, or from `stops` when a custom ramp is given. `min` and `max` bound the value range; leaving either unset resolves it from the data, so one colormap can be shared between series that resolve different ranges. Each series reports what it resolved through `ColormappedSeries::dataValueMin()` and `ColormappedSeries::dataValueMax()`.




**See also:** [**PointCloud**](classQAccelPlot_1_1PointCloud.md), [**HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md), [**BarSeries**](classQAccelPlot_1_1BarSeries.md), [**GradientFill**](classQAccelPlot_1_1GradientFill.md), [**GradientStroke**](classQAccelPlot_1_1GradientStroke.md) 



    
## Public Types Documentation





### enum Preset {#enum-preset}

_Built-in color ramps._ 
```C++
enum QAccelPlot::Colormap::Preset {
    Viridis,
    Plasma,
    Inferno,
    Magma,
    Grayscale,
    Rainbow
};
```



The perceptually uniform ramps are sampled from the matplotlib originals. Prefer them over `Rainbow`, whose uneven lightness invents boundaries that are not in the data. 


        

<hr>
## Public Properties Documentation





### property invalidColor {#property-invalidcolor-12}

_Color of every color value the colormap cannot map: non-finite values, and values at or below zero under_ `logScale` _. Unset by default: each series keeps its own fallback._
```C++
QColor QAccelPlot::Colormap::invalidColor;
```



While unset, a `HeatmapSeries` leaves such cells transparent, a `PointCloud` draws such points in its `color`, and a `BarSeries` keeps `color` or the bar's category color. Once set, every series using the colormap draws such values in this color; a translucent color blends over what lies underneath. Values outside `min` and `max` still take the color at the nearer end of the ramp, and unmappable values still do not count toward an unset bound.


Reads an invalid color while unset; assign `undefined` to unset it. 


        

<hr>




### property logScale {#property-logscale-12}

_Whether values are placed on the ramp in log10 instead of linearly. Default:_ `false` _._
```C++
bool QAccelPlot::Colormap::logScale;
```



Values at or below zero are unmapped. A `ColorBar` showing the colormap gets decade ticks. 


        

<hr>




### property max {#property-max-12}

_Value at ramp position 1. Unset by default: each series resolves it from its data._ 
```C++
qreal QAccelPlot::Colormap::max;
```



Reads NaN while unset; assign `undefined` to unset it. `ColormappedSeries::dataValueMax` holds the value a series resolved. 


        

<hr>




### property min {#property-min-12}

_Value at ramp position 0. Unset by default: each series resolves it from its data._ 
```C++
qreal QAccelPlot::Colormap::min;
```



Reads NaN while unset; assign `undefined` to unset it. `ColormappedSeries::dataValueMin` holds the value a series resolved. 


        

<hr>




### property preset {#property-preset-12}

_Built-in color ramp. Ignored when_ `stops` _is non-empty. Default:_`Viridis` _._
```C++
Preset QAccelPlot::Colormap::preset;
```




<hr>




### property reversed {#property-reversed-12}

_Whether the ramp runs from its last color to its first. Applies to_ `preset` _and_`stops` _alike. Default:_`false` _._
```C++
bool QAccelPlot::Colormap::reversed;
```




<hr>




### property stops {#property-stops-12}

_Custom ramp as a list of objects with_ `position` _and_`color` _, such as_`GradientStop` _. Overrides_`preset` _when non-empty. Stops are read again once the component is complete. The ramp follows changes to a stop that notifies them, to a_`GradientStop` _inside a_`Gradient` _, and to a_`GradientStop` _declared in this list._
```C++
QQmlListProperty<QObject> QAccelPlot::Colormap::stops;
```




<hr>
## Public Signals Documentation





### signal colormapChanged {#signal-colormapchanged}

_Emitted when the ramp, its bounds,_ `logScale` _, or_`invalidColor` _changes._
```C++
void QAccelPlot::Colormap::colormapChanged;
```




<hr>
## Public Functions Documentation





### function Colormap {#function-colormap}

_Constructs a_ [_**Colormap**_](classQAccelPlot_1_1Colormap.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::Colormap::Colormap (
    QObject * parent=nullptr
) 
```




<hr>




### function invalidColor {#function-invalidcolor-22}

_Returns the color of unmappable values, or an invalid color while unset._ 
```C++
QColor QAccelPlot::Colormap::invalidColor () const
```




<hr>




### function logScale {#function-logscale-22}

_Returns_ `true` _when values are placed on the ramp in log10._
```C++
bool QAccelPlot::Colormap::logScale () const
```




<hr>




### function max {#function-max-22}

_Returns the fixed upper bound, or NaN when it is resolved from the data._ 
```C++
qreal QAccelPlot::Colormap::max () const
```




<hr>




### function min {#function-min-22}

_Returns the fixed lower bound, or NaN when it is resolved from the data._ 
```C++
qreal QAccelPlot::Colormap::min () const
```




<hr>




### function preset {#function-preset-22}

_Returns the built-in ramp._ 
```C++
Preset QAccelPlot::Colormap::preset () const
```




<hr>




### function resetInvalidColor {#function-resetinvalidcolor}

_Unsets the color of unmappable values, so each series uses its own fallback again._ 
```C++
void QAccelPlot::Colormap::resetInvalidColor () 
```




<hr>




### function resetMax {#function-resetmax}

_Unsets the upper bound, so it is resolved from the data again._ 
```C++
void QAccelPlot::Colormap::resetMax () 
```




<hr>




### function resetMin {#function-resetmin}

_Unsets the lower bound, so it is resolved from the data again._ 
```C++
void QAccelPlot::Colormap::resetMin () 
```




<hr>




### function resolvedStops {#function-resolvedstops}

_Returns the resolved ramp stops, in position order and covering [0, 1]._ 
```C++
const std::vector< GradientStopData > & QAccelPlot::Colormap::resolvedStops () const
```



Custom `stops` when set, otherwise the `preset` ramp, flipped when `reversed` is set. 


        

<hr>




### function reversed {#function-reversed-22}

_Returns whether the ramp is reversed._ 
```C++
bool QAccelPlot::Colormap::reversed () const
```




<hr>




### function setInvalidColor {#function-setinvalidcolor}

_Sets the color of unmappable values to_ _color_ _. An invalid color unsets it._
```C++
void QAccelPlot::Colormap::setInvalidColor (
    const QColor & color
) 
```




<hr>




### function setLogScale {#function-setlogscale}

_Sets log-scale placement to_ _on_ _._
```C++
void QAccelPlot::Colormap::setLogScale (
    bool on
) 
```




<hr>




### function setMax {#function-setmax}

_Sets the fixed upper bound to_ _value_ _. NaN resolves it from the data._
```C++
void QAccelPlot::Colormap::setMax (
    qreal value
) 
```




<hr>




### function setMin {#function-setmin}

_Sets the fixed lower bound to_ _value_ _. NaN resolves it from the data._
```C++
void QAccelPlot::Colormap::setMin (
    qreal value
) 
```




<hr>




### function setPreset {#function-setpreset}

_Sets the built-in ramp to_ _preset_ _._
```C++
void QAccelPlot::Colormap::setPreset (
    Preset preset
) 
```




<hr>




### function setRange {#function-setrange}

_Sets both bounds to_ _min_ _and__max_ _with a single_`colormapChanged()` _. NaN unsets a bound._
```C++
Q_INVOKABLE void QAccelPlot::Colormap::setRange (
    qreal min,
    qreal max
) 
```




<hr>




### function setReversed {#function-setreversed}

_Sets whether the ramp is reversed to_ _reversed_ _._
```C++
void QAccelPlot::Colormap::setReversed (
    bool reversed
) 
```




<hr>




### function stops {#function-stops-22}

_Returns the custom ramp stops, empty when the preset supplies the ramp._ 
```C++
QQmlListProperty< QObject > QAccelPlot::Colormap::stops () 
```




<hr>
## Protected Functions Documentation





### function classBegin {#function-classbegin}

_Does nothing; part of_ `QQmlParserStatus` _._
```C++
void QAccelPlot::Colormap::classBegin () override
```




<hr>




### function componentComplete {#function-componentcomplete}

_Reads the stops again after their bindings are evaluated._ 
```C++
void QAccelPlot::Colormap::componentComplete () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/effects/Colormap.hpp`

