








# Struct QAccelPlot::LegendEntry



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md)



_How a legend draws one row of a series: its label, symbol, color, line, and marker._ [More...](#detailed-description)

* `#include <LegendEntry.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  QString | [**name**](#variable-name-22)  <br>_Row label, or empty for the series name._  |








## Public Properties

| Type | Name |
| ---: | :--- |
| property bool | [**antialiasing**](structQAccelPlot_1_1LegendEntry.md#property-antialiasing)  <br>_Whether the line and marker are antialiased._  |
| property qreal | [**antialiasingFeather**](structQAccelPlot_1_1LegendEntry.md#property-antialiasingfeather)  <br>_Antialiasing feather width in pixels._  |
| property QColor | [**color**](structQAccelPlot_1_1LegendEntry.md#property-color)  <br>_Color of the line, marker, or fill; of the up candle for the_ `Candle` _symbol._ |
| property [**LineStyle**](classQAccelPlot_1_1LineStyle.md) \* | [**lineStyle**](structQAccelPlot_1_1LegendEntry.md#property-linestyle)  <br>_Line style, or null for a solid line. Owned by the series._  |
| property qreal | [**lineWidth**](structQAccelPlot_1_1LegendEntry.md#property-linewidth)  <br>_Line width in pixels._  |
| property bool | [**markerFilled**](structQAccelPlot_1_1LegendEntry.md#property-markerfilled)  <br>_Whether the marker is filled._  |
| property [**MarkerShape**](namespaceQAccelPlot_1_1MarkerShapeNS.md#enum-shape) | [**markerShape**](structQAccelPlot_1_1LegendEntry.md#property-markershape)  <br>_Marker shape;_ `None` _draws no marker._ |
| property qreal | [**markerSize**](structQAccelPlot_1_1LegendEntry.md#property-markersize)  <br>_Marker radius in pixels._  |
| property qreal | [**markerStrokeWidth**](structQAccelPlot_1_1LegendEntry.md#property-markerstrokewidth)  <br>_Outline width in pixels of a hollow marker._  |
| property QML\_ANONYMOUSQString | [**name**](structQAccelPlot_1_1LegendEntry.md#property-name-12)  <br>_Row label, such as a category name. Empty labels the row with the series name._  |
| property QColor | [**secondaryColor**](structQAccelPlot_1_1LegendEntry.md#property-secondarycolor)  <br>_Color of the down candle for the_ `Candle` _symbol; unused by the other symbols._ |
| property [**PlotSeries::LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol) | [**symbol**](structQAccelPlot_1_1LegendEntry.md#property-symbol)  <br>_Symbol style._  |








## Public Functions

| Type | Name |
| ---: | :--- |
|  QColor | [**downCandleColor**](#function-downcandlecolor) () const<br>_Returns_ `secondaryColor` _, or_`color` _when_`secondaryColor` _is invalid._ |




























## Detailed Description


Returned by `PlotSeries::legendEntry()` and `PlotSeries::legendEntries()`, and exposed by `LegendModel` as the `entry` role. The line fields apply to the `Line` symbol and the marker fields to `Line` and `Marker`.




**See also:** [**LegendModel**](classQAccelPlot_1_1LegendModel.md), [**PlotSeries::legendEntries()**](classQAccelPlot_1_1PlotSeries.md#function-legendentries) 



    
## Public Attributes Documentation





### variable name {#variable-name-22}

_Row label, or empty for the series name._ 
```C++
QString QAccelPlot::LegendEntry::name;
```




<hr>
## Public Properties Documentation





### property antialiasing {#property-antialiasing}

_Whether the line and marker are antialiased._ 
```C++
bool QAccelPlot::LegendEntry::antialiasing;
```



Whether antialiasing is on. 


        

<hr>




### property antialiasingFeather {#property-antialiasingfeather}

_Antialiasing feather width in pixels._ 
```C++
qreal QAccelPlot::LegendEntry::antialiasingFeather;
```



Antialiasing feather width. 


        

<hr>




### property color {#property-color}

_Color of the line, marker, or fill; of the up candle for the_ `Candle` _symbol._
```C++
QColor QAccelPlot::LegendEntry::color;
```



Line, marker, fill, or up candle color. 


        

<hr>




### property lineStyle {#property-linestyle}

_Line style, or null for a solid line. Owned by the series._ 
```C++
LineStyle * QAccelPlot::LegendEntry::lineStyle;
```



Line style, or null for solid. 


        

<hr>




### property lineWidth {#property-linewidth}

_Line width in pixels._ 
```C++
qreal QAccelPlot::LegendEntry::lineWidth;
```




<hr>




### property markerFilled {#property-markerfilled}

_Whether the marker is filled._ 
```C++
bool QAccelPlot::LegendEntry::markerFilled;
```




<hr>




### property markerShape {#property-markershape}

_Marker shape;_ `None` _draws no marker._
```C++
MarkerShape QAccelPlot::LegendEntry::markerShape;
```



Marker shape. 


        

<hr>




### property markerSize {#property-markersize}

_Marker radius in pixels._ 
```C++
qreal QAccelPlot::LegendEntry::markerSize;
```




<hr>




### property markerStrokeWidth {#property-markerstrokewidth}

_Outline width in pixels of a hollow marker._ 
```C++
qreal QAccelPlot::LegendEntry::markerStrokeWidth;
```



Hollow marker outline width. 


        

<hr>




### property name {#property-name-12}

_Row label, such as a category name. Empty labels the row with the series name._ 
```C++
QML_ANONYMOUSQString QAccelPlot::LegendEntry::name;
```




<hr>




### property secondaryColor {#property-secondarycolor}

_Color of the down candle for the_ `Candle` _symbol; unused by the other symbols._
```C++
QColor QAccelPlot::LegendEntry::secondaryColor;
```



Down candle color, or invalid for `color`.


Reads as `color` when the series sets no down candle color. 


        

<hr>




### property symbol {#property-symbol}

_Symbol style._ 
```C++
PlotSeries::LegendSymbol QAccelPlot::LegendEntry::symbol;
```




<hr>
## Public Functions Documentation





### function downCandleColor {#function-downcandlecolor}

_Returns_ `secondaryColor` _, or_`color` _when_`secondaryColor` _is invalid._
```C++
QColor QAccelPlot::LegendEntry::downCandleColor () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/legend/LegendEntry.hpp`

