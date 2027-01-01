








# Class QAccelPlot::Axis



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Axis**](classQAccelPlot_1_1Axis.md)



_A visual axis item that maps a data-space range to pixel coordinates and renders tick marks and labels._ [More...](#detailed-description)

* `#include <Axis.hpp>`



Inherits the following classes: QQuickPaintedItem




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1Axis["QAccelPlot::Axis"]

  external_base_classQAccelPlot_1_1Axis_1["QQuickPaintedItem"]
  external_base_classQAccelPlot_1_1Axis_1 --> classQAccelPlot_1_1Axis

```












## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**LabelAlignment**](#enum-labelalignment)  <br>_Position of the axis label along the axis._  |
| enum  | [**Side**](#enum-side)  <br>[_**Side**_](classQAccelPlot_1_1Axis.md#enum-side) _of the plot on which the axis is positioned._ |












## Public Properties

| Type | Name |
| ---: | :--- |
| property [**Axis**](classQAccelPlot_1_1Axis.md#function-axis) \* | [**aspectAxis**](classQAccelPlot_1_1Axis.md#property-aspectaxis-12)  <br>_Perpendicular axis of the same plot that this axis is locked to with_ `aspectRatio` _. Default:_`null` _, no lock._ |
| property qreal | [**aspectRatio**](classQAccelPlot_1_1Axis.md#property-aspectratio-12)  <br>_Pixels per data unit on this axis divided by pixels per data unit on_ `aspectAxis` _. Default: 1._ |
| property bool | [**autoRescale**](classQAccelPlot_1_1Axis.md#property-autorescale-12)  <br>_Whether the viewport follows the data range. Default:_ `false` _._ |
| property [**AxisAutoScroll**](classQAccelPlot_1_1AxisAutoScroll.md) \* | [**autoScroll**](classQAccelPlot_1_1Axis.md#property-autoscroll-12)  <br>_Read-only constant: keeps a fixed span of the newest data in view, e.g._ `autoScroll.span: 20` _._ |
| property QColor | [**baselineColor**](classQAccelPlot_1_1Axis.md#property-baselinecolor-12)  <br>_Color of the axis baseline. Default:_ `Colors.dark.axisLine` _._ |
| property qreal | [**baselinePadding**](classQAccelPlot_1_1Axis.md#property-baselinepadding-12)  <br>_Pixels of padding between the plot area edge and the baseline. Default: 0._  |
| property qreal | [**baselineWidth**](classQAccelPlot_1_1Axis.md#property-baselinewidth-12)  <br>_Width in pixels of the axis baseline. Default: 2._  |
| property qreal | [**dataMax**](classQAccelPlot_1_1Axis.md#property-datamax-12)  <br>_Maximum data value of the series bound to this axis. Default: 1. Computed like_ `dataMin` _._ |
| property qreal | [**dataMin**](classQAccelPlot_1_1Axis.md#property-datamin-12)  <br>_Minimum data value of the series bound to this axis. Default: 0._  |
| property QColor | [**hoverColor**](classQAccelPlot_1_1Axis.md#property-hovercolor-12)  <br>_Color of the baseline, ticks, tick labels, and axis label while the axis is hovered. Default:_ `Colors.dark.hover` _._ |
| property bool | [**hoverEnabled**](classQAccelPlot_1_1Axis.md#property-hoverenabled-12)  <br>_Whether the axis reacts to the mouse cursor and draws in_ `hoverColor` _under it. Default:_`true` _._ |
| property bool | [**hovered**](classQAccelPlot_1_1Axis.md#property-hovered-12)  <br>_Read-only:_ `true` _while the mouse cursor is over the axis widget._ |
| property InteractionNS::Interactions | [**interactions**](classQAccelPlot_1_1Axis.md#property-interactions-12)  <br>_Mouse gestures that change the viewport range. Default:_ `Interaction.All` _._ |
| property [**AxisLabel**](classQAccelPlot_1_1AxisLabel.md) \* | [**label**](classQAccelPlot_1_1Axis.md#property-label-12)  <br>_Read-only constant: axis label and its placement, e.g._ `label.text: "Time (s)"` _._ |
| property qreal | [**layoutSize**](classQAccelPlot_1_1Axis.md#property-layoutsize-12)  <br>_Layout thickness in pixels: width for vertical axes and height for horizontal axes. Default: 50._  |
| property [**AxisLimits**](classQAccelPlot_1_1AxisLimits.md) \* | [**limits**](classQAccelPlot_1_1Axis.md#property-limits-12)  <br>_Read-only constant: range the viewport range must stay inside and the smallest span it may zoom in to, e.g._ `limits.lowerBound: 0` _._ |
| property bool | [**logScale**](classQAccelPlot_1_1Axis.md#property-logscale-12)  <br>_Whether the axis uses a base-10 logarithmic scale. Default:_ `false` _._ |
| property Qt::Orientation | [**orientation**](classQAccelPlot_1_1Axis.md#property-orientation-12)  <br>[_**Axis**_](classQAccelPlot_1_1Axis.md) _orientation:_`Qt.Horizontal` _or_`Qt.Vertical` _._ |
| property qreal | [**rangePadding**](classQAccelPlot_1_1Axis.md#property-rangepadding-12)  <br>_Space a viewport range that follows the data leaves beyond it, as a fraction of the span. Default: 0._  |
| property [**Side**](classQAccelPlot_1_1Axis.md#enum-side) | [**side**](classQAccelPlot_1_1Axis.md#property-side-12)  <br>[_**Side**_](classQAccelPlot_1_1Axis.md#enum-side) _of the plot on which the axis is drawn. Default:_`Axis.Bottom` _._ |
| property [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) \* | [**ticker**](classQAccelPlot_1_1Axis.md#property-ticker-12)  <br>_Read-only constant: tick appearance configuration object._  |
| property qreal | [**viewportMax**](classQAccelPlot_1_1Axis.md#property-viewportmax-12)  <br>_Upper bound of the visible range. Default: 1._  |
| property qreal | [**viewportMin**](classQAccelPlot_1_1Axis.md#property-viewportmin-12)  <br>_Lower bound of the visible range. Default: 0._  |
| property qreal | [**zoomScaleFactor**](classQAccelPlot_1_1Axis.md#property-zoomscalefactor-12)  <br>_Factor that multiplies the visible range on each mouse-wheel step that zooms in. Default: 0.9._  |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**aspectAxisChanged**](classQAccelPlot_1_1Axis.md#signal-aspectaxischanged)  <br>_Emitted when the aspectAxis property changes._  |
| signal void | [**aspectRatioChanged**](classQAccelPlot_1_1Axis.md#signal-aspectratiochanged)  <br>_Emitted when the aspectRatio property changes._  |
| signal void | [**autoRescaleChanged**](classQAccelPlot_1_1Axis.md#signal-autorescalechanged)  <br>_Emitted when the autoRescale property changes._  |
| signal void | [**baselineColorChanged**](classQAccelPlot_1_1Axis.md#signal-baselinecolorchanged)  <br>_Emitted when the baselineColor property changes._  |
| signal void | [**baselinePaddingChanged**](classQAccelPlot_1_1Axis.md#signal-baselinepaddingchanged)  <br>_Emitted when the baselinePadding property changes._  |
| signal void | [**baselineWidthChanged**](classQAccelPlot_1_1Axis.md#signal-baselinewidthchanged)  <br>_Emitted when the baselineWidth property changes._  |
| signal void | [**dataMaxChanged**](classQAccelPlot_1_1Axis.md#signal-datamaxchanged)  <br>_Emitted when the dataMax property changes._  |
| signal void | [**dataMinChanged**](classQAccelPlot_1_1Axis.md#signal-dataminchanged)  <br>_Emitted when the dataMin property changes._  |
| signal void | [**doubleClicked**](classQAccelPlot_1_1Axis.md#signal-doubleclicked) ([**PlotMouseEvent**](classQAccelPlot_1_1PlotMouseEvent.md) \* event) <br>_Emitted when the axis is double-clicked with the left button._  |
| signal void | [**hoverColorChanged**](classQAccelPlot_1_1Axis.md#signal-hovercolorchanged)  <br>_Emitted when the hoverColor property changes._  |
| signal void | [**hoverEnabledChanged**](classQAccelPlot_1_1Axis.md#signal-hoverenabledchanged)  <br>_Emitted when the hoverEnabled property changes._  |
| signal void | [**hoveredChanged**](classQAccelPlot_1_1Axis.md#signal-hoveredchanged)  <br>_Emitted when the hovered property changes._  |
| signal void | [**interactionsChanged**](classQAccelPlot_1_1Axis.md#signal-interactionschanged)  <br>_Emitted when the interactions property changes._  |
| signal void | [**layoutSizeChanged**](classQAccelPlot_1_1Axis.md#signal-layoutsizechanged)  <br>_Emitted when the layoutSize property changes._  |
| signal void | [**logScaleChanged**](classQAccelPlot_1_1Axis.md#signal-logscalechanged)  <br>_Emitted when the logScale property changes._  |
| signal void | [**orientationChanged**](classQAccelPlot_1_1Axis.md#signal-orientationchanged)  <br>_Emitted when the orientation property changes._  |
| signal void | [**rangeChanged**](classQAccelPlot_1_1Axis.md#signal-rangechanged)  <br>_Emitted when either viewportMin or viewportMax changes._  |
| signal void | [**rangePaddingChanged**](classQAccelPlot_1_1Axis.md#signal-rangepaddingchanged)  <br>_Emitted when the rangePadding property changes._  |
| signal void | [**sideChanged**](classQAccelPlot_1_1Axis.md#signal-sidechanged)  <br>_Emitted when the side property changes._  |
| signal void | [**viewportMaxChanged**](classQAccelPlot_1_1Axis.md#signal-viewportmaxchanged)  <br>_Emitted when the viewportMax property changes._  |
| signal void | [**viewportMinChanged**](classQAccelPlot_1_1Axis.md#signal-viewportminchanged)  <br>_Emitted when the viewportMin property changes._  |
| signal void | [**zoomScaleFactorChanged**](classQAccelPlot_1_1Axis.md#signal-zoomscalefactorchanged)  <br>_Emitted when the zoomScaleFactor property changes._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**Axis**](#function-axis) (QQuickItem \* parent=nullptr, [**Side**](classQAccelPlot_1_1Axis.md#enum-side) side=Bottom) <br>_Constructs an_ [_**Axis**_](classQAccelPlot_1_1Axis.md) _with the given__parent_ _and initial__side_ _._ |
|  bool | [**allows**](#function-allows) ([**Interaction**](namespaceQAccelPlot_1_1InteractionNS.md#enum-interaction) interaction) const<br>_Returns whether_ `interactions` _includes__interaction_ _._ |
|  [**Axis**](classQAccelPlot_1_1Axis.md#function-axis) \* | [**aspectAxis**](#function-aspectaxis-22) () const<br>_Returns the axis this axis is locked to, or_ `nullptr` _when it is not locked._ |
|  qreal | [**aspectRatio**](#function-aspectratio-22) () const<br>_Returns pixels per data unit on this axis divided by pixels per data unit on_ `aspectAxis` _._ |
|  bool | [**autoRescale**](#function-autorescale-22) () const<br>_Returns_ `true` _when the viewport follows the data range._ |
|  [**AxisAutoScroll**](classQAccelPlot_1_1AxisAutoScroll.md) \* | [**autoScroll**](#function-autoscroll-22) () const<br>_Returns the settings for scrolling with the newest data._  |
|  QColor | [**baselineColor**](#function-baselinecolor-22) () const<br>_Returns the axis baseline color._  |
|  qreal | [**baselinePadding**](#function-baselinepadding-22) () const<br>_Returns the padding between the plot area edge and the baseline in pixels._  |
|  qreal | [**baselineWidth**](#function-baselinewidth-22) () const<br>_Returns the axis baseline width in pixels._  |
|  Q\_INVOKABLE qreal | [**coordToPixel**](#function-coordtopixel) (qreal value, qreal length) const<br>_Maps a data-space_ _value_ _to a pixel position along an axis of__length_ _pixels._ |
|  qreal | [**dataMax**](#function-datamax-22) () const<br>_Returns the maximum data value of the bound series, computing it if their data changed._  |
|  qreal | [**dataMin**](#function-datamin-22) () const<br>_Returns the minimum data value of the bound series, computing it if their data changed._  |
|  Q\_INVOKABLE QString | [**formatValue**](#function-formatvalue) (qreal value, qreal length) const<br>_Formats_ _value_ _for a readout on an axis of__length_ _pixels._ |
|  bool | [**hasDataRange**](#function-hasdatarange) () const<br>_Returns_ `true` _if_`dataMin` _and_`dataMax` _come from a bound series with data or were set by the application, rather than being the default range._ |
|  QColor | [**hoverColor**](#function-hovercolor-22) () const<br>_Returns the color of the axis while it is hovered._  |
|  bool | [**hoverEnabled**](#function-hoverenabled-22) () const<br>_Returns whether the axis reacts to the mouse cursor._  |
|  bool | [**hovered**](#function-hovered-22) () const<br>_Returns_ `true` _if the mouse is currently over the axis widget._ |
|  InteractionNS::Interactions | [**interactions**](#function-interactions-22) () const<br>_Returns the mouse gestures that change the viewport range._  |
|  qreal | [**inwardTickOverlap**](#function-inwardtickoverlap) () const<br>_Returns the inward tick overlap beyond_ `baselinePadding` _, used by_[_**PlotView**_](classQAccelPlot_1_1PlotView.md) _to size the plot area._ |
|  [**AxisLabel**](classQAccelPlot_1_1AxisLabel.md) \* | [**label**](#function-label-22) () const<br>_Returns the axis label configuration object. Include_ `AxisLabel.hpp` _to use it._ |
|  qreal | [**labelOverflow**](#function-labeloverflow) () const<br>_Returns extra width/height needed to accommodate edge tick labels that extend beyond the axis bounds._  |
|  qreal | [**layoutSize**](#function-layoutsize-22) () const<br>_Returns the layout thickness in pixels._  |
|  [**AxisLimits**](classQAccelPlot_1_1AxisLimits.md) \* | [**limits**](#function-limits-22) () const<br>_Returns the range the viewport range must stay inside._  |
|  bool | [**logScale**](#function-logscale-22) () const<br>_Returns_ `true` _when log scale is active._ |
|  [**AxisMapping**](structQAccelPlot_1_1AxisMapping.md) | [**mapping**](#function-mapping) () const<br>_Returns a snapshot of the current viewport mapping._  |
|  Qt::Orientation | [**orientation**](#function-orientation-22) () const<br>_Returns the axis orientation._  |
|  void | [**paint**](#function-paint) (QPainter \* painter) override<br>_Paints the baseline, ticks, tick labels, and axis label._  |
|  Q\_INVOKABLE qreal | [**pixelToCoord**](#function-pixeltocoord) (qreal pos, qreal length) const<br>_Maps a pixel_ _pos_ _along an axis of__length_ _pixels back to a data-space value._ |
|  qreal | [**rangePadding**](#function-rangepadding-22) () const<br>_Returns the space a viewport range that follows the data leaves beyond it, as a fraction of the span._  |
|  Q\_INVOKABLE void | [**rescaleToData**](#function-rescaletodata) () <br>_Fits the viewport range to the current_ `dataMin` _/_`dataMax` _range, with_`rangePadding` _._ |
|  void | [**setAspectAxis**](#function-setaspectaxis) ([**Axis**](classQAccelPlot_1_1Axis.md#function-axis) \* axis) <br>_Locks this axis to the perpendicular_ _axis_ _;_`nullptr` _releases the lock._ |
|  void | [**setAspectRatio**](#function-setaspectratio) (qreal ratio) <br>_Sets the aspect ratio to_ _ratio_ _; zero, negative, and non-finite values are rejected with a warning._ |
|  void | [**setAutoRescale**](#function-setautorescale) (bool on) <br>_Sets whether the viewport follows the data range to_ _on_ _. Enabling it rescales to the current data range, unless_`autoScroll` _is in effect._ |
|  void | [**setBaselineColor**](#function-setbaselinecolor) (const QColor & c) <br>_Sets the axis baseline color to_ _c_ _._ |
|  void | [**setBaselinePadding**](#function-setbaselinepadding) (qreal padding) <br>_Sets the padding between the plot area edge and the baseline to_ _padding_ _pixels._ |
|  void | [**setBaselineWidth**](#function-setbaselinewidth) (qreal width) <br>_Sets the axis baseline width to_ _width_ _pixels. Negative values are clamped to zero._ |
|  void | [**setDataMax**](#function-setdatamax) (qreal m) <br>_Sets the data maximum to_ _m_ _until a bound series with data changes its records._ |
|  void | [**setDataMin**](#function-setdatamin) (qreal m) <br>_Sets the data minimum to_ _m_ _until a bound series with data changes its records._ |
|  Q\_INVOKABLE void | [**setDataRange**](#function-setdatarange) (qreal min, qreal max) <br>_Sets the data range to [_ _min_ _,__max_ _] until a bound series with data changes its records._ |
|  void | [**setHoverColor**](#function-sethovercolor) (const QColor & c) <br>_Sets the color of the axis while it is hovered to_ _c_ _._ |
|  void | [**setHoverEnabled**](#function-sethoverenabled) (bool enabled) <br>_Sets whether the axis reacts to the mouse cursor to_ _enabled_ _. Turning it off clears_`hovered` _at once._ |
|  void | [**setInteractions**](#function-setinteractions) (InteractionNS::Interactions interactions) <br>_Sets the mouse gestures that change the viewport range to_ _interactions_ _._ |
|  void | [**setLayoutSize**](#function-setlayoutsize) (qreal size) <br>_Sets the layout thickness to_ _size_ _pixels. Negative values are clamped to zero._ |
|  void | [**setLogScale**](#function-setlogscale) (bool on) <br>_Sets log-scale mode to_ _on_ _._ |
|  void | [**setOrientation**](#function-setorientation) (Qt::Orientation o) <br>_Sets the axis orientation to_ _o_ _._ |
|  void | [**setRangePadding**](#function-setrangepadding) (qreal padding) <br>_Sets the space a viewport range that follows the data leaves beyond it to_ _padding_ _, a fraction of the span; negative and non-finite values are rejected with a warning._ |
|  void | [**setSide**](#function-setside) ([**Side**](classQAccelPlot_1_1Axis.md#enum-side) s) <br>_Sets the axis side to_ _s_ _._ |
|  void | [**setViewportMax**](#function-setviewportmax) (qreal m) <br>_Sets the upper bound of the visible range to_ _m_ _._ |
|  void | [**setViewportMin**](#function-setviewportmin) (qreal m) <br>_Sets the lower bound of the visible range to_ _m_ _._ |
|  Q\_INVOKABLE void | [**setViewportRange**](#function-setviewportrange) (qreal min, qreal max) <br>_Sets the visible range to [_ _min_ _,__max_ _] and emits_`rangeChanged()` _once._ |
|  void | [**setZoomScaleFactor**](#function-setzoomscalefactor) (qreal factor) <br>_Sets the zoom scale factor to_ _factor_ _, clamped to [0, 1]; NaN is ignored._ |
|  [**Side**](classQAccelPlot_1_1Axis.md#enum-side) | [**side**](#function-side-22) () const<br>_Returns the axis side._  |
|  [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) \* | [**ticker**](#function-ticker-22) () const<br>_Returns the tick configuration object._  |
|  Q\_INVOKABLE void | [**toggleLogScale**](#function-togglelogscale) () <br>_Toggles the log-scale mode on or off._  |
|  QString | [**unitText**](#function-unittext) () const<br>_Returns the unit text the tick label formatter chose for the latest tick computation._  |
|  qreal | [**viewportMax**](#function-viewportmax-22) () const<br>_Returns the upper bound of the visible range._  |
|  qreal | [**viewportMin**](#function-viewportmin-22) () const<br>_Returns the lower bound of the visible range._  |
|  qreal | [**zoomScaleFactor**](#function-zoomscalefactor-22) () const<br>_Returns the zoom scale factor._  |
























## Protected Functions

| Type | Name |
| ---: | :--- |
|  void | [**componentComplete**](#function-componentcomplete) () override<br> |
|  void | [**hoverEnterEvent**](#function-hoverenterevent) (QHoverEvent \* event) override<br> |
|  void | [**hoverLeaveEvent**](#function-hoverleaveevent) (QHoverEvent \* event) override<br> |
|  void | [**keyPressEvent**](#function-keypressevent) (QKeyEvent \* event) override<br> |
|  void | [**mouseDoubleClickEvent**](#function-mousedoubleclickevent) (QMouseEvent \* event) override<br> |
|  void | [**mouseMoveEvent**](#function-mousemoveevent) (QMouseEvent \* event) override<br> |
|  void | [**mousePressEvent**](#function-mousepressevent) (QMouseEvent \* event) override<br> |
|  void | [**mouseReleaseEvent**](#function-mousereleaseevent) (QMouseEvent \* event) override<br> |
|  void | [**updatePolish**](#function-updatepolish) () override<br>_Recomputes the visible tick values and formats their labels on the GUI thread, ahead of_ `paint()` _._ |




## Detailed Description


Assign an [**Axis**](classQAccelPlot_1_1Axis.md) to the corresponding property of `PlotView` (`xAxis`, `yAxis`, etc.) to connect it to the plot. Tick appearance is configured via the `ticker` property. Supports linear and logarithmic scaling, mouse-driven pan/zoom, and custom label formatters. Set the inherited `visible` property to `false` to hide the axis and reclaim its layout space while preserving its range, coordinate mapping, and plot-wide navigation behavior.




**See also:** [**PlotView**](classQAccelPlot_1_1PlotView.md), [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md), [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) 



    
## Public Types Documentation





### enum LabelAlignment {#enum-labelalignment}

_Position of the axis label along the axis._ 
```C++
enum QAccelPlot::Axis::LabelAlignment {
    Start,
    Center,
    End
};
```



![Axis LabelAlignment](../assets/api/Axis_LabelAlignment.webp)
 


        

<hr>




### enum Side {#enum-side}

[_**Side**_](classQAccelPlot_1_1Axis.md#enum-side) _of the plot on which the axis is positioned._
```C++
enum QAccelPlot::Axis::Side {
    Left,
    Top,
    Right,
    Bottom
};
```




<hr>
## Public Properties Documentation





### property aspectAxis {#property-aspectaxis-12}

_Perpendicular axis of the same plot that this axis is locked to with_ `aspectRatio` _. Default:_`null` _, no lock._
```C++
Axis* QAccelPlot::Axis::aspectAxis;
```



The plot keeps the ratio by widening whichever viewport range is too short around its center: after a resize, a viewport range set from code, a rectangle zoom, a rescale to the data (also through `autoRescale`), and a change of `aspectAxis`, `aspectRatio`, or `limits`. Several axes may lock to the same axis.



* Widening starts from the viewport range last requested for each axis, by any of these or by setting a bound. A plot resized back shows the same view again, and an axis widened for another one returns to its own request once that one needs less. Setting a bound to the value it already has requests nothing. Panning and wheel zooming move and scale the requested ranges with the view.
* A viewport range set from code is widened once control returns to the event loop, so setting both bounds separately, in either order, gives the same result as `setViewportRange()`.
* The `limits` of every axis in the group win: where widening would cross them, the plot shows the largest viewport ranges with the ratio that fit inside them, centered on the requested ranges and then shifted inside the limits. Zooming out stops when the first axis spans its limits, and zooming in at the first `limits.minSpan` in the group (see `AxisLimits`).
* Chains, cycles, and links to an axis of the same orientation or of another `PlotView` are ignored with a warning.
* While either axis uses a log scale, the lock is suspended with a warning.
* While the plot is hidden, no viewport range is widened; the lock is applied when the plot is shown.
* Clearing the property leaves the viewport ranges as they are.




![Axis aspectAxis](../assets/api/Axis_aspectAxis.webp)
 


        

<hr>




### property aspectRatio {#property-aspectratio-12}

_Pixels per data unit on this axis divided by pixels per data unit on_ `aspectAxis` _. Default: 1._
```C++
qreal QAccelPlot::Axis::aspectRatio;
```



A ratio of 1 draws one data unit equally long on both axes. Zero, negative, and non-finite values are rejected.


![Axis aspectRatio](../assets/api/Axis_aspectRatio.webp)
 


        

<hr>




### property autoRescale {#property-autorescale-12}

_Whether the viewport follows the data range. Default:_ `false` _._
```C++
bool QAccelPlot::Axis::autoRescale;
```



While `true`, every data update of a bound series sets the viewport as `rescaleToData()` does, replacing a viewport set by panning, zooming, or `viewportMin` / `viewportMax`. Replacing the data scans it unless its data ranges are passed with it; appending does not. The viewport is kept when the last series on the axis clears its data. A viewport range declared reversed stays reversed. Has no effect while `autoScroll.span` is set on a linear axis.


![Axis autoRescale](../assets/api/Axis_autoRescale.webp)
 


        

<hr>




### property autoScroll {#property-autoscroll-12}

_Read-only constant: keeps a fixed span of the newest data in view, e.g._ `autoScroll.span: 20` _._
```C++
AxisAutoScroll* QAccelPlot::Axis::autoScroll;
```



Off by default. See `AxisAutoScroll`.


![Axis autoScroll](../assets/api/Axis_autoScroll.webp)
 


        

<hr>




### property baselineColor {#property-baselinecolor-12}

_Color of the axis baseline. Default:_ `Colors.dark.axisLine` _._
```C++
QColor QAccelPlot::Axis::baselineColor;
```



![Axis baselineColor](../assets/api/Axis_baselineColor.webp)
 


        

<hr>




### property baselinePadding {#property-baselinepadding-12}

_Pixels of padding between the plot area edge and the baseline. Default: 0._ 
```C++
qreal QAccelPlot::Axis::baselinePadding;
```



![Axis baselinePadding](../assets/api/Axis_baselinePadding.webp)
 


        

<hr>




### property baselineWidth {#property-baselinewidth-12}

_Width in pixels of the axis baseline. Default: 2._ 
```C++
qreal QAccelPlot::Axis::baselineWidth;
```



![Axis baselineWidth](../assets/api/Axis_baselineWidth.webp)
 


        

<hr>




### property dataMax {#property-datamax-12}

_Maximum data value of the series bound to this axis. Default: 1. Computed like_ `dataMin` _._
```C++
qreal QAccelPlot::Axis::dataMax;
```




<hr>




### property dataMin {#property-datamin-12}

_Minimum data value of the series bound to this axis. Default: 0._ 
```C++
qreal QAccelPlot::Axis::dataMin;
```



Computed from the series when read. The first read after their data was replaced scans their records unless their data ranges were passed with the data. A value set here is used until a bound series with data changes its records. `dataMinChanged()` also announces a data update whose new minimum has not been computed yet. 


        

<hr>




### property hoverColor {#property-hovercolor-12}

_Color of the baseline, ticks, tick labels, and axis label while the axis is hovered. Default:_ `Colors.dark.hover` _._
```C++
QColor QAccelPlot::Axis::hoverColor;
```



![Axis hoverColor](../assets/api/Axis_hoverColor.webp)
 


        

<hr>




### property hoverEnabled {#property-hoverenabled-12}

_Whether the axis reacts to the mouse cursor and draws in_ `hoverColor` _under it. Default:_`true` _._
```C++
bool QAccelPlot::Axis::hoverEnabled;
```



When `false`, the axis is never hovered; dragging and the wheel still work. `QACCELPLOT_HOVER_ENABLED=0` turns hover off for every axis regardless of this property. 


        

<hr>




### property hovered {#property-hovered-12}

_Read-only:_ `true` _while the mouse cursor is over the axis widget._
```C++
bool QAccelPlot::Axis::hovered;
```




<hr>




### property interactions {#property-interactions-12}

_Mouse gestures that change the viewport range. Default:_ `Interaction.All` _._
```C++
InteractionNS::Interactions QAccelPlot::Axis::interactions;
```




* `Interaction.Pan:` a drag on the axis or in the plot area.
* `Interaction.Zoom:` the wheel over the axis or the plot area, and a rectangle selection.
* `Interaction.Rescale:` a double-click on the axis or in the plot area.




A gesture in the plot area changes only the attached axes that allow it. A gesture on an axis that doesn't allow it changes no range on any axis: a drag or double-click is still consumed, and `doubleClicked()` is still emitted. The plot ignores a wheel event that changes no viewport range, because of the flags or `limits`, so a `Flickable` around it scrolls; only during a rectangle selection does it consume every wheel event.


Axes locked through `aspectAxis` zoom as a group, and only when every axis in it has `Interaction.Zoom`; panning stays per axis. After a double-click, the lock may widen any axis in the group, whatever its flags.


The flags are read on every event, so a change during a drag applies at the next move. Setting the viewport from code is not affected. 


        

<hr>




### property label {#property-label-12}

_Read-only constant: axis label and its placement, e.g._ `label.text: "Time (s)"` _._
```C++
AxisLabel* QAccelPlot::Axis::label;
```




<hr>




### property layoutSize {#property-layoutsize-12}

_Layout thickness in pixels: width for vertical axes and height for horizontal axes. Default: 50._ 
```C++
qreal QAccelPlot::Axis::layoutSize;
```



![Axis layoutSize](../assets/api/Axis_layoutSize.webp)
 


        

<hr>




### property limits {#property-limits-12}

_Read-only constant: range the viewport range must stay inside and the smallest span it may zoom in to, e.g._ `limits.lowerBound: 0` _._
```C++
AxisLimits* QAccelPlot::Axis::limits;
```



Unset by default, so the viewport range is free. See `AxisLimits`. 


        

<hr>




### property logScale {#property-logscale-12}

_Whether the axis uses a base-10 logarithmic scale. Default:_ `false` _._
```C++
bool QAccelPlot::Axis::logScale;
```



A viewport range that is not positive is replaced, keeping its direction:
* One bound at or below 0 becomes the smallest positive data value, with the space that `rescaleToData()` leaves, or a thousandth of the other bound when there is no such value below it.
* Both bounds at or below 0 are fitted to the data, or set to 0.001 to 1 without positive data.




This happens once control returns to the event loop, or at once when `logScale` is turned on for an axis with data. Returning to a linear scale does not restore the replaced bounds.


![Axis logScale](../assets/api/Axis_logScale.webp)
 


        

<hr>




### property orientation {#property-orientation-12}

[_**Axis**_](classQAccelPlot_1_1Axis.md) _orientation:_`Qt.Horizontal` _or_`Qt.Vertical` _._
```C++
Qt::Orientation QAccelPlot::Axis::orientation;
```




<hr>




### property rangePadding {#property-rangepadding-12}

_Space a viewport range that follows the data leaves beyond it, as a fraction of the span. Default: 0._ 
```C++
qreal QAccelPlot::Axis::rangePadding;
```



A fit leaves it beyond both ends of the data range: with 0.1, data from 20 to 30 shows 19 to 31; 0.05 keeps peaks and markers off the plot edge. On a log scale, the fraction is of the span in `log10` space. Applies to `rescaleToData()`, `autoRescale`, `PlotView::rescaleAllAxes()`, a double-click, and the bound `logScale` replaces. Flat data, which a fit shows with space around its value, is not padded.


`autoScroll` leaves it after the newest value only, as a fraction of the visible span of data and added to it: with 0.1, an `autoScroll.span` of 20, and the newest value at 60, the axis shows 40 to 62.


Padding past a bound of `limits` is dropped, so `limits.lowerBound: 0` keeps bars on the plot edge. A changed value applies at once while `autoRescale` or an unpaused `autoScroll` is in effect, otherwise at the next fit or when scrolling resumes. While they are in effect with padding, a changed bound also fits or scrolls to the data again. Negative and non-finite values are rejected.


![Axis rangePadding](../assets/api/Axis_rangePadding.webp)
 


        

<hr>




### property side {#property-side-12}

[_**Side**_](classQAccelPlot_1_1Axis.md#enum-side) _of the plot on which the axis is drawn. Default:_`Axis.Bottom` _._
```C++
Side QAccelPlot::Axis::side;
```



Changing it also sets `orientation`. The plot assigns it for `xAxis`, `yAxis`, `x2Axis`, and `y2Axis`; set it yourself for an axis in `extraAxes`.


![Axis side](../assets/api/Axis_side.webp)
 


        

<hr>




### property ticker {#property-ticker-12}

_Read-only constant: tick appearance configuration object._ 
```C++
AxisTicker* QAccelPlot::Axis::ticker;
```




<hr>




### property viewportMax {#property-viewportmax-12}

_Upper bound of the visible range. Default: 1._ 
```C++
qreal QAccelPlot::Axis::viewportMax;
```



Kept inside `limits` and above 0 on a log scale as `viewportMin` is. 


        

<hr>




### property viewportMin {#property-viewportmin-12}

_Lower bound of the visible range. Default: 0._ 
```C++
qreal QAccelPlot::Axis::viewportMin;
```



Kept inside `limits`, and above 0 on a log scale (see `logScale`), once control returns to the event loop. 


        

<hr>




### property zoomScaleFactor {#property-zoomscalefactor-12}

_Factor that multiplies the visible range on each mouse-wheel step that zooms in. Default: 0.9._ 
```C++
qreal QAccelPlot::Axis::zoomScaleFactor;
```



A zoom-out step multiplies the range by the reciprocal. A smaller factor zooms faster. Values are clamped to [0, 1], where 0 zooms like 0.01 and 1 like 0.99. 


        

<hr>
## Public Signals Documentation





### signal aspectAxisChanged {#signal-aspectaxischanged}

_Emitted when the aspectAxis property changes._ 
```C++
void QAccelPlot::Axis::aspectAxisChanged;
```




<hr>




### signal aspectRatioChanged {#signal-aspectratiochanged}

_Emitted when the aspectRatio property changes._ 
```C++
void QAccelPlot::Axis::aspectRatioChanged;
```




<hr>




### signal autoRescaleChanged {#signal-autorescalechanged}

_Emitted when the autoRescale property changes._ 
```C++
void QAccelPlot::Axis::autoRescaleChanged;
```




<hr>




### signal baselineColorChanged {#signal-baselinecolorchanged}

_Emitted when the baselineColor property changes._ 
```C++
void QAccelPlot::Axis::baselineColorChanged;
```




<hr>




### signal baselinePaddingChanged {#signal-baselinepaddingchanged}

_Emitted when the baselinePadding property changes._ 
```C++
void QAccelPlot::Axis::baselinePaddingChanged;
```




<hr>




### signal baselineWidthChanged {#signal-baselinewidthchanged}

_Emitted when the baselineWidth property changes._ 
```C++
void QAccelPlot::Axis::baselineWidthChanged;
```




<hr>




### signal dataMaxChanged {#signal-datamaxchanged}

_Emitted when the dataMax property changes._ 
```C++
void QAccelPlot::Axis::dataMaxChanged;
```




<hr>




### signal dataMinChanged {#signal-dataminchanged}

_Emitted when the dataMin property changes._ 
```C++
void QAccelPlot::Axis::dataMinChanged;
```




<hr>




### signal doubleClicked {#signal-doubleclicked}

_Emitted when the axis is double-clicked with the left button._ 
```C++
void QAccelPlot::Axis::doubleClicked;
```



Call `event->accept()` to suppress built-in handling (rescale this axis to its data, or resume its `autoScroll`, when it belongs to a `PlotView`). 


        

<hr>




### signal hoverColorChanged {#signal-hovercolorchanged}

_Emitted when the hoverColor property changes._ 
```C++
void QAccelPlot::Axis::hoverColorChanged;
```




<hr>




### signal hoverEnabledChanged {#signal-hoverenabledchanged}

_Emitted when the hoverEnabled property changes._ 
```C++
void QAccelPlot::Axis::hoverEnabledChanged;
```




<hr>




### signal hoveredChanged {#signal-hoveredchanged}

_Emitted when the hovered property changes._ 
```C++
void QAccelPlot::Axis::hoveredChanged;
```




<hr>




### signal interactionsChanged {#signal-interactionschanged}

_Emitted when the interactions property changes._ 
```C++
void QAccelPlot::Axis::interactionsChanged;
```




<hr>




### signal layoutSizeChanged {#signal-layoutsizechanged}

_Emitted when the layoutSize property changes._ 
```C++
void QAccelPlot::Axis::layoutSizeChanged;
```




<hr>




### signal logScaleChanged {#signal-logscalechanged}

_Emitted when the logScale property changes._ 
```C++
void QAccelPlot::Axis::logScaleChanged;
```




<hr>




### signal orientationChanged {#signal-orientationchanged}

_Emitted when the orientation property changes._ 
```C++
void QAccelPlot::Axis::orientationChanged;
```




<hr>




### signal rangeChanged {#signal-rangechanged}

_Emitted when either viewportMin or viewportMax changes._ 
```C++
void QAccelPlot::Axis::rangeChanged;
```




<hr>




### signal rangePaddingChanged {#signal-rangepaddingchanged}

_Emitted when the rangePadding property changes._ 
```C++
void QAccelPlot::Axis::rangePaddingChanged;
```




<hr>




### signal sideChanged {#signal-sidechanged}

_Emitted when the side property changes._ 
```C++
void QAccelPlot::Axis::sideChanged;
```




<hr>




### signal viewportMaxChanged {#signal-viewportmaxchanged}

_Emitted when the viewportMax property changes._ 
```C++
void QAccelPlot::Axis::viewportMaxChanged;
```




<hr>




### signal viewportMinChanged {#signal-viewportminchanged}

_Emitted when the viewportMin property changes._ 
```C++
void QAccelPlot::Axis::viewportMinChanged;
```




<hr>




### signal zoomScaleFactorChanged {#signal-zoomscalefactorchanged}

_Emitted when the zoomScaleFactor property changes._ 
```C++
void QAccelPlot::Axis::zoomScaleFactorChanged;
```




<hr>
## Public Functions Documentation





### function Axis {#function-axis}

_Constructs an_ [_**Axis**_](classQAccelPlot_1_1Axis.md) _with the given__parent_ _and initial__side_ _._
```C++
explicit QAccelPlot::Axis::Axis (
    QQuickItem * parent=nullptr,
    Side side=Bottom
) 
```




<hr>




### function allows {#function-allows}

_Returns whether_ `interactions` _includes__interaction_ _._
```C++
bool QAccelPlot::Axis::allows (
    Interaction interaction
) const
```




<hr>




### function aspectAxis {#function-aspectaxis-22}

_Returns the axis this axis is locked to, or_ `nullptr` _when it is not locked._
```C++
Axis * QAccelPlot::Axis::aspectAxis () const
```




<hr>




### function aspectRatio {#function-aspectratio-22}

_Returns pixels per data unit on this axis divided by pixels per data unit on_ `aspectAxis` _._
```C++
qreal QAccelPlot::Axis::aspectRatio () const
```




<hr>




### function autoRescale {#function-autorescale-22}

_Returns_ `true` _when the viewport follows the data range._
```C++
bool QAccelPlot::Axis::autoRescale () const
```




<hr>




### function autoScroll {#function-autoscroll-22}

_Returns the settings for scrolling with the newest data._ 
```C++
AxisAutoScroll * QAccelPlot::Axis::autoScroll () const
```




<hr>




### function baselineColor {#function-baselinecolor-22}

_Returns the axis baseline color._ 
```C++
QColor QAccelPlot::Axis::baselineColor () const
```




<hr>




### function baselinePadding {#function-baselinepadding-22}

_Returns the padding between the plot area edge and the baseline in pixels._ 
```C++
qreal QAccelPlot::Axis::baselinePadding () const
```




<hr>




### function baselineWidth {#function-baselinewidth-22}

_Returns the axis baseline width in pixels._ 
```C++
qreal QAccelPlot::Axis::baselineWidth () const
```




<hr>




### function coordToPixel {#function-coordtopixel}

_Maps a data-space_ _value_ _to a pixel position along an axis of__length_ _pixels._
```C++
Q_INVOKABLE qreal QAccelPlot::Axis::coordToPixel (
    qreal value,
    qreal length
) const
```




<hr>




### function dataMax {#function-datamax-22}

_Returns the maximum data value of the bound series, computing it if their data changed._ 
```C++
qreal QAccelPlot::Axis::dataMax () const
```




<hr>




### function dataMin {#function-datamin-22}

_Returns the minimum data value of the bound series, computing it if their data changed._ 
```C++
qreal QAccelPlot::Axis::dataMin () const
```




<hr>




### function formatValue {#function-formatvalue}

_Formats_ _value_ _for a readout on an axis of__length_ _pixels._
```C++
Q_INVOKABLE QString QAccelPlot::Axis::formatValue (
    qreal value,
    qreal length
) const
```



Uses the tick label formatter with a precision one decimal digit finer than a pixel, so the text follows the zoom level instead of the tick spacing. Follows what the formatter decided for the current ticks, such as the unit prefix of a `UnitTickLabelFormatter` ("12.3 mm"). Returns an empty string for a nonfinite _value_. 


        

<hr>




### function hasDataRange {#function-hasdatarange}

_Returns_ `true` _if_`dataMin` _and_`dataMax` _come from a bound series with data or were set by the application, rather than being the default range._
```C++
bool QAccelPlot::Axis::hasDataRange () const
```




<hr>




### function hoverColor {#function-hovercolor-22}

_Returns the color of the axis while it is hovered._ 
```C++
QColor QAccelPlot::Axis::hoverColor () const
```




<hr>




### function hoverEnabled {#function-hoverenabled-22}

_Returns whether the axis reacts to the mouse cursor._ 
```C++
bool QAccelPlot::Axis::hoverEnabled () const
```




<hr>




### function hovered {#function-hovered-22}

_Returns_ `true` _if the mouse is currently over the axis widget._
```C++
bool QAccelPlot::Axis::hovered () const
```




<hr>




### function interactions {#function-interactions-22}

_Returns the mouse gestures that change the viewport range._ 
```C++
InteractionNS::Interactions QAccelPlot::Axis::interactions () const
```




<hr>




### function inwardTickOverlap {#function-inwardtickoverlap}

_Returns the inward tick overlap beyond_ `baselinePadding` _, used by_[_**PlotView**_](classQAccelPlot_1_1PlotView.md) _to size the plot area._
```C++
qreal QAccelPlot::Axis::inwardTickOverlap () const
```




<hr>




### function label {#function-label-22}

_Returns the axis label configuration object. Include_ `AxisLabel.hpp` _to use it._
```C++
AxisLabel * QAccelPlot::Axis::label () const
```




<hr>




### function labelOverflow {#function-labeloverflow}

_Returns extra width/height needed to accommodate edge tick labels that extend beyond the axis bounds._ 
```C++
qreal QAccelPlot::Axis::labelOverflow () const
```




<hr>




### function layoutSize {#function-layoutsize-22}

_Returns the layout thickness in pixels._ 
```C++
qreal QAccelPlot::Axis::layoutSize () const
```




<hr>




### function limits {#function-limits-22}

_Returns the range the viewport range must stay inside._ 
```C++
AxisLimits * QAccelPlot::Axis::limits () const
```




<hr>




### function logScale {#function-logscale-22}

_Returns_ `true` _when log scale is active._
```C++
bool QAccelPlot::Axis::logScale () const
```




<hr>




### function mapping {#function-mapping}

_Returns a snapshot of the current viewport mapping._ 
```C++
AxisMapping QAccelPlot::Axis::mapping () const
```




<hr>




### function orientation {#function-orientation-22}

_Returns the axis orientation._ 
```C++
Qt::Orientation QAccelPlot::Axis::orientation () const
```




<hr>




### function paint {#function-paint}

_Paints the baseline, ticks, tick labels, and axis label._ 
```C++
void QAccelPlot::Axis::paint (
    QPainter * painter
) override
```



Draws the ticks and labels computed in `updatePolish()`; with the threaded render loop this runs on the render thread. 


        

<hr>




### function pixelToCoord {#function-pixeltocoord}

_Maps a pixel_ _pos_ _along an axis of__length_ _pixels back to a data-space value._
```C++
Q_INVOKABLE qreal QAccelPlot::Axis::pixelToCoord (
    qreal pos,
    qreal length
) const
```




<hr>




### function rangePadding {#function-rangepadding-22}

_Returns the space a viewport range that follows the data leaves beyond it, as a fraction of the span._ 
```C++
qreal QAccelPlot::Axis::rangePadding () const
```




<hr>




### function rescaleToData {#function-rescaletodata}

_Fits the viewport range to the current_ `dataMin` _/_`dataMax` _range, with_`rangePadding` _._
```C++
Q_INVOKABLE void QAccelPlot::Axis::rescaleToData () 
```



Leaves room beyond a bar or rectangle that ends at `dataMin` or `dataMax` and starts at the plot edge there, because the axis cannot place its other end (infinite, or at or below 0 on a log scale): a decade on a log scale, otherwise a tenth of the data range's span. The larger of the room and the padding counts at each end, and both stop at `limits`.


A reversed axis (`viewportMin` above `viewportMax`) stays reversed. Keeps the viewport while the axis has no data range (see `hasDataRange()`), and keeps it inside `limits`. With an aspect lock, the range of this axis or of the other locked axes may be widened to keep the ratio (see `aspectAxis`). Emits `rangeChanged()` at most once on each axis. 


        

<hr>




### function setAspectAxis {#function-setaspectaxis}

_Locks this axis to the perpendicular_ _axis_ _;_`nullptr` _releases the lock._
```C++
void QAccelPlot::Axis::setAspectAxis (
    Axis * axis
) 
```




<hr>




### function setAspectRatio {#function-setaspectratio}

_Sets the aspect ratio to_ _ratio_ _; zero, negative, and non-finite values are rejected with a warning._
```C++
void QAccelPlot::Axis::setAspectRatio (
    qreal ratio
) 
```




<hr>




### function setAutoRescale {#function-setautorescale}

_Sets whether the viewport follows the data range to_ _on_ _. Enabling it rescales to the current data range, unless_`autoScroll` _is in effect._
```C++
void QAccelPlot::Axis::setAutoRescale (
    bool on
) 
```




<hr>




### function setBaselineColor {#function-setbaselinecolor}

_Sets the axis baseline color to_ _c_ _._
```C++
void QAccelPlot::Axis::setBaselineColor (
    const QColor & c
) 
```




<hr>




### function setBaselinePadding {#function-setbaselinepadding}

_Sets the padding between the plot area edge and the baseline to_ _padding_ _pixels._
```C++
void QAccelPlot::Axis::setBaselinePadding (
    qreal padding
) 
```




<hr>




### function setBaselineWidth {#function-setbaselinewidth}

_Sets the axis baseline width to_ _width_ _pixels. Negative values are clamped to zero._
```C++
void QAccelPlot::Axis::setBaselineWidth (
    qreal width
) 
```




<hr>




### function setDataMax {#function-setdatamax}

_Sets the data maximum to_ _m_ _until a bound series with data changes its records._
```C++
void QAccelPlot::Axis::setDataMax (
    qreal m
) 
```




<hr>




### function setDataMin {#function-setdatamin}

_Sets the data minimum to_ _m_ _until a bound series with data changes its records._
```C++
void QAccelPlot::Axis::setDataMin (
    qreal m
) 
```




<hr>




### function setDataRange {#function-setdatarange}

_Sets the data range to [_ _min_ _,__max_ _] until a bound series with data changes its records._
```C++
Q_INVOKABLE void QAccelPlot::Axis::setDataRange (
    qreal min,
    qreal max
) 
```



Unlike `setDataMin()` and `setDataMax()`, this never computes the range from the series. 


        

<hr>




### function setHoverColor {#function-sethovercolor}

_Sets the color of the axis while it is hovered to_ _c_ _._
```C++
void QAccelPlot::Axis::setHoverColor (
    const QColor & c
) 
```




<hr>




### function setHoverEnabled {#function-sethoverenabled}

_Sets whether the axis reacts to the mouse cursor to_ _enabled_ _. Turning it off clears_`hovered` _at once._
```C++
void QAccelPlot::Axis::setHoverEnabled (
    bool enabled
) 
```




<hr>




### function setInteractions {#function-setinteractions}

_Sets the mouse gestures that change the viewport range to_ _interactions_ _._
```C++
void QAccelPlot::Axis::setInteractions (
    InteractionNS::Interactions interactions
) 
```




<hr>




### function setLayoutSize {#function-setlayoutsize}

_Sets the layout thickness to_ _size_ _pixels. Negative values are clamped to zero._
```C++
void QAccelPlot::Axis::setLayoutSize (
    qreal size
) 
```




<hr>




### function setLogScale {#function-setlogscale}

_Sets log-scale mode to_ _on_ _._
```C++
void QAccelPlot::Axis::setLogScale (
    bool on
) 
```




<hr>




### function setOrientation {#function-setorientation}

_Sets the axis orientation to_ _o_ _._
```C++
void QAccelPlot::Axis::setOrientation (
    Qt::Orientation o
) 
```




<hr>




### function setRangePadding {#function-setrangepadding}

_Sets the space a viewport range that follows the data leaves beyond it to_ _padding_ _, a fraction of the span; negative and non-finite values are rejected with a warning._
```C++
void QAccelPlot::Axis::setRangePadding (
    qreal padding
) 
```




<hr>




### function setSide {#function-setside}

_Sets the axis side to_ _s_ _._
```C++
void QAccelPlot::Axis::setSide (
    Side s
) 
```




<hr>




### function setViewportMax {#function-setviewportmax}

_Sets the upper bound of the visible range to_ _m_ _._
```C++
void QAccelPlot::Axis::setViewportMax (
    qreal m
) 
```




<hr>




### function setViewportMin {#function-setviewportmin}

_Sets the lower bound of the visible range to_ _m_ _._
```C++
void QAccelPlot::Axis::setViewportMin (
    qreal m
) 
```




<hr>




### function setViewportRange {#function-setviewportrange}

_Sets the visible range to [_ _min_ _,__max_ _] and emits_`rangeChanged()` _once._
```C++
Q_INVOKABLE void QAccelPlot::Axis::setViewportRange (
    qreal min,
    qreal max
) 
```



Unlike `setViewportMin()` followed by `setViewportMax()`, handlers never see one bound updated without the other. The range is kept inside `limits`, and positive on a log scale, once control returns to the event loop. 


        

<hr>




### function setZoomScaleFactor {#function-setzoomscalefactor}

_Sets the zoom scale factor to_ _factor_ _, clamped to [0, 1]; NaN is ignored._
```C++
void QAccelPlot::Axis::setZoomScaleFactor (
    qreal factor
) 
```




<hr>




### function side {#function-side-22}

_Returns the axis side._ 
```C++
Side QAccelPlot::Axis::side () const
```




<hr>




### function ticker {#function-ticker-22}

_Returns the tick configuration object._ 
```C++
AxisTicker * QAccelPlot::Axis::ticker () const
```




<hr>




### function toggleLogScale {#function-togglelogscale}

_Toggles the log-scale mode on or off._ 
```C++
Q_INVOKABLE void QAccelPlot::Axis::toggleLogScale () 
```




<hr>




### function unitText {#function-unittext}

_Returns the unit text the tick label formatter chose for the latest tick computation._ 
```C++
QString QAccelPlot::Axis::unitText () const
```



Updated on the GUI thread when the axis is polished. Empty when the formatter shows no unit in the axis label. 


        

<hr>




### function viewportMax {#function-viewportmax-22}

_Returns the upper bound of the visible range._ 
```C++
qreal QAccelPlot::Axis::viewportMax () const
```




<hr>




### function viewportMin {#function-viewportmin-22}

_Returns the lower bound of the visible range._ 
```C++
qreal QAccelPlot::Axis::viewportMin () const
```




<hr>




### function zoomScaleFactor {#function-zoomscalefactor-22}

_Returns the zoom scale factor._ 
```C++
qreal QAccelPlot::Axis::zoomScaleFactor () const
```




<hr>
## Protected Functions Documentation





### function componentComplete {#function-componentcomplete}

```C++
void QAccelPlot::Axis::componentComplete () override
```




<hr>




### function hoverEnterEvent {#function-hoverenterevent}

```C++
void QAccelPlot::Axis::hoverEnterEvent (
    QHoverEvent * event
) override
```




<hr>




### function hoverLeaveEvent {#function-hoverleaveevent}

```C++
void QAccelPlot::Axis::hoverLeaveEvent (
    QHoverEvent * event
) override
```




<hr>




### function keyPressEvent {#function-keypressevent}

```C++
void QAccelPlot::Axis::keyPressEvent (
    QKeyEvent * event
) override
```




<hr>




### function mouseDoubleClickEvent {#function-mousedoubleclickevent}

```C++
void QAccelPlot::Axis::mouseDoubleClickEvent (
    QMouseEvent * event
) override
```




<hr>




### function mouseMoveEvent {#function-mousemoveevent}

```C++
void QAccelPlot::Axis::mouseMoveEvent (
    QMouseEvent * event
) override
```




<hr>




### function mousePressEvent {#function-mousepressevent}

```C++
void QAccelPlot::Axis::mousePressEvent (
    QMouseEvent * event
) override
```




<hr>




### function mouseReleaseEvent {#function-mousereleaseevent}

```C++
void QAccelPlot::Axis::mouseReleaseEvent (
    QMouseEvent * event
) override
```




<hr>




### function updatePolish {#function-updatepolish}

_Recomputes the visible tick values and formats their labels on the GUI thread, ahead of_ `paint()` _._
```C++
void QAccelPlot::Axis::updatePolish () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/Axis.hpp`

