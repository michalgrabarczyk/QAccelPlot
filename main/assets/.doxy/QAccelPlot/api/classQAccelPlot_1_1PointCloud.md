








# Class QAccelPlot::PointCloud



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**PointCloud**](classQAccelPlot_1_1PointCloud.md)



_A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ [More...](#detailed-description)

* `#include <PointCloud.hpp>`



Inherits the following classes: [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1PointCloud["QAccelPlot::PointCloud"]

  classQAccelPlot_1_1ColormappedSeries["QAccelPlot::ColormappedSeries"]
  classQAccelPlot_1_1ColormappedSeries --> classQAccelPlot_1_1PointCloud
  click classQAccelPlot_1_1ColormappedSeries "../classQAccelPlot_1_1ColormappedSeries/" "Open QAccelPlot::ColormappedSeries"

  classQAccelPlot_1_1PlotSeries["QAccelPlot::PlotSeries"]
  classQAccelPlot_1_1PlotSeries --> classQAccelPlot_1_1ColormappedSeries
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
| property qreal | [**antialiasingFeather**](classQAccelPlot_1_1PointCloud.md#property-antialiasingfeather-12)  <br>_Antialiasing feather width in pixels, clamped to [0, 10]. Has effect only when the inherited_ `antialiasing` _is_`true` _. Default: 1._ |
| property QColor | [**color**](classQAccelPlot_1_1PointCloud.md#property-color-12)  <br>_Uniform marker color, also used by the legend. Default:_ `Colors.dark.seriesPrimary` _._ |
| property [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**enterTransition**](classQAccelPlot_1_1PointCloud.md#property-entertransition-12)  <br>_Transition of the points a data change adds, or_ `nullptr` _to show them at once._ |
| property [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**exitTransition**](classQAccelPlot_1_1PointCloud.md#property-exittransition-12)  <br>_Transition of the points a data change removes, or_ `nullptr` _to remove them at once._ |
| property QColor | [**hoverColor**](classQAccelPlot_1_1PointCloud.md#property-hovercolor-12)  <br>_Color of the hovered point, over_ `color` _and the colormap. Unset by default: no highlight._ |
| property qreal | [**hoverRadius**](classQAccelPlot_1_1PointCloud.md#property-hoverradius-12)  <br>_Pick distance in pixels beyond a drawn point,_ `marker.size` _from its center, clamped to at least 0; 0 picks only the drawn point. Default: 6._ |
| property int | [**hoveredIndex**](classQAccelPlot_1_1PointCloud.md#property-hoveredindex-12)  <br>_Read-only: index of the nearest valid point drawn within_ `hoverRadius` _of the pointer, or -1 when none._ |
| property [**SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md) \* | [**marker**](classQAccelPlot_1_1PointCloud.md#property-marker-12)  <br>_Grouped marker settings, e.g._ `marker.shape` _and_`marker.size` _._`marker.shape` _defaults to_`Circle` _and does not accept_`None` _, because a cloud always draws markers;_`marker.size` _defaults to 3._ |
| property [**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* | [**updateTransition**](classQAccelPlot_1_1PointCloud.md#property-updatetransition-12)  <br>_Transition of the points a data change keeps, or_ `nullptr` _to move them at once._ |


## Public Properties inherited from QAccelPlot::ColormappedSeries

See [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)

| Type | Name |
| ---: | :--- |
| property [**Colormap**](classQAccelPlot_1_1Colormap.md) \* | [**colormap**](classQAccelPlot_1_1ColormappedSeries.md#property-colormap-12)  <br>_Maps values to colors. What a series draws without one is described by the series._  |
| property qreal | [**dataValueMax**](classQAccelPlot_1_1ColormappedSeries.md#property-datavaluemax-12)  <br>_Read-only: upper bound of the value range, taken from_ `Colormap::max` _when it is set and from the data otherwise._ |
| property qreal | [**dataValueMin**](classQAccelPlot_1_1ColormappedSeries.md#property-datavaluemin-12)  <br>_Read-only: lower bound of the value range, taken from_ `Colormap::min` _when it is set and from the data otherwise._`ColorBar` _labels its ticks from this and_`dataValueMax` _._ |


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
| signal void | [**antialiasingFeatherChanged**](classQAccelPlot_1_1PointCloud.md#signal-antialiasingfeatherchanged)  <br>_Emitted when the antialiasingFeather property changes._  |
| signal void | [**colorChanged**](classQAccelPlot_1_1PointCloud.md#signal-colorchanged)  <br>_Emitted when the color property changes._  |
| signal void | [**enterTransitionChanged**](classQAccelPlot_1_1PointCloud.md#signal-entertransitionchanged)  <br>_Emitted when the enterTransition property changes._  |
| signal void | [**exitTransitionChanged**](classQAccelPlot_1_1PointCloud.md#signal-exittransitionchanged)  <br>_Emitted when the exitTransition property changes._  |
| signal void | [**hoverColorChanged**](classQAccelPlot_1_1PointCloud.md#signal-hovercolorchanged)  <br>_Emitted when the hoverColor property changes._  |
| signal void | [**hoverRadiusChanged**](classQAccelPlot_1_1PointCloud.md#signal-hoverradiuschanged)  <br>_Emitted when the hoverRadius property changes._  |
| signal void | [**hoveredIndexChanged**](classQAccelPlot_1_1PointCloud.md#signal-hoveredindexchanged)  <br>_Emitted when the hovered point changes._  |
| signal void | [**updateTransitionChanged**](classQAccelPlot_1_1PointCloud.md#signal-updatetransitionchanged)  <br>_Emitted when the updateTransition property changes._  |


## Public Signals inherited from QAccelPlot::ColormappedSeries

See [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)

| Type | Name |
| ---: | :--- |
| signal void | [**colormapChanged**](classQAccelPlot_1_1ColormappedSeries.md#signal-colormapchanged)  <br>_Emitted when the colormap property changes._  |
| signal void | [**valueRangeChanged**](classQAccelPlot_1_1ColormappedSeries.md#signal-valuerangechanged)  <br>_Emitted when_ `dataValueMin` _or_`dataValueMax` _changes._ |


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
|   | [**PointCloud**](#function-pointcloud) (QQuickItem \* parent=nullptr) <br>_Constructs a_ [_**PointCloud**_](classQAccelPlot_1_1PointCloud.md) _with the given__parent_ _._ |
|  qreal | [**antialiasingFeather**](#function-antialiasingfeather-22) () const<br>_Returns the antialiasing feather width in pixels._  |
| virtual Q\_INVOKABLE void | [**clearData**](#function-cleardata) () override<br>_Removes all points and values._  |
|  QColor | [**color**](#function-color-22) () const<br>_Returns the uniform marker color._  |
|  bool | [**contains**](#function-contains) (const QPointF & point) override const<br>_Returns_ `true` _when the marker of a valid point is within_`hoverRadius` _of item position__point_ _._ |
|  [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**enterTransition**](#function-entertransition-22) () const<br>_Returns the transition of added points, or_ `nullptr` _._ |
|  [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**exitTransition**](#function-exittransition-22) () const<br>_Returns the transition of removed points, or_ `nullptr` _._ |
|  QColor | [**hoverColor**](#function-hovercolor-22) () const<br>_Returns the color of the hovered point, or an invalid color while unset._  |
|  qreal | [**hoverRadius**](#function-hoverradius-22) () const<br>_Returns the hover pick distance beyond a drawn point, in pixels._  |
|  int | [**hoveredIndex**](#function-hoveredindex-22) () const<br>_Returns the index of the hovered point, or -1._  |
| virtual std::optional&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntry**](#function-legendentry) () override const<br>_Returns the legend entry: the symbol, color, and marker of the points._  |
|  [**SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md) \* | [**marker**](#function-marker-22) () const<br>_Returns the grouped marker settings. The object is owned by the cloud._  |
|  Q\_INVOKABLE QPointF | [**pointAt**](#function-pointat) (int index) const<br>_Returns point_ _index_ _, or a NaN point when__index_ _is out of range._ |
|  Q\_INVOKABLE int | [**pointIndexAt**](#function-pointindexat) (const QPointF & position) const<br>_Returns the index of the valid point whose marker is within_ `hoverRadius` _of item position__position_ _, or -1._ |
|  void | [**postData**](#function-postdata-12) (std::vector&lt; double &gt; && xyInterleaved, std::vector&lt; double &gt; && values, int pointCount) <br>_Thread-safe: queues_ `setData` _(__xyInterleaved_ _,__values_ _,__pointCount_ _) to the item's thread._ |
|  void | [**postData**](#function-postdata-22) (std::vector&lt; double &gt; && data, int count) <br>_Queues a moved double buffer for assignment on the series' thread._  |
|  void | [**postDataF**](#function-postdataf-12) (std::vector&lt; float &gt; && xyInterleaved, std::vector&lt; float &gt; && values, int pointCount) <br>_Thread-safe: queues_ `setDataF` _(__xyInterleaved_ _,__values_ _,__pointCount_ _) to the item's thread._ |
|  void | [**postDataF**](#function-postdataf-22) (std::vector&lt; float &gt; && data, int count) <br>_Queues a moved float buffer for assignment on the series' thread._  |
|  void | [**resetHoverColor**](#function-resethovercolor) () <br>_Unsets the color of the hovered point, so no highlight is drawn._  |
|  void | [**setAntialiasingFeather**](#function-setantialiasingfeather) (qreal feather) <br>_Sets the antialiasing feather width to_ _feather_ _pixels, clamped to [0, 10]._ |
|  void | [**setColor**](#function-setcolor) (const QColor & color) <br>_Sets the uniform marker color to_ _color_ _._ |
|  Q\_INVOKABLE void | [**setData**](#function-setdata-19) (const QJSValue & points) <br>_Replaces the points with a list from QML._  |
|  Q\_INVOKABLE void | [**setData**](#function-setdata-29) (const QJSValue & xs, const QJSValue & ys) <br>_Replaces the points with separate lists of X and Y coordinates from QML, read like_ `setData(points)` _._ |
|  void | [**setData**](#function-setdata-39) (const QList&lt; QPointF &gt; & points) <br>_Replaces all points with_ _points_ _and clears per-point values._ |
|  void | [**setData**](#function-setdata-49) (std::initializer\_list&lt; QPointF &gt; points) <br>_Replaces all points with_ _points_ _, such as_`{{x0, y0}, {x1, y1}}` _, and clears per-point values._ |
|  void | [**setData**](#function-setdata-59) (std::vector&lt; double &gt; && xyInterleaved, std::vector&lt; double &gt; && values, int pointCount) <br>_Sets double-precision positions and per-point_ _values_ _(empty, or exactly__pointCount_ _doubles)._ |
|  void | [**setData**](#function-setdata-69) (const double \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved double array._ |
|  void | [**setData**](#function-setdata-79) (std::vector&lt; double &gt; && data, int count) <br>_Replaces the series data by moving an interleaved double buffer._  |
|  void | [**setData**](#function-setdata-89) (const double \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setData**](#function-setdata-99) (std::vector&lt; double &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](#function-setdataf-15) (std::vector&lt; float &gt; && xyInterleaved, std::vector&lt; float &gt; && values, int pointCount) <br>_Sets positions and per-point_ _values_ _(empty, or exactly__pointCount_ _floats)._ |
|  void | [**setDataF**](#function-setdataf-25) (const float \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved float array._ |
|  void | [**setDataF**](#function-setdataf-35) (std::vector&lt; float &gt; && data, int count) <br>_Replaces the series data by moving an interleaved float buffer._  |
|  void | [**setDataF**](#function-setdataf-45) (const float \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](#function-setdataf-55) (std::vector&lt; float &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setEnterTransition**](#function-setentertransition) ([**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* transition) <br>_Sets the transition of added points to_ _transition_ _._ |
|  void | [**setExitTransition**](#function-setexittransition) ([**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* transition) <br>_Sets the transition of removed points to_ _transition_ _._ |
|  void | [**setHoverColor**](#function-sethovercolor) (const QColor & color) <br>_Sets the color of the hovered point to_ _color_ _. An invalid color removes the highlight._ |
|  void | [**setHoverRadius**](#function-sethoverradius) (qreal radius) <br>_Sets the hover pick distance beyond a drawn point to_ _radius_ _pixels. Negative values are clamped to 0._ |
|  void | [**setUpdateTransition**](#function-setupdatetransition) ([**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* transition) <br>_Sets the transition of kept points to_ _transition_ _._ |
|  Q\_INVOKABLE void | [**setValues**](#function-setvalues) (const QList&lt; qreal &gt; & values) <br>_Sets one value per point, kept as a double._  |
|  [**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* | [**updateTransition**](#function-updatetransition-22) () const<br>_Returns the transition of kept points, or_ `nullptr` _._ |
|  Q\_INVOKABLE qreal | [**valueAt**](#function-valueat) (int index) const<br>_Returns the value of point_ _index_ _, or NaN when out of range or no values are stored._ |
|   | [**~PointCloud**](#function-pointcloud) () override<br>_Destroys the point cloud, ending its animation on the assigned transition._  |


## Public Functions inherited from QAccelPlot::ColormappedSeries

See [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)

| Type | Name |
| ---: | :--- |
|  [**Colormap**](classQAccelPlot_1_1Colormap.md) \* | [**colormap**](classQAccelPlot_1_1ColormappedSeries.md#function-colormap-22) () const<br>_Returns the colormap, or_ `nullptr` _when none is assigned._ |
|  qreal | [**dataValueMax**](classQAccelPlot_1_1ColormappedSeries.md#function-datavaluemax-22) () const<br>_Returns the resolved upper bound of the value range._  |
|  qreal | [**dataValueMin**](classQAccelPlot_1_1ColormappedSeries.md#function-datavaluemin-22) () const<br>_Returns the resolved lower bound of the value range._  |
|  void | [**setColormap**](classQAccelPlot_1_1ColormappedSeries.md#function-setcolormap) ([**Colormap**](classQAccelPlot_1_1Colormap.md) \* colormap) <br>_Sets the colormap to_ _colormap_ _._ |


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
| virtual void | [**applyDataPoints**](#function-applydatapoints) ([**DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) && input) override<br>_Applies new points without values, animating to them when a transition is enabled._  |
| virtual void | [**collectColorValues**](#function-collectcolorvalues) ([**ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md) & range) override const<br>_Passes every point value to_ _range_ _._ |
| virtual void | [**onAxisScaleChanged**](#function-onaxisscalechanged) () override<br>_Rebuilds the hover index, because log dimensions map points differently._  |
| virtual void | [**onDataPointsChanged**](#function-ondatapointschanged) (const [**DataUpdate**](structQAccelPlot_1_1PlotSeries_1_1DataUpdate.md) & dataUpdate) override<br>_Refreshes the hover index and the value range after the points changed._  |
| virtual bool | [**supportsEffect**](#function-supportseffect) (const [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) & effect) override const<br>_Returns_ `true` _for_`Glow` _and_`FadeTrail` _._ |


## Protected Functions inherited from QAccelPlot::ColormappedSeries

See [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)

| Type | Name |
| ---: | :--- |
|   | [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md#function-colormappedseries) ([**DataPointStore::Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) layout, [**DataPointWording**](structQAccelPlot_1_1PlotSeries_1_1DataPointWording.md) wording, QQuickItem \* parent) <br>_Creates a series whose data points have_ _layout_ _;__wording_ _names them in warnings._ |
| virtual void | [**collectColorValues**](classQAccelPlot_1_1ColormappedSeries.md#function-collectcolorvalues) ([**ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md) & range) const<br>_Passes every color value of the series to_ _range_ _. Default: none._ |
|  const std::vector&lt; [**GradientStopData**](structQAccelPlot_1_1GradientStopData.md) &gt; & | [**colorStops**](classQAccelPlot_1_1ColormappedSeries.md#function-colorstops) () const<br>_Returns the ramp stops of the colormap, empty without one._  |
|  void | [**updateValueRange**](classQAccelPlot_1_1ColormappedSeries.md#function-updatevaluerange) () <br>_Resolves the value range again. Call after every change of the values._  |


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
|  void | [**extendXDataRange**](classQAccelPlot_1_1PlotSeries.md#function-extendxdatarange) (qreal x) <br>_Widens the X range to include_ _x_ _and notifies the horizontal axis._ |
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


Every point is drawn as a GPU billboard with one of the marker shapes shared with `LineCurve`. Points are colored by a per-point scalar value mapped through `colormap`, or uniformly with `color` while `colormap` is null or no values are stored.


Positions and values are uploaded as a single data texture; the vertex buffer depends only on the point count, so updating a cloud of constant size is one texture upload per frame. Methods whose names end in `F` take interleaved float XY pairs `[x0, y0, x1, y1, …]` and an optional value vector with one float per point; the others take doubles for both, and keep them as doubles. `valueAt()`, the value range, and inspection return the values as stored. `postData()` and `postDataF()` may be called from any thread.




**
**

Non-finite coordinates, and non-positive coordinates on a logarithmic axis, are kept in storage so indices stay stable, but they are not drawn, not hit-tested, and do not contribute to data ranges. A point with a non-finite value, or a value at or below zero under `Colormap::logScale`, is drawn in the colormap's `ColormapExtremes::invalidColor`, or in the uniform `color` while that is unset, and does not count toward an unset bound of the value range. A point whose value lies past the value range or a threshold takes the colormap's `Colormap::extremes` colors, as `ColormapExtremes` describes. `hoverColor` still marks either when hovered.




**
**

`enterTransition` animates added points, `updateTransition` kept points, and `exitTransition` removed points, matched by index; a staggered transition follows the point order, so sort the points to sweep across the plot. With a `MorphTransition`, kept points move to their new position, and their values, when the old and the new points both have them, change with them. `count`, `pointAt()`, `valueAt()`, the data and value ranges, and inspection use the new data from the start of the animation, while hover picks the points as drawn. `updateTransition` also animates `setValues()`. Values are interpolated in double precision. Replacing, clearing, or canceling a transition skips to the new data; `clearData()` runs the exit transition.




**
**

Double values map onto the colormap as split-precision values, a float high part plus a float low part, so points that differ far below float resolution, such as `1e6 + k * 1e-3`, take different colors. A log-scale colormap maps the high parts only, at float precision. Float values map at float precision.




**
**

The number of renderable points is bounded by the GPU's maximum texture size: for an 8192-pixel limit, about 33 million points without values, 22 million with float values, or 16 million with double values, and twice that for 16384. Points beyond it are not drawn or hovered, and a warning is logged. A cloud with double values beyond it draws nothing.




**See also:** [**LineCurve**](classQAccelPlot_1_1LineCurve.md), [**Axis**](classQAccelPlot_1_1Axis.md), [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md), [**ColorBar**](classQAccelPlot_1_1ColorBar.md), [**MorphTransition**](classQAccelPlot_1_1MorphTransition.md), [**DrawTransition**](classQAccelPlot_1_1DrawTransition.md) 



    
## Public Properties Documentation





### property antialiasingFeather {#property-antialiasingfeather-12}

_Antialiasing feather width in pixels, clamped to [0, 10]. Has effect only when the inherited_ `antialiasing` _is_`true` _. Default: 1._
```C++
qreal QAccelPlot::PointCloud::antialiasingFeather;
```




<hr>




### property color {#property-color-12}

_Uniform marker color, also used by the legend. Default:_ `Colors.dark.seriesPrimary` _._
```C++
QColor QAccelPlot::PointCloud::color;
```




<hr>




### property enterTransition {#property-entertransition-12}

_Transition of the points a data change adds, or_ `nullptr` _to show them at once._
```C++
EnterExitTransition* QAccelPlot::PointCloud::enterTransition;
```




<hr>




### property exitTransition {#property-exittransition-12}

_Transition of the points a data change removes, or_ `nullptr` _to remove them at once._
```C++
EnterExitTransition* QAccelPlot::PointCloud::exitTransition;
```




<hr>




### property hoverColor {#property-hovercolor-12}

_Color of the hovered point, over_ `color` _and the colormap. Unset by default: no highlight._
```C++
QColor QAccelPlot::PointCloud::hoverColor;
```



Reads an invalid color while unset; assign `undefined` to remove the highlight. 


        

<hr>




### property hoverRadius {#property-hoverradius-12}

_Pick distance in pixels beyond a drawn point,_ `marker.size` _from its center, clamped to at least 0; 0 picks only the drawn point. Default: 6._
```C++
qreal QAccelPlot::PointCloud::hoverRadius;
```




<hr>




### property hoveredIndex {#property-hoveredindex-12}

_Read-only: index of the nearest valid point drawn within_ `hoverRadius` _of the pointer, or -1 when none._
```C++
int QAccelPlot::PointCloud::hoveredIndex;
```




<hr>




### property marker {#property-marker-12}

_Grouped marker settings, e.g._ `marker.shape` _and_`marker.size` _._`marker.shape` _defaults to_`Circle` _and does not accept_`None` _, because a cloud always draws markers;_`marker.size` _defaults to 3._
```C++
SeriesMarker* QAccelPlot::PointCloud::marker;
```




<hr>




### property updateTransition {#property-updatetransition-12}

_Transition of the points a data change keeps, or_ `nullptr` _to move them at once._
```C++
DataTransition* QAccelPlot::PointCloud::updateTransition;
```




<hr>
## Public Signals Documentation





### signal antialiasingFeatherChanged {#signal-antialiasingfeatherchanged}

_Emitted when the antialiasingFeather property changes._ 
```C++
void QAccelPlot::PointCloud::antialiasingFeatherChanged;
```




<hr>




### signal colorChanged {#signal-colorchanged}

_Emitted when the color property changes._ 
```C++
void QAccelPlot::PointCloud::colorChanged;
```




<hr>




### signal enterTransitionChanged {#signal-entertransitionchanged}

_Emitted when the enterTransition property changes._ 
```C++
void QAccelPlot::PointCloud::enterTransitionChanged;
```




<hr>




### signal exitTransitionChanged {#signal-exittransitionchanged}

_Emitted when the exitTransition property changes._ 
```C++
void QAccelPlot::PointCloud::exitTransitionChanged;
```




<hr>




### signal hoverColorChanged {#signal-hovercolorchanged}

_Emitted when the hoverColor property changes._ 
```C++
void QAccelPlot::PointCloud::hoverColorChanged;
```




<hr>




### signal hoverRadiusChanged {#signal-hoverradiuschanged}

_Emitted when the hoverRadius property changes._ 
```C++
void QAccelPlot::PointCloud::hoverRadiusChanged;
```




<hr>




### signal hoveredIndexChanged {#signal-hoveredindexchanged}

_Emitted when the hovered point changes._ 
```C++
void QAccelPlot::PointCloud::hoveredIndexChanged;
```




<hr>




### signal updateTransitionChanged {#signal-updatetransitionchanged}

_Emitted when the updateTransition property changes._ 
```C++
void QAccelPlot::PointCloud::updateTransitionChanged;
```




<hr>
## Public Functions Documentation





### function PointCloud {#function-pointcloud}

_Constructs a_ [_**PointCloud**_](classQAccelPlot_1_1PointCloud.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::PointCloud::PointCloud (
    QQuickItem * parent=nullptr
) 
```




<hr>




### function antialiasingFeather {#function-antialiasingfeather-22}

_Returns the antialiasing feather width in pixels._ 
```C++
qreal QAccelPlot::PointCloud::antialiasingFeather () const
```




<hr>




### function clearData {#function-cleardata}

_Removes all points and values._ 
```C++
virtual Q_INVOKABLE void QAccelPlot::PointCloud::clearData () override
```



Implements [*QAccelPlot::PlotSeries::clearData*](classQAccelPlot_1_1PlotSeries.md#function-cleardata)


<hr>




### function color {#function-color-22}

_Returns the uniform marker color._ 
```C++
QColor QAccelPlot::PointCloud::color () const
```




<hr>




### function contains {#function-contains}

_Returns_ `true` _when the marker of a valid point is within_`hoverRadius` _of item position__point_ _._
```C++
bool QAccelPlot::PointCloud::contains (
    const QPointF & point
) override const
```



Hover delivery uses this test, so stacked series underneath still receive hover events away from this cloud's points. 


        

<hr>




### function enterTransition {#function-entertransition-22}

_Returns the transition of added points, or_ `nullptr` _._
```C++
EnterExitTransition * QAccelPlot::PointCloud::enterTransition () const
```




<hr>




### function exitTransition {#function-exittransition-22}

_Returns the transition of removed points, or_ `nullptr` _._
```C++
EnterExitTransition * QAccelPlot::PointCloud::exitTransition () const
```




<hr>




### function hoverColor {#function-hovercolor-22}

_Returns the color of the hovered point, or an invalid color while unset._ 
```C++
QColor QAccelPlot::PointCloud::hoverColor () const
```




<hr>




### function hoverRadius {#function-hoverradius-22}

_Returns the hover pick distance beyond a drawn point, in pixels._ 
```C++
qreal QAccelPlot::PointCloud::hoverRadius () const
```




<hr>




### function hoveredIndex {#function-hoveredindex-22}

_Returns the index of the hovered point, or -1._ 
```C++
int QAccelPlot::PointCloud::hoveredIndex () const
```




<hr>




### function legendEntry {#function-legendentry}

_Returns the legend entry: the symbol, color, and marker of the points._ 
```C++
virtual std::optional< LegendEntry > QAccelPlot::PointCloud::legendEntry () override const
```



Implements [*QAccelPlot::PlotSeries::legendEntry*](classQAccelPlot_1_1PlotSeries.md#function-legendentry)


<hr>




### function marker {#function-marker-22}

_Returns the grouped marker settings. The object is owned by the cloud._ 
```C++
SeriesMarker * QAccelPlot::PointCloud::marker () const
```




<hr>




### function pointAt {#function-pointat}

_Returns point_ _index_ _, or a NaN point when__index_ _is out of range._
```C++
Q_INVOKABLE QPointF QAccelPlot::PointCloud::pointAt (
    int index
) const
```




<hr>




### function pointIndexAt {#function-pointindexat}

_Returns the index of the valid point whose marker is within_ `hoverRadius` _of item position__position_ _, or -1._
```C++
Q_INVOKABLE int QAccelPlot::PointCloud::pointIndexAt (
    const QPointF & position
) const
```



The nearest point wins; on a tie, the one with the highest index. 


        

<hr>




### function postData {#function-postdata-12}

_Thread-safe: queues_ `setData` _(__xyInterleaved_ _,__values_ _,__pointCount_ _) to the item's thread._
```C++
void QAccelPlot::PointCloud::postData (
    std::vector< double > && xyInterleaved,
    std::vector< double > && values,
    int pointCount
) 
```




<hr>




### function postData {#function-postdata-22}

_Queues a moved double buffer for assignment on the series' thread._ 
```C++
void QAccelPlot::PointCloud::postData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function postDataF {#function-postdataf-12}

_Thread-safe: queues_ `setDataF` _(__xyInterleaved_ _,__values_ _,__pointCount_ _) to the item's thread._
```C++
void QAccelPlot::PointCloud::postDataF (
    std::vector< float > && xyInterleaved,
    std::vector< float > && values,
    int pointCount
) 
```




<hr>




### function postDataF {#function-postdataf-22}

_Queues a moved float buffer for assignment on the series' thread._ 
```C++
void QAccelPlot::PointCloud::postDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function resetHoverColor {#function-resethovercolor}

_Unsets the color of the hovered point, so no highlight is drawn._ 
```C++
void QAccelPlot::PointCloud::resetHoverColor () 
```




<hr>




### function setAntialiasingFeather {#function-setantialiasingfeather}

_Sets the antialiasing feather width to_ _feather_ _pixels, clamped to [0, 10]._
```C++
void QAccelPlot::PointCloud::setAntialiasingFeather (
    qreal feather
) 
```




<hr>




### function setColor {#function-setcolor}

_Sets the uniform marker color to_ _color_ _._
```C++
void QAccelPlot::PointCloud::setColor (
    const QColor & color
) 
```




<hr>




### function setData {#function-setdata-19}

_Replaces the points with a list from QML._ 
```C++
Q_INVOKABLE void QAccelPlot::PointCloud::setData (
    const QJSValue & points
) 
```



Each data point is `[x, y]`, `{ x, y }`, or `Qt.point(x, y)`. A coordinate is a number or a `Date`, read as milliseconds since the Unix epoch. `null` marks a missing data point or coordinate and is stored as NaN. An unreadable one is stored as NaN too, and the first one logs a warning. An argument that is not a list logs a warning and changes nothing. Clears per-point values. 


        

<hr>




### function setData {#function-setdata-29}

_Replaces the points with separate lists of X and Y coordinates from QML, read like_ `setData(points)` _._
```C++
Q_INVOKABLE void QAccelPlot::PointCloud::setData (
    const QJSValue & xs,
    const QJSValue & ys
) 
```



If their lengths differ, the shorter one is used. 


        

<hr>




### function setData {#function-setdata-39}

_Replaces all points with_ _points_ _and clears per-point values._
```C++
void QAccelPlot::PointCloud::setData (
    const QList< QPointF > & points
) 
```




<hr>




### function setData {#function-setdata-49}

_Replaces all points with_ _points_ _, such as_`{{x0, y0}, {x1, y1}}` _, and clears per-point values._
```C++
void QAccelPlot::PointCloud::setData (
    std::initializer_list< QPointF > points
) 
```




<hr>




### function setData {#function-setdata-59}

_Sets double-precision positions and per-point_ _values_ _(empty, or exactly__pointCount_ _doubles)._
```C++
void QAccelPlot::PointCloud::setData (
    std::vector< double > && xyInterleaved,
    std::vector< double > && values,
    int pointCount
) 
```




<hr>




### function setData {#function-setdata-69}

_Replaces the series data with_ _count_ _data points copied from an interleaved double array._
```C++
void QAccelPlot::PointCloud::setData (
    const double * data,
    int count
) 
```



See the class description for the data point layout of each series. 


        

<hr>




### function setData {#function-setdata-79}

_Replaces the series data by moving an interleaved double buffer._ 
```C++
void QAccelPlot::PointCloud::setData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function setData {#function-setdata-89}

_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::PointCloud::setData (
    const double * data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setData {#function-setdata-99}

_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::PointCloud::setData (
    std::vector< double > && data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataF {#function-setdataf-15}

_Sets positions and per-point_ _values_ _(empty, or exactly__pointCount_ _floats)._
```C++
void QAccelPlot::PointCloud::setDataF (
    std::vector< float > && xyInterleaved,
    std::vector< float > && values,
    int pointCount
) 
```



Values take half the GPU texture of `setData()` and map onto the colormap at float precision. 


        

<hr>




### function setDataF {#function-setdataf-25}

_Replaces the series data with_ _count_ _data points copied from an interleaved float array._
```C++
void QAccelPlot::PointCloud::setDataF (
    const float * data,
    int count
) 
```




<hr>




### function setDataF {#function-setdataf-35}

_Replaces the series data by moving an interleaved float buffer._ 
```C++
void QAccelPlot::PointCloud::setDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function setDataF {#function-setdataf-45}

_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::PointCloud::setDataF (
    const float * data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataF {#function-setdataf-55}

_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::PointCloud::setDataF (
    std::vector< float > && data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setEnterTransition {#function-setentertransition}

_Sets the transition of added points to_ _transition_ _._
```C++
void QAccelPlot::PointCloud::setEnterTransition (
    EnterExitTransition * transition
) 
```




<hr>




### function setExitTransition {#function-setexittransition}

_Sets the transition of removed points to_ _transition_ _._
```C++
void QAccelPlot::PointCloud::setExitTransition (
    EnterExitTransition * transition
) 
```




<hr>




### function setHoverColor {#function-sethovercolor}

_Sets the color of the hovered point to_ _color_ _. An invalid color removes the highlight._
```C++
void QAccelPlot::PointCloud::setHoverColor (
    const QColor & color
) 
```




<hr>




### function setHoverRadius {#function-sethoverradius}

_Sets the hover pick distance beyond a drawn point to_ _radius_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::PointCloud::setHoverRadius (
    qreal radius
) 
```




<hr>




### function setUpdateTransition {#function-setupdatetransition}

_Sets the transition of kept points to_ _transition_ _._
```C++
void QAccelPlot::PointCloud::setUpdateTransition (
    DataTransition * transition
) 
```




<hr>




### function setValues {#function-setvalues}

_Sets one value per point, kept as a double._ 
```C++
Q_INVOKABLE void QAccelPlot::PointCloud::setValues (
    const QList< qreal > & values
) 
```



An empty list clears values; any other size must equal `count`. Points set as floats are converted to double first. 


        

<hr>




### function updateTransition {#function-updatetransition-22}

_Returns the transition of kept points, or_ `nullptr` _._
```C++
DataTransition * QAccelPlot::PointCloud::updateTransition () const
```




<hr>




### function valueAt {#function-valueat}

_Returns the value of point_ _index_ _, or NaN when out of range or no values are stored._
```C++
Q_INVOKABLE qreal QAccelPlot::PointCloud::valueAt (
    int index
) const
```




<hr>




### function ~PointCloud {#function-pointcloud}

_Destroys the point cloud, ending its animation on the assigned transition._ 
```C++
QAccelPlot::PointCloud::~PointCloud () override
```




<hr>
## Protected Functions Documentation





### function applyDataPoints {#function-applydatapoints}

_Applies new points without values, animating to them when a transition is enabled._ 
```C++
virtual void QAccelPlot::PointCloud::applyDataPoints (
    DataPointInput && input
) override
```



Implements [*QAccelPlot::PlotSeries::applyDataPoints*](classQAccelPlot_1_1PlotSeries.md#function-applydatapoints)


<hr>




### function collectColorValues {#function-collectcolorvalues}

_Passes every point value to_ _range_ _._
```C++
virtual void QAccelPlot::PointCloud::collectColorValues (
    ColorValueRange & range
) override const
```



Implements [*QAccelPlot::ColormappedSeries::collectColorValues*](classQAccelPlot_1_1ColormappedSeries.md#function-collectcolorvalues)


<hr>




### function onAxisScaleChanged {#function-onaxisscalechanged}

_Rebuilds the hover index, because log dimensions map points differently._ 
```C++
virtual void QAccelPlot::PointCloud::onAxisScaleChanged () override
```



Implements [*QAccelPlot::PlotSeries::onAxisScaleChanged*](classQAccelPlot_1_1PlotSeries.md#function-onaxisscalechanged)


<hr>




### function onDataPointsChanged {#function-ondatapointschanged}

_Refreshes the hover index and the value range after the points changed._ 
```C++
virtual void QAccelPlot::PointCloud::onDataPointsChanged (
    const DataUpdate & dataUpdate
) override
```



Implements [*QAccelPlot::PlotSeries::onDataPointsChanged*](classQAccelPlot_1_1PlotSeries.md#function-ondatapointschanged)


<hr>




### function supportsEffect {#function-supportseffect}

_Returns_ `true` _for_`Glow` _and_`FadeTrail` _._
```C++
virtual bool QAccelPlot::PointCloud::supportsEffect (
    const SeriesEffect & effect
) override const
```



Implements [*QAccelPlot::PlotSeries::supportsEffect*](classQAccelPlot_1_1PlotSeries.md#function-supportseffect)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/PointCloud.hpp`

