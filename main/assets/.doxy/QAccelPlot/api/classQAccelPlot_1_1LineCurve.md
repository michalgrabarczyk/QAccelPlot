








# Class QAccelPlot::LineCurve



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**LineCurve**](classQAccelPlot_1_1LineCurve.md)



_A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ [More...](#detailed-description)

* `#include <LineCurve.hpp>`



Inherits the following classes: [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1LineCurve["QAccelPlot::LineCurve"]

  classQAccelPlot_1_1PlotSeries["QAccelPlot::PlotSeries"]
  classQAccelPlot_1_1PlotSeries --> classQAccelPlot_1_1LineCurve
  click classQAccelPlot_1_1PlotSeries "../classQAccelPlot_1_1PlotSeries/" "Open QAccelPlot::PlotSeries"

  external_base_classQAccelPlot_1_1PlotSeries_1["QQuickItem"]
  external_base_classQAccelPlot_1_1PlotSeries_1 --> classQAccelPlot_1_1PlotSeries

```














## Public Types inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
| enum  | [**LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol)  <br>_Supported default legend symbols._  |






















## Public Properties

| Type | Name |
| ---: | :--- |
| property qreal | [**antialiasingFeather**](classQAccelPlot_1_1LineCurve.md#property-antialiasingfeather-12)  <br>_Antialiasing feather width in pixels, clamped to [0, 10]. Has effect only when the inherited_ `antialiasing` _is_`true` _. Default: 1._ |
| property int | [**capacity**](classQAccelPlot_1_1LineCurve.md#property-capacity-12)  <br>_Largest number of data points kept, or 0 for no limit. Default: 0. Negative values are clamped to 0._  |
| property QColor | [**color**](classQAccelPlot_1_1LineCurve.md#property-color-12)  <br>_Base line color. Default:_ `Colors.dark.seriesPrimary` _._ |
| property [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**enterTransition**](classQAccelPlot_1_1LineCurve.md#property-entertransition-12)  <br>_Transition of the points a data change adds, or_ `nullptr` _to show them at once._ |
| property [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**exitTransition**](classQAccelPlot_1_1LineCurve.md#property-exittransition-12)  <br>_Transition of the points a data change removes, or_ `nullptr` _to remove them at once._ |
| property [**LineCurveGaps**](classQAccelPlot_1_1LineCurveGaps.md) \* | [**gaps**](classQAccelPlot_1_1LineCurve.md#property-gaps-12)  <br>_Grouped gap-rendering settings, e.g._ `gaps.nanMode` _._ |
| property QColor | [**hoverColor**](classQAccelPlot_1_1LineCurve.md#property-hovercolor-12)  <br>_Color of the line and markers while the curve is hovered. Unset by default: no highlight._  |
| property qreal | [**hoverRadius**](classQAccelPlot_1_1LineCurve.md#property-hoverradius-12)  <br>_Pick distance in pixels beyond the drawn line and markers, clamped to at least 0; 0 picks only the drawn line and markers. Default: 6._  |
| property [**LineStyle**](classQAccelPlot_1_1LineStyle.md) \* | [**lineStyle**](classQAccelPlot_1_1LineCurve.md#property-linestyle-12)  <br>_Line style (_ [_**SolidLine**_](classQAccelPlot_1_1SolidLine.md) _,_[_**DashLine**_](classQAccelPlot_1_1DashLine.md) _, or_[_**NoLine**_](classQAccelPlot_1_1NoLine.md) _). Default:_[_**SolidLine**_](classQAccelPlot_1_1SolidLine.md) _._ |
| property qreal | [**lineWidth**](classQAccelPlot_1_1LineCurve.md#property-linewidth-12)  <br>_Line stroke width in pixels, clamped to at least 0. Default: 1._  |
| property [**SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md) \* | [**marker**](classQAccelPlot_1_1LineCurve.md#property-marker-12)  <br>_Grouped marker settings, e.g._ `marker.shape` _and_`marker.size` _._ |
| property [**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) | [**stepMode**](classQAccelPlot_1_1LineCurve.md#property-stepmode-12)  <br>_How the line joins consecutive data points. Default:_ `StepMode.None` _._ |
| property [**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* | [**updateTransition**](classQAccelPlot_1_1LineCurve.md#property-updatetransition-12)  <br>_Transition of the points a data change keeps, or_ `nullptr` _to move them at once._ |


## Public Properties inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
| property bool | [**animating**](classQAccelPlot_1_1PlotSeries.md#property-animating-12)  <br>_Read-only:_ `true` _while a transition animates the series' data._ |
| property int | [**count**](classQAccelPlot_1_1PlotSeries.md#property-count-12)  <br>_Read-only: number of records stored, including invalid ones._  |
| property quint64 | [**dataRevision**](classQAccelPlot_1_1PlotSeries.md#property-datarevision-12)  <br>_Revision incremented by every accepted change of the series' records._  |
| property QQmlListProperty&lt; [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) &gt; | [**effects**](classQAccelPlot_1_1PlotSeries.md#property-effects-12)  <br>_Visual effects drawn with the series, such as_ `GradientFill` _or_`Glow` _._ |
| property bool | [**hoverEnabled**](classQAccelPlot_1_1PlotSeries.md#property-hoverenabled-12)  <br>_Whether the series reacts to the mouse cursor. Default:_ `true` _._ |
| property bool | [**hovered**](classQAccelPlot_1_1PlotSeries.md#property-hovered-12)  <br>_Read-only:_ `true` _while the mouse cursor is over the series._ |
| property SeriesInspection \* | [**inspection**](classQAccelPlot_1_1PlotSeries.md#property-inspection-12)  <br>_Read-only constant: data queries for this series._  |
| property [**LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol) | [**legendSymbol**](classQAccelPlot_1_1PlotSeries.md#property-legendsymbol-12)  <br>_Symbol style requested from the default legend._  |
| property QString | [**name**](classQAccelPlot_1_1PlotSeries.md#property-name-12)  <br>_Identifying name used by the default legend._  |
| property QRectF | [**plotRect**](classQAccelPlot_1_1PlotSeries.md#property-plotrect-12)  <br>_Plot area in parent-item coordinates, assigned by_ `PlotView` _._ |
| property Axis \* | [**xAxis**](classQAccelPlot_1_1PlotSeries.md#property-xaxis-12)  <br>_Horizontal axis used for data-to-pixel coordinate mapping. Default: the_ `xAxis` _of the plot._ |
| property Axis \* | [**yAxis**](classQAccelPlot_1_1PlotSeries.md#property-yaxis-12)  <br>_Vertical axis used for data-to-pixel coordinate mapping. Default: the_ `yAxis` _of the plot._ |






## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**antialiasingFeatherChanged**](classQAccelPlot_1_1LineCurve.md#signal-antialiasingfeatherchanged)  <br>_Emitted when the antialiasingFeather property changes._  |
| signal void | [**capacityChanged**](classQAccelPlot_1_1LineCurve.md#signal-capacitychanged)  <br>_Emitted when the capacity property changes._  |
| signal void | [**colorChanged**](classQAccelPlot_1_1LineCurve.md#signal-colorchanged)  <br>_Emitted when the color property changes._  |
| signal void | [**enterTransitionChanged**](classQAccelPlot_1_1LineCurve.md#signal-entertransitionchanged)  <br>_Emitted when the enterTransition property changes._  |
| signal void | [**exitTransitionChanged**](classQAccelPlot_1_1LineCurve.md#signal-exittransitionchanged)  <br>_Emitted when the exitTransition property changes._  |
| signal void | [**hoverColorChanged**](classQAccelPlot_1_1LineCurve.md#signal-hovercolorchanged)  <br>_Emitted when the hoverColor property changes._  |
| signal void | [**hoverRadiusChanged**](classQAccelPlot_1_1LineCurve.md#signal-hoverradiuschanged)  <br>_Emitted when the hoverRadius property changes._  |
| signal void | [**lineStyleChanged**](classQAccelPlot_1_1LineCurve.md#signal-linestylechanged)  <br>_Emitted when the lineStyle property changes._  |
| signal void | [**lineWidthChanged**](classQAccelPlot_1_1LineCurve.md#signal-linewidthchanged)  <br>_Emitted when the lineWidth property changes._  |
| signal void | [**stepModeChanged**](classQAccelPlot_1_1LineCurve.md#signal-stepmodechanged)  <br>_Emitted when the stepMode property changes._  |
| signal void | [**updateTransitionChanged**](classQAccelPlot_1_1LineCurve.md#signal-updatetransitionchanged)  <br>_Emitted when the updateTransition property changes._  |


## Public Signals inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
| signal void | [**animatingChanged**](classQAccelPlot_1_1PlotSeries.md#signal-animatingchanged)  <br>_Emitted when the animating property changes._  |
| signal void | [**countChanged**](classQAccelPlot_1_1PlotSeries.md#signal-countchanged)  <br>_Emitted when the number of records changes._  |
| signal void | [**dataRevisionChanged**](classQAccelPlot_1_1PlotSeries.md#signal-datarevisionchanged)  <br>_Emitted when the dataRevision property changes._  |
| signal void | [**hoverEnabledChanged**](classQAccelPlot_1_1PlotSeries.md#signal-hoverenabledchanged)  <br>_Emitted when the hoverEnabled property changes._  |
| signal void | [**hoveredChanged**](classQAccelPlot_1_1PlotSeries.md#signal-hoveredchanged)  <br>_Emitted when the hovered property changes._  |
| signal void | [**legendEntryChanged**](classQAccelPlot_1_1PlotSeries.md#signal-legendentrychanged)  <br>_Emitted when the result of_ `legendEntry()` _or_`legendEntries()` _changes._ |
| signal void | [**legendSymbolChanged**](classQAccelPlot_1_1PlotSeries.md#signal-legendsymbolchanged)  <br> |
| signal void | [**nameChanged**](classQAccelPlot_1_1PlotSeries.md#signal-namechanged)  <br> |
| signal void | [**plotRectChanged**](classQAccelPlot_1_1PlotSeries.md#signal-plotrectchanged)  <br> |
| signal void | [**xAxisChanged**](classQAccelPlot_1_1PlotSeries.md#signal-xaxischanged)  <br> |
| signal void | [**yAxisChanged**](classQAccelPlot_1_1PlotSeries.md#signal-yaxischanged)  <br> |






## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**LineCurve**](#function-linecurve) (QQuickItem \* parent=nullptr) <br>_Constructs a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _with the given__parent_ _._ |
|  qreal | [**antialiasingFeather**](#function-antialiasingfeather-22) () const<br>_Returns the antialiasing feather width in pixels._  |
|  Q\_INVOKABLE void | [**appendData**](#function-appenddata-12) (qreal x, qreal y) <br>_Appends a single data point (_ _x_ _,__y_ _) to the curve. Triggers a redraw._ |
|  void | [**appendData**](#function-appenddata-22) (const std::vector&lt; double &gt; & data, int count) <br>_Appends_ _count_ _data points of interleaved XY doubles,_`[x0, y0, x1, y1, ...]` _._ |
|  void | [**appendDataF**](#function-appenddataf) (const std::vector&lt; float &gt; & data, int count) <br>_Appends_ _count_ _data points of interleaved XY floats, like_`appendData()` _. A curve that stores doubles keeps doubles._ |
|  int | [**capacity**](#function-capacity-22) () const<br>_Returns the largest number of data points kept, or 0 for no limit._  |
| virtual Q\_INVOKABLE void | [**clearData**](#function-cleardata) () override<br>_Removes all data points from the curve._  |
|  QColor | [**color**](#function-color-22) () const<br>_Returns the base line color._  |
|  [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**enterTransition**](#function-entertransition-22) () const<br>_Returns the transition of added points, or_ `nullptr` _._ |
|  [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**exitTransition**](#function-exittransition-22) () const<br>_Returns the transition of removed points, or_ `nullptr` _._ |
|  [**LineCurveGaps**](classQAccelPlot_1_1LineCurveGaps.md) \* | [**gaps**](#function-gaps-22) () const<br>_Returns the grouped gap-rendering settings. The object is owned by the curve._  |
|  QColor | [**hoverColor**](#function-hovercolor-22) () const<br>_Returns the color of the hovered line and markers, or an invalid color while unset._  |
|  qreal | [**hoverRadius**](#function-hoverradius-22) () const<br>_Returns the hover pick distance beyond the drawn line and markers, in pixels._  |
| virtual std::optional&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntry**](#function-legendentry) () override const<br>_Returns the legend entry: the symbol, color, line, and marker of the curve._  |
|  [**LineStyle**](classQAccelPlot_1_1LineStyle.md) \* | [**lineStyle**](#function-linestyle-22) () const<br>_Returns the active line style._  |
|  qreal | [**lineWidth**](#function-linewidth-22) () const<br>_Returns the line stroke width._  |
|  [**SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md) \* | [**marker**](#function-marker-22) () const<br>_Returns the grouped marker settings. The object is owned by the curve._  |
|  void | [**postAppendData**](#function-postappenddata) (std::vector&lt; double &gt; && data, int count) <br>_Queues a moved double buffer for_ `appendData()` _on the curve's thread. Thread-safe._ |
|  void | [**postAppendDataF**](#function-postappenddataf) (std::vector&lt; float &gt; && data, int count) <br>_Queues a moved float buffer for_ `appendDataF()` _on the curve's thread. Thread-safe._ |
|  void | [**postData**](#function-postdata) (std::vector&lt; double &gt; && data, int count) <br>_Queues a moved double buffer for assignment on the series' thread._  |
|  void | [**postDataF**](#function-postdataf) (std::vector&lt; float &gt; && data, int count) <br>_Queues a moved float buffer for assignment on the series' thread._  |
|  Q\_INVOKABLE void | [**replaceData**](#function-replacedata) (int index, qreal x, qreal y) <br>_Replaces data point_ _index_ _with (__x_ _,__y_ _). Triggers a redraw._ |
|  void | [**resetHoverColor**](#function-resethovercolor) () <br>_Unsets the color of the hovered line and markers, so no highlight is drawn._  |
|  void | [**setAntialiasingFeather**](#function-setantialiasingfeather) (qreal feather) <br>_Sets the antialiasing feather width to_ _feather_ _pixels, clamped to [0, 10]; NaN is ignored._ |
|  void | [**setCapacity**](#function-setcapacity) (int capacity) <br>_Limits the curve to its newest_ _capacity_ _data points, dropping the others at once; 0 or less removes the limit._ |
|  void | [**setColor**](#function-setcolor) (const QColor & c) <br>_Sets the line color to_ _c_ _._ |
|  Q\_INVOKABLE void | [**setData**](#function-setdata-19) (const QJSValue & points) <br>_Replaces the curve data with a list from QML._  |
|  Q\_INVOKABLE void | [**setData**](#function-setdata-29) (const QJSValue & xs, const QJSValue & ys) <br>_Replaces the curve data with separate lists of X and Y coordinates from QML, read like_ `setData(points)` _._ |
|  void | [**setData**](#function-setdata-39) (const QList&lt; QPointF &gt; & data) <br>_Replaces the curve data with_ _data_ _(a list of QPointF values)._ |
|  void | [**setData**](#function-setdata-49) (std::initializer\_list&lt; QPointF &gt; data) <br>_Replaces the curve data with_ _data_ _, such as_`{{x0, y0}, {x1, y1}}` _._ |
|  void | [**setData**](#function-setdata-59) (const std::vector&lt; double &gt; & xs, const std::vector&lt; double &gt; & ys) <br>_Sets data from separate X and Y vectors. If sizes don't match, the shorter length is used._  |
|  void | [**setData**](#function-setdata-69) (const double \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved double array._ |
|  void | [**setData**](#function-setdata-79) (std::vector&lt; double &gt; && data, int count) <br>_Replaces the series data by moving an interleaved double buffer._  |
|  void | [**setData**](#function-setdata-89) (const double \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setData**](#function-setdata-99) (std::vector&lt; double &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](#function-setdataf-14) (const float \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved float array._ |
|  void | [**setDataF**](#function-setdataf-24) (std::vector&lt; float &gt; && data, int count) <br>_Replaces the series data by moving an interleaved float buffer._  |
|  void | [**setDataF**](#function-setdataf-34) (const float \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](#function-setdataf-44) (std::vector&lt; float &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setEnterTransition**](#function-setentertransition) ([**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* transition) <br>_Sets the transition of added points to_ _transition_ _._ |
|  void | [**setExitTransition**](#function-setexittransition) ([**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* transition) <br>_Sets the transition of removed points to_ _transition_ _._ |
|  void | [**setHoverColor**](#function-sethovercolor) (const QColor & color) <br>_Sets the color of the hovered line and markers to_ _color_ _. An invalid color removes the highlight._ |
|  void | [**setHoverRadius**](#function-sethoverradius) (qreal radius) <br>_Sets the hover pick distance beyond the drawn line and markers to_ _radius_ _pixels. Negative values are clamped to 0._ |
|  void | [**setLineStyle**](#function-setlinestyle) ([**LineStyle**](classQAccelPlot_1_1LineStyle.md) \* style) <br>_Sets the line style to_ _style_ _._ |
|  void | [**setLineWidth**](#function-setlinewidth) (qreal width) <br>_Sets the line stroke width to_ _width_ _pixels. Negative values are clamped to 0._ |
|  void | [**setStepMode**](#function-setstepmode) ([**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) mode) <br>_Sets how the line joins consecutive data points to_ _mode_ _._ |
|  void | [**setUpdateTransition**](#function-setupdatetransition) ([**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* transition) <br>_Sets the transition of kept points to_ _transition_ _._ |
|  [**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) | [**stepMode**](#function-stepmode-22) () const<br>_Returns how the line joins consecutive data points._  |
|  [**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* | [**updateTransition**](#function-updatetransition-22) () const<br>_Returns the transition of kept points, or_ `nullptr` _._ |
|   | [**~LineCurve**](#function-linecurve) () override<br>_Destroys the curve, ending its animation on the assigned transition._  |


## Public Functions inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
|   | [**PlotSeries**](classQAccelPlot_1_1PlotSeries.md#function-plotseries-12) (QQuickItem \* parent=nullptr) <br> |
|  bool | [**animating**](classQAccelPlot_1_1PlotSeries.md#function-animating-22) () const<br>_Returns whether a transition animates the series' data._  |
| virtual void | [**clearData**](classQAccelPlot_1_1PlotSeries.md#function-cleardata) () <br>_Removes all data points from the series._  |
| virtual int | [**count**](classQAccelPlot_1_1PlotSeries.md#function-count-22) () const<br>_Returns the number of records stored. The default is the number of stored data points._  |
|  quint64 | [**dataRevision**](classQAccelPlot_1_1PlotSeries.md#function-datarevision-22) () const<br>_Returns the current data revision._  |
|  QQmlListProperty&lt; [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) &gt; | [**effects**](classQAccelPlot_1_1PlotSeries.md#function-effects-22) () <br>_Returns the QML list property of the effects._  |
|  bool | [**hoverEnabled**](classQAccelPlot_1_1PlotSeries.md#function-hoverenabled-22) () const<br>_Returns whether the series reacts to the mouse cursor._  |
|  bool | [**hovered**](classQAccelPlot_1_1PlotSeries.md#function-hovered-22) () const<br>_Returns whether the mouse cursor is over the series._  |
|  SeriesInspection \* | [**inspection**](classQAccelPlot_1_1PlotSeries.md#function-inspection-22) () const<br>_Returns the data queries for this series; created on first use and owned by the series._  |
| virtual QList&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntries**](classQAccelPlot_1_1PlotSeries.md#function-legendentries) () const<br>_Returns the legend rows of the series. Default: the_ `legendEntry()` _, if any._ |
| virtual std::optional&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntry**](classQAccelPlot_1_1PlotSeries.md#function-legendentry) () const<br>_Returns how a legend draws the series, or_ `std::nullopt` _for no legend entry. Default: no entry._ |
|  [**LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol) | [**legendSymbol**](classQAccelPlot_1_1PlotSeries.md#function-legendsymbol-22) () const<br> |
|  QString | [**name**](classQAccelPlot_1_1PlotSeries.md#function-name-22) () const<br> |
|  QRectF | [**plotRect**](classQAccelPlot_1_1PlotSeries.md#function-plotrect-22) () const<br> |
|  void | [**postData**](classQAccelPlot_1_1PlotSeries.md#function-postdata) (std::vector&lt; double &gt; && data, int count) <br>_Queues a moved double buffer for assignment on the series' thread._  |
|  void | [**postDataF**](classQAccelPlot_1_1PlotSeries.md#function-postdataf) (std::vector&lt; float &gt; && data, int count) <br>_Queues a moved float buffer for assignment on the series' thread._  |
|  void | [**resetXAxis**](classQAccelPlot_1_1PlotSeries.md#function-resetxaxis) () <br>_Restores the default horizontal axis, the_ `xAxis` _of the plot._ |
|  void | [**resetYAxis**](classQAccelPlot_1_1PlotSeries.md#function-resetyaxis) () <br>_Restores the default vertical axis, the_ `yAxis` _of the plot._ |
|  void | [**setData**](classQAccelPlot_1_1PlotSeries.md#function-setdata-14) (const double \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved double array._ |
|  void | [**setData**](classQAccelPlot_1_1PlotSeries.md#function-setdata-24) (std::vector&lt; double &gt; && data, int count) <br>_Replaces the series data by moving an interleaved double buffer._  |
|  void | [**setData**](classQAccelPlot_1_1PlotSeries.md#function-setdata-34) (const double \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setData**](classQAccelPlot_1_1PlotSeries.md#function-setdata-44) (std::vector&lt; double &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](classQAccelPlot_1_1PlotSeries.md#function-setdataf-14) (const float \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved float array._ |
|  void | [**setDataF**](classQAccelPlot_1_1PlotSeries.md#function-setdataf-24) (std::vector&lt; float &gt; && data, int count) <br>_Replaces the series data by moving an interleaved float buffer._  |
|  void | [**setDataF**](classQAccelPlot_1_1PlotSeries.md#function-setdataf-34) (const float \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](classQAccelPlot_1_1PlotSeries.md#function-setdataf-44) (std::vector&lt; float &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setHoverEnabled**](classQAccelPlot_1_1PlotSeries.md#function-sethoverenabled) (bool enabled) <br>_Sets whether the series reacts to the mouse cursor to_ _enabled_ _._ |
|  void | [**setLegendSymbol**](classQAccelPlot_1_1PlotSeries.md#function-setlegendsymbol) ([**LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol) symbol) <br> |
|  void | [**setName**](classQAccelPlot_1_1PlotSeries.md#function-setname) (const QString & name) <br> |
|  void | [**setPlotRect**](classQAccelPlot_1_1PlotSeries.md#function-setplotrect) (const QRectF & rect) <br>_Updates the series geometry to exactly cover_ _rect_ _._ |
|  void | [**setXAxis**](classQAccelPlot_1_1PlotSeries.md#function-setxaxis) (Axis \* axis) <br>_Sets the horizontal axis; null leaves the series without one instead of restoring the default._  |
|  void | [**setYAxis**](classQAccelPlot_1_1PlotSeries.md#function-setyaxis) (Axis \* axis) <br>_Sets the vertical axis; null leaves the series without one instead of restoring the default._  |
|  Axis \* | [**xAxis**](classQAccelPlot_1_1PlotSeries.md#function-xaxis-22) () const<br>_Returns the horizontal axis in effect, or null for none._  |
|  std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; | [**xDataRange**](classQAccelPlot_1_1PlotSeries.md#function-xdatarange) () const<br>_Returns the range this series reports to its horizontal axis, or_ `std::nullopt` _when it has none._ |
|  Axis \* | [**yAxis**](classQAccelPlot_1_1PlotSeries.md#function-yaxis-22) () const<br>_Returns the vertical axis in effect, or null for none._  |
|  std::optional&lt; [**Range**](structQAccelPlot_1_1Range.md) &gt; | [**yDataRange**](classQAccelPlot_1_1PlotSeries.md#function-ydatarange) () const<br>_Returns the range this series reports to its vertical axis, or_ `std::nullopt` _when it has none._ |
|   | [**~PlotSeries**](classQAccelPlot_1_1PlotSeries.md#function-plotseries) () override<br> |








## Protected Types inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
| enum  | [**CapacityOverflow**](classQAccelPlot_1_1PlotSeries.md#enum-capacityoverflow)  <br>_What a series draws when its records outgrow its GPU capacity._  |
| enum  | [**DataChange**](classQAccelPlot_1_1PlotSeries.md#enum-datachange)  <br>_How the records changed in a data update._  |








## Protected Attributes inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
|  bool | [**overRenderCapacity\_**](classQAccelPlot_1_1PlotSeries.md#variable-overrendercapacity_)   = `{false}`<br>_Whether the record count of the last_ `updateRenderCapacity()` _exceeded_`renderCapacity_` _._ |
|  int | [**renderCapacity\_**](classQAccelPlot_1_1PlotSeries.md#variable-rendercapacity_)   = `{std::numeric\_limits&lt;int&gt;::max()}`<br>_Records the GPU buffers hold, as of the last_ `updateRenderCapacity()` _; the largest_`int` _before the first._ |






























## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual void | [**applyDataPoints**](#function-applydatapoints) ([**DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) && input) override<br>_Applies new points, animating to them when a transition is enabled._  |
|  bool | [**contains**](#function-contains) (const QPointF & point) override const<br>_Returns_ `true` _if__point_ _lies within the curve's hit-test region._ |
| virtual void | [**onAxisScaleChanged**](#function-onaxisscalechanged) () override<br>_Refreshes cached geometry when a bound axis changes between linear and log scale._  |
| virtual void | [**onDataPointsChanged**](#function-ondatapointschanged) (const [**DataUpdate**](structQAccelPlot_1_1PlotSeries_1_1DataUpdate.md) & dataUpdate) override<br>_Refreshes the vertex cache and the hit-test chunks after the points changed._  |
| virtual bool | [**supportsEffect**](#function-supportseffect) (const [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) & effect) override const<br>_Returns_ `true` _for_`GradientFill` _,_`GradientStroke` _,_`Glow` _, and_`FadeTrail` _._ |


## Protected Functions inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
|   | [**PlotSeries**](classQAccelPlot_1_1PlotSeries.md#function-plotseries-22) ([**DataPointStore::Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) layout, [**DataPointWording**](structQAccelPlot_1_1PlotSeries_1_1DataPointWording.md) wording, QQuickItem \* parent) <br>_Creates a series whose data points have_ _layout_ _;__wording_ _names them in warnings._ |
|  void | [**appendDataPoint**](classQAccelPlot_1_1PlotSeries.md#function-appenddatapoint) (const double \* coordinates) <br>_Appends one double data point and widens the data ranges by its_ `dataPointRanges()` _._ |
|  void | [**appendDataPoints**](classQAccelPlot_1_1PlotSeries.md#function-appenddatapoints) (const double \* coordinates, int count) <br>_Appends_ _count_ _interleaved double data points in one change, like_`appendDataPoint()` _._ |
|  void | [**appendDataPointsF**](classQAccelPlot_1_1PlotSeries.md#function-appenddatapointsf) (const float \* coordinates, int count) <br>_Appends_ _count_ _interleaved float data points in one change. Stored doubles stay doubles._ |
| virtual void | [**applyDataPoints**](classQAccelPlot_1_1PlotSeries.md#function-applydatapoints) ([**DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) && input) <br>_Applies data points passed to_ `setData()` _or_`setDataF()` _._ |
|  void | [**classBegin**](classQAccelPlot_1_1PlotSeries.md#function-classbegin) () override<br>_Holds back the warnings about ignored effects while the component loads._  |
|  void | [**componentComplete**](classQAccelPlot_1_1PlotSeries.md#function-componentcomplete) () override<br>_Applies the default axes and reports ignored effects once the component is complete._  |
| virtual [**DataRanges**](structQAccelPlot_1_1PlotSeries_1_1DataRanges.md) | [**computeDataRanges**](classQAccelPlot_1_1PlotSeries.md#function-computedataranges) () const<br>_Scans the records for their ranges. The default implementation scans the data points._  |
| virtual [**DataPointStore::Ranges**](classQAccelPlot_1_1DataPointStore.md#typedef-ranges) | [**dataPointRanges**](classQAccelPlot_1_1PlotSeries.md#function-datapointranges) (int first, int last) const<br>_Returns the ranges stored data points [_ _first_ _,__last_ _) add to the data ranges._ |
| virtual int | [**dataPointValueCount**](classQAccelPlot_1_1PlotSeries.md#function-datapointvaluecount) () const<br>_Returns the number of values per data point that_ `setData()` _and_`setDataF()` _take._ |
|  [**DataPointStore**](classQAccelPlot_1_1DataPointStore.md) & | [**dataPoints**](classQAccelPlot_1_1PlotSeries.md#function-datapoints-12) () <br>_Returns the data points of the series._  |
|  const [**DataPointStore**](classQAccelPlot_1_1DataPointStore.md) & | [**dataPoints**](classQAccelPlot_1_1PlotSeries.md#function-datapoints-22) () const<br>_Returns the data points of the series._  |
|  void | [**discardDataBounds**](classQAccelPlot_1_1PlotSeries.md#function-discarddatabounds) () <br>_Discards the_ `DataBounds` _of the data update in progress, so that its records are scanned._ |
|  const [**Internal::SeriesEffectList**](classQAccelPlot_1_1Internal_1_1SeriesEffectList.md) & | [**effectList**](classQAccelPlot_1_1PlotSeries.md#function-effectlist) () const<br>_Returns the effects of the series._  |
|  bool | [**event**](classQAccelPlot_1_1PlotSeries.md#function-event) (QEvent \* event) override<br>_Withholds hover events from a series beneath another series under the cursor._  |
|  void | [**extendXDataRange**](classQAccelPlot_1_1PlotSeries.md#function-extendxdatarange) (qreal x) <br>_Widens the X range to include_ _x_ _and notifies the bound axes._ |
|  void | [**extendYDataRange**](classQAccelPlot_1_1PlotSeries.md#function-extendydatarange) (qreal y) <br>_Widens the Y range to include_ _y_ _. A non-finite__y_ _leaves the range unchanged._ |
| virtual [**Internal::FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) | [**fitRoom**](classQAccelPlot_1_1PlotSeries.md#function-fitroom) (Qt::Orientation dimension) const<br>_Returns the ends of the data range along_ _dimension_ _that a fit leaves room beyond._ |
| virtual bool | [**inspectionAvailable**](classQAccelPlot_1_1PlotSeries.md#function-inspectionavailable) () const<br>_Returns false while the records are ambiguous, such as during a data transition. Default: true._  |
|  void | [**inspectionDataChanged**](classQAccelPlot_1_1PlotSeries.md#function-inspectiondatachanged) ([**DataChange**](classQAccelPlot_1_1PlotSeries.md#enum-datachange) change=DataChange::Replaced, int index=-1, int droppedCount=0) <br>_Advances the data revision and refreshes the data queries. Call after every accepted record change._  |
| virtual [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**inspectionDataPointAt**](classQAccelPlot_1_1PlotSeries.md#function-inspectiondatapointat) (const QPointF & position) const<br>_Returns the record drawn at the series-local_ _position_ _as a data point. Default: unsupported._ |
| virtual [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**inspectionRecord**](classQAccelPlot_1_1PlotSeries.md#function-inspectionrecord) (int index) const<br>_Returns the native record at_ _index_ _for series that are not plain XY series. Default: unsupported._ |
| virtual [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**inspectionRecordAt**](classQAccelPlot_1_1PlotSeries.md#function-inspectionrecordat) (const QPointF & position) const<br>_Returns the native record drawn at the series-local_ _position_ _. Default: unsupported._ |
| virtual [**Internal::InspectionSource**](structQAccelPlot_1_1Internal_1_1InspectionSource.md) | [**inspectionSource**](classQAccelPlot_1_1PlotSeries.md#function-inspectionsource) () const<br>_Returns a view of the XY records that data point queries search. The default has none._  |
|  void | [**invalidateDataRanges**](classQAccelPlot_1_1PlotSeries.md#function-invalidatedataranges) () <br>_Discards the cached ranges and notifies the bound axes._  |
|  void | [**invalidateInspection**](classQAccelPlot_1_1PlotSeries.md#function-invalidateinspection) () <br>_Refreshes the data queries after record validity changed without a data change, such as an axis scale switch._  |
|  void | [**itemChange**](classQAccelPlot_1_1PlotSeries.md#function-itemchange) (ItemChange change, const ItemChangeData & value) override<br>_Follows the window, whose frames refresh the effects._  |
|  bool | [**logScaleX**](classQAccelPlot_1_1PlotSeries.md#function-logscalex) () const<br>_Returns whether the horizontal axis is logarithmic; false without an axis._  |
|  bool | [**logScaleY**](classQAccelPlot_1_1PlotSeries.md#function-logscaley) () const<br>_Returns whether the vertical axis is logarithmic; false without an axis._  |
|  void | [**notifyDataPointsReplaced**](classQAccelPlot_1_1PlotSeries.md#function-notifydatapointsreplaced) (int previousCount) <br>_Finishes replacing all data points, after a series stored the new ones._  |
| virtual void | [**onAxisRangeChanged**](classQAccelPlot_1_1PlotSeries.md#function-onaxisrangechanged) () <br>_Called when the viewport of a bound axis changes. The default implementation schedules a repaint._  |
| virtual void | [**onAxisScaleChanged**](classQAccelPlot_1_1PlotSeries.md#function-onaxisscalechanged) () <br>_Called when a bound axis switches between linear and logarithmic scale, or a different axis is bound._  |
| virtual void | [**onDataPointsChanged**](classQAccelPlot_1_1PlotSeries.md#function-ondatapointschanged) (const [**DataUpdate**](structQAccelPlot_1_1PlotSeries_1_1DataUpdate.md) & dataUpdate) <br>_Called after the data ranges reflect a change of the data points, before the data queries are refreshed. The default does nothing._  |
| virtual bool | [**positionInspectionSupported**](classQAccelPlot_1_1PlotSeries.md#function-positioninspectionsupported) () const<br>_Returns whether_ `inspectionDataPointAt()` _matches records drawn as areas, such as heatmap cells. Default: false._ |
| virtual bool | [**recordInspectionSupported**](classQAccelPlot_1_1PlotSeries.md#function-recordinspectionsupported) () const<br>_Returns whether_ `inspectionRecord()` _and_`inspectionRecordAt()` _answer for this series. Default: false._ |
|  void | [**replaceDataPoint**](classQAccelPlot_1_1PlotSeries.md#function-replacedatapoint) (int index, const double \* coordinates) <br>_Replaces stored data point_ _index_ _with the double__coordinates_ _._ |
|  QRectF | [**resolvePlotRect**](classQAccelPlot_1_1PlotSeries.md#function-resolveplotrect) () const<br>_Returns the plot area to render into:_ `plotRect` _when set, otherwise the item's current size._ |
|  void | [**setAnimating**](classQAccelPlot_1_1PlotSeries.md#function-setanimating) (bool animating) <br>_Sets the animating property to_ _animating_ _. Called when the series'_`TransitionRunner` _becomes active or idle._ |
|  void | [**setHovered**](classQAccelPlot_1_1PlotSeries.md#function-sethovered) (bool hovered) <br>_Sets the hovered property to_ _hovered_ _. Called by the hover handling of a series._ |
|  void | [**storeDataPoints**](classQAccelPlot_1_1PlotSeries.md#function-storedatapoints) ([**DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) && input) <br>_Stores_ _input_ _as the data points and finishes the change._ |
|  void | [**supportHover**](classQAccelPlot_1_1PlotSeries.md#function-supporthover) () <br>_Makes the series accept hover events while_ `hoverEnabled` _is_`true` _._ |
| virtual bool | [**supportsEffect**](classQAccelPlot_1_1PlotSeries.md#function-supportseffect) (const [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) & effect) const<br>_Returns whether the series draws_ _effect_ _. The default draws none._ |
| virtual bool | [**updateDataRangeInputs**](classQAccelPlot_1_1PlotSeries.md#function-updatedatarangeinputs) (const [**DataUpdate**](structQAccelPlot_1_1PlotSeries_1_1DataUpdate.md) & dataUpdate) <br>_Updates what_ `computeDataRanges()` _and_`dataPointRanges()` _read after the data points changed._ |
|  void | [**updatePolish**](classQAccelPlot_1_1PlotSeries.md#function-updatepolish) () override<br>_Warns when the series has data but no axis to draw it against._  |
|  void | [**updateRenderCapacity**](classQAccelPlot_1_1PlotSeries.md#function-updaterendercapacity) (int capacity, int recordCount, [**CapacityOverflow**](classQAccelPlot_1_1PlotSeries.md#enum-capacityoverflow) overflow=CapacityOverflow::DropsExcess) <br>_Stores_ _capacity_ _, the number of records the GPU buffers hold, and warns when__recordCount_ _newly exceeds it._ |
|  bool | [**validateDataPointIndex**](classQAccelPlot_1_1PlotSeries.md#function-validatedatapointindex) (int index) const<br>_Returns whether_ _index_ _is the index of a stored data point; warns otherwise._ |
|  bool | [**validateDataSize**](classQAccelPlot_1_1PlotSeries.md#function-validatedatasize) (std::size\_t valueCount, int count, bool floatData, int valuesPerDataPoint=0) const<br>_Returns whether_ _valueCount_ _values hold__count_ _data points; warns otherwise._ |
|  bool | [**validateRawDataArguments**](classQAccelPlot_1_1PlotSeries.md#function-validaterawdataarguments) (const void \* data, int count) const<br>_Returns whether_ _data_ _and__count_ _are valid arguments for copying data points; warns otherwise._ |






## Detailed Description


The `setData()` overloads retain double-precision coordinates, including large timestamp values. Methods whose names end in `F` store interleaved float XY pairs `[x0, y0, x1, y1, …]`. For maximum throughput prefer `setDataF(std::vector<float>&&, int)` or `postDataF(std::vector<float>&&, int)`, which move an already-interleaved float buffer with zero allocation and no type conversion. `postData(std::vector<double>&&, int)` hands off a double-precision buffer from a worker thread instead. The curve is rendered on the Qt Scene Graph render thread using GPU-side data textures, making it suitable for real-time plots with millions of points.




**
**

Markers are configured through the `marker` grouped property, for example `marker.shape: QAccelPlot.MarkerShape.Circle`. No markers are drawn by default.




**
**

Visual effects (gradient stroke, gradient fill) are attached via the `effects` list property.




**
**

`enterTransition` animates added points, `updateTransition` kept points, and `exitTransition` removed points, matched by index. Several curves can share one transition. Replacing or clearing a transition, cancelling it, or appending data during an animation skips to the new data.




**
**

`stepMode` draws the line as steps, for example `stepMode : QAccelPlot.StepMode.After`. The gradient fill, dash pattern, and hover follow the steps, markers stay on the data points, and interpolated inspection reads the value a step holds. The line follows the data points in order and is not sorted by X.




**
**

A data point is invalid when its X or Y coordinate is NaN or ±Inf, or is not strictly positive on a log-scale axis. Invalid data points are never drawn as markers, never hit-tested, and are excluded from auto-ranging coordinate by coordinate (a finite X with an invalid Y still extends the X range). How the line and gradient fill treat them is controlled by the `gaps` grouped property: `gaps.nanMode` `Break` (default) leaves a gap, `Connect` joins the neighboring valid data points. Insert `NaN` to mark missing telemetry explicitly. With a step mode and `Break`, a value holds up to the X of an invalid neighbor when that X is finite.




**See also:** [**Axis**](classQAccelPlot_1_1Axis.md), [**SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md), [**GradientFill**](classQAccelPlot_1_1GradientFill.md), [**GradientStroke**](classQAccelPlot_1_1GradientStroke.md), [**DrawTransition**](classQAccelPlot_1_1DrawTransition.md), [**GrowTransition**](classQAccelPlot_1_1GrowTransition.md), [**MorphTransition**](classQAccelPlot_1_1MorphTransition.md) 



    
## Public Properties Documentation





### property antialiasingFeather {#property-antialiasingfeather-12}

_Antialiasing feather width in pixels, clamped to [0, 10]. Has effect only when the inherited_ `antialiasing` _is_`true` _. Default: 1._
```C++
qreal QAccelPlot::LineCurve::antialiasingFeather;
```




<hr>




### property capacity {#property-capacity-12}

_Largest number of data points kept, or 0 for no limit. Default: 0. Negative values are clamped to 0._ 
```C++
int QAccelPlot::LineCurve::capacity;
```



A full curve drops its oldest data points as new ones are appended, so index 0 is always the oldest data point kept. Lowering the capacity drops them at once, and `setData()` with more data points than fit keeps the newest. The data ranges shrink with the dropped data points. 


        

<hr>




### property color {#property-color-12}

_Base line color. Default:_ `Colors.dark.seriesPrimary` _._
```C++
QColor QAccelPlot::LineCurve::color;
```




<hr>




### property enterTransition {#property-entertransition-12}

_Transition of the points a data change adds, or_ `nullptr` _to show them at once._
```C++
EnterExitTransition* QAccelPlot::LineCurve::enterTransition;
```




<hr>




### property exitTransition {#property-exittransition-12}

_Transition of the points a data change removes, or_ `nullptr` _to remove them at once._
```C++
EnterExitTransition* QAccelPlot::LineCurve::exitTransition;
```




<hr>




### property gaps {#property-gaps-12}

_Grouped gap-rendering settings, e.g._ `gaps.nanMode` _._
```C++
LineCurveGaps* QAccelPlot::LineCurve::gaps;
```




<hr>




### property hoverColor {#property-hovercolor-12}

_Color of the line and markers while the curve is hovered. Unset by default: no highlight._ 
```C++
QColor QAccelPlot::LineCurve::hoverColor;
```



Reads an invalid color while unset; assign `undefined` to remove the highlight. 


        

<hr>




### property hoverRadius {#property-hoverradius-12}

_Pick distance in pixels beyond the drawn line and markers, clamped to at least 0; 0 picks only the drawn line and markers. Default: 6._ 
```C++
qreal QAccelPlot::LineCurve::hoverRadius;
```




<hr>




### property lineStyle {#property-linestyle-12}

_Line style (_ [_**SolidLine**_](classQAccelPlot_1_1SolidLine.md) _,_[_**DashLine**_](classQAccelPlot_1_1DashLine.md) _, or_[_**NoLine**_](classQAccelPlot_1_1NoLine.md) _). Default:_[_**SolidLine**_](classQAccelPlot_1_1SolidLine.md) _._
```C++
LineStyle* QAccelPlot::LineCurve::lineStyle;
```




<hr>




### property lineWidth {#property-linewidth-12}

_Line stroke width in pixels, clamped to at least 0. Default: 1._ 
```C++
qreal QAccelPlot::LineCurve::lineWidth;
```




<hr>




### property marker {#property-marker-12}

_Grouped marker settings, e.g._ `marker.shape` _and_`marker.size` _._
```C++
SeriesMarker* QAccelPlot::LineCurve::marker;
```




<hr>




### property stepMode {#property-stepmode-12}

_How the line joins consecutive data points. Default:_ `StepMode.None` _._
```C++
StepMode QAccelPlot::LineCurve::stepMode;
```




<hr>




### property updateTransition {#property-updatetransition-12}

_Transition of the points a data change keeps, or_ `nullptr` _to move them at once._
```C++
DataTransition* QAccelPlot::LineCurve::updateTransition;
```




<hr>
## Public Signals Documentation





### signal antialiasingFeatherChanged {#signal-antialiasingfeatherchanged}

_Emitted when the antialiasingFeather property changes._ 
```C++
void QAccelPlot::LineCurve::antialiasingFeatherChanged;
```




<hr>




### signal capacityChanged {#signal-capacitychanged}

_Emitted when the capacity property changes._ 
```C++
void QAccelPlot::LineCurve::capacityChanged;
```




<hr>




### signal colorChanged {#signal-colorchanged}

_Emitted when the color property changes._ 
```C++
void QAccelPlot::LineCurve::colorChanged;
```




<hr>




### signal enterTransitionChanged {#signal-entertransitionchanged}

_Emitted when the enterTransition property changes._ 
```C++
void QAccelPlot::LineCurve::enterTransitionChanged;
```




<hr>




### signal exitTransitionChanged {#signal-exittransitionchanged}

_Emitted when the exitTransition property changes._ 
```C++
void QAccelPlot::LineCurve::exitTransitionChanged;
```




<hr>




### signal hoverColorChanged {#signal-hovercolorchanged}

_Emitted when the hoverColor property changes._ 
```C++
void QAccelPlot::LineCurve::hoverColorChanged;
```




<hr>




### signal hoverRadiusChanged {#signal-hoverradiuschanged}

_Emitted when the hoverRadius property changes._ 
```C++
void QAccelPlot::LineCurve::hoverRadiusChanged;
```




<hr>




### signal lineStyleChanged {#signal-linestylechanged}

_Emitted when the lineStyle property changes._ 
```C++
void QAccelPlot::LineCurve::lineStyleChanged;
```




<hr>




### signal lineWidthChanged {#signal-linewidthchanged}

_Emitted when the lineWidth property changes._ 
```C++
void QAccelPlot::LineCurve::lineWidthChanged;
```




<hr>




### signal stepModeChanged {#signal-stepmodechanged}

_Emitted when the stepMode property changes._ 
```C++
void QAccelPlot::LineCurve::stepModeChanged;
```




<hr>




### signal updateTransitionChanged {#signal-updatetransitionchanged}

_Emitted when the updateTransition property changes._ 
```C++
void QAccelPlot::LineCurve::updateTransitionChanged;
```




<hr>
## Public Functions Documentation





### function LineCurve {#function-linecurve}

_Constructs a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::LineCurve::LineCurve (
    QQuickItem * parent=nullptr
) 
```




<hr>




### function antialiasingFeather {#function-antialiasingfeather-22}

_Returns the antialiasing feather width in pixels._ 
```C++
qreal QAccelPlot::LineCurve::antialiasingFeather () const
```




<hr>




### function appendData {#function-appenddata-12}

_Appends a single data point (_ _x_ _,__y_ _) to the curve. Triggers a redraw._
```C++
Q_INVOKABLE void QAccelPlot::LineCurve::appendData (
    qreal x,
    qreal y
) 
```




<hr>




### function appendData {#function-appenddata-22}

_Appends_ _count_ _data points of interleaved XY doubles,_`[x0, y0, x1, y1, ...]` _._
```C++
void QAccelPlot::LineCurve::appendData (
    const std::vector< double > & data,
    int count
) 
```



The batch updates the data ranges, notifies, and repaints once. It appears at once, ending a running transition. A curve that stores floats converts them to doubles; an empty one takes the precision of the batch. Data of another size than twice _count_ logs a warning and changes nothing. 


        

<hr>




### function appendDataF {#function-appenddataf}

_Appends_ _count_ _data points of interleaved XY floats, like_`appendData()` _. A curve that stores doubles keeps doubles._
```C++
void QAccelPlot::LineCurve::appendDataF (
    const std::vector< float > & data,
    int count
) 
```




<hr>




### function capacity {#function-capacity-22}

_Returns the largest number of data points kept, or 0 for no limit._ 
```C++
int QAccelPlot::LineCurve::capacity () const
```




<hr>




### function clearData {#function-cleardata}

_Removes all data points from the curve._ 
```C++
virtual Q_INVOKABLE void QAccelPlot::LineCurve::clearData () override
```



Implements [*QAccelPlot::PlotSeries::clearData*](classQAccelPlot_1_1PlotSeries.md#function-cleardata)


<hr>




### function color {#function-color-22}

_Returns the base line color._ 
```C++
QColor QAccelPlot::LineCurve::color () const
```




<hr>




### function enterTransition {#function-entertransition-22}

_Returns the transition of added points, or_ `nullptr` _._
```C++
EnterExitTransition * QAccelPlot::LineCurve::enterTransition () const
```




<hr>




### function exitTransition {#function-exittransition-22}

_Returns the transition of removed points, or_ `nullptr` _._
```C++
EnterExitTransition * QAccelPlot::LineCurve::exitTransition () const
```




<hr>




### function gaps {#function-gaps-22}

_Returns the grouped gap-rendering settings. The object is owned by the curve._ 
```C++
LineCurveGaps * QAccelPlot::LineCurve::gaps () const
```




<hr>




### function hoverColor {#function-hovercolor-22}

_Returns the color of the hovered line and markers, or an invalid color while unset._ 
```C++
QColor QAccelPlot::LineCurve::hoverColor () const
```




<hr>




### function hoverRadius {#function-hoverradius-22}

_Returns the hover pick distance beyond the drawn line and markers, in pixels._ 
```C++
qreal QAccelPlot::LineCurve::hoverRadius () const
```




<hr>




### function legendEntry {#function-legendentry}

_Returns the legend entry: the symbol, color, line, and marker of the curve._ 
```C++
virtual std::optional< LegendEntry > QAccelPlot::LineCurve::legendEntry () override const
```



Implements [*QAccelPlot::PlotSeries::legendEntry*](classQAccelPlot_1_1PlotSeries.md#function-legendentry)


<hr>




### function lineStyle {#function-linestyle-22}

_Returns the active line style._ 
```C++
LineStyle * QAccelPlot::LineCurve::lineStyle () const
```




<hr>




### function lineWidth {#function-linewidth-22}

_Returns the line stroke width._ 
```C++
qreal QAccelPlot::LineCurve::lineWidth () const
```




<hr>




### function marker {#function-marker-22}

_Returns the grouped marker settings. The object is owned by the curve._ 
```C++
SeriesMarker * QAccelPlot::LineCurve::marker () const
```




<hr>




### function postAppendData {#function-postappenddata}

_Queues a moved double buffer for_ `appendData()` _on the curve's thread. Thread-safe._
```C++
void QAccelPlot::LineCurve::postAppendData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function postAppendDataF {#function-postappenddataf}

_Queues a moved float buffer for_ `appendDataF()` _on the curve's thread. Thread-safe._
```C++
void QAccelPlot::LineCurve::postAppendDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function postData {#function-postdata}

_Queues a moved double buffer for assignment on the series' thread._ 
```C++
void QAccelPlot::LineCurve::postData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function postDataF {#function-postdataf}

_Queues a moved float buffer for assignment on the series' thread._ 
```C++
void QAccelPlot::LineCurve::postDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function replaceData {#function-replacedata}

_Replaces data point_ _index_ _with (__x_ _,__y_ _). Triggers a redraw._
```C++
Q_INVOKABLE void QAccelPlot::LineCurve::replaceData (
    int index,
    qreal x,
    qreal y
) 
```



An _index_ out of range logs a warning and changes nothing. 


        

<hr>




### function resetHoverColor {#function-resethovercolor}

_Unsets the color of the hovered line and markers, so no highlight is drawn._ 
```C++
void QAccelPlot::LineCurve::resetHoverColor () 
```




<hr>




### function setAntialiasingFeather {#function-setantialiasingfeather}

_Sets the antialiasing feather width to_ _feather_ _pixels, clamped to [0, 10]; NaN is ignored._
```C++
void QAccelPlot::LineCurve::setAntialiasingFeather (
    qreal feather
) 
```




<hr>




### function setCapacity {#function-setcapacity}

_Limits the curve to its newest_ _capacity_ _data points, dropping the others at once; 0 or less removes the limit._
```C++
void QAccelPlot::LineCurve::setCapacity (
    int capacity
) 
```




<hr>




### function setColor {#function-setcolor}

_Sets the line color to_ _c_ _._
```C++
void QAccelPlot::LineCurve::setColor (
    const QColor & c
) 
```




<hr>




### function setData {#function-setdata-19}

_Replaces the curve data with a list from QML._ 
```C++
Q_INVOKABLE void QAccelPlot::LineCurve::setData (
    const QJSValue & points
) 
```



Each data point is `[x, y]`, `{ x, y }`, or `Qt.point(x, y)`. A coordinate is a number or a `Date`, read as milliseconds since the Unix epoch. `null` marks a missing data point or coordinate and is stored as NaN. An unreadable one is stored as NaN too, and the first one logs a warning. An argument that is not a list logs a warning and changes nothing. 


        

<hr>




### function setData {#function-setdata-29}

_Replaces the curve data with separate lists of X and Y coordinates from QML, read like_ `setData(points)` _._
```C++
Q_INVOKABLE void QAccelPlot::LineCurve::setData (
    const QJSValue & xs,
    const QJSValue & ys
) 
```



If their lengths differ, the shorter one is used. 


        

<hr>




### function setData {#function-setdata-39}

_Replaces the curve data with_ _data_ _(a list of QPointF values)._
```C++
void QAccelPlot::LineCurve::setData (
    const QList< QPointF > & data
) 
```




<hr>




### function setData {#function-setdata-49}

_Replaces the curve data with_ _data_ _, such as_`{{x0, y0}, {x1, y1}}` _._
```C++
void QAccelPlot::LineCurve::setData (
    std::initializer_list< QPointF > data
) 
```




<hr>




### function setData {#function-setdata-59}

_Sets data from separate X and Y vectors. If sizes don't match, the shorter length is used._ 
```C++
void QAccelPlot::LineCurve::setData (
    const std::vector< double > & xs,
    const std::vector< double > & ys
) 
```




<hr>




### function setData {#function-setdata-69}

_Replaces the series data with_ _count_ _data points copied from an interleaved double array._
```C++
void QAccelPlot::LineCurve::setData (
    const double * data,
    int count
) 
```



See the class description for the data point layout of each series. 


        

<hr>




### function setData {#function-setdata-79}

_Replaces the series data by moving an interleaved double buffer._ 
```C++
void QAccelPlot::LineCurve::setData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function setData {#function-setdata-89}

_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::LineCurve::setData (
    const double * data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setData {#function-setdata-99}

_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::LineCurve::setData (
    std::vector< double > && data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataF {#function-setdataf-14}

_Replaces the series data with_ _count_ _data points copied from an interleaved float array._
```C++
void QAccelPlot::LineCurve::setDataF (
    const float * data,
    int count
) 
```




<hr>




### function setDataF {#function-setdataf-24}

_Replaces the series data by moving an interleaved float buffer._ 
```C++
void QAccelPlot::LineCurve::setDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function setDataF {#function-setdataf-34}

_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::LineCurve::setDataF (
    const float * data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataF {#function-setdataf-44}

_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::LineCurve::setDataF (
    std::vector< float > && data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setEnterTransition {#function-setentertransition}

_Sets the transition of added points to_ _transition_ _._
```C++
void QAccelPlot::LineCurve::setEnterTransition (
    EnterExitTransition * transition
) 
```




<hr>




### function setExitTransition {#function-setexittransition}

_Sets the transition of removed points to_ _transition_ _._
```C++
void QAccelPlot::LineCurve::setExitTransition (
    EnterExitTransition * transition
) 
```




<hr>




### function setHoverColor {#function-sethovercolor}

_Sets the color of the hovered line and markers to_ _color_ _. An invalid color removes the highlight._
```C++
void QAccelPlot::LineCurve::setHoverColor (
    const QColor & color
) 
```




<hr>




### function setHoverRadius {#function-sethoverradius}

_Sets the hover pick distance beyond the drawn line and markers to_ _radius_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::LineCurve::setHoverRadius (
    qreal radius
) 
```




<hr>




### function setLineStyle {#function-setlinestyle}

_Sets the line style to_ _style_ _._
```C++
void QAccelPlot::LineCurve::setLineStyle (
    LineStyle * style
) 
```




<hr>




### function setLineWidth {#function-setlinewidth}

_Sets the line stroke width to_ _width_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::LineCurve::setLineWidth (
    qreal width
) 
```




<hr>




### function setStepMode {#function-setstepmode}

_Sets how the line joins consecutive data points to_ _mode_ _._
```C++
void QAccelPlot::LineCurve::setStepMode (
    StepMode mode
) 
```




<hr>




### function setUpdateTransition {#function-setupdatetransition}

_Sets the transition of kept points to_ _transition_ _._
```C++
void QAccelPlot::LineCurve::setUpdateTransition (
    DataTransition * transition
) 
```




<hr>




### function stepMode {#function-stepmode-22}

_Returns how the line joins consecutive data points._ 
```C++
StepMode QAccelPlot::LineCurve::stepMode () const
```




<hr>




### function updateTransition {#function-updatetransition-22}

_Returns the transition of kept points, or_ `nullptr` _._
```C++
DataTransition * QAccelPlot::LineCurve::updateTransition () const
```




<hr>




### function ~LineCurve {#function-linecurve}

_Destroys the curve, ending its animation on the assigned transition._ 
```C++
QAccelPlot::LineCurve::~LineCurve () override
```




<hr>
## Protected Functions Documentation





### function applyDataPoints {#function-applydatapoints}

_Applies new points, animating to them when a transition is enabled._ 
```C++
virtual void QAccelPlot::LineCurve::applyDataPoints (
    DataPointInput && input
) override
```



Implements [*QAccelPlot::PlotSeries::applyDataPoints*](classQAccelPlot_1_1PlotSeries.md#function-applydatapoints)


<hr>




### function contains {#function-contains}

_Returns_ `true` _if__point_ _lies within the curve's hit-test region._
```C++
bool QAccelPlot::LineCurve::contains (
    const QPointF & point
) override const
```




<hr>




### function onAxisScaleChanged {#function-onaxisscalechanged}

_Refreshes cached geometry when a bound axis changes between linear and log scale._ 
```C++
virtual void QAccelPlot::LineCurve::onAxisScaleChanged () override
```



Implements [*QAccelPlot::PlotSeries::onAxisScaleChanged*](classQAccelPlot_1_1PlotSeries.md#function-onaxisscalechanged)


<hr>




### function onDataPointsChanged {#function-ondatapointschanged}

_Refreshes the vertex cache and the hit-test chunks after the points changed._ 
```C++
virtual void QAccelPlot::LineCurve::onDataPointsChanged (
    const DataUpdate & dataUpdate
) override
```



Implements [*QAccelPlot::PlotSeries::onDataPointsChanged*](classQAccelPlot_1_1PlotSeries.md#function-ondatapointschanged)


<hr>




### function supportsEffect {#function-supportseffect}

_Returns_ `true` _for_`GradientFill` _,_`GradientStroke` _,_`Glow` _, and_`FadeTrail` _._
```C++
virtual bool QAccelPlot::LineCurve::supportsEffect (
    const SeriesEffect & effect
) override const
```



Implements [*QAccelPlot::PlotSeries::supportsEffect*](classQAccelPlot_1_1PlotSeries.md#function-supportseffect)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/LineCurve.hpp`

