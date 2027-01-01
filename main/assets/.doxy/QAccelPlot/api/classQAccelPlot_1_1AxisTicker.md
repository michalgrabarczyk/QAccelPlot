








# Class QAccelPlot::AxisTicker



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md)



_Position and appearance of ticks, sub-ticks, and tick labels, grouped as the_ `ticker` _property of an_`Axis` _or a_`ColorBar` _._[More...](#detailed-description)

* `#include <AxisTicker.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1AxisTicker["QAccelPlot::AxisTicker"]

  external_base_classQAccelPlot_1_1AxisTicker_1["QObject"]
  external_base_classQAccelPlot_1_1AxisTicker_1 --> classQAccelPlot_1_1AxisTicker

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property QColor | [**subtickColor**](classQAccelPlot_1_1AxisTicker.md#property-subtickcolor-12)  <br>_Color of sub-tick marks. Default:_ `Colors.dark.subtick` _._ |
| property int | [**subtickCount**](classQAccelPlot_1_1AxisTicker.md#property-subtickcount-12)  <br>_Number of subticks between adjacent major ticks, capped at 100. Default: 10._  |
| property qreal | [**subtickLength**](classQAccelPlot_1_1AxisTicker.md#property-subticklength-12)  <br>_Total length in pixels of sub-tick marks,_ `subtickLengthIn` _plus_`subtickLengthOut` _. Default: 8._ |
| property qreal | [**subtickLengthIn**](classQAccelPlot_1_1AxisTicker.md#property-subticklengthin-12)  <br>_Inward length in pixels of sub-tick marks. Default: 4._  |
| property qreal | [**subtickLengthOut**](classQAccelPlot_1_1AxisTicker.md#property-subticklengthout-12)  <br>_Outward length in pixels of sub-tick marks. Default: 4._  |
| property QList&lt; qreal &gt; | [**subtickValues**](classQAccelPlot_1_1AxisTicker.md#property-subtickvalues-12)  <br>_Data-space values that replace the calculated subticks and sub-grid lines. Default: unset._  |
| property qreal | [**subtickWidth**](classQAccelPlot_1_1AxisTicker.md#property-subtickwidth-12)  <br>_Width in pixels of sub-tick mark lines. Default: 1._  |
| property QML\_ANONYMOUSQColor | [**tickColor**](classQAccelPlot_1_1AxisTicker.md#property-tickcolor-12)  <br>_Color of major tick marks. Default:_ `Colors.dark.tick` _._ |
| property int | [**tickCount**](classQAccelPlot_1_1AxisTicker.md#property-tickcount-12)  <br>_Target number of major ticks, capped at 500. Default: 5._  |
| property QColor | [**tickLabelColor**](classQAccelPlot_1_1AxisTicker.md#property-ticklabelcolor-12)  <br>_Color of tick labels. Default:_ `tickColor` _. Assign_`undefined` _to return to it._ |
| property QFont | [**tickLabelFont**](classQAccelPlot_1_1AxisTicker.md#property-ticklabelfont-12)  <br>_Font used to render tick labels. Default: application default font._  |
| property [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) \* | [**tickLabelFormatter**](classQAccelPlot_1_1AxisTicker.md#property-ticklabelformatter-12)  <br>_Formatter that turns tick values into label text. Default: a_ `NumericTickLabelFormatter` _owned by the ticker. Assign_`undefined` _to return to it._ |
| property qreal | [**tickLabelPadding**](classQAccelPlot_1_1AxisTicker.md#property-ticklabelpadding-12)  <br>_Spacing in pixels between a tick mark and its label. Default: 5._  |
| property qreal | [**tickLabelRotation**](classQAccelPlot_1_1AxisTicker.md#property-ticklabelrotation-12)  <br>_Clockwise rotation in degrees of each tick label. Default: 0._  |
| property qreal | [**tickLength**](classQAccelPlot_1_1AxisTicker.md#property-ticklength-12)  <br>_Total length in pixels of major tick marks,_ `tickLengthIn` _plus_`tickLengthOut` _. Default: 16._ |
| property qreal | [**tickLengthIn**](classQAccelPlot_1_1AxisTicker.md#property-ticklengthin-12)  <br>_Length in pixels of the portion of a major tick that extends into the plot area. Default: 8._  |
| property qreal | [**tickLengthOut**](classQAccelPlot_1_1AxisTicker.md#property-ticklengthout-12)  <br>_Length in pixels of the portion of a major tick that extends outside the plot area. Default: 8._  |
| property [**TickPlacement**](namespaceQAccelPlot_1_1TickPlacementNS.md#enum-mode) | [**tickPlacement**](classQAccelPlot_1_1AxisTicker.md#property-tickplacement-12)  <br>_Where the labeled major ticks go. Default:_ `TickPlacement.RoundValues` _._ |
| property QList&lt; qreal &gt; | [**tickValues**](classQAccelPlot_1_1AxisTicker.md#property-tickvalues-12)  <br>_Data-space values of the explicit ticks, which replace the calculated major ticks, their labels, and major grid lines. Default: unset._  |
| property qreal | [**tickWidth**](classQAccelPlot_1_1AxisTicker.md#property-tickwidth-12)  <br>_Width in pixels of major tick mark lines. Default: 2._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**subtickColorChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subtickcolorchanged)  <br>_Emitted when the subtickColor property changes._  |
| signal void | [**subtickCountChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subtickcountchanged)  <br>_Emitted when the subtickCount property changes._  |
| signal void | [**subtickLengthChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subticklengthchanged)  <br>_Emitted when the subtickLength property changes._  |
| signal void | [**subtickLengthInChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subticklengthinchanged)  <br>_Emitted when the subtickLengthIn property changes._  |
| signal void | [**subtickLengthOutChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subticklengthoutchanged)  <br>_Emitted when the subtickLengthOut property changes._  |
| signal void | [**subtickValuesChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subtickvalueschanged)  <br>_Emitted when the subtickValues property changes, including between unset and empty._  |
| signal void | [**subtickWidthChanged**](classQAccelPlot_1_1AxisTicker.md#signal-subtickwidthchanged)  <br>_Emitted when the subtickWidth property changes._  |
| signal void | [**tickColorChanged**](classQAccelPlot_1_1AxisTicker.md#signal-tickcolorchanged)  <br>_Emitted when the tickColor property changes._  |
| signal void | [**tickCountChanged**](classQAccelPlot_1_1AxisTicker.md#signal-tickcountchanged)  <br>_Emitted when the tickCount property changes._  |
| signal void | [**tickLabelColorChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklabelcolorchanged)  <br>_Emitted when the tickLabelColor property changes._  |
| signal void | [**tickLabelFontChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklabelfontchanged)  <br>_Emitted when the tickLabelFont property changes._  |
| signal void | [**tickLabelFormatChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklabelformatchanged)  <br>_Emitted when the current formatter's output configuration changes._  |
| signal void | [**tickLabelFormatterChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklabelformatterchanged)  <br>_Emitted when the tickLabelFormatter property changes._  |
| signal void | [**tickLabelPaddingChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklabelpaddingchanged)  <br>_Emitted when the tickLabelPadding property changes._  |
| signal void | [**tickLabelRotationChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklabelrotationchanged)  <br>_Emitted when the tickLabelRotation property changes._  |
| signal void | [**tickLengthChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklengthchanged)  <br>_Emitted when the tickLength property changes._  |
| signal void | [**tickLengthInChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklengthinchanged)  <br>_Emitted when the tickLengthIn property changes._  |
| signal void | [**tickLengthOutChanged**](classQAccelPlot_1_1AxisTicker.md#signal-ticklengthoutchanged)  <br>_Emitted when the tickLengthOut property changes._  |
| signal void | [**tickPlacementChanged**](classQAccelPlot_1_1AxisTicker.md#signal-tickplacementchanged)  <br>_Emitted when the tickPlacement property changes._  |
| signal void | [**tickValuesChanged**](classQAccelPlot_1_1AxisTicker.md#signal-tickvalueschanged)  <br>_Emitted when the tickValues property changes, including between unset and empty._  |
| signal void | [**tickWidthChanged**](classQAccelPlot_1_1AxisTicker.md#signal-tickwidthchanged)  <br>_Emitted when the tickWidth property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**AxisTicker**](#function-axisticker) (QObject \* parent=nullptr) <br>_Constructs an_ [_**AxisTicker**_](classQAccelPlot_1_1AxisTicker.md) _with the given__parent_ _._ |
|  bool | [**hasSubtickValues**](#function-hassubtickvalues) () const<br>_Returns whether_ `subtickValues` _is set, also when it is set to an empty list._ |
|  bool | [**hasTickValues**](#function-hastickvalues) () const<br>_Returns whether_ `tickValues` _is set, also when it is set to an empty list._ |
|  void | [**resetSubtickValues**](#function-resetsubtickvalues) () <br>_Returns to the calculated subticks._  |
|  void | [**resetTickLabelColor**](#function-resetticklabelcolor) () <br>_Makes the tick-label color follow_ `tickColor` _again._ |
|  void | [**resetTickLabelFormatter**](#function-resetticklabelformatter) () <br>_Restores the default tick label formatter._  |
|  void | [**resetTickValues**](#function-resettickvalues) () <br>_Returns to the calculated major ticks._  |
|  void | [**setSubtickColor**](#function-setsubtickcolor) (const QColor & c) <br>_Sets the sub-tick color to_ _c_ _._ |
|  void | [**setSubtickCount**](#function-setsubtickcount) (int count) <br>_Sets the number of subticks between adjacent major ticks to_ _count_ _._ |
|  void | [**setSubtickLength**](#function-setsubticklength) (qreal length) <br>_Sets_ `subtickLengthIn` _and_`subtickLengthOut` _to half of__length_ _each._ |
|  void | [**setSubtickLengthIn**](#function-setsubticklengthin) (qreal length) <br>_Sets the inward sub-tick length to_ _length_ _._ |
|  void | [**setSubtickLengthOut**](#function-setsubticklengthout) (qreal length) <br>_Sets the outward sub-tick length to_ _length_ _._ |
|  void | [**setSubtickValues**](#function-setsubtickvalues) (const QList&lt; qreal &gt; & values) <br>_Replaces the calculated subticks with subticks at_ _values_ _._ |
|  void | [**setSubtickWidth**](#function-setsubtickwidth) (qreal width) <br>_Sets the sub-tick line width to_ _width_ _._ |
|  void | [**setTickColor**](#function-settickcolor) (const QColor & c) <br>_Sets the major tick color to_ _c_ _._ |
|  void | [**setTickCount**](#function-settickcount) (int count) <br>_Sets the target major tick count to_ _count_ _._ |
|  void | [**setTickLabelColor**](#function-setticklabelcolor) (const QColor & c) <br>_Sets the tick-label color to_ _c_ _. An invalid color restores the_`tickColor` _default._ |
|  void | [**setTickLabelFont**](#function-setticklabelfont) (const QFont & f) <br>_Sets the tick label font to_ _f_ _._ |
|  void | [**setTickLabelFormatter**](#function-setticklabelformatter) ([**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) \* formatter) <br>_Sets the tick label formatter to_ _formatter_ _._`nullptr` _restores the default._ |
|  void | [**setTickLabelPadding**](#function-setticklabelpadding) (qreal padding) <br>_Sets the tick label padding to_ _padding_ _._ |
|  void | [**setTickLabelRotation**](#function-setticklabelrotation) (qreal rotation) <br>_Sets the tick label rotation to_ _rotation_ _degrees._ |
|  void | [**setTickLength**](#function-setticklength) (qreal length) <br>_Sets_ `tickLengthIn` _and_`tickLengthOut` _to half of__length_ _each._ |
|  void | [**setTickLengthIn**](#function-setticklengthin) (qreal length) <br>_Sets the inward major tick length to_ _length_ _._ |
|  void | [**setTickLengthOut**](#function-setticklengthout) (qreal length) <br>_Sets the outward major tick length to_ _length_ _._ |
|  void | [**setTickPlacement**](#function-settickplacement) ([**TickPlacement**](namespaceQAccelPlot_1_1TickPlacementNS.md#enum-mode) placement) <br>_Sets where the labeled major ticks go to_ _placement_ _._ |
|  void | [**setTickValues**](#function-settickvalues) (const QList&lt; qreal &gt; & values) <br>_Replaces the calculated major ticks with explicit ticks at_ _values_ _._ |
|  void | [**setTickWidth**](#function-settickwidth) (qreal width) <br>_Sets the major tick line width to_ _width_ _._ |
|  QColor | [**subtickColor**](#function-subtickcolor-22) () const<br>_Returns the sub-tick color._  |
|  int | [**subtickCount**](#function-subtickcount-22) () const<br>_Returns the number of subticks between adjacent major ticks._  |
|  qreal | [**subtickLength**](#function-subticklength-22) () const<br>_Returns the sum of_ `subtickLengthIn` _and_`subtickLengthOut` _._ |
|  qreal | [**subtickLengthIn**](#function-subticklengthin-22) () const<br>_Returns the inward sub-tick length._  |
|  qreal | [**subtickLengthOut**](#function-subticklengthout-22) () const<br>_Returns the outward sub-tick length._  |
|  QList&lt; qreal &gt; | [**subtickValues**](#function-subtickvalues-22) () const<br>_Returns the values of the explicit subticks as set; empty while unset._  |
|  qreal | [**subtickWidth**](#function-subtickwidth-22) () const<br>_Returns the sub-tick line width._  |
|  QColor | [**tickColor**](#function-tickcolor-22) () const<br>_Returns the major tick color._  |
|  int | [**tickCount**](#function-tickcount-22) () const<br>_Returns the target number of major ticks._  |
|  QColor | [**tickLabelColor**](#function-ticklabelcolor-22) () const<br>_Returns the tick-label color in effect._  |
|  QFont | [**tickLabelFont**](#function-ticklabelfont-22) () const<br>_Returns the tick label font._  |
|  [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) \* | [**tickLabelFormatter**](#function-ticklabelformatter-22) () const<br>_Returns the tick label formatter in effect: the custom one, or the default._  |
|  qreal | [**tickLabelPadding**](#function-ticklabelpadding-22) () const<br>_Returns the tick label padding._  |
|  qreal | [**tickLabelRotation**](#function-ticklabelrotation-22) () const<br>_Returns the tick label rotation in degrees._  |
|  qreal | [**tickLength**](#function-ticklength-22) () const<br>_Returns the sum of_ `tickLengthIn` _and_`tickLengthOut` _._ |
|  qreal | [**tickLengthIn**](#function-ticklengthin-22) () const<br>_Returns the inward major tick length._  |
|  qreal | [**tickLengthOut**](#function-ticklengthout-22) () const<br>_Returns the outward major tick length._  |
|  [**TickPlacement**](namespaceQAccelPlot_1_1TickPlacementNS.md#enum-mode) | [**tickPlacement**](#function-tickplacement-22) () const<br>_Returns where the labeled major ticks go._  |
|  QList&lt; qreal &gt; | [**tickValues**](#function-tickvalues-22) () const<br>_Returns the values of the explicit ticks as set; empty while unset._  |
|  qreal | [**tickWidth**](#function-tickwidth-22) () const<br>_Returns the major tick line width._  |




























## Detailed Description




**See also:** [**Axis**](classQAccelPlot_1_1Axis.md), [**ColorBar**](classQAccelPlot_1_1ColorBar.md) 



    
## Public Properties Documentation





### property subtickColor {#property-subtickcolor-12}

_Color of sub-tick marks. Default:_ `Colors.dark.subtick` _._
```C++
QColor QAccelPlot::AxisTicker::subtickColor;
```




<hr>




### property subtickCount {#property-subtickcount-12}

_Number of subticks between adjacent major ticks, capped at 100. Default: 10._ 
```C++
int QAccelPlot::AxisTicker::subtickCount;
```



Between powers of ten on a logarithmic axis, any number above 0 gives the eight subticks at 2 to 9 times the lower one. 


        

<hr>




### property subtickLength {#property-subticklength-12}

_Total length in pixels of sub-tick marks,_ `subtickLengthIn` _plus_`subtickLengthOut` _. Default: 8._
```C++
qreal QAccelPlot::AxisTicker::subtickLength;
```



Setting it gives each of the two half the length. 


        

<hr>




### property subtickLengthIn {#property-subticklengthin-12}

_Inward length in pixels of sub-tick marks. Default: 4._ 
```C++
qreal QAccelPlot::AxisTicker::subtickLengthIn;
```




<hr>




### property subtickLengthOut {#property-subticklengthout-12}

_Outward length in pixels of sub-tick marks. Default: 4._ 
```C++
qreal QAccelPlot::AxisTicker::subtickLengthOut;
```




<hr>




### property subtickValues {#property-subtickvalues-12}

_Data-space values that replace the calculated subticks and sub-grid lines. Default: unset._ 
```C++
QList<qreal> QAccelPlot::AxisTicker::subtickValues;
```



Assign `undefined` to return to the calculated subticks. While unset, this reads as an empty list. Setting an empty list instead draws no subticks.


Values are skipped as for `tickValues`; the lowest 50,000 of the others are drawn in every `tickPlacement`, whatever `tickCount` and `subtickCount` say. 


        

<hr>




### property subtickWidth {#property-subtickwidth-12}

_Width in pixels of sub-tick mark lines. Default: 1._ 
```C++
qreal QAccelPlot::AxisTicker::subtickWidth;
```




<hr>




### property tickColor {#property-tickcolor-12}

_Color of major tick marks. Default:_ `Colors.dark.tick` _._
```C++
QML_ANONYMOUSQColor QAccelPlot::AxisTicker::tickColor;
```




<hr>




### property tickCount {#property-tickcount-12}

_Target number of major ticks, capped at 500. Default: 5._ 
```C++
int QAccelPlot::AxisTicker::tickCount;
```



The step is rounded up to a round value, so the actual count differs. A logarithmic axis has a tick at every visible power of ten instead, if there is one. 0 leaves no calculated ticks or subticks. 


        

<hr>




### property tickLabelColor {#property-ticklabelcolor-12}

_Color of tick labels. Default:_ `tickColor` _. Assign_`undefined` _to return to it._
```C++
QColor QAccelPlot::AxisTicker::tickLabelColor;
```




<hr>




### property tickLabelFont {#property-ticklabelfont-12}

_Font used to render tick labels. Default: application default font._ 
```C++
QFont QAccelPlot::AxisTicker::tickLabelFont;
```




<hr>




### property tickLabelFormatter {#property-ticklabelformatter-12}

_Formatter that turns tick values into label text. Default: a_ `NumericTickLabelFormatter` _owned by the ticker. Assign_`undefined` _to return to it._
```C++
TickLabelFormatter* QAccelPlot::AxisTicker::tickLabelFormatter;
```




<hr>




### property tickLabelPadding {#property-ticklabelpadding-12}

_Spacing in pixels between a tick mark and its label. Default: 5._ 
```C++
qreal QAccelPlot::AxisTicker::tickLabelPadding;
```




<hr>




### property tickLabelRotation {#property-ticklabelrotation-12}

_Clockwise rotation in degrees of each tick label. Default: 0._ 
```C++
qreal QAccelPlot::AxisTicker::tickLabelRotation;
```



A rotated label is centered on its tick, and its rotated bounding box starts `tickLabelPadding` past the outward tick. Use -90 or 90 on a vertical axis for labels that run along the axis. 


        

<hr>




### property tickLength {#property-ticklength-12}

_Total length in pixels of major tick marks,_ `tickLengthIn` _plus_`tickLengthOut` _. Default: 16._
```C++
qreal QAccelPlot::AxisTicker::tickLength;
```



Setting it gives each of the two half the length. 


        

<hr>




### property tickLengthIn {#property-ticklengthin-12}

_Length in pixels of the portion of a major tick that extends into the plot area. Default: 8._ 
```C++
qreal QAccelPlot::AxisTicker::tickLengthIn;
```




<hr>




### property tickLengthOut {#property-ticklengthout-12}

_Length in pixels of the portion of a major tick that extends outside the plot area. Default: 8._ 
```C++
qreal QAccelPlot::AxisTicker::tickLengthOut;
```




<hr>




### property tickPlacement {#property-tickplacement-12}

_Where the labeled major ticks go. Default:_ `TickPlacement.RoundValues` _._
```C++
TickPlacement QAccelPlot::AxisTicker::tickPlacement;
```



`TickPlacement.Bounds` places ticks at the lower and upper viewport bound and draws no other calculated ticks or subtick marks. Explicit `tickValues` and `subtickValues` are drawn in every placement.


On a linear axis a bound label resolves to the third significant digit of the visible span: to 0.1 for a span of 10, and to 1 for a span of 480. On a logarithmic axis each bound label is a plain number with at least three significant digits of its own value.


`TickPlacement.RoundValuesAndBounds` adds the two bound ticks to the round-value ticks and subticks; on a linear axis the round labels take the decimals of the bound labels.


Labels that do not fit side by side overlap.


Major grid lines are at the major ticks, and sub-grid lines at the subticks. With `TickPlacement.Bounds` the sub-grid still shows the subticks and also the round values, unless `subtickCount` is 0. 


        

<hr>




### property tickValues {#property-tickvalues-12}

_Data-space values of the explicit ticks, which replace the calculated major ticks, their labels, and major grid lines. Default: unset._ 
```C++
QList<qreal> QAccelPlot::AxisTicker::tickValues;
```



Assign `undefined` to return to the calculated ticks. While unset, this reads as an empty list. Setting an empty list instead draws no ticks.


Order and duplicates do not matter. Values that are not finite, outside the viewport, or not positive on a logarithmic axis are skipped; the lowest 500 of the others are drawn, whatever `tickCount` says.


`tickPlacement` adds the bound ticks to explicit ticks as it does to round values, and never hides explicit ticks. Unless `subtickValues` is set or `subtickCount` is 0, the round values that are no longer major ticks join the calculated subticks. `tickCount` still sets the spacing of both, and 0 leaves no calculated subticks.


On a linear axis the labels share the decimals their values need, up to one more than a bound label has. On a logarithmic axis a power of ten is labeled as one, and any other value as a plain number with decimals up to its third significant digit; while no power of ten is visible, the labels are as on a linear axis. 


        

<hr>




### property tickWidth {#property-tickwidth-12}

_Width in pixels of major tick mark lines. Default: 2._ 
```C++
qreal QAccelPlot::AxisTicker::tickWidth;
```




<hr>
## Public Signals Documentation





### signal subtickColorChanged {#signal-subtickcolorchanged}

_Emitted when the subtickColor property changes._ 
```C++
void QAccelPlot::AxisTicker::subtickColorChanged;
```




<hr>




### signal subtickCountChanged {#signal-subtickcountchanged}

_Emitted when the subtickCount property changes._ 
```C++
void QAccelPlot::AxisTicker::subtickCountChanged;
```




<hr>




### signal subtickLengthChanged {#signal-subticklengthchanged}

_Emitted when the subtickLength property changes._ 
```C++
void QAccelPlot::AxisTicker::subtickLengthChanged;
```




<hr>




### signal subtickLengthInChanged {#signal-subticklengthinchanged}

_Emitted when the subtickLengthIn property changes._ 
```C++
void QAccelPlot::AxisTicker::subtickLengthInChanged;
```




<hr>




### signal subtickLengthOutChanged {#signal-subticklengthoutchanged}

_Emitted when the subtickLengthOut property changes._ 
```C++
void QAccelPlot::AxisTicker::subtickLengthOutChanged;
```




<hr>




### signal subtickValuesChanged {#signal-subtickvalueschanged}

_Emitted when the subtickValues property changes, including between unset and empty._ 
```C++
void QAccelPlot::AxisTicker::subtickValuesChanged;
```




<hr>




### signal subtickWidthChanged {#signal-subtickwidthchanged}

_Emitted when the subtickWidth property changes._ 
```C++
void QAccelPlot::AxisTicker::subtickWidthChanged;
```




<hr>




### signal tickColorChanged {#signal-tickcolorchanged}

_Emitted when the tickColor property changes._ 
```C++
void QAccelPlot::AxisTicker::tickColorChanged;
```




<hr>




### signal tickCountChanged {#signal-tickcountchanged}

_Emitted when the tickCount property changes._ 
```C++
void QAccelPlot::AxisTicker::tickCountChanged;
```




<hr>




### signal tickLabelColorChanged {#signal-ticklabelcolorchanged}

_Emitted when the tickLabelColor property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLabelColorChanged;
```




<hr>




### signal tickLabelFontChanged {#signal-ticklabelfontchanged}

_Emitted when the tickLabelFont property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLabelFontChanged;
```




<hr>




### signal tickLabelFormatChanged {#signal-ticklabelformatchanged}

_Emitted when the current formatter's output configuration changes._ 
```C++
void QAccelPlot::AxisTicker::tickLabelFormatChanged;
```




<hr>




### signal tickLabelFormatterChanged {#signal-ticklabelformatterchanged}

_Emitted when the tickLabelFormatter property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLabelFormatterChanged;
```




<hr>




### signal tickLabelPaddingChanged {#signal-ticklabelpaddingchanged}

_Emitted when the tickLabelPadding property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLabelPaddingChanged;
```




<hr>




### signal tickLabelRotationChanged {#signal-ticklabelrotationchanged}

_Emitted when the tickLabelRotation property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLabelRotationChanged;
```




<hr>




### signal tickLengthChanged {#signal-ticklengthchanged}

_Emitted when the tickLength property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLengthChanged;
```




<hr>




### signal tickLengthInChanged {#signal-ticklengthinchanged}

_Emitted when the tickLengthIn property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLengthInChanged;
```




<hr>




### signal tickLengthOutChanged {#signal-ticklengthoutchanged}

_Emitted when the tickLengthOut property changes._ 
```C++
void QAccelPlot::AxisTicker::tickLengthOutChanged;
```




<hr>




### signal tickPlacementChanged {#signal-tickplacementchanged}

_Emitted when the tickPlacement property changes._ 
```C++
void QAccelPlot::AxisTicker::tickPlacementChanged;
```




<hr>




### signal tickValuesChanged {#signal-tickvalueschanged}

_Emitted when the tickValues property changes, including between unset and empty._ 
```C++
void QAccelPlot::AxisTicker::tickValuesChanged;
```




<hr>




### signal tickWidthChanged {#signal-tickwidthchanged}

_Emitted when the tickWidth property changes._ 
```C++
void QAccelPlot::AxisTicker::tickWidthChanged;
```




<hr>
## Public Functions Documentation





### function AxisTicker {#function-axisticker}

_Constructs an_ [_**AxisTicker**_](classQAccelPlot_1_1AxisTicker.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::AxisTicker::AxisTicker (
    QObject * parent=nullptr
) 
```




<hr>




### function hasSubtickValues {#function-hassubtickvalues}

_Returns whether_ `subtickValues` _is set, also when it is set to an empty list._
```C++
bool QAccelPlot::AxisTicker::hasSubtickValues () const
```




<hr>




### function hasTickValues {#function-hastickvalues}

_Returns whether_ `tickValues` _is set, also when it is set to an empty list._
```C++
bool QAccelPlot::AxisTicker::hasTickValues () const
```




<hr>




### function resetSubtickValues {#function-resetsubtickvalues}

_Returns to the calculated subticks._ 
```C++
void QAccelPlot::AxisTicker::resetSubtickValues () 
```




<hr>




### function resetTickLabelColor {#function-resetticklabelcolor}

_Makes the tick-label color follow_ `tickColor` _again._
```C++
void QAccelPlot::AxisTicker::resetTickLabelColor () 
```




<hr>




### function resetTickLabelFormatter {#function-resetticklabelformatter}

_Restores the default tick label formatter._ 
```C++
void QAccelPlot::AxisTicker::resetTickLabelFormatter () 
```




<hr>




### function resetTickValues {#function-resettickvalues}

_Returns to the calculated major ticks._ 
```C++
void QAccelPlot::AxisTicker::resetTickValues () 
```




<hr>




### function setSubtickColor {#function-setsubtickcolor}

_Sets the sub-tick color to_ _c_ _._
```C++
void QAccelPlot::AxisTicker::setSubtickColor (
    const QColor & c
) 
```




<hr>




### function setSubtickCount {#function-setsubtickcount}

_Sets the number of subticks between adjacent major ticks to_ _count_ _._
```C++
void QAccelPlot::AxisTicker::setSubtickCount (
    int count
) 
```




<hr>




### function setSubtickLength {#function-setsubticklength}

_Sets_ `subtickLengthIn` _and_`subtickLengthOut` _to half of__length_ _each._
```C++
void QAccelPlot::AxisTicker::setSubtickLength (
    qreal length
) 
```




<hr>




### function setSubtickLengthIn {#function-setsubticklengthin}

_Sets the inward sub-tick length to_ _length_ _._
```C++
void QAccelPlot::AxisTicker::setSubtickLengthIn (
    qreal length
) 
```




<hr>




### function setSubtickLengthOut {#function-setsubticklengthout}

_Sets the outward sub-tick length to_ _length_ _._
```C++
void QAccelPlot::AxisTicker::setSubtickLengthOut (
    qreal length
) 
```




<hr>




### function setSubtickValues {#function-setsubtickvalues}

_Replaces the calculated subticks with subticks at_ _values_ _._
```C++
void QAccelPlot::AxisTicker::setSubtickValues (
    const QList< qreal > & values
) 
```



An empty list draws none. 


        

<hr>




### function setSubtickWidth {#function-setsubtickwidth}

_Sets the sub-tick line width to_ _width_ _._
```C++
void QAccelPlot::AxisTicker::setSubtickWidth (
    qreal width
) 
```




<hr>




### function setTickColor {#function-settickcolor}

_Sets the major tick color to_ _c_ _._
```C++
void QAccelPlot::AxisTicker::setTickColor (
    const QColor & c
) 
```




<hr>




### function setTickCount {#function-settickcount}

_Sets the target major tick count to_ _count_ _._
```C++
void QAccelPlot::AxisTicker::setTickCount (
    int count
) 
```




<hr>




### function setTickLabelColor {#function-setticklabelcolor}

_Sets the tick-label color to_ _c_ _. An invalid color restores the_`tickColor` _default._
```C++
void QAccelPlot::AxisTicker::setTickLabelColor (
    const QColor & c
) 
```




<hr>




### function setTickLabelFont {#function-setticklabelfont}

_Sets the tick label font to_ _f_ _._
```C++
void QAccelPlot::AxisTicker::setTickLabelFont (
    const QFont & f
) 
```




<hr>




### function setTickLabelFormatter {#function-setticklabelformatter}

_Sets the tick label formatter to_ _formatter_ _._`nullptr` _restores the default._
```C++
void QAccelPlot::AxisTicker::setTickLabelFormatter (
    TickLabelFormatter * formatter
) 
```




<hr>




### function setTickLabelPadding {#function-setticklabelpadding}

_Sets the tick label padding to_ _padding_ _._
```C++
void QAccelPlot::AxisTicker::setTickLabelPadding (
    qreal padding
) 
```




<hr>




### function setTickLabelRotation {#function-setticklabelrotation}

_Sets the tick label rotation to_ _rotation_ _degrees._
```C++
void QAccelPlot::AxisTicker::setTickLabelRotation (
    qreal rotation
) 
```




<hr>




### function setTickLength {#function-setticklength}

_Sets_ `tickLengthIn` _and_`tickLengthOut` _to half of__length_ _each._
```C++
void QAccelPlot::AxisTicker::setTickLength (
    qreal length
) 
```




<hr>




### function setTickLengthIn {#function-setticklengthin}

_Sets the inward major tick length to_ _length_ _._
```C++
void QAccelPlot::AxisTicker::setTickLengthIn (
    qreal length
) 
```




<hr>




### function setTickLengthOut {#function-setticklengthout}

_Sets the outward major tick length to_ _length_ _._
```C++
void QAccelPlot::AxisTicker::setTickLengthOut (
    qreal length
) 
```




<hr>




### function setTickPlacement {#function-settickplacement}

_Sets where the labeled major ticks go to_ _placement_ _._
```C++
void QAccelPlot::AxisTicker::setTickPlacement (
    TickPlacement placement
) 
```




<hr>




### function setTickValues {#function-settickvalues}

_Replaces the calculated major ticks with explicit ticks at_ _values_ _._
```C++
void QAccelPlot::AxisTicker::setTickValues (
    const QList< qreal > & values
) 
```



An empty list draws none. 


        

<hr>




### function setTickWidth {#function-settickwidth}

_Sets the major tick line width to_ _width_ _._
```C++
void QAccelPlot::AxisTicker::setTickWidth (
    qreal width
) 
```




<hr>




### function subtickColor {#function-subtickcolor-22}

_Returns the sub-tick color._ 
```C++
QColor QAccelPlot::AxisTicker::subtickColor () const
```




<hr>




### function subtickCount {#function-subtickcount-22}

_Returns the number of subticks between adjacent major ticks._ 
```C++
int QAccelPlot::AxisTicker::subtickCount () const
```




<hr>




### function subtickLength {#function-subticklength-22}

_Returns the sum of_ `subtickLengthIn` _and_`subtickLengthOut` _._
```C++
qreal QAccelPlot::AxisTicker::subtickLength () const
```




<hr>




### function subtickLengthIn {#function-subticklengthin-22}

_Returns the inward sub-tick length._ 
```C++
qreal QAccelPlot::AxisTicker::subtickLengthIn () const
```




<hr>




### function subtickLengthOut {#function-subticklengthout-22}

_Returns the outward sub-tick length._ 
```C++
qreal QAccelPlot::AxisTicker::subtickLengthOut () const
```




<hr>




### function subtickValues {#function-subtickvalues-22}

_Returns the values of the explicit subticks as set; empty while unset._ 
```C++
QList< qreal > QAccelPlot::AxisTicker::subtickValues () const
```




<hr>




### function subtickWidth {#function-subtickwidth-22}

_Returns the sub-tick line width._ 
```C++
qreal QAccelPlot::AxisTicker::subtickWidth () const
```




<hr>




### function tickColor {#function-tickcolor-22}

_Returns the major tick color._ 
```C++
QColor QAccelPlot::AxisTicker::tickColor () const
```




<hr>




### function tickCount {#function-tickcount-22}

_Returns the target number of major ticks._ 
```C++
int QAccelPlot::AxisTicker::tickCount () const
```




<hr>




### function tickLabelColor {#function-ticklabelcolor-22}

_Returns the tick-label color in effect._ 
```C++
QColor QAccelPlot::AxisTicker::tickLabelColor () const
```




<hr>




### function tickLabelFont {#function-ticklabelfont-22}

_Returns the tick label font._ 
```C++
QFont QAccelPlot::AxisTicker::tickLabelFont () const
```




<hr>




### function tickLabelFormatter {#function-ticklabelformatter-22}

_Returns the tick label formatter in effect: the custom one, or the default._ 
```C++
TickLabelFormatter * QAccelPlot::AxisTicker::tickLabelFormatter () const
```




<hr>




### function tickLabelPadding {#function-ticklabelpadding-22}

_Returns the tick label padding._ 
```C++
qreal QAccelPlot::AxisTicker::tickLabelPadding () const
```




<hr>




### function tickLabelRotation {#function-ticklabelrotation-22}

_Returns the tick label rotation in degrees._ 
```C++
qreal QAccelPlot::AxisTicker::tickLabelRotation () const
```




<hr>




### function tickLength {#function-ticklength-22}

_Returns the sum of_ `tickLengthIn` _and_`tickLengthOut` _._
```C++
qreal QAccelPlot::AxisTicker::tickLength () const
```




<hr>




### function tickLengthIn {#function-ticklengthin-22}

_Returns the inward major tick length._ 
```C++
qreal QAccelPlot::AxisTicker::tickLengthIn () const
```




<hr>




### function tickLengthOut {#function-ticklengthout-22}

_Returns the outward major tick length._ 
```C++
qreal QAccelPlot::AxisTicker::tickLengthOut () const
```




<hr>




### function tickPlacement {#function-tickplacement-22}

_Returns where the labeled major ticks go._ 
```C++
TickPlacement QAccelPlot::AxisTicker::tickPlacement () const
```




<hr>




### function tickValues {#function-tickvalues-22}

_Returns the values of the explicit ticks as set; empty while unset._ 
```C++
QList< qreal > QAccelPlot::AxisTicker::tickValues () const
```




<hr>




### function tickWidth {#function-tickwidth-22}

_Returns the major tick line width._ 
```C++
qreal QAccelPlot::AxisTicker::tickWidth () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/AxisTicker.hpp`

