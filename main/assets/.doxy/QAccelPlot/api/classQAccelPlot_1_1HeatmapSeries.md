








# Class QAccelPlot::HeatmapSeries



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md)



_A hardware-accelerated QML item that draws a grid of values as colored cells._ [More...](#detailed-description)

* `#include <HeatmapSeries.hpp>`



Inherits the following classes: [QAccelPlot::ColormappedSeries](classQAccelPlot_1_1ColormappedSeries.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1HeatmapSeries["QAccelPlot::HeatmapSeries"]

  classQAccelPlot_1_1ColormappedSeries["QAccelPlot::ColormappedSeries"]
  classQAccelPlot_1_1ColormappedSeries --> classQAccelPlot_1_1HeatmapSeries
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
| enum  | [**Spacing**](#enum-spacing)  <br>_How the cells of one dimension are spaced between its grid edges._  |




## Public Types inherited from QAccelPlot::PlotSeries

See [QAccelPlot::PlotSeries](classQAccelPlot_1_1PlotSeries.md)

| Type | Name |
| ---: | :--- |
| enum  | [**LegendSymbol**](classQAccelPlot_1_1PlotSeries.md#enum-legendsymbol)  <br>_Supported default legend symbols._  |
































## Public Properties

| Type | Name |
| ---: | :--- |
| property int | [**capacity**](classQAccelPlot_1_1HeatmapSeries.md#property-capacity-12)  <br>_Largest number of rows or columns kept in the scroll direction, or 0 for no limit. Default: 0. Negative values are clamped to 0._  |
| property qreal | [**cellSpan**](classQAccelPlot_1_1HeatmapSeries.md#property-cellspan-12)  <br>_Span of one cell in the scroll direction, in data units. Assign_ `undefined` _to return to the default._ |
| property int | [**columns**](classQAccelPlot_1_1HeatmapSeries.md#property-columns-12)  <br>_Number of cells per row. Changing it keeps the values and recomputes_ `rows` _. Default: 0._ |
| property int | [**rows**](classQAccelPlot_1_1HeatmapSeries.md#property-rows-12)  <br>_Read-only: number of complete rows of_ `columns` _values._ |
| property qreal | [**xMax**](classQAccelPlot_1_1HeatmapSeries.md#property-xmax-12)  <br>_Right edge of the last column in data coordinates. Default:_ `columns` _. Assign_`undefined` _to return to it._ |
| property qreal | [**xMin**](classQAccelPlot_1_1HeatmapSeries.md#property-xmin-12)  <br>_Left edge of column 0 in data coordinates. Default: 0. Assign_ `undefined` _to return to it._ |
| property [**Spacing**](classQAccelPlot_1_1HeatmapSeries.md#enum-spacing) | [**xSpacing**](classQAccelPlot_1_1HeatmapSeries.md#property-xspacing-12)  <br>_How the columns are spaced between_ `xMin` _and_`xMax` _. Default:_`Linear` _._ |
| property qreal | [**yMax**](classQAccelPlot_1_1HeatmapSeries.md#property-ymax-12)  <br>_Top edge of the last row in data coordinates. Default:_ `rows` _. Assign_`undefined` _to return to it._ |
| property qreal | [**yMin**](classQAccelPlot_1_1HeatmapSeries.md#property-ymin-12)  <br>_Bottom edge of row 0 in data coordinates. Default: 0. Assign_ `undefined` _to return to it._ |
| property [**Spacing**](classQAccelPlot_1_1HeatmapSeries.md#enum-spacing) | [**ySpacing**](classQAccelPlot_1_1HeatmapSeries.md#property-yspacing-12)  <br>_How the rows are spaced between_ `yMin` _and_`yMax` _. Default:_`Linear` _._ |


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
| signal void | [**capacityChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-capacitychanged)  <br>_Emitted when the capacity property changes._  |
| signal void | [**cellSpanChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-cellspanchanged)  <br>_Emitted when the cellSpan property changes._  |
| signal void | [**columnsChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-columnschanged)  <br>_Emitted when the columns property changes._  |
| signal void | [**rowsChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-rowschanged)  <br>_Emitted when the rows property changes._  |
| signal void | [**xMaxChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-xmaxchanged)  <br>_Emitted when the xMax property changes._  |
| signal void | [**xMinChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-xminchanged)  <br>_Emitted when the xMin property changes._  |
| signal void | [**xSpacingChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-xspacingchanged)  <br>_Emitted when the xSpacing property changes._  |
| signal void | [**yMaxChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-ymaxchanged)  <br>_Emitted when the yMax property changes._  |
| signal void | [**yMinChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-yminchanged)  <br>_Emitted when the yMin property changes._  |
| signal void | [**ySpacingChanged**](classQAccelPlot_1_1HeatmapSeries.md#signal-yspacingchanged)  <br>_Emitted when the ySpacing property changes._  |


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
|   | [**HeatmapSeries**](#function-heatmapseries) (QQuickItem \* parent=nullptr) <br>_Constructs a_ [_**HeatmapSeries**_](classQAccelPlot_1_1HeatmapSeries.md) _with the given__parent_ _._ |
|  void | [**appendColumns**](#function-appendcolumns) (const std::vector&lt; double &gt; & values, int columns) <br>_Appends_ _columns_ _columns of double__values_ _after the last column, in one change._ |
|  void | [**appendColumnsF**](#function-appendcolumnsf) (const std::vector&lt; float &gt; & values, int columns) <br>_Appends_ _columns_ _columns of float__values_ _, like_`appendColumns()` _. A heatmap that stores doubles keeps doubles._ |
|  void | [**appendRows**](#function-appendrows) (const std::vector&lt; double &gt; & values, int rows) <br>_Appends_ _rows_ _rows of double__values_ _, row by row, above the last row, in one change._ |
|  void | [**appendRowsF**](#function-appendrowsf) (const std::vector&lt; float &gt; & values, int rows) <br>_Appends_ _rows_ _rows of float__values_ _, like_`appendRows()` _. A heatmap that stores doubles keeps doubles._ |
|  int | [**capacity**](#function-capacity-22) () const<br>_Returns the largest number of rows or columns kept in the scroll direction, or 0 without a limit._  |
|  qreal | [**cellSpan**](#function-cellspan-22) () const<br>_Returns the cell span in effect._  |
| virtual Q\_INVOKABLE void | [**clearData**](#function-cleardata) () override<br>_Removes all values and keeps_ `columns` _._ |
|  int | [**columns**](#function-columns-22) () const<br>_Returns the number of cells per row._  |
| virtual int | [**count**](#function-count) () override const<br>_Returns the number of cells,_ `columns` _×_`rows` _._ |
|  void | [**postAppendColumns**](#function-postappendcolumns) (std::vector&lt; double &gt; && values, int columns) <br>_Queues moved double values for_ `appendColumns()` _on the heatmap's thread. Thread-safe._ |
|  void | [**postAppendColumnsF**](#function-postappendcolumnsf) (std::vector&lt; float &gt; && values, int columns) <br>_Queues moved float values for_ `appendColumnsF()` _on the heatmap's thread. Thread-safe._ |
|  void | [**postAppendRows**](#function-postappendrows) (std::vector&lt; double &gt; && values, int rows) <br>_Queues moved double values for_ `appendRows()` _on the heatmap's thread. Thread-safe._ |
|  void | [**postAppendRowsF**](#function-postappendrowsf) (std::vector&lt; float &gt; && values, int rows) <br>_Queues moved float values for_ `appendRowsF()` _on the heatmap's thread. Thread-safe._ |
|  void | [**postValues**](#function-postvalues) (std::vector&lt; double &gt; && values, int columns, int rows) <br>_Thread-safe: queues_ `setValues` _(__values_ _,__columns_ _,__rows_ _) to the item's thread._ |
|  void | [**postValuesF**](#function-postvaluesf) (std::vector&lt; float &gt; && values, int columns, int rows) <br>_Thread-safe: queues_ `setValuesF` _(__values_ _,__columns_ _,__rows_ _) to the item's thread._ |
|  void | [**resetCellSpan**](#function-resetcellspan) () <br>_Restores the default cell span._  |
|  void | [**resetXMax**](#function-resetxmax) () <br>_Restores the default right grid edge,_ `columns` _._ |
|  void | [**resetXMin**](#function-resetxmin) () <br>_Restores the default left grid edge, 0._  |
|  void | [**resetYMax**](#function-resetymax) () <br>_Restores the default top grid edge,_ `rows` _._ |
|  void | [**resetYMin**](#function-resetymin) () <br>_Restores the default bottom grid edge, 0._  |
|  int | [**rows**](#function-rows-22) () const<br>_Returns the number of complete rows._  |
|  void | [**setCapacity**](#function-setcapacity) (int capacity) <br>_Limits the grid to its newest_ _capacity_ _rows or columns in the scroll direction; 0 or less removes the limit._ |
|  void | [**setCellSpan**](#function-setcellspan) (qreal value) <br>_Sets the cell span to_ _value_ _. NaN restores the default._ |
|  void | [**setColumns**](#function-setcolumns) (int columns) <br>_Sets the number of cells per row to_ _columns_ _. Negative values are clamped to 0._ |
|  Q\_INVOKABLE void | [**setValues**](#function-setvalues-12) (const QList&lt; qreal &gt; & values, int columns) <br>_Replaces the grid with_ _values_ _, row by row,__columns_ _per row._ |
|  void | [**setValues**](#function-setvalues-22) (std::vector&lt; double &gt; && values, int columns, int rows) <br>_Replaces the grid with_ _columns_ _by__rows_ _double values moved from__values_ _, row by row._ |
|  void | [**setValuesF**](#function-setvaluesf) (std::vector&lt; float &gt; && values, int columns, int rows) <br>_Replaces the grid with_ _columns_ _by__rows_ _float values moved from__values_ _, row by row._ |
|  void | [**setXMax**](#function-setxmax) (qreal value) <br>_Sets the right grid edge to_ _value_ _. NaN restores the default._ |
|  void | [**setXMin**](#function-setxmin) (qreal value) <br>_Sets the left grid edge to_ _value_ _. NaN restores the default._ |
|  void | [**setXSpacing**](#function-setxspacing) ([**Spacing**](classQAccelPlot_1_1HeatmapSeries.md#enum-spacing) spacing) <br>_Sets how the columns are spaced to_ _spacing_ _._ |
|  void | [**setYMax**](#function-setymax) (qreal value) <br>_Sets the top grid edge to_ _value_ _. NaN restores the default._ |
|  void | [**setYMin**](#function-setymin) (qreal value) <br>_Sets the bottom grid edge to_ _value_ _. NaN restores the default._ |
|  void | [**setYSpacing**](#function-setyspacing) ([**Spacing**](classQAccelPlot_1_1HeatmapSeries.md#enum-spacing) spacing) <br>_Sets how the rows are spaced to_ _spacing_ _._ |
|  Q\_INVOKABLE qreal | [**valueAt**](#function-valueat) (int row, int column) const<br>_Returns the value of the cell at_ _row_ _and__column_ _, or NaN when it is outside the grid._ |
|  qreal | [**xMax**](#function-xmax-22) () const<br>_Returns the right grid edge in effect._  |
|  qreal | [**xMin**](#function-xmin-22) () const<br>_Returns the left grid edge in effect._  |
|  [**Spacing**](classQAccelPlot_1_1HeatmapSeries.md#enum-spacing) | [**xSpacing**](#function-xspacing-22) () const<br>_Returns how the columns are spaced._  |
|  qreal | [**yMax**](#function-ymax-22) () const<br>_Returns the top grid edge in effect._  |
|  qreal | [**yMin**](#function-ymin-22) () const<br>_Returns the bottom grid edge in effect._  |
|  [**Spacing**](classQAccelPlot_1_1HeatmapSeries.md#enum-spacing) | [**ySpacing**](#function-yspacing-22) () const<br>_Returns how the rows are spaced._  |
|   | [**~HeatmapSeries**](#function-heatmapseries) () override<br>_Destroys the series, detaching its cell selection._  |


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
| virtual void | [**applyDataPoints**](#function-applydatapoints) ([**DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) && input) override<br>_Stores the cell values passed to the_ `PlotSeries` _setters, keeping_`columns` _._ |
| virtual void | [**collectColorValues**](#function-collectcolorvalues) ([**ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md) & range) override const<br>_Passes every cell value to_ _range_ _._ |
| virtual [**DataRanges**](structQAccelPlot_1_1PlotSeries_1_1DataRanges.md) | [**computeDataRanges**](#function-computedataranges) () override const<br>_Returns the grid edges in each dimension; on a log axis from the first cell edge above zero._  |
| virtual int | [**dataPointValueCount**](#function-datapointvaluecount) () override const<br>_Returns 1: the_ `PlotSeries` _setters take one value per cell._ |
| virtual [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**inspectionDataPointAt**](#function-inspectiondatapointat) (const QPointF & position) override const<br>_Returns the cell drawn at the series-local_ _position_ _as a data point at its center._ |
| virtual [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**inspectionRecord**](#function-inspectionrecord) (int index) override const<br>_Returns the cell record at_ _index_ _._ |
| virtual [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**inspectionRecordAt**](#function-inspectionrecordat) (const QPointF & position) override const<br>_Returns the record of the cell drawn at the series-local_ _position_ _._ |
| virtual void | [**onAxisScaleChanged**](#function-onaxisscalechanged) () override<br>_Repaints, because the mapping from pixels to cells depends on the axis scale._  |
| virtual bool | [**positionInspectionSupported**](#function-positioninspectionsupported) () override const<br>_Returns true: cells are matched by position._  |
| virtual bool | [**recordInspectionSupported**](#function-recordinspectionsupported) () override const<br>_Returns true: cells are inspected as records._  |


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


The grid has `columns` cells per row and `rows` rows of cells. Values are stored row by row: the value of a cell has index `row *  columns + column`, with row 0 at `yMin` and column 0 at `xMin`. `xMin`, `xMax`, `yMin`, and `yMax` are the outer edges of the grid; an unset bound places the grid in index space, so column _c_ spans [c, c + 1].


Each cell is colored by mapping its value through `colormap`. The series starts with a Viridis colormap of its own whose range is resolved from the data; assign a shared `Colormap` to replace it. Nothing is drawn while `colormap` is null. The series has no legend entry: a `ColorBar` is its key.



```C++
QAccelPlot.HeatmapSeries {
    xMin: -10; xMax: 10
    yMin: -5; yMax: 5
    // Three columns by two rows.
    Component.onCompleted: setValues([0, 1, 2, 3, 4, 5], 3)
}
```





**
**

`setValues()` replaces the values and the shape together. The `PlotSeries` setters take one value per cell and keep `columns`, so their count must be a multiple of it. `DataBounds` passed to them replace the grid edges as the data range until the values, the shape, or an edge next changes, which includes appending. Double input (`setValues()`, `postValues()`, `setData()`, and QML `setValues()`) is stored as doubles and read back exactly by `valueAt()`, `dataValueMin`, `dataValueMax`, and inspection. Float input (`setValuesF()`, `postValuesF()`, and `setDataF()`) is stored as floats. `postValues()`, `postValuesF()`, `postData()`, and `postDataF()` may be called from any thread.




**
**

`appendRows()` and `appendColumns()` add cells after `yMax` or `xMax` and scroll the grid in that direction: once it holds `capacity` rows or columns, the oldest are dropped. Index 0 is always the oldest row or column kept, and the edges in the scroll direction move by `cellSpan` per cell, so cells stay at their position. Set the start edge, `xMin` or `yMin`, once.



```C++
QAccelPlot.HeatmapSeries {
    xMin: 0; cellSpan: 0.05 // Each column covers 0.05 s.
    yMin: 0; yMax: 1000
    capacity: 400
}
```



From the first append on, the grid in the scroll direction is laid out from its start edge by `cellSpan:` 
* Setting either edge moves the whole grid. While it is empty, setting an edge ends the scrolling instead, so that the edges and cells of a new grid apply as usual.
* Setting other values or `columns` keeps the start edge and `cellSpan`. Of more rows or columns than `capacity`, the newest are kept, and the dropped ones move the start edge.
* `clearData()` drops all cells: the next ones start where the last ones ended.
* Appending in the other direction leaves the edges of the previous one where they are.




Usually, only the appended cells are uploaded to the GPU, rounded up to rows of its data texture, and only they are scanned for unset bounds of the colormap. The first append in a direction uploads all cells, as does one that outgrows the texture, and every append in a build without the private Qt API.




**
**

Double values map onto the colormap as split-precision values, a float high part plus a float low part, so cells that differ far below float resolution, such as `1e6 + k * 1e-3`, take different colors. A log-scale colormap maps the high parts only, at float precision.




**
**

Cells with a non-finite value, and cells with a value at or below zero under a log-scale colormap, take the colormap's `ColormapExtremes::invalidColor`, and are transparent while it is unset. Areas outside the grid stay transparent either way. Cells past the value range or a threshold take the colormap's `Colormap::extremes` colors, as `ColormapExtremes` describes. Non-finite values do not count toward the value range. Under a log-scale colormap, neither do values at or below zero or subnormal values.




**
**

`xSpacing` and `ySpacing` space the cells evenly in data or in log10, independently of the axis scale. On a log axis, `Log` cells have equal widths, `Linear` cells narrow toward larger values, and the parts of cells at or below zero are not drawn; the data range starts at the first cell edge above zero. Under `Log` spacing, both edges of that dimension must be positive, so set them: an unset edge resolves to index space, which starts at 0. Otherwise the series draws nothing, reports no data range in that dimension, and logs a warning.




**
**

`inspection.recordAt()` and `inspection.recordAtPosition()` return a record with the fields `x` and `y` (the cell center, geometric under `Log` spacing), `value`, `row`, and `column`. `inspection.dataPointAtPosition()` returns the cell as a data point at its center, with `index` `row *  columns + column`, which `PlotInspector` reports in every mode. A cell with a non-finite value is still a match. While a grid edge is not finite, or not positive under `Log` spacing, `recordAt()` returns `Unavailable` and no position matches a cell.




**
**

Each pixel takes the color of the cell under its center, without interpolation, and `antialiasing` has no effect. A grid with an infinite edge draws nothing. A grid of more than 16,777,216 (2^24) columns or rows, or of more cells than the GPU data texture holds, about 67 million float or 33 million double cells for an 8192-pixel texture limit, draws nothing and logs a warning.




**See also:** [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md), [**Colormap**](classQAccelPlot_1_1Colormap.md), [**ColorBar**](classQAccelPlot_1_1ColorBar.md), [**HeatmapCellSelection**](classQAccelPlot_1_1HeatmapCellSelection.md), [**PlotSeries**](classQAccelPlot_1_1PlotSeries.md) 



    
## Public Types Documentation





### enum Spacing {#enum-spacing}

_How the cells of one dimension are spaced between its grid edges._ 
```C++
enum QAccelPlot::HeatmapSeries::Spacing {
    Linear,
    Log
};
```




<hr>
## Public Properties Documentation





### property capacity {#property-capacity-12}

_Largest number of rows or columns kept in the scroll direction, or 0 for no limit. Default: 0. Negative values are clamped to 0._ 
```C++
int QAccelPlot::HeatmapSeries::capacity;
```



It limits the rows once rows were appended, or the columns once columns were; a grid to which nothing was appended yet keeps all its cells. Lowering the capacity drops the oldest rows or columns at once. 


        

<hr>




### property cellSpan {#property-cellspan-12}

_Span of one cell in the scroll direction, in data units. Assign_ `undefined` _to return to the default._
```C++
qreal QAccelPlot::HeatmapSeries::cellSpan;
```



Default: the span that the cells had between their edges when the first row or column was appended to a filled grid, or 1 if the grid was empty. A grid emptied by `clearData()` keeps its span. `cellSpan` has no effect before the first append. Set it for a long stream: it is exact, while a span derived from the edges carries their rounding error. Setting it keeps the start edge. A negative span makes the grid run toward smaller values. 0 and infinite values are ignored with a warning. 


        

<hr>




### property columns {#property-columns-12}

_Number of cells per row. Changing it keeps the values and recomputes_ `rows` _. Default: 0._
```C++
int QAccelPlot::HeatmapSeries::columns;
```



Values of an incomplete last row are kept but not drawn or inspected. `setValues()` sets it, so do not bind `columns` while using `setValues()`: the binding reshapes the grid when it is re-evaluated. 


        

<hr>




### property rows {#property-rows-12}

_Read-only: number of complete rows of_ `columns` _values._
```C++
int QAccelPlot::HeatmapSeries::rows;
```




<hr>




### property xMax {#property-xmax-12}

_Right edge of the last column in data coordinates. Default:_ `columns` _. Assign_`undefined` _to return to it._
```C++
qreal QAccelPlot::HeatmapSeries::xMax;
```




<hr>




### property xMin {#property-xmin-12}

_Left edge of column 0 in data coordinates. Default: 0. Assign_ `undefined` _to return to it._
```C++
qreal QAccelPlot::HeatmapSeries::xMin;
```




<hr>




### property xSpacing {#property-xspacing-12}

_How the columns are spaced between_ `xMin` _and_`xMax` _. Default:_`Linear` _._
```C++
Spacing QAccelPlot::HeatmapSeries::xSpacing;
```




<hr>




### property yMax {#property-ymax-12}

_Top edge of the last row in data coordinates. Default:_ `rows` _. Assign_`undefined` _to return to it._
```C++
qreal QAccelPlot::HeatmapSeries::yMax;
```




<hr>




### property yMin {#property-ymin-12}

_Bottom edge of row 0 in data coordinates. Default: 0. Assign_ `undefined` _to return to it._
```C++
qreal QAccelPlot::HeatmapSeries::yMin;
```




<hr>




### property ySpacing {#property-yspacing-12}

_How the rows are spaced between_ `yMin` _and_`yMax` _. Default:_`Linear` _._
```C++
Spacing QAccelPlot::HeatmapSeries::ySpacing;
```




<hr>
## Public Signals Documentation





### signal capacityChanged {#signal-capacitychanged}

_Emitted when the capacity property changes._ 
```C++
void QAccelPlot::HeatmapSeries::capacityChanged;
```




<hr>




### signal cellSpanChanged {#signal-cellspanchanged}

_Emitted when the cellSpan property changes._ 
```C++
void QAccelPlot::HeatmapSeries::cellSpanChanged;
```




<hr>




### signal columnsChanged {#signal-columnschanged}

_Emitted when the columns property changes._ 
```C++
void QAccelPlot::HeatmapSeries::columnsChanged;
```




<hr>




### signal rowsChanged {#signal-rowschanged}

_Emitted when the rows property changes._ 
```C++
void QAccelPlot::HeatmapSeries::rowsChanged;
```




<hr>




### signal xMaxChanged {#signal-xmaxchanged}

_Emitted when the xMax property changes._ 
```C++
void QAccelPlot::HeatmapSeries::xMaxChanged;
```




<hr>




### signal xMinChanged {#signal-xminchanged}

_Emitted when the xMin property changes._ 
```C++
void QAccelPlot::HeatmapSeries::xMinChanged;
```




<hr>




### signal xSpacingChanged {#signal-xspacingchanged}

_Emitted when the xSpacing property changes._ 
```C++
void QAccelPlot::HeatmapSeries::xSpacingChanged;
```




<hr>




### signal yMaxChanged {#signal-ymaxchanged}

_Emitted when the yMax property changes._ 
```C++
void QAccelPlot::HeatmapSeries::yMaxChanged;
```




<hr>




### signal yMinChanged {#signal-yminchanged}

_Emitted when the yMin property changes._ 
```C++
void QAccelPlot::HeatmapSeries::yMinChanged;
```




<hr>




### signal ySpacingChanged {#signal-yspacingchanged}

_Emitted when the ySpacing property changes._ 
```C++
void QAccelPlot::HeatmapSeries::ySpacingChanged;
```




<hr>
## Public Functions Documentation





### function HeatmapSeries {#function-heatmapseries}

_Constructs a_ [_**HeatmapSeries**_](classQAccelPlot_1_1HeatmapSeries.md) _with the given__parent_ _._
```C++
explicit QAccelPlot::HeatmapSeries::HeatmapSeries (
    QQuickItem * parent=nullptr
) 
```




<hr>




### function appendColumns {#function-appendcolumns}

_Appends_ _columns_ _columns of double__values_ _after the last column, in one change._
```C++
void QAccelPlot::HeatmapSeries::appendColumns (
    const std::vector< double > & values,
    int columns
) 
```



The values are ordered column by column, each from row 0 up, unlike those of `setValues()`. They must hold `rows` cells per column, or any number of them when the heatmap is empty. Batches are rejected and converted as by `appendRows()`, with `xSpacing` in place of `ySpacing`. 


        

<hr>




### function appendColumnsF {#function-appendcolumnsf}

_Appends_ _columns_ _columns of float__values_ _, like_`appendColumns()` _. A heatmap that stores doubles keeps doubles._
```C++
void QAccelPlot::HeatmapSeries::appendColumnsF (
    const std::vector< float > & values,
    int columns
) 
```




<hr>




### function appendRows {#function-appendrows}

_Appends_ _rows_ _rows of double__values_ _, row by row, above the last row, in one change._
```C++
void QAccelPlot::HeatmapSeries::appendRows (
    const std::vector< double > & values,
    int rows
) 
```



The values must hold `columns` cells per row, or any number of them when the heatmap is empty. A batch that doesn't match, or that is appended while `ySpacing` is `Log`, is rejected with a warning. A heatmap that stores floats converts them to doubles once; an empty one takes the precision of its first batch. 


        

<hr>




### function appendRowsF {#function-appendrowsf}

_Appends_ _rows_ _rows of float__values_ _, like_`appendRows()` _. A heatmap that stores doubles keeps doubles._
```C++
void QAccelPlot::HeatmapSeries::appendRowsF (
    const std::vector< float > & values,
    int rows
) 
```




<hr>




### function capacity {#function-capacity-22}

_Returns the largest number of rows or columns kept in the scroll direction, or 0 without a limit._ 
```C++
int QAccelPlot::HeatmapSeries::capacity () const
```




<hr>




### function cellSpan {#function-cellspan-22}

_Returns the cell span in effect._ 
```C++
qreal QAccelPlot::HeatmapSeries::cellSpan () const
```




<hr>




### function clearData {#function-cleardata}

_Removes all values and keeps_ `columns` _._
```C++
virtual Q_INVOKABLE void QAccelPlot::HeatmapSeries::clearData () override
```



Implements [*QAccelPlot::PlotSeries::clearData*](classQAccelPlot_1_1PlotSeries.md#function-cleardata)


<hr>




### function columns {#function-columns-22}

_Returns the number of cells per row._ 
```C++
int QAccelPlot::HeatmapSeries::columns () const
```




<hr>




### function count {#function-count}

_Returns the number of cells,_ `columns` _×_`rows` _._
```C++
virtual int QAccelPlot::HeatmapSeries::count () override const
```



Implements [*QAccelPlot::PlotSeries::count*](classQAccelPlot_1_1PlotSeries.md#function-count-22)


<hr>




### function postAppendColumns {#function-postappendcolumns}

_Queues moved double values for_ `appendColumns()` _on the heatmap's thread. Thread-safe._
```C++
void QAccelPlot::HeatmapSeries::postAppendColumns (
    std::vector< double > && values,
    int columns
) 
```




<hr>




### function postAppendColumnsF {#function-postappendcolumnsf}

_Queues moved float values for_ `appendColumnsF()` _on the heatmap's thread. Thread-safe._
```C++
void QAccelPlot::HeatmapSeries::postAppendColumnsF (
    std::vector< float > && values,
    int columns
) 
```




<hr>




### function postAppendRows {#function-postappendrows}

_Queues moved double values for_ `appendRows()` _on the heatmap's thread. Thread-safe._
```C++
void QAccelPlot::HeatmapSeries::postAppendRows (
    std::vector< double > && values,
    int rows
) 
```




<hr>




### function postAppendRowsF {#function-postappendrowsf}

_Queues moved float values for_ `appendRowsF()` _on the heatmap's thread. Thread-safe._
```C++
void QAccelPlot::HeatmapSeries::postAppendRowsF (
    std::vector< float > && values,
    int rows
) 
```




<hr>




### function postValues {#function-postvalues}

_Thread-safe: queues_ `setValues` _(__values_ _,__columns_ _,__rows_ _) to the item's thread._
```C++
void QAccelPlot::HeatmapSeries::postValues (
    std::vector< double > && values,
    int columns,
    int rows
) 
```




<hr>




### function postValuesF {#function-postvaluesf}

_Thread-safe: queues_ `setValuesF` _(__values_ _,__columns_ _,__rows_ _) to the item's thread._
```C++
void QAccelPlot::HeatmapSeries::postValuesF (
    std::vector< float > && values,
    int columns,
    int rows
) 
```




<hr>




### function resetCellSpan {#function-resetcellspan}

_Restores the default cell span._ 
```C++
void QAccelPlot::HeatmapSeries::resetCellSpan () 
```




<hr>




### function resetXMax {#function-resetxmax}

_Restores the default right grid edge,_ `columns` _._
```C++
void QAccelPlot::HeatmapSeries::resetXMax () 
```




<hr>




### function resetXMin {#function-resetxmin}

_Restores the default left grid edge, 0._ 
```C++
void QAccelPlot::HeatmapSeries::resetXMin () 
```




<hr>




### function resetYMax {#function-resetymax}

_Restores the default top grid edge,_ `rows` _._
```C++
void QAccelPlot::HeatmapSeries::resetYMax () 
```




<hr>




### function resetYMin {#function-resetymin}

_Restores the default bottom grid edge, 0._ 
```C++
void QAccelPlot::HeatmapSeries::resetYMin () 
```




<hr>




### function rows {#function-rows-22}

_Returns the number of complete rows._ 
```C++
int QAccelPlot::HeatmapSeries::rows () const
```




<hr>




### function setCapacity {#function-setcapacity}

_Limits the grid to its newest_ _capacity_ _rows or columns in the scroll direction; 0 or less removes the limit._
```C++
void QAccelPlot::HeatmapSeries::setCapacity (
    int capacity
) 
```




<hr>




### function setCellSpan {#function-setcellspan}

_Sets the cell span to_ _value_ _. NaN restores the default._
```C++
void QAccelPlot::HeatmapSeries::setCellSpan (
    qreal value
) 
```




<hr>




### function setColumns {#function-setcolumns}

_Sets the number of cells per row to_ _columns_ _. Negative values are clamped to 0._
```C++
void QAccelPlot::HeatmapSeries::setColumns (
    int columns
) 
```




<hr>




### function setValues {#function-setvalues-12}

_Replaces the grid with_ _values_ _, row by row,__columns_ _per row._
```C++
Q_INVOKABLE void QAccelPlot::HeatmapSeries::setValues (
    const QList< qreal > & values,
    int columns
) 
```



The number of values must be a multiple of _columns_. An empty list clears the values and keeps `columns`. Sets `columns` without removing a binding on it, so do not bind `columns` while using this function. The values are stored as doubles. 


        

<hr>




### function setValues {#function-setvalues-22}

_Replaces the grid with_ _columns_ _by__rows_ _double values moved from__values_ _, row by row._
```C++
void QAccelPlot::HeatmapSeries::setValues (
    std::vector< double > && values,
    int columns,
    int rows
) 
```




<hr>




### function setValuesF {#function-setvaluesf}

_Replaces the grid with_ _columns_ _by__rows_ _float values moved from__values_ _, row by row._
```C++
void QAccelPlot::HeatmapSeries::setValuesF (
    std::vector< float > && values,
    int columns,
    int rows
) 
```



Uses half the memory and GPU texture of `setValues()`; `valueAt()` and inspection return the float values, and the colormap maps them at float precision. 


        

<hr>




### function setXMax {#function-setxmax}

_Sets the right grid edge to_ _value_ _. NaN restores the default._
```C++
void QAccelPlot::HeatmapSeries::setXMax (
    qreal value
) 
```




<hr>




### function setXMin {#function-setxmin}

_Sets the left grid edge to_ _value_ _. NaN restores the default._
```C++
void QAccelPlot::HeatmapSeries::setXMin (
    qreal value
) 
```




<hr>




### function setXSpacing {#function-setxspacing}

_Sets how the columns are spaced to_ _spacing_ _._
```C++
void QAccelPlot::HeatmapSeries::setXSpacing (
    Spacing spacing
) 
```




<hr>




### function setYMax {#function-setymax}

_Sets the top grid edge to_ _value_ _. NaN restores the default._
```C++
void QAccelPlot::HeatmapSeries::setYMax (
    qreal value
) 
```




<hr>




### function setYMin {#function-setymin}

_Sets the bottom grid edge to_ _value_ _. NaN restores the default._
```C++
void QAccelPlot::HeatmapSeries::setYMin (
    qreal value
) 
```




<hr>




### function setYSpacing {#function-setyspacing}

_Sets how the rows are spaced to_ _spacing_ _._
```C++
void QAccelPlot::HeatmapSeries::setYSpacing (
    Spacing spacing
) 
```




<hr>




### function valueAt {#function-valueat}

_Returns the value of the cell at_ _row_ _and__column_ _, or NaN when it is outside the grid._
```C++
Q_INVOKABLE qreal QAccelPlot::HeatmapSeries::valueAt (
    int row,
    int column
) const
```




<hr>




### function xMax {#function-xmax-22}

_Returns the right grid edge in effect._ 
```C++
qreal QAccelPlot::HeatmapSeries::xMax () const
```




<hr>




### function xMin {#function-xmin-22}

_Returns the left grid edge in effect._ 
```C++
qreal QAccelPlot::HeatmapSeries::xMin () const
```




<hr>




### function xSpacing {#function-xspacing-22}

_Returns how the columns are spaced._ 
```C++
Spacing QAccelPlot::HeatmapSeries::xSpacing () const
```




<hr>




### function yMax {#function-ymax-22}

_Returns the top grid edge in effect._ 
```C++
qreal QAccelPlot::HeatmapSeries::yMax () const
```




<hr>




### function yMin {#function-ymin-22}

_Returns the bottom grid edge in effect._ 
```C++
qreal QAccelPlot::HeatmapSeries::yMin () const
```




<hr>




### function ySpacing {#function-yspacing-22}

_Returns how the rows are spaced._ 
```C++
Spacing QAccelPlot::HeatmapSeries::ySpacing () const
```




<hr>




### function ~HeatmapSeries {#function-heatmapseries}

_Destroys the series, detaching its cell selection._ 
```C++
QAccelPlot::HeatmapSeries::~HeatmapSeries () override
```




<hr>
## Protected Functions Documentation





### function applyDataPoints {#function-applydatapoints}

_Stores the cell values passed to the_ `PlotSeries` _setters, keeping_`columns` _._
```C++
virtual void QAccelPlot::HeatmapSeries::applyDataPoints (
    DataPointInput && input
) override
```



Implements [*QAccelPlot::PlotSeries::applyDataPoints*](classQAccelPlot_1_1PlotSeries.md#function-applydatapoints)


<hr>




### function collectColorValues {#function-collectcolorvalues}

_Passes every cell value to_ _range_ _._
```C++
virtual void QAccelPlot::HeatmapSeries::collectColorValues (
    ColorValueRange & range
) override const
```



Implements [*QAccelPlot::ColormappedSeries::collectColorValues*](classQAccelPlot_1_1ColormappedSeries.md#function-collectcolorvalues)


<hr>




### function computeDataRanges {#function-computedataranges}

_Returns the grid edges in each dimension; on a log axis from the first cell edge above zero._ 
```C++
virtual DataRanges QAccelPlot::HeatmapSeries::computeDataRanges () override const
```



Implements [*QAccelPlot::PlotSeries::computeDataRanges*](classQAccelPlot_1_1PlotSeries.md#function-computedataranges)


<hr>




### function dataPointValueCount {#function-datapointvaluecount}

_Returns 1: the_ `PlotSeries` _setters take one value per cell._
```C++
virtual int QAccelPlot::HeatmapSeries::dataPointValueCount () override const
```



Implements [*QAccelPlot::PlotSeries::dataPointValueCount*](classQAccelPlot_1_1PlotSeries.md#function-datapointvaluecount)


<hr>




### function inspectionDataPointAt {#function-inspectiondatapointat}

_Returns the cell drawn at the series-local_ _position_ _as a data point at its center._
```C++
virtual InspectionDataPoint QAccelPlot::HeatmapSeries::inspectionDataPointAt (
    const QPointF & position
) override const
```



Implements [*QAccelPlot::PlotSeries::inspectionDataPointAt*](classQAccelPlot_1_1PlotSeries.md#function-inspectiondatapointat)


<hr>




### function inspectionRecord {#function-inspectionrecord}

_Returns the cell record at_ _index_ _._
```C++
virtual InspectionRecord QAccelPlot::HeatmapSeries::inspectionRecord (
    int index
) override const
```



Implements [*QAccelPlot::PlotSeries::inspectionRecord*](classQAccelPlot_1_1PlotSeries.md#function-inspectionrecord)


<hr>




### function inspectionRecordAt {#function-inspectionrecordat}

_Returns the record of the cell drawn at the series-local_ _position_ _._
```C++
virtual InspectionRecord QAccelPlot::HeatmapSeries::inspectionRecordAt (
    const QPointF & position
) override const
```



Implements [*QAccelPlot::PlotSeries::inspectionRecordAt*](classQAccelPlot_1_1PlotSeries.md#function-inspectionrecordat)


<hr>




### function onAxisScaleChanged {#function-onaxisscalechanged}

_Repaints, because the mapping from pixels to cells depends on the axis scale._ 
```C++
virtual void QAccelPlot::HeatmapSeries::onAxisScaleChanged () override
```



Implements [*QAccelPlot::PlotSeries::onAxisScaleChanged*](classQAccelPlot_1_1PlotSeries.md#function-onaxisscalechanged)


<hr>




### function positionInspectionSupported {#function-positioninspectionsupported}

_Returns true: cells are matched by position._ 
```C++
virtual bool QAccelPlot::HeatmapSeries::positionInspectionSupported () override const
```



Implements [*QAccelPlot::PlotSeries::positionInspectionSupported*](classQAccelPlot_1_1PlotSeries.md#function-positioninspectionsupported)


<hr>




### function recordInspectionSupported {#function-recordinspectionsupported}

_Returns true: cells are inspected as records._ 
```C++
virtual bool QAccelPlot::HeatmapSeries::recordInspectionSupported () override const
```



Implements [*QAccelPlot::PlotSeries::recordInspectionSupported*](classQAccelPlot_1_1PlotSeries.md#function-recordinspectionsupported)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/HeatmapSeries.hpp`

