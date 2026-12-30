








# Class QAccelPlot::ColorBar



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**ColorBar**](classQAccelPlot_1_1ColorBar.md)



_A continuous key that shows how a series'_ `Colormap` _maps values to colors._[More...](#detailed-description)

* `#include <ColorBar.hpp>`



Inherits the following classes: QQuickPaintedItem




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1ColorBar["QAccelPlot::ColorBar"]

  external_base_classQAccelPlot_1_1ColorBar_1["QQuickPaintedItem"]
  external_base_classQAccelPlot_1_1ColorBar_1 --> classQAccelPlot_1_1ColorBar

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property qreal | [**barThickness**](classQAccelPlot_1_1ColorBar.md#property-barthickness-12)  <br>_Thickness in pixels of the color strip across the ramp direction. Default: 12._  |
| property [**Border**](classQAccelPlot_1_1Border.md) \* | [**border**](classQAccelPlot_1_1ColorBar.md#property-border-12)  <br>_Outline inside the strip's edges, e.g._ `border.width: 2` _. Default:_`Colors.dark.axisLine` _, width 1._ |
| property bool | [**hoverEnabled**](classQAccelPlot_1_1ColorBar.md#property-hoverenabled-12)  <br>_Whether the bar reacts to the mouse cursor. Default:_ `true` _._ |
| property bool | [**hovered**](classQAccelPlot_1_1ColorBar.md#property-hovered-12)  <br>_Read-only:_ `true` _while the mouse cursor is over the bar, whatever_`interactions` _allows._ |
| property InteractionNS::Interactions | [**interactions**](classQAccelPlot_1_1ColorBar.md#property-interactions-12)  <br>_Mouse gestures on the bar that change the colormap's value range. Default:_ `Interaction.None` _._ |
| property [**AxisLabel**](classQAccelPlot_1_1AxisLabel.md) \* | [**label**](classQAccelPlot_1_1ColorBar.md#property-label-12)  <br>[_**Axis**_](classQAccelPlot_1_1Axis.md) _label drawn beside the tick labels, e.g._`label.text: "Intensity"` _._ |
| property qreal | [**layoutSize**](classQAccelPlot_1_1ColorBar.md#property-layoutsize-12)  <br>_Layout thickness in pixels: width for a vertical bar and height for a horizontal bar. Default: 64._  |
| property Qt::Orientation | [**orientation**](classQAccelPlot_1_1ColorBar.md#property-orientation-12)  <br>_Direction of the ramp:_ `Qt.Vertical` _or_`Qt.Horizontal` _. Default:_`Qt.Vertical` _._ |
| property [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) \* | [**series**](classQAccelPlot_1_1ColorBar.md#property-series-12)  <br>_Series whose colormap and resolved value range are shown. Default: null._  |
| property qreal | [**tickLabelWidth**](classQAccelPlot_1_1ColorBar.md#property-ticklabelwidth-12)  <br>_Width in pixels reserved for the tick labels of a vertical bar. Default: 16._  |
| property [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) \* | [**ticker**](classQAccelPlot_1_1ColorBar.md#property-ticker-12)  <br>_Read-only constant: tick appearance, count, and label formatter._  |
| property qreal | [**zoomScaleFactor**](classQAccelPlot_1_1ColorBar.md#property-zoomscalefactor-12)  <br>_Fraction by which the value range is multiplied on each inward mouse-wheel step. Must be in (0, 1). Default: 0.9._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**barThicknessChanged**](classQAccelPlot_1_1ColorBar.md#signal-barthicknesschanged)  <br>_Emitted when the barThickness property changes._  |
| signal void | [**hoverEnabledChanged**](classQAccelPlot_1_1ColorBar.md#signal-hoverenabledchanged)  <br>_Emitted when the hoverEnabled property changes._  |
| signal void | [**hoveredChanged**](classQAccelPlot_1_1ColorBar.md#signal-hoveredchanged)  <br>_Emitted when the hovered property changes._  |
| signal void | [**interactionsChanged**](classQAccelPlot_1_1ColorBar.md#signal-interactionschanged)  <br>_Emitted when the interactions property changes._  |
| signal void | [**layoutSizeChanged**](classQAccelPlot_1_1ColorBar.md#signal-layoutsizechanged)  <br>_Emitted when the layoutSize property changes._  |
| signal void | [**orientationChanged**](classQAccelPlot_1_1ColorBar.md#signal-orientationchanged)  <br>_Emitted when the orientation property changes._  |
| signal void | [**seriesChanged**](classQAccelPlot_1_1ColorBar.md#signal-serieschanged)  <br>_Emitted when the series property changes._  |
| signal void | [**tickLabelWidthChanged**](classQAccelPlot_1_1ColorBar.md#signal-ticklabelwidthchanged)  <br>_Emitted when the tickLabelWidth property changes._  |
| signal void | [**zoomScaleFactorChanged**](classQAccelPlot_1_1ColorBar.md#signal-zoomscalefactorchanged)  <br>_Emitted when the zoomScaleFactor property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**ColorBar**](#function-colorbar) (QQuickItem \* parent=nullptr) <br>_Constructs a_ [_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _with the given__parent_ _._ |
|  qreal | [**barThickness**](#function-barthickness-22) () const<br>_Returns the strip thickness in pixels._  |
|  [**Border**](classQAccelPlot_1_1Border.md) \* | [**border**](#function-border-22) () const<br>_Returns the strip outline settings. The object is owned by the bar._  |
|  bool | [**hoverEnabled**](#function-hoverenabled-22) () const<br>_Returns whether the bar reacts to the mouse cursor._  |
|  bool | [**hovered**](#function-hovered-22) () const<br>_Returns_ `true` _while the mouse cursor is over the bar._ |
|  InteractionNS::Interactions | [**interactions**](#function-interactions-22) () const<br>_Returns the mouse gestures that change the colormap's value range._  |
|  [**AxisLabel**](classQAccelPlot_1_1AxisLabel.md) \* | [**label**](#function-label-22) () const<br>_Returns the axis label settings. The object is owned by the bar._  |
|  qreal | [**layoutSize**](#function-layoutsize-22) () const<br>_Returns the layout thickness in pixels._  |
|  Qt::Orientation | [**orientation**](#function-orientation-22) () const<br>_Returns the ramp direction._  |
|  void | [**paint**](#function-paint) (QPainter \* painter) override<br>_Paints the strip, ticks, tick labels, and axis label computed in_ `updatePolish()` _._ |
|  qreal | [**pixelToValue**](#function-pixeltovalue) (qreal pixel, qreal length) const<br>_Maps a_ _pixel_ _position along a strip of__length_ _pixels back to a value._ |
|  Q\_INVOKABLE void | [**rescaleToData**](#function-rescaletodata) () <br>_Unsets the colormap's_ `min` _and_`max` _, so the range is resolved from the data again._ |
|  [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) \* | [**series**](#function-series-22) () const<br>_Returns the series whose colormap is shown, or_ `nullptr` _._ |
|  void | [**setBarThickness**](#function-setbarthickness) (qreal thickness) <br>_Sets the strip thickness to_ _thickness_ _pixels. Negative values are clamped to 0._ |
|  void | [**setHoverEnabled**](#function-sethoverenabled) (bool enabled) <br>_Sets whether the bar reacts to the mouse cursor to_ _enabled_ _._ |
|  void | [**setInteractions**](#function-setinteractions) (InteractionNS::Interactions interactions) <br>_Sets the mouse gestures that change the colormap's value range to_ _interactions_ _._ |
|  void | [**setLayoutSize**](#function-setlayoutsize) (qreal size) <br>_Sets the layout thickness to_ _size_ _pixels. Negative values are clamped to 0._ |
|  void | [**setOrientation**](#function-setorientation) (Qt::Orientation orientation) <br>_Sets the ramp direction to_ _orientation_ _._ |
|  void | [**setSeries**](#function-setseries) ([**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) \* series) <br>_Sets the series whose colormap is shown to_ _series_ _._ |
|  void | [**setTickLabelWidth**](#function-setticklabelwidth) (qreal width) <br>_Sets the width reserved for tick labels to_ _width_ _pixels. Negative values are clamped to 0._ |
|  void | [**setZoomScaleFactor**](#function-setzoomscalefactor) (qreal factor) <br>_Sets the zoom scale factor to_ _factor_ _(clamped to the range (0, 1)); NaN is ignored._ |
|  qreal | [**tickLabelWidth**](#function-ticklabelwidth-22) () const<br>_Returns the width reserved for tick labels in pixels._  |
|  [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) \* | [**ticker**](#function-ticker-22) () const<br>_Returns the tick configuration object. The object is owned by the color bar._  |
|  QString | [**unitText**](#function-unittext) () const<br>_Returns the unit text the tick label formatter chose for the latest tick computation._  |
|  qreal | [**valueToPixel**](#function-valuetopixel) (qreal value, qreal length) const<br>_Maps_ _value_ _to a pixel position along a strip of__length_ _pixels._ |
|  qreal | [**zoomScaleFactor**](#function-zoomscalefactor-22) () const<br>_Returns the zoom scale factor._  |
























## Protected Functions

| Type | Name |
| ---: | :--- |
|  void | [**componentComplete**](#function-componentcomplete) () override<br>_Creates the_ `label.delegate` _instance once QML has set the properties._ |
|  void | [**geometryChange**](#function-geometrychange) (const QRectF & newGeometry, const QRectF & oldGeometry) override<br>_Schedules a new layout when the item is resized._  |
|  void | [**hoverEnterEvent**](#function-hoverenterevent) (QHoverEvent \* event) override<br>_Marks the bar as hovered._  |
|  void | [**hoverLeaveEvent**](#function-hoverleaveevent) (QHoverEvent \* event) override<br>_Clears the hovered state._  |
|  void | [**mouseDoubleClickEvent**](#function-mousedoubleclickevent) (QMouseEvent \* event) override<br>_Consumes a left-button double-click while_ `interactions` _is not_`Interaction.None` _, and calls_`rescaleToData()` _when it includes_`Interaction.Rescale` _._ |
|  void | [**mouseMoveEvent**](#function-mousemoveevent) (QMouseEvent \* event) override<br>_Pans the value range by the distance dragged along the ramp._  |
|  void | [**mousePressEvent**](#function-mousepressevent) (QMouseEvent \* event) override<br>_Consumes a left-button press while_ `interactions` _is not_`Interaction.None` _, and starts panning the value range when it includes_`Interaction.Pan` _._ |
|  void | [**mouseReleaseEvent**](#function-mousereleaseevent) (QMouseEvent \* event) override<br>_Ends a consumed press on a left-button release._  |
|  void | [**mouseUngrabEvent**](#function-mouseungrabevent) () override<br>_Ends a consumed press when the mouse grab is lost._  |
|  void | [**updatePolish**](#function-updatepolish) () override<br>_Captures the colormap, formats tick labels, and lays out the bar on the GUI thread, ahead of_ `paint()` _._ |
|  void | [**wheelEvent**](#function-wheelevent) (QWheelEvent \* event) override<br>_Zooms the value range around the value under the cursor when_ `interactions` _includes_`Interaction.Zoom` _, and ignores the event when the value range doesn't change._ |




## Detailed Description


Draws the color ramp of a `PointCloud`, `HeatmapSeries`, or `BarSeries` as a strip, with ticks and labels for the value range the series resolved (`ColormappedSeries::dataValueMin` and `ColormappedSeries::dataValueMax`). Ticks follow the colormap's `logScale`, so a log-scale colormap gets decade ticks. The bar redraws when the colormap, the resolved range, or the assigned colormap changes. Nothing is drawn while the series has no colormap.


A vertical bar has its minimum at the bottom, with ticks on the right and `label` beside them, reading top to bottom by default. A horizontal bar has its minimum on the left, with ticks and `label` below. Position the bar like any item, for example inside the plot area:



```C++
QAccelPlot.ColorBar {
    series: cloud
    label.text: "Intensity"
    x: plot.plotRect.right - width - 8
    y: plot.plotRect.y + 8
}
```



The implicit size is a fixed `layoutSize` across the ramp, 64 pixels by default, and 160 pixels along it. Label text, fonts, and tick settings don't change it, so raise `layoutSize` when a larger label doesn't fit. A vertical bar gives its tick labels the fixed `tickLabelWidth` and clips wider ones. Tick labels at the ends are kept inside the item.


With `interactions : QAccelPlot.Interaction.All`, a left drag along the ramp pans the colormap's value range, the mouse wheel zooms it around the value under the cursor, and a double-click calls `rescaleToData()`. The gestures write `Colormap::min` and `Colormap::max`, so every series sharing the colormap follows. A QML binding on either bound overrides them when it is next evaluated.




**See also:** [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md), [**PointCloud**](classQAccelPlot_1_1PointCloud.md), [**HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md), [**BarSeries**](classQAccelPlot_1_1BarSeries.md), [**Colormap**](classQAccelPlot_1_1Colormap.md), [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) 



    
## Public Properties Documentation





### property barThickness {#property-barthickness-12}

_Thickness in pixels of the color strip across the ramp direction. Default: 12._ 
```C++
qreal QAccelPlot::ColorBar::barThickness;
```




<hr>




### property border {#property-border-12}

_Outline inside the strip's edges, e.g._ `border.width: 2` _. Default:_`Colors.dark.axisLine` _, width 1._
```C++
Border* QAccelPlot::ColorBar::border;
```




<hr>




### property hoverEnabled {#property-hoverenabled-12}

_Whether the bar reacts to the mouse cursor. Default:_ `true` _._
```C++
bool QAccelPlot::ColorBar::hoverEnabled;
```



When `false`, the bar accepts no hover events, `hovered` stays `false`, and hover reaches the items beneath it. In Qt Quick, an item that accepts hover hides it from the sibling items beneath it, so set it to `false` on a bar laid over a plot to keep the plot's hover and hover inspection working. Independent of `interactions`. `QACCELPLOT_HOVER_ENABLED=0` turns hover off for every bar regardless of this property. 


        

<hr>




### property hovered {#property-hovered-12}

_Read-only:_ `true` _while the mouse cursor is over the bar, whatever_`interactions` _allows._
```C++
bool QAccelPlot::ColorBar::hovered;
```



Always `false` while `hoverEnabled` is `false`. The bar draws no highlight of its own. Bind to it, for example `border.color:  hovered ? "white" : "gray"`. 


        

<hr>




### property interactions {#property-interactions-12}

_Mouse gestures on the bar that change the colormap's value range. Default:_ `Interaction.None` _._
```C++
InteractionNS::Interactions QAccelPlot::ColorBar::interactions;
```



A drag along the ramp follows `Interaction.Pan`, the wheel follows `Interaction.Zoom`, and a double-click follows `Interaction.Rescale`. With any value but `Interaction.None`, the bar consumes every press, drag, and double-click on it, so one it doesn't allow does nothing and doesn't reach the items below it. It consumes a wheel step only when the step changes the value range, and leaves any other to the items below and around it. With `Interaction.None`, or while the series has no colormap, the bar leaves every gesture to those items. Clearing `Interaction.Pan` during a drag ends the drag. 


        

<hr>




### property label {#property-label-12}

[_**Axis**_](classQAccelPlot_1_1Axis.md) _label drawn beside the tick labels, e.g._`label.text: "Intensity"` _._
```C++
AxisLabel* QAccelPlot::ColorBar::label;
```



Placed as on `Axis.label :` `alignment` moves it along the strip, flush with the strip's ends (`Axis.Start` is the bottom of a vertical bar and the left of a horizontal one), `rotation` defaults to 90 on a vertical bar and 0 on a horizontal one, and `offset` shifts it after placement. `padding` is measured from the strip's outer edge and may be negative. The label is clipped to the bar, which never grows to fit it.


`label.delegate` replaces the painted label with a QML item whose `parent` is the bar. The instance may extend beyond the bar and doesn't change its size.


With a `UnitTickLabelFormatter`, the axis label includes the prefixed unit from `label.unitText`, such as "Intensity (mW)". 


        

<hr>




### property layoutSize {#property-layoutsize-12}

_Layout thickness in pixels: width for a vertical bar and height for a horizontal bar. Default: 64._ 
```C++
qreal QAccelPlot::ColorBar::layoutSize;
```



Sets the implicit size across the ramp. The label, fonts, and tick settings don't change it. 


        

<hr>




### property orientation {#property-orientation-12}

_Direction of the ramp:_ `Qt.Vertical` _or_`Qt.Horizontal` _. Default:_`Qt.Vertical` _._
```C++
Qt::Orientation QAccelPlot::ColorBar::orientation;
```




<hr>




### property series {#property-series-12}

_Series whose colormap and resolved value range are shown. Default: null._ 
```C++
ColormappedSeries* QAccelPlot::ColorBar::series;
```




<hr>




### property tickLabelWidth {#property-ticklabelwidth-12}

_Width in pixels reserved for the tick labels of a vertical bar. Default: 16._ 
```C++
qreal QAccelPlot::ColorBar::tickLabelWidth;
```



The width is fixed, so the axis label stays in place while the labels change. Labels wider than it are clipped. Ignored by horizontal bars. 


        

<hr>




### property ticker {#property-ticker-12}

_Read-only constant: tick appearance, count, and label formatter._ 
```C++
AxisTicker* QAccelPlot::ColorBar::ticker;
```



Defaults differ from `Axis :` `tickLengthIn` 0, `tickLengthOut` 4, `subtickLengthIn` 0, `subtickLengthOut` 2, `subtickCount` 0, and `tickWidth` 1. 


        

<hr>




### property zoomScaleFactor {#property-zoomscalefactor-12}

_Fraction by which the value range is multiplied on each inward mouse-wheel step. Must be in (0, 1). Default: 0.9._ 
```C++
qreal QAccelPlot::ColorBar::zoomScaleFactor;
```



On a zoom-out step the range is multiplied by the reciprocal. Used only while `interactions` includes `Interaction.Zoom`. 


        

<hr>
## Public Signals Documentation





### signal barThicknessChanged {#signal-barthicknesschanged}

_Emitted when the barThickness property changes._ 
```C++
void QAccelPlot::ColorBar::barThicknessChanged;
```




<hr>




### signal hoverEnabledChanged {#signal-hoverenabledchanged}

_Emitted when the hoverEnabled property changes._ 
```C++
void QAccelPlot::ColorBar::hoverEnabledChanged;
```




<hr>




### signal hoveredChanged {#signal-hoveredchanged}

_Emitted when the hovered property changes._ 
```C++
void QAccelPlot::ColorBar::hoveredChanged;
```




<hr>




### signal interactionsChanged {#signal-interactionschanged}

_Emitted when the interactions property changes._ 
```C++
void QAccelPlot::ColorBar::interactionsChanged;
```




<hr>




### signal layoutSizeChanged {#signal-layoutsizechanged}

_Emitted when the layoutSize property changes._ 
```C++
void QAccelPlot::ColorBar::layoutSizeChanged;
```




<hr>




### signal orientationChanged {#signal-orientationchanged}

_Emitted when the orientation property changes._ 
```C++
void QAccelPlot::ColorBar::orientationChanged;
```




<hr>




### signal seriesChanged {#signal-serieschanged}

_Emitted when the series property changes._ 
```C++
void QAccelPlot::ColorBar::seriesChanged;
```




<hr>




### signal tickLabelWidthChanged {#signal-ticklabelwidthchanged}

_Emitted when the tickLabelWidth property changes._ 
```C++
void QAccelPlot::ColorBar::tickLabelWidthChanged;
```




<hr>




### signal zoomScaleFactorChanged {#signal-zoomscalefactorchanged}

_Emitted when the zoomScaleFactor property changes._ 
```C++
void QAccelPlot::ColorBar::zoomScaleFactorChanged;
```




<hr>
## Public Functions Documentation





### function ColorBar {#function-colorbar}

_Constructs a_ [_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::ColorBar::ColorBar (
    QQuickItem * parent=nullptr
) 
```




<hr>




### function barThickness {#function-barthickness-22}

_Returns the strip thickness in pixels._ 
```C++
qreal QAccelPlot::ColorBar::barThickness () const
```




<hr>




### function border {#function-border-22}

_Returns the strip outline settings. The object is owned by the bar._ 
```C++
Border * QAccelPlot::ColorBar::border () const
```




<hr>




### function hoverEnabled {#function-hoverenabled-22}

_Returns whether the bar reacts to the mouse cursor._ 
```C++
bool QAccelPlot::ColorBar::hoverEnabled () const
```




<hr>




### function hovered {#function-hovered-22}

_Returns_ `true` _while the mouse cursor is over the bar._
```C++
bool QAccelPlot::ColorBar::hovered () const
```




<hr>




### function interactions {#function-interactions-22}

_Returns the mouse gestures that change the colormap's value range._ 
```C++
InteractionNS::Interactions QAccelPlot::ColorBar::interactions () const
```




<hr>




### function label {#function-label-22}

_Returns the axis label settings. The object is owned by the bar._ 
```C++
AxisLabel * QAccelPlot::ColorBar::label () const
```




<hr>




### function layoutSize {#function-layoutsize-22}

_Returns the layout thickness in pixels._ 
```C++
qreal QAccelPlot::ColorBar::layoutSize () const
```




<hr>




### function orientation {#function-orientation-22}

_Returns the ramp direction._ 
```C++
Qt::Orientation QAccelPlot::ColorBar::orientation () const
```




<hr>




### function paint {#function-paint}

_Paints the strip, ticks, tick labels, and axis label computed in_ `updatePolish()` _._
```C++
void QAccelPlot::ColorBar::paint (
    QPainter * painter
) override
```




<hr>




### function pixelToValue {#function-pixeltovalue}

_Maps a_ _pixel_ _position along a strip of__length_ _pixels back to a value._
```C++
qreal QAccelPlot::ColorBar::pixelToValue (
    qreal pixel,
    qreal length
) const
```



The inverse of `valueToPixel()`. Returns the range minimum when _length_ is 0. 


        

<hr>




### function rescaleToData {#function-rescaletodata}

_Unsets the colormap's_ `min` _and_`max` _, so the range is resolved from the data again._
```C++
Q_INVOKABLE void QAccelPlot::ColorBar::rescaleToData () 
```




<hr>




### function series {#function-series-22}

_Returns the series whose colormap is shown, or_ `nullptr` _._
```C++
ColormappedSeries * QAccelPlot::ColorBar::series () const
```




<hr>




### function setBarThickness {#function-setbarthickness}

_Sets the strip thickness to_ _thickness_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::ColorBar::setBarThickness (
    qreal thickness
) 
```




<hr>




### function setHoverEnabled {#function-sethoverenabled}

_Sets whether the bar reacts to the mouse cursor to_ _enabled_ _._
```C++
void QAccelPlot::ColorBar::setHoverEnabled (
    bool enabled
) 
```



Turning hover off while the bar is hovered clears `hovered` at once. 


        

<hr>




### function setInteractions {#function-setinteractions}

_Sets the mouse gestures that change the colormap's value range to_ _interactions_ _._
```C++
void QAccelPlot::ColorBar::setInteractions (
    InteractionNS::Interactions interactions
) 
```




<hr>




### function setLayoutSize {#function-setlayoutsize}

_Sets the layout thickness to_ _size_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::ColorBar::setLayoutSize (
    qreal size
) 
```




<hr>




### function setOrientation {#function-setorientation}

_Sets the ramp direction to_ _orientation_ _._
```C++
void QAccelPlot::ColorBar::setOrientation (
    Qt::Orientation orientation
) 
```




<hr>




### function setSeries {#function-setseries}

_Sets the series whose colormap is shown to_ _series_ _._
```C++
void QAccelPlot::ColorBar::setSeries (
    ColormappedSeries * series
) 
```




<hr>




### function setTickLabelWidth {#function-setticklabelwidth}

_Sets the width reserved for tick labels to_ _width_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::ColorBar::setTickLabelWidth (
    qreal width
) 
```




<hr>




### function setZoomScaleFactor {#function-setzoomscalefactor}

_Sets the zoom scale factor to_ _factor_ _(clamped to the range (0, 1)); NaN is ignored._
```C++
void QAccelPlot::ColorBar::setZoomScaleFactor (
    qreal factor
) 
```




<hr>




### function tickLabelWidth {#function-ticklabelwidth-22}

_Returns the width reserved for tick labels in pixels._ 
```C++
qreal QAccelPlot::ColorBar::tickLabelWidth () const
```




<hr>




### function ticker {#function-ticker-22}

_Returns the tick configuration object. The object is owned by the color bar._ 
```C++
AxisTicker * QAccelPlot::ColorBar::ticker () const
```




<hr>




### function unitText {#function-unittext}

_Returns the unit text the tick label formatter chose for the latest tick computation._ 
```C++
QString QAccelPlot::ColorBar::unitText () const
```



Updated on the GUI thread when the bar is polished. Empty when the bar has no ticks or the formatter shows no unit in the axis label. 


        

<hr>




### function valueToPixel {#function-valuetopixel}

_Maps_ _value_ _to a pixel position along a strip of__length_ _pixels._
```C++
qreal QAccelPlot::ColorBar::valueToPixel (
    qreal value,
    qreal length
) const
```



Horizontal bars measure from the left edge, vertical bars from the top edge. Uses the range and normalization captured at the last polish, so it matches what `paint()` draws. 


        

<hr>




### function zoomScaleFactor {#function-zoomscalefactor-22}

_Returns the zoom scale factor._ 
```C++
qreal QAccelPlot::ColorBar::zoomScaleFactor () const
```




<hr>
## Protected Functions Documentation





### function componentComplete {#function-componentcomplete}

_Creates the_ `label.delegate` _instance once QML has set the properties._
```C++
void QAccelPlot::ColorBar::componentComplete () override
```




<hr>




### function geometryChange {#function-geometrychange}

_Schedules a new layout when the item is resized._ 
```C++
void QAccelPlot::ColorBar::geometryChange (
    const QRectF & newGeometry,
    const QRectF & oldGeometry
) override
```




<hr>




### function hoverEnterEvent {#function-hoverenterevent}

_Marks the bar as hovered._ 
```C++
void QAccelPlot::ColorBar::hoverEnterEvent (
    QHoverEvent * event
) override
```




<hr>




### function hoverLeaveEvent {#function-hoverleaveevent}

_Clears the hovered state._ 
```C++
void QAccelPlot::ColorBar::hoverLeaveEvent (
    QHoverEvent * event
) override
```




<hr>




### function mouseDoubleClickEvent {#function-mousedoubleclickevent}

_Consumes a left-button double-click while_ `interactions` _is not_`Interaction.None` _, and calls_`rescaleToData()` _when it includes_`Interaction.Rescale` _._
```C++
void QAccelPlot::ColorBar::mouseDoubleClickEvent (
    QMouseEvent * event
) override
```




<hr>




### function mouseMoveEvent {#function-mousemoveevent}

_Pans the value range by the distance dragged along the ramp._ 
```C++
void QAccelPlot::ColorBar::mouseMoveEvent (
    QMouseEvent * event
) override
```




<hr>




### function mousePressEvent {#function-mousepressevent}

_Consumes a left-button press while_ `interactions` _is not_`Interaction.None` _, and starts panning the value range when it includes_`Interaction.Pan` _._
```C++
void QAccelPlot::ColorBar::mousePressEvent (
    QMouseEvent * event
) override
```




<hr>




### function mouseReleaseEvent {#function-mousereleaseevent}

_Ends a consumed press on a left-button release._ 
```C++
void QAccelPlot::ColorBar::mouseReleaseEvent (
    QMouseEvent * event
) override
```




<hr>




### function mouseUngrabEvent {#function-mouseungrabevent}

_Ends a consumed press when the mouse grab is lost._ 
```C++
void QAccelPlot::ColorBar::mouseUngrabEvent () override
```




<hr>




### function updatePolish {#function-updatepolish}

_Captures the colormap, formats tick labels, and lays out the bar on the GUI thread, ahead of_ `paint()` _._
```C++
void QAccelPlot::ColorBar::updatePolish () override
```




<hr>




### function wheelEvent {#function-wheelevent}

_Zooms the value range around the value under the cursor when_ `interactions` _includes_`Interaction.Zoom` _, and ignores the event when the value range doesn't change._
```C++
void QAccelPlot::ColorBar::wheelEvent (
    QWheelEvent * event
) override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/ColorBar.hpp`

