








# Class QAccelPlot::BarSeries



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**BarSeries**](classQAccelPlot_1_1BarSeries.md)



_A hardware-accelerated QML item that renders a bar chart._ [More...](#detailed-description)

* `#include <BarSeries.hpp>`



Inherits the following classes: [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1BarSeries["QAccelPlot::BarSeries"]

  classQAccelPlot_1_1ColormappedSeries["QAccelPlot::ColormappedSeries"]
  classQAccelPlot_1_1ColormappedSeries --> classQAccelPlot_1_1BarSeries
  click classQAccelPlot_1_1ColormappedSeries "../classQAccelPlot_1_1ColormappedSeries/" "Open QAccelPlot::ColormappedSeries"

  classQAccelPlot_1_1PlotSeries["QAccelPlot::PlotSeries"]
  classQAccelPlot_1_1PlotSeries --> classQAccelPlot_1_1ColormappedSeries
  click classQAccelPlot_1_1PlotSeries "../classQAccelPlot_1_1PlotSeries/" "Open QAccelPlot::PlotSeries"

  external_base_classQAccelPlot_1_1PlotSeries_1["QQuickItem"]
  external_base_classQAccelPlot_1_1PlotSeries_1 --> classQAccelPlot_1_1PlotSeries

```












## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**ColorSource**](#enum-colorsource)  <br>_The part of a bar that the_ `colormap` _maps to its color._ |
| enum  | [**Edge**](#enum-edge)  <br>_An edge of a bar that_ `border.edges` _can stroke, named relative to the bar._ |




## Public Types inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
| enum  | [**LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol)  <br>_Supported default legend symbols._  |
































## Public Properties

| Type | Name |
| ---: | :--- |
| property qreal | [**barOffset**](classQAccelPlot_1_1BarSeries.md#property-baroffset-12)  <br>_Shift of every bar along the position axis in data units, e.g. for grouped bars. Default: 0._  |
| property qreal | [**barWidth**](classQAccelPlot_1_1BarSeries.md#property-barwidth-12)  <br>_Bar width in position-axis data units. Default: 0.8. Clamped to at least 0._  |
| property qreal | [**baselineValue**](classQAccelPlot_1_1BarSeries.md#property-baselinevalue-12)  <br>_Value the bars start from. Default: 0._  |
| property [**BarBorder**](classQAccelPlot_1_1BarBorder.md) \* | [**border**](classQAccelPlot_1_1BarSeries.md#property-border-12)  <br>_Outline inside each bar's edges, e.g._ `border.width: 1` _. Default: black, width 0, all edges._ |
| property QQmlListProperty&lt; [**Category**](classQAccelPlot_1_1Category.md) &gt; | [**categories**](classQAccelPlot_1_1BarSeries.md#property-categories-12)  <br>_The bars' categories. Default: empty._  |
| property QColor | [**color**](classQAccelPlot_1_1BarSeries.md#property-color-12)  <br>_Fill color of bars without a category color. Default:_ `Colors.dark.seriesPrimary` _._ |
| property [**ColorSource**](classQAccelPlot_1_1BarSeries.md#enum-colorsource) | [**colorSource**](classQAccelPlot_1_1BarSeries.md#property-colorsource-12)  <br>_What the_ `colormap` _maps to a bar's color. Default:_`Value` _._ |
| property [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**enterTransition**](classQAccelPlot_1_1BarSeries.md#property-entertransition-12)  <br>_Transition of the bars a data change adds, or_ `nullptr` _to show them at once._ |
| property [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**exitTransition**](classQAccelPlot_1_1BarSeries.md#property-exittransition-12)  <br>_Transition of the bars a data change removes, or_ `nullptr` _to remove them at once._ |
| property QColor | [**hoverColor**](classQAccelPlot_1_1BarSeries.md#property-hovercolor-12)  <br>_Fill color of the bar under the cursor. Unset by default: no highlight._  |
| property int | [**hoveredIndex**](classQAccelPlot_1_1BarSeries.md#property-hoveredindex-12)  <br>_Read-only: index of the bar under the cursor, or -1 when none._  |
| property qreal | [**minimumWidth**](classQAccelPlot_1_1BarSeries.md#property-minimumwidth-12)  <br>_Minimum drawn bar width in pixels, so bars stay visible when zoomed out. Default: 1. Clamped to at least 0._  |
| property Qt::Orientation | [**orientation**](classQAccelPlot_1_1BarSeries.md#property-orientation-12)  <br>_Direction the bars grow in. Default:_ `Qt.Vertical` _, positions on the X axis and values on the Y axis._ |
| property [**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* | [**updateTransition**](classQAccelPlot_1_1BarSeries.md#property-updatetransition-12)  <br>_Transition of the bars a data change keeps, or_ `nullptr` _to move them at once._ |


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
| signal void | [**barOffsetChanged**](classQAccelPlot_1_1BarSeries.md#signal-baroffsetchanged)  <br>_Emitted when the barOffset property changes._  |
| signal void | [**barWidthChanged**](classQAccelPlot_1_1BarSeries.md#signal-barwidthchanged)  <br>_Emitted when the barWidth property changes._  |
| signal void | [**baselineValueChanged**](classQAccelPlot_1_1BarSeries.md#signal-baselinevaluechanged)  <br>_Emitted when the baselineValue property changes._  |
| signal void | [**categoriesChanged**](classQAccelPlot_1_1BarSeries.md#signal-categorieschanged)  <br>_Emitted when a category is added, removed, or edited._  |
| signal void | [**colorChanged**](classQAccelPlot_1_1BarSeries.md#signal-colorchanged)  <br>_Emitted when the color property changes._  |
| signal void | [**colorSourceChanged**](classQAccelPlot_1_1BarSeries.md#signal-colorsourcechanged)  <br>_Emitted when the colorSource property changes._  |
| signal void | [**enterTransitionChanged**](classQAccelPlot_1_1BarSeries.md#signal-entertransitionchanged)  <br>_Emitted when the enterTransition property changes._  |
| signal void | [**exitTransitionChanged**](classQAccelPlot_1_1BarSeries.md#signal-exittransitionchanged)  <br>_Emitted when the exitTransition property changes._  |
| signal void | [**hoverColorChanged**](classQAccelPlot_1_1BarSeries.md#signal-hovercolorchanged)  <br>_Emitted when the hoverColor property changes._  |
| signal void | [**hoveredIndexChanged**](classQAccelPlot_1_1BarSeries.md#signal-hoveredindexchanged)  <br>_Emitted when the hovered bar index changes._  |
| signal void | [**minimumWidthChanged**](classQAccelPlot_1_1BarSeries.md#signal-minimumwidthchanged)  <br>_Emitted when the minimumWidth property changes._  |
| signal void | [**orientationChanged**](classQAccelPlot_1_1BarSeries.md#signal-orientationchanged)  <br>_Emitted when the orientation property changes._  |
| signal void | [**updateTransitionChanged**](classQAccelPlot_1_1BarSeries.md#signal-updatetransitionchanged)  <br>_Emitted when the updateTransition property changes._  |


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
|   | [**BarSeries**](#function-barseries) (QQuickItem \* parent=nullptr) <br>_A combination of_ `Edge` _values._ |
|  Q\_INVOKABLE QVariantMap | [**barAt**](#function-barat) (int index) const<br>_Returns bar_ _index_ _as an object with_`position` _and_`value` _, or_`from` _,_`to` _, and_`value` _for a ranged bar._ |
|  Q\_INVOKABLE int | [**barIndexAt**](#function-barindexat) (const QPointF & position) const<br>_Returns the index of the topmost bar under item position_ _position_ _, or -1._ |
|  qreal | [**barOffset**](#function-baroffset-22) () const<br>_Returns the shift of every bar along the position axis in data units._  |
|  qreal | [**barWidth**](#function-barwidth-22) () const<br>_Returns the bar width in position-axis data units._  |
|  qreal | [**baselineValue**](#function-baselinevalue-22) () const<br>_Returns the value the bars start from._  |
|  [**BarBorder**](classQAccelPlot_1_1BarBorder.md) \* | [**border**](#function-border-22) () const<br>_Returns the grouped outline settings. The object is owned by the series._  |
|  QQmlListProperty&lt; [**Category**](classQAccelPlot_1_1Category.md) &gt; | [**categories**](#function-categories-22) () <br>_Returns the categories as a QML list._  |
| virtual Q\_INVOKABLE void | [**clearData**](#function-cleardata) () override<br>_Removes all bars._  |
|  QColor | [**color**](#function-color-22) () const<br>_Returns the bar fill color._  |
|  [**ColorSource**](classQAccelPlot_1_1BarSeries.md#enum-colorsource) | [**colorSource**](#function-colorsource-22) () const<br>_Returns what the colormap maps to a bar's color._  |
|  bool | [**contains**](#function-contains) (const QPointF & point) override const<br>_Returns_ `true` _when a bar lies under item position__point_ _._ |
|  [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**enterTransition**](#function-entertransition-22) () const<br>_Returns the transition of added bars, or_ `nullptr` _._ |
|  [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* | [**exitTransition**](#function-exittransition-22) () const<br>_Returns the transition of removed bars, or_ `nullptr` _._ |
|  QColor | [**hoverColor**](#function-hovercolor-22) () const<br>_Returns the fill color of the hovered bar, or an invalid color while unset._  |
|  int | [**hoveredIndex**](#function-hoveredindex-22) () const<br>_Returns the index of the hovered bar, or -1 if none._  |
| virtual QList&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntries**](#function-legendentries) () override const<br>_Returns one legend entry per category, or the_ `legendEntry()` _when there are no categories or a_`colormap` _is assigned._ |
| virtual std::optional&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntry**](#function-legendentry) () override const<br>_Returns the legend entry: the symbol and color of the bars._  |
|  qreal | [**minimumWidth**](#function-minimumwidth-22) () const<br>_Returns the minimum drawn bar width in pixels._  |
|  Qt::Orientation | [**orientation**](#function-orientation-22) () const<br>_Returns the direction the bars grow in._  |
|  void | [**postData**](#function-postdata-12) (std::vector&lt; double &gt; && data, std::vector&lt; int &gt; && categories, int barCount) <br>_Thread-safe: queues_ `setData` _(__data_ _,__categories_ _,__barCount_ _) to the item's thread._ |
|  void | [**postData**](#function-postdata-22) (std::vector&lt; double &gt; && data, int count) <br>_Queues a moved double buffer for assignment on the series' thread._  |
|  void | [**postDataF**](#function-postdataf-12) (std::vector&lt; float &gt; && data, std::vector&lt; int &gt; && categories, int barCount) <br>_Thread-safe: queues_ `setDataF` _(__data_ _,__categories_ _,__barCount_ _) to the item's thread._ |
|  void | [**postDataF**](#function-postdataf-22) (std::vector&lt; float &gt; && data, int count) <br>_Queues a moved float buffer for assignment on the series' thread._  |
|  void | [**postRangedData**](#function-postrangeddata) (std::vector&lt; double &gt; && data, int barCount) <br>_Thread-safe: queues_ `setRangedData` _(__data_ _,__barCount_ _) to the item's thread._ |
|  Q\_INVOKABLE void | [**replaceData**](#function-replacedata-12) (int index, qreal position, qreal value) <br>_Replaces bar_ _index_ _with (__position_ _,__value_ _), keeping its category. Triggers a redraw._ |
|  Q\_INVOKABLE void | [**replaceData**](#function-replacedata-22) (int index, qreal position, qreal value, const QVariant & category) <br>_Like_ `replaceData` _(__index_ _,__position_ _,__value_ _) and also sets the bar's category to__category_ _._ |
|  void | [**resetHoverColor**](#function-resethovercolor) () <br>_Unsets the fill color of the hovered bar, so no highlight is drawn._  |
|  void | [**setBarOffset**](#function-setbaroffset) (qreal offset) <br>_Sets the shift of every bar along the position axis to_ _offset_ _data units; ignores NaN and infinity._ |
|  void | [**setBarWidth**](#function-setbarwidth) (qreal width) <br>_Sets the bar width to_ _width_ _data units. Negative values are clamped to 0._ |
|  void | [**setBaselineValue**](#function-setbaselinevalue) (qreal baselineValue) <br>_Sets the value the bars start from to_ _baselineValue_ _. NaN is ignored._ |
|  void | [**setCategories**](#function-setcategories) (const QList&lt; [**Category**](classQAccelPlot_1_1Category.md) \* &gt; & categories) <br>_Replaces the categories with_ _categories_ _. The series does not take ownership._ |
|  void | [**setColor**](#function-setcolor) (const QColor & color) <br>_Sets the fill color to_ _color_ _._ |
|  void | [**setColorSource**](#function-setcolorsource) ([**ColorSource**](classQAccelPlot_1_1BarSeries.md#enum-colorsource) source) <br>_Sets what the colormap maps to a bar's color to_ _source_ _._ |
|  Q\_INVOKABLE void | [**setData**](#function-setdata-16) (const QVariantList & bars) <br>_Loads bars from_ _bars_ _, a QML list of numbers or objects._ |
|  void | [**setData**](#function-setdata-26) (std::vector&lt; double &gt; && data, std::vector&lt; int &gt; && categories, int barCount) <br>_Moves_ _data_ _and per-bar category values__categories_ _(empty, or exactly__barCount_ _) into the series._ |
|  void | [**setData**](#function-setdata-36) (const double \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved double array._ |
|  void | [**setData**](#function-setdata-46) (std::vector&lt; double &gt; && data, int count) <br>_Replaces the series data by moving an interleaved double buffer._  |
|  void | [**setData**](#function-setdata-56) (const double \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setData**](#function-setdata-66) (std::vector&lt; double &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](#function-setdataf-15) (std::vector&lt; float &gt; && data, std::vector&lt; int &gt; && categories, int barCount) <br>_Like_ `setDataF` _(__data_ _,__barCount_ _) and also moves per-bar category values__categories_ _(empty, or exactly__barCount_ _) into the series._ |
|  void | [**setDataF**](#function-setdataf-25) (const float \* data, int count) <br>_Replaces the series data with_ _count_ _data points copied from an interleaved float array._ |
|  void | [**setDataF**](#function-setdataf-35) (std::vector&lt; float &gt; && data, int count) <br>_Replaces the series data by moving an interleaved float buffer._  |
|  void | [**setDataF**](#function-setdataf-45) (const float \* data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  void | [**setDataF**](#function-setdataf-55) (std::vector&lt; float &gt; && data, int count, const [**DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) & bounds) <br>_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._ |
|  Q\_INVOKABLE void | [**setDataPointCategories**](#function-setdatapointcategories) (const QVariantList & categories) <br>_Sets one category per bar, each a category_ `value` _or_`name` _._ |
|  void | [**setEnterTransition**](#function-setentertransition) ([**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* transition) <br>_Sets the transition of added bars to_ _transition_ _._ |
|  void | [**setExitTransition**](#function-setexittransition) ([**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) \* transition) <br>_Sets the transition of removed bars to_ _transition_ _._ |
|  void | [**setHoverColor**](#function-sethovercolor) (const QColor & color) <br>_Sets the fill color of the hovered bar to_ _color_ _. An invalid color removes the highlight._ |
|  void | [**setMinimumWidth**](#function-setminimumwidth) (qreal width) <br>_Sets the minimum drawn bar width to_ _width_ _pixels. Negative values are clamped to 0._ |
|  void | [**setOrientation**](#function-setorientation) (Qt::Orientation orientation) <br>_Sets the direction the bars grow in to_ _orientation_ _._ |
|  void | [**setRangedData**](#function-setrangeddata-12) (std::vector&lt; double &gt; && data, int barCount) <br>_Moves ranged bars into the series:_ _data_ _holds__barCount_ _× 3 doubles (from, to, value). Clears categories._ |
|  void | [**setRangedData**](#function-setrangeddata-22) (std::vector&lt; double &gt; && data, std::vector&lt; int &gt; && categories, int barCount) <br>_Like_ `setRangedData` _(__data_ _,__barCount_ _) and also moves per-bar category values__categories_ _(empty, or exactly__barCount_ _) into the series._ |
|  void | [**setUpdateTransition**](#function-setupdatetransition) ([**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* transition) <br>_Sets the transition of kept bars to_ _transition_ _._ |
|  [**DataTransition**](classQAccelPlot_1_1DataTransition.md) \* | [**updateTransition**](#function-updatetransition-22) () const<br>_Returns the transition of kept bars, or_ `nullptr` _._ |
|   | [**~BarSeries**](#function-barseries) () override<br>_Destroys the series, ending its animation on the assigned transition._  |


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
| virtual void | [**applyDataPoints**](#function-applydatapoints) ([**DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) && input) override<br>_Applies new (position, value) bars, animating to them when a transition is enabled._  |
| virtual void | [**collectColorValues**](#function-collectcolorvalues) ([**ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md) & range) override const<br>_Passes the_ `colorSource` _value of every bar to__range_ _while a colormap is assigned._ |
| virtual [**DataRanges**](structQAccelPlot_1_1PlotSeries_1_1DataRanges.md) | [**computeDataRanges**](#function-computedataranges) () override const<br>_Scans the records for their ranges. The default implementation scans the data points._  |
| virtual [**DataPointStore::Ranges**](classQAccelPlot_1_1DataPointStore.md#typedef-ranges) | [**dataPointRanges**](#function-datapointranges) (int first, int last) override const<br>_Returns the ranges bars [_ _first_ _,__last_ _) add to the data ranges, as_`computeDataRanges()` _includes them._ |
| virtual int | [**dataPointValueCount**](#function-datapointvaluecount) () override const<br>_Returns 2:_ `setData()` _and_`setDataF()` _take (position, value) bars, whatever the current layout._ |
| virtual [**Internal::FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) | [**fitRoom**](#function-fitroom) (Qt::Orientation dimension) override const<br>_Asks for room at the smallest bar when the value axis cannot place_ `baselineValue` _, or at the largest one for_`+Infinity` _._ |
|  void | [**hoverEnterEvent**](#function-hoverenterevent) (QHoverEvent \* event) override<br> |
|  void | [**hoverLeaveEvent**](#function-hoverleaveevent) (QHoverEvent \* event) override<br> |
|  void | [**hoverMoveEvent**](#function-hovermoveevent) (QHoverEvent \* event) override<br> |
| virtual [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**inspectionRecord**](#function-inspectionrecord) (int index) override const<br>_Returns the bar at_ _index_ _with its position, value, and category._ |
| virtual [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**inspectionRecordAt**](#function-inspectionrecordat) (const QPointF & position) override const<br>_Returns the bar drawn at the series-local_ _position_ _._ |
| virtual void | [**onAxisScaleChanged**](#function-onaxisscalechanged) () override<br>_Repaints with the coordinates mapped for the new scale._  |
| virtual void | [**onDataPointsChanged**](#function-ondatapointschanged) (const [**DataUpdate**](structQAccelPlot_1_1PlotSeries_1_1DataUpdate.md) & dataUpdate) override<br>_Refreshes the vertices, the hover index, and the value range after the bars changed._  |
| virtual bool | [**recordInspectionSupported**](#function-recordinspectionsupported) () override const<br>_Returns true: bars are inspected as records._  |
| virtual bool | [**supportsEffect**](#function-supportseffect) (const [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) & effect) override const<br>_Returns_ `true` _for_`Glow` _._ |
|  QSGNode \* | [**updatePaintNode**](#function-updatepaintnode) (QSGNode \* oldNode, UpdatePaintNodeData \*) override<br> |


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


Each bar is a (position, value) pair. A vertical bar is centered on `position` along the X axis and spans from `baselineValue` to `value` along the Y axis; `orientation` `Qt.Horizontal` swaps the axes. Bars are uploaded to the GPU as a float data texture of two floats per bar, and `barWidth`, `barOffset`, and `baselineValue` are applied in the shader, so changing them does not re-upload the data. The `setData()` overloads keep doubles and upload them relative to an origin near the viewport, so large positions such as epoch timestamps stay precise.


Bars with a NaN or infinite position, or a NaN value, are not drawn or hovered. An infinite value extends the bar to the plot edge. Values below `baselineValue` extend the bar the other way.


A ranged bar is a (from, to, value) triple that spans from `from` to `to` along the position axis, e.g. a histogram bin. `barWidth` and `barOffset` do not apply to ranged bars. A ranged bar with a NaN edge is not drawn, and an infinite edge extends it to the plot edge. A series holds either ranged bars or (position, value) bars.


Each bar can carry a `category`. List the categories in `categories` as `Category` objects, as in `QAccelPlot.Category { value: 0; name : "Loss"; color : "red" }`. A bar is filled with the color of the category whose `value` equals its `category`. Bars without a category, or whose category has no color or is not listed, use `color`. The legend shows one row per category unless a `colormap` is assigned.


For grouped bars, use one series per group with a narrower `barWidth` and a different `barOffset`.


Set `antialiasing` to smooth edges that fall between pixels. It is off by default because bars that touch, such as histogram bins, then show faint seams.




**
**

Assign a `colormap` to color each bar by `colorSource:` its `value`, or its `position`. The position of a ranged bar is the middle of its edges as the colormap places them, and `barOffset` does not apply. A colormap with at least two stops overrides `color` and the category colors, and `hoverColor` still marks the hovered bar. Sources past the value range or a threshold take the colormap's `Colormap::extremes` colors, as `ColormapExtremes` describes. A bar whose source the colormap cannot map, such as an infinite one or a non-positive one under `Colormap::logScale`, takes `ColormapExtremes::invalidColor`, and keeps `color` or its category color while that is unset. Such a bar does not count toward an unset bound of the value range. Sources reach the colormap as the origin-relative floats the bars upload, so a source closer to a bound or threshold than their float spacing, such as 1e-4 past one near 1e6 in data that starts at 0, may take the ramp color. Bars can be histogram bins colored by their bin, with a `ColorBar` or the position axis as the key:



```C++
QAccelPlot.BarSeries {
    orientation: Qt.Horizontal
    colorSource: QAccelPlot.BarSeries.Position
    colormap: QAccelPlot.Colormap { preset: QAccelPlot.Colormap.Viridis }
}
```



The value range is scanned only while a colormap is assigned, so streaming bars without one does not scan them. Without a colormap, `dataValueMin` and `dataValueMax` are 0 and 1.




**
**

`enterTransition` animates added bars, `updateTransition` kept bars, and `exitTransition` removed bars, matched by index. A `GrowTransition` grows bars from `baselineValue`, or from the viewport edge the bars are drawn from when the value axis cannot place the baseline: infinite, or at or below 0 on a log axis. Bars that change between ranged and (position, value) all enter. `count`, `barAt()`, the data ranges, hover, and inspection use the new data from the start of the animation. When a transition animates the change, the `setDataF()` overloads store doubles. `replaceData()` and replacing, clearing, or canceling a transition skip to the new data; `clearData()` runs the exit transition.




**
**

At most 16,777,216 (2^24) bars are drawn, because the shader indexes them in single precision. GPUs with a maximum texture size below 8192 may draw fewer. Bars beyond the limit are not drawn, and a warning is logged.




**See also:** [**RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md), [**Axis**](classQAccelPlot_1_1Axis.md), [**Colormap**](classQAccelPlot_1_1Colormap.md), [**ColorBar**](classQAccelPlot_1_1ColorBar.md), [**MorphTransition**](classQAccelPlot_1_1MorphTransition.md), [**DrawTransition**](classQAccelPlot_1_1DrawTransition.md), [**GrowTransition**](classQAccelPlot_1_1GrowTransition.md) 



    
## Public Types Documentation





### enum ColorSource {#enum-colorsource}

_The part of a bar that the_ `colormap` _maps to its color._
```C++
enum QAccelPlot::BarSeries::ColorSource {
    Value,
    Position
};
```




<hr>




### enum Edge {#enum-edge}

_An edge of a bar that_ `border.edges` _can stroke, named relative to the bar._
```C++
enum QAccelPlot::BarSeries::Edge {
    ValueEdge = 0x1,
    BaseEdge = 0x2,
    Sides = 0x4,
    AllEdges = ValueEdge | BaseEdge | Sides
};
```




<hr>
## Public Properties Documentation





### property barOffset {#property-baroffset-12}

_Shift of every bar along the position axis in data units, e.g. for grouped bars. Default: 0._ 
```C++
qreal QAccelPlot::BarSeries::barOffset;
```




<hr>




### property barWidth {#property-barwidth-12}

_Bar width in position-axis data units. Default: 0.8. Clamped to at least 0._ 
```C++
qreal QAccelPlot::BarSeries::barWidth;
```




<hr>




### property baselineValue {#property-baselinevalue-12}

_Value the bars start from. Default: 0._ 
```C++
qreal QAccelPlot::BarSeries::baselineValue;
```



`-Infinity`, or a non-positive baseline on a logarithmic value axis, starts the bars at the plot edge. `Axis::rescaleToData()` then leaves room below the smallest bar. 


        

<hr>




### property border {#property-border-12}

_Outline inside each bar's edges, e.g._ `border.width: 1` _. Default: black, width 0, all edges._
```C++
BarBorder* QAccelPlot::BarSeries::border;
```



`border.edges` picks the edges it strokes, such as only the value end with `border.edges:  BarSeries.ValueEdge`. `BarBorder` describes the edges and how the outline fits small bars. 


        

<hr>




### property categories {#property-categories-12}

_The bars' categories. Default: empty._ 
```C++
QQmlListProperty<Category> QAccelPlot::BarSeries::categories;
```



The first of categories that share a value or a name wins, and the others log a warning. Edits to a listed `Category` apply at once. 


        

<hr>




### property color {#property-color-12}

_Fill color of bars without a category color. Default:_ `Colors.dark.seriesPrimary` _._
```C++
QColor QAccelPlot::BarSeries::color;
```




<hr>




### property colorSource {#property-colorsource-12}

_What the_ `colormap` _maps to a bar's color. Default:_`Value` _._
```C++
ColorSource QAccelPlot::BarSeries::colorSource;
```




<hr>




### property enterTransition {#property-entertransition-12}

_Transition of the bars a data change adds, or_ `nullptr` _to show them at once._
```C++
EnterExitTransition* QAccelPlot::BarSeries::enterTransition;
```




<hr>




### property exitTransition {#property-exittransition-12}

_Transition of the bars a data change removes, or_ `nullptr` _to remove them at once._
```C++
EnterExitTransition* QAccelPlot::BarSeries::exitTransition;
```




<hr>




### property hoverColor {#property-hovercolor-12}

_Fill color of the bar under the cursor. Unset by default: no highlight._ 
```C++
QColor QAccelPlot::BarSeries::hoverColor;
```



Reads an invalid color while unset; assign `undefined` to remove the highlight. 


        

<hr>




### property hoveredIndex {#property-hoveredindex-12}

_Read-only: index of the bar under the cursor, or -1 when none._ 
```C++
int QAccelPlot::BarSeries::hoveredIndex;
```




<hr>




### property minimumWidth {#property-minimumwidth-12}

_Minimum drawn bar width in pixels, so bars stay visible when zoomed out. Default: 1. Clamped to at least 0._ 
```C++
qreal QAccelPlot::BarSeries::minimumWidth;
```




<hr>




### property orientation {#property-orientation-12}

_Direction the bars grow in. Default:_ `Qt.Vertical` _, positions on the X axis and values on the Y axis._
```C++
Qt::Orientation QAccelPlot::BarSeries::orientation;
```




<hr>




### property updateTransition {#property-updatetransition-12}

_Transition of the bars a data change keeps, or_ `nullptr` _to move them at once._
```C++
DataTransition* QAccelPlot::BarSeries::updateTransition;
```




<hr>
## Public Signals Documentation





### signal barOffsetChanged {#signal-baroffsetchanged}

_Emitted when the barOffset property changes._ 
```C++
void QAccelPlot::BarSeries::barOffsetChanged;
```




<hr>




### signal barWidthChanged {#signal-barwidthchanged}

_Emitted when the barWidth property changes._ 
```C++
void QAccelPlot::BarSeries::barWidthChanged;
```




<hr>




### signal baselineValueChanged {#signal-baselinevaluechanged}

_Emitted when the baselineValue property changes._ 
```C++
void QAccelPlot::BarSeries::baselineValueChanged;
```




<hr>




### signal categoriesChanged {#signal-categorieschanged}

_Emitted when a category is added, removed, or edited._ 
```C++
void QAccelPlot::BarSeries::categoriesChanged;
```




<hr>




### signal colorChanged {#signal-colorchanged}

_Emitted when the color property changes._ 
```C++
void QAccelPlot::BarSeries::colorChanged;
```




<hr>




### signal colorSourceChanged {#signal-colorsourcechanged}

_Emitted when the colorSource property changes._ 
```C++
void QAccelPlot::BarSeries::colorSourceChanged;
```




<hr>




### signal enterTransitionChanged {#signal-entertransitionchanged}

_Emitted when the enterTransition property changes._ 
```C++
void QAccelPlot::BarSeries::enterTransitionChanged;
```




<hr>




### signal exitTransitionChanged {#signal-exittransitionchanged}

_Emitted when the exitTransition property changes._ 
```C++
void QAccelPlot::BarSeries::exitTransitionChanged;
```




<hr>




### signal hoverColorChanged {#signal-hovercolorchanged}

_Emitted when the hoverColor property changes._ 
```C++
void QAccelPlot::BarSeries::hoverColorChanged;
```




<hr>




### signal hoveredIndexChanged {#signal-hoveredindexchanged}

_Emitted when the hovered bar index changes._ 
```C++
void QAccelPlot::BarSeries::hoveredIndexChanged;
```




<hr>




### signal minimumWidthChanged {#signal-minimumwidthchanged}

_Emitted when the minimumWidth property changes._ 
```C++
void QAccelPlot::BarSeries::minimumWidthChanged;
```




<hr>




### signal orientationChanged {#signal-orientationchanged}

_Emitted when the orientation property changes._ 
```C++
void QAccelPlot::BarSeries::orientationChanged;
```




<hr>




### signal updateTransitionChanged {#signal-updatetransitionchanged}

_Emitted when the updateTransition property changes._ 
```C++
void QAccelPlot::BarSeries::updateTransitionChanged;
```




<hr>
## Public Functions Documentation





### function BarSeries {#function-barseries}

_A combination of_ `Edge` _values._
```C++
explicit QAccelPlot::BarSeries::BarSeries (
    QQuickItem * parent=nullptr
) 
```



Constructs a [**BarSeries**](classQAccelPlot_1_1BarSeries.md) with the given _parent_. 


        

<hr>




### function barAt {#function-barat}

_Returns bar_ _index_ _as an object with_`position` _and_`value` _, or_`from` _,_`to` _, and_`value` _for a ranged bar._
```C++
Q_INVOKABLE QVariantMap QAccelPlot::BarSeries::barAt (
    int index
) const
```



Includes `category` when the bars have categories, and `categoryName` when that category has a name. Returns an empty object when _index_ is out of range. 


        

<hr>




### function barIndexAt {#function-barindexat}

_Returns the index of the topmost bar under item position_ _position_ _, or -1._
```C++
Q_INVOKABLE int QAccelPlot::BarSeries::barIndexAt (
    const QPointF & position
) const
```




<hr>




### function barOffset {#function-baroffset-22}

_Returns the shift of every bar along the position axis in data units._ 
```C++
qreal QAccelPlot::BarSeries::barOffset () const
```




<hr>




### function barWidth {#function-barwidth-22}

_Returns the bar width in position-axis data units._ 
```C++
qreal QAccelPlot::BarSeries::barWidth () const
```




<hr>




### function baselineValue {#function-baselinevalue-22}

_Returns the value the bars start from._ 
```C++
qreal QAccelPlot::BarSeries::baselineValue () const
```




<hr>




### function border {#function-border-22}

_Returns the grouped outline settings. The object is owned by the series._ 
```C++
BarBorder * QAccelPlot::BarSeries::border () const
```



Include `QAccelPlot/series/BarBorder.hpp` to use it from C++. 


        

<hr>




### function categories {#function-categories-22}

_Returns the categories as a QML list._ 
```C++
QQmlListProperty< Category > QAccelPlot::BarSeries::categories () 
```




<hr>




### function clearData {#function-cleardata}

_Removes all bars._ 
```C++
virtual Q_INVOKABLE void QAccelPlot::BarSeries::clearData () override
```



Implements [*QAccelPlot::PlotSeries::clearData*](classQAccelPlot_1_1PlotSeries.md#function-cleardata)


<hr>




### function color {#function-color-22}

_Returns the bar fill color._ 
```C++
QColor QAccelPlot::BarSeries::color () const
```




<hr>




### function colorSource {#function-colorsource-22}

_Returns what the colormap maps to a bar's color._ 
```C++
ColorSource QAccelPlot::BarSeries::colorSource () const
```




<hr>




### function contains {#function-contains}

_Returns_ `true` _when a bar lies under item position__point_ _._
```C++
bool QAccelPlot::BarSeries::contains (
    const QPointF & point
) override const
```



Hover delivery uses this test, so stacked series underneath still receive hover events outside the bars. 


        

<hr>




### function enterTransition {#function-entertransition-22}

_Returns the transition of added bars, or_ `nullptr` _._
```C++
EnterExitTransition * QAccelPlot::BarSeries::enterTransition () const
```




<hr>




### function exitTransition {#function-exittransition-22}

_Returns the transition of removed bars, or_ `nullptr` _._
```C++
EnterExitTransition * QAccelPlot::BarSeries::exitTransition () const
```




<hr>




### function hoverColor {#function-hovercolor-22}

_Returns the fill color of the hovered bar, or an invalid color while unset._ 
```C++
QColor QAccelPlot::BarSeries::hoverColor () const
```




<hr>




### function hoveredIndex {#function-hoveredindex-22}

_Returns the index of the hovered bar, or -1 if none._ 
```C++
int QAccelPlot::BarSeries::hoveredIndex () const
```




<hr>




### function legendEntries {#function-legendentries}

_Returns one legend entry per category, or the_ `legendEntry()` _when there are no categories or a_`colormap` _is assigned._
```C++
virtual QList< LegendEntry > QAccelPlot::BarSeries::legendEntries () override const
```



Implements [*QAccelPlot::PlotSeries::legendEntries*](classQAccelPlot_1_1PlotSeries.md#function-legendentries)


<hr>




### function legendEntry {#function-legendentry}

_Returns the legend entry: the symbol and color of the bars._ 
```C++
virtual std::optional< LegendEntry > QAccelPlot::BarSeries::legendEntry () override const
```



Implements [*QAccelPlot::PlotSeries::legendEntry*](classQAccelPlot_1_1PlotSeries.md#function-legendentry)


<hr>




### function minimumWidth {#function-minimumwidth-22}

_Returns the minimum drawn bar width in pixels._ 
```C++
qreal QAccelPlot::BarSeries::minimumWidth () const
```




<hr>




### function orientation {#function-orientation-22}

_Returns the direction the bars grow in._ 
```C++
Qt::Orientation QAccelPlot::BarSeries::orientation () const
```




<hr>




### function postData {#function-postdata-12}

_Thread-safe: queues_ `setData` _(__data_ _,__categories_ _,__barCount_ _) to the item's thread._
```C++
void QAccelPlot::BarSeries::postData (
    std::vector< double > && data,
    std::vector< int > && categories,
    int barCount
) 
```




<hr>




### function postData {#function-postdata-22}

_Queues a moved double buffer for assignment on the series' thread._ 
```C++
void QAccelPlot::BarSeries::postData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function postDataF {#function-postdataf-12}

_Thread-safe: queues_ `setDataF` _(__data_ _,__categories_ _,__barCount_ _) to the item's thread._
```C++
void QAccelPlot::BarSeries::postDataF (
    std::vector< float > && data,
    std::vector< int > && categories,
    int barCount
) 
```




<hr>




### function postDataF {#function-postdataf-22}

_Queues a moved float buffer for assignment on the series' thread._ 
```C++
void QAccelPlot::BarSeries::postDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function postRangedData {#function-postrangeddata}

_Thread-safe: queues_ `setRangedData` _(__data_ _,__barCount_ _) to the item's thread._
```C++
void QAccelPlot::BarSeries::postRangedData (
    std::vector< double > && data,
    int barCount
) 
```




<hr>




### function replaceData {#function-replacedata-12}

_Replaces bar_ _index_ _with (__position_ _,__value_ _), keeping its category. Triggers a redraw._
```C++
Q_INVOKABLE void QAccelPlot::BarSeries::replaceData (
    int index,
    qreal position,
    qreal value
) 
```



An _index_ out of range, or ranged bars, log a warning and change nothing. 


        

<hr>




### function replaceData {#function-replacedata-22}

_Like_ `replaceData` _(__index_ _,__position_ _,__value_ _) and also sets the bar's category to__category_ _._
```C++
Q_INVOKABLE void QAccelPlot::BarSeries::replaceData (
    int index,
    qreal position,
    qreal value,
    const QVariant & category
) 
```



_category_ is a category `value` or `name`; `null` leaves the bar without a category. Any other value does too and logs a warning. 


        

<hr>




### function resetHoverColor {#function-resethovercolor}

_Unsets the fill color of the hovered bar, so no highlight is drawn._ 
```C++
void QAccelPlot::BarSeries::resetHoverColor () 
```




<hr>




### function setBarOffset {#function-setbaroffset}

_Sets the shift of every bar along the position axis to_ _offset_ _data units; ignores NaN and infinity._
```C++
void QAccelPlot::BarSeries::setBarOffset (
    qreal offset
) 
```




<hr>




### function setBarWidth {#function-setbarwidth}

_Sets the bar width to_ _width_ _data units. Negative values are clamped to 0._
```C++
void QAccelPlot::BarSeries::setBarWidth (
    qreal width
) 
```




<hr>




### function setBaselineValue {#function-setbaselinevalue}

_Sets the value the bars start from to_ _baselineValue_ _. NaN is ignored._
```C++
void QAccelPlot::BarSeries::setBaselineValue (
    qreal baselineValue
) 
```




<hr>




### function setCategories {#function-setcategories}

_Replaces the categories with_ _categories_ _. The series does not take ownership._
```C++
void QAccelPlot::BarSeries::setCategories (
    const QList< Category * > & categories
) 
```




<hr>




### function setColor {#function-setcolor}

_Sets the fill color to_ _color_ _._
```C++
void QAccelPlot::BarSeries::setColor (
    const QColor & color
) 
```




<hr>




### function setColorSource {#function-setcolorsource}

_Sets what the colormap maps to a bar's color to_ _source_ _._
```C++
void QAccelPlot::BarSeries::setColorSource (
    ColorSource source
) 
```




<hr>




### function setData {#function-setdata-16}

_Loads bars from_ _bars_ _, a QML list of numbers or objects._
```C++
Q_INVOKABLE void QAccelPlot::BarSeries::setData (
    const QVariantList & bars
) 
```



A number is the value of a bar at position = its list index. An object has `position`, `value`, and an optional `category:` a category `value` or `name`, with names resolved against `categories` now. A missing `position` is the list index; a missing `value` is NaN. Any other `category` is ignored with a warning.


When any object has `from` or `to`, all bars are ranged: each object has `from`, `to`, `value`, and an optional `category`, and a missing `from` or `to` is NaN.


A `Date` is read as milliseconds since the Unix epoch, and a `QDate` in a list from C++ as its midnight in UTC. Any other coordinate that is not a number is NaN, and the first one logs a warning. 


        

<hr>




### function setData {#function-setdata-26}

_Moves_ _data_ _and per-bar category values__categories_ _(empty, or exactly__barCount_ _) into the series._
```C++
void QAccelPlot::BarSeries::setData (
    std::vector< double > && data,
    std::vector< int > && categories,
    int barCount
) 
```




<hr>




### function setData {#function-setdata-36}

_Replaces the series data with_ _count_ _data points copied from an interleaved double array._
```C++
void QAccelPlot::BarSeries::setData (
    const double * data,
    int count
) 
```



See the class description for the data point layout of each series. 


        

<hr>




### function setData {#function-setdata-46}

_Replaces the series data by moving an interleaved double buffer._ 
```C++
void QAccelPlot::BarSeries::setData (
    std::vector< double > && data,
    int count
) 
```




<hr>




### function setData {#function-setdata-56}

_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::BarSeries::setData (
    const double * data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setData {#function-setdata-66}

_Like_ `setData` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::BarSeries::setData (
    std::vector< double > && data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataF {#function-setdataf-15}

_Like_ `setDataF` _(__data_ _,__barCount_ _) and also moves per-bar category values__categories_ _(empty, or exactly__barCount_ _) into the series._
```C++
void QAccelPlot::BarSeries::setDataF (
    std::vector< float > && data,
    std::vector< int > && categories,
    int barCount
) 
```




<hr>




### function setDataF {#function-setdataf-25}

_Replaces the series data with_ _count_ _data points copied from an interleaved float array._
```C++
void QAccelPlot::BarSeries::setDataF (
    const float * data,
    int count
) 
```




<hr>




### function setDataF {#function-setdataf-35}

_Replaces the series data by moving an interleaved float buffer._ 
```C++
void QAccelPlot::BarSeries::setDataF (
    std::vector< float > && data,
    int count
) 
```




<hr>




### function setDataF {#function-setdataf-45}

_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::BarSeries::setDataF (
    const float * data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataF {#function-setdataf-55}

_Like_ `setDataF` _(__data_ _,__count_ _), with the data ranges given as__bounds_ _instead of scanned for._
```C++
void QAccelPlot::BarSeries::setDataF (
    std::vector< float > && data,
    int count,
    const DataBounds & bounds
) 
```




<hr>




### function setDataPointCategories {#function-setdatapointcategories}

_Sets one category per bar, each a category_ `value` _or_`name` _._
```C++
Q_INVOKABLE void QAccelPlot::BarSeries::setDataPointCategories (
    const QVariantList & categories
) 
```



An empty list clears them; any other size must equal `count`. `null` leaves its bar without a category. Any other value does too and logs a warning. 


        

<hr>




### function setEnterTransition {#function-setentertransition}

_Sets the transition of added bars to_ _transition_ _._
```C++
void QAccelPlot::BarSeries::setEnterTransition (
    EnterExitTransition * transition
) 
```




<hr>




### function setExitTransition {#function-setexittransition}

_Sets the transition of removed bars to_ _transition_ _._
```C++
void QAccelPlot::BarSeries::setExitTransition (
    EnterExitTransition * transition
) 
```




<hr>




### function setHoverColor {#function-sethovercolor}

_Sets the fill color of the hovered bar to_ _color_ _. An invalid color removes the highlight._
```C++
void QAccelPlot::BarSeries::setHoverColor (
    const QColor & color
) 
```




<hr>




### function setMinimumWidth {#function-setminimumwidth}

_Sets the minimum drawn bar width to_ _width_ _pixels. Negative values are clamped to 0._
```C++
void QAccelPlot::BarSeries::setMinimumWidth (
    qreal width
) 
```




<hr>




### function setOrientation {#function-setorientation}

_Sets the direction the bars grow in to_ _orientation_ _._
```C++
void QAccelPlot::BarSeries::setOrientation (
    Qt::Orientation orientation
) 
```




<hr>




### function setRangedData {#function-setrangeddata-12}

_Moves ranged bars into the series:_ _data_ _holds__barCount_ _× 3 doubles (from, to, value). Clears categories._
```C++
void QAccelPlot::BarSeries::setRangedData (
    std::vector< double > && data,
    int barCount
) 
```




<hr>




### function setRangedData {#function-setrangeddata-22}

_Like_ `setRangedData` _(__data_ _,__barCount_ _) and also moves per-bar category values__categories_ _(empty, or exactly__barCount_ _) into the series._
```C++
void QAccelPlot::BarSeries::setRangedData (
    std::vector< double > && data,
    std::vector< int > && categories,
    int barCount
) 
```




<hr>




### function setUpdateTransition {#function-setupdatetransition}

_Sets the transition of kept bars to_ _transition_ _._
```C++
void QAccelPlot::BarSeries::setUpdateTransition (
    DataTransition * transition
) 
```




<hr>




### function updateTransition {#function-updatetransition-22}

_Returns the transition of kept bars, or_ `nullptr` _._
```C++
DataTransition * QAccelPlot::BarSeries::updateTransition () const
```




<hr>




### function ~BarSeries {#function-barseries}

_Destroys the series, ending its animation on the assigned transition._ 
```C++
QAccelPlot::BarSeries::~BarSeries () override
```




<hr>
## Protected Functions Documentation





### function applyDataPoints {#function-applydatapoints}

_Applies new (position, value) bars, animating to them when a transition is enabled._ 
```C++
virtual void QAccelPlot::BarSeries::applyDataPoints (
    DataPointInput && input
) override
```



Implements [*QAccelPlot::PlotSeries::applyDataPoints*](classQAccelPlot_1_1PlotSeries.md#function-applydatapoints)


<hr>




### function collectColorValues {#function-collectcolorvalues}

_Passes the_ `colorSource` _value of every bar to__range_ _while a colormap is assigned._
```C++
virtual void QAccelPlot::BarSeries::collectColorValues (
    ColorValueRange & range
) override const
```



Ranged bars pass both edges for `Position`. Bars with a missing position or value pass nothing. 


        
Implements [*QAccelPlot::ColormappedSeries::collectColorValues*](classQAccelPlot_1_1ColormappedSeries.md#function-collectcolorvalues)


<hr>




### function computeDataRanges {#function-computedataranges}

_Scans the records for their ranges. The default implementation scans the data points._ 
```C++
virtual DataRanges QAccelPlot::BarSeries::computeDataRanges () override const
```



Called when a data range is read after `invalidateDataRanges()`, so a series that nothing asks for its range never scans. 


        
Implements [*QAccelPlot::PlotSeries::computeDataRanges*](classQAccelPlot_1_1PlotSeries.md#function-computedataranges)


<hr>




### function dataPointRanges {#function-datapointranges}

_Returns the ranges bars [_ _first_ _,__last_ _) add to the data ranges, as_`computeDataRanges()` _includes them._
```C++
virtual DataPointStore::Ranges QAccelPlot::BarSeries::dataPointRanges (
    int first,
    int last
) override const
```



Implements [*QAccelPlot::PlotSeries::dataPointRanges*](classQAccelPlot_1_1PlotSeries.md#function-datapointranges)


<hr>




### function dataPointValueCount {#function-datapointvaluecount}

_Returns 2:_ `setData()` _and_`setDataF()` _take (position, value) bars, whatever the current layout._
```C++
virtual int QAccelPlot::BarSeries::dataPointValueCount () override const
```



Implements [*QAccelPlot::PlotSeries::dataPointValueCount*](classQAccelPlot_1_1PlotSeries.md#function-datapointvaluecount)


<hr>




### function fitRoom {#function-fitroom}

_Asks for room at the smallest bar when the value axis cannot place_ `baselineValue` _, or at the largest one for_`+Infinity` _._
```C++
virtual Internal::FitRoom QAccelPlot::BarSeries::fitRoom (
    Qt::Orientation dimension
) override const
```



Implements [*QAccelPlot::PlotSeries::fitRoom*](classQAccelPlot_1_1PlotSeries.md#function-fitroom)


<hr>




### function hoverEnterEvent {#function-hoverenterevent}

```C++
void QAccelPlot::BarSeries::hoverEnterEvent (
    QHoverEvent * event
) override
```




<hr>




### function hoverLeaveEvent {#function-hoverleaveevent}

```C++
void QAccelPlot::BarSeries::hoverLeaveEvent (
    QHoverEvent * event
) override
```




<hr>




### function hoverMoveEvent {#function-hovermoveevent}

```C++
void QAccelPlot::BarSeries::hoverMoveEvent (
    QHoverEvent * event
) override
```




<hr>




### function inspectionRecord {#function-inspectionrecord}

_Returns the bar at_ _index_ _with its position, value, and category._
```C++
virtual InspectionRecord QAccelPlot::BarSeries::inspectionRecord (
    int index
) override const
```



Implements [*QAccelPlot::PlotSeries::inspectionRecord*](classQAccelPlot_1_1PlotSeries.md#function-inspectionrecord)


<hr>




### function inspectionRecordAt {#function-inspectionrecordat}

_Returns the bar drawn at the series-local_ _position_ _._
```C++
virtual InspectionRecord QAccelPlot::BarSeries::inspectionRecordAt (
    const QPointF & position
) override const
```



Implements [*QAccelPlot::PlotSeries::inspectionRecordAt*](classQAccelPlot_1_1PlotSeries.md#function-inspectionrecordat)


<hr>




### function onAxisScaleChanged {#function-onaxisscalechanged}

_Repaints with the coordinates mapped for the new scale._ 
```C++
virtual void QAccelPlot::BarSeries::onAxisScaleChanged () override
```



Implements [*QAccelPlot::PlotSeries::onAxisScaleChanged*](classQAccelPlot_1_1PlotSeries.md#function-onaxisscalechanged)


<hr>




### function onDataPointsChanged {#function-ondatapointschanged}

_Refreshes the vertices, the hover index, and the value range after the bars changed._ 
```C++
virtual void QAccelPlot::BarSeries::onDataPointsChanged (
    const DataUpdate & dataUpdate
) override
```



Implements [*QAccelPlot::PlotSeries::onDataPointsChanged*](classQAccelPlot_1_1PlotSeries.md#function-ondatapointschanged)


<hr>




### function recordInspectionSupported {#function-recordinspectionsupported}

_Returns true: bars are inspected as records._ 
```C++
virtual bool QAccelPlot::BarSeries::recordInspectionSupported () override const
```



Implements [*QAccelPlot::PlotSeries::recordInspectionSupported*](classQAccelPlot_1_1PlotSeries.md#function-recordinspectionsupported)


<hr>




### function supportsEffect {#function-supportseffect}

_Returns_ `true` _for_`Glow` _._
```C++
virtual bool QAccelPlot::BarSeries::supportsEffect (
    const SeriesEffect & effect
) override const
```



Implements [*QAccelPlot::PlotSeries::supportsEffect*](classQAccelPlot_1_1PlotSeries.md#function-supportseffect)


<hr>




### function updatePaintNode {#function-updatepaintnode}

```C++
QSGNode * QAccelPlot::BarSeries::updatePaintNode (
    QSGNode * oldNode,
    UpdatePaintNodeData *
) override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/BarSeries.hpp`

