








# Namespace QAccelPlot



[**Namespace List**](namespaces.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md)




















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**InspectionNS**](namespaceQAccelPlot_1_1InspectionNS.md) <br>_Namespace exposing the inspection_ `Status` _enum to QML as_`Inspection` _._ |
| namespace | [**InteractionNS**](namespaceQAccelPlot_1_1InteractionNS.md) <br>_Namespace exposing the mouse interaction flags to QML as_ `Interaction` _._ |
| namespace | [**Internal**](namespaceQAccelPlot_1_1Internal.md) <br> |
| namespace | [**LineCurveGapFilter**](namespaceQAccelPlot_1_1LineCurveGapFilter.md) <br>_Stateless helpers implementing the invalid-data-point contract shared by_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _subsystems._ |
| namespace | [**LineStroke**](namespaceQAccelPlot_1_1LineStroke.md) <br>_Building blocks for the line ribbon drawn by the line shaders, shared by the line renderers._  |
| namespace | [**MarkerShapeNS**](namespaceQAccelPlot_1_1MarkerShapeNS.md) <br>_Namespace exposing the_ `MarkerShape` _enum to QML._ |
| namespace | [**NanGapModeNS**](namespaceQAccelPlot_1_1NanGapModeNS.md) <br>_Namespace exposing the_ `NanGapMode` _enum to QML._ |
| namespace | [**StepModeNS**](namespaceQAccelPlot_1_1StepModeNS.md) <br>_Namespace exposing the_ `StepMode` _enum to QML._ |
| namespace | [**TickPlacementNS**](namespaceQAccelPlot_1_1TickPlacementNS.md) <br>_Namespace exposing the_ `TickPlacement` _enum to QML._ |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**Axis**](classQAccelPlot_1_1Axis.md) <br>_A visual axis item that maps a data-space range to pixel coordinates and renders tick marks and labels._  |
| class | [**AxisAutoScroll**](classQAccelPlot_1_1AxisAutoScroll.md) <br>_Scrolling of an axis with the newest data, grouped as the_ [_**Axis**_](classQAccelPlot_1_1Axis.md) __`autoScroll` _property, e.g._`autoScroll.span: 20` _._ |
| class | [**AxisLabel**](classQAccelPlot_1_1AxisLabel.md) <br>[_**Axis**_](classQAccelPlot_1_1Axis.md) _label and its placement, grouped as the_`label` _property of an_[_**Axis**_](classQAccelPlot_1_1Axis.md) _or a_[_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _, e.g._`label.text: "Time (s)"` _._ |
| class | [**AxisLimits**](classQAccelPlot_1_1AxisLimits.md) <br>[_**Range**_](structQAccelPlot_1_1Range.md) _an axis' viewport range must stay inside, grouped as the_[_**Axis**_](classQAccelPlot_1_1Axis.md) __`limits` _property, e.g._`limits.lowerBound: 0` _._ |
| struct | [**AxisMapping**](structQAccelPlot_1_1AxisMapping.md) <br>_Snapshot of an axis viewport that maps between data values and pixel positions._  |
| struct | [**AxisTick**](structQAccelPlot_1_1AxisTick.md) <br>_A single major tick: its data-space value and its formatted label._  |
| class | [**AxisTickPainter**](classQAccelPlot_1_1AxisTickPainter.md) <br>_Internal helper that computes and paints tick marks and labels for a single_ [_**Axis**_](classQAccelPlot_1_1Axis.md) _._ |
| struct | [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) <br>_The visible tick and subtick values for one axis viewport, without labels._  |
| class | [**AxisTicker**](classQAccelPlot_1_1AxisTicker.md) <br>_Controls the visual appearance of ticks, sub-ticks, and tick labels on an_ `Axis` _._ |
| struct | [**AxisTicks**](structQAccelPlot_1_1AxisTicks.md) <br>_The visible tick and subtick values, with formatted labels, for one axis viewport._  |
| class | [**BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) <br>_Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._ |
| struct | [**BandEdgeRenderParams**](structQAccelPlot_1_1BandEdgeRenderParams.md) <br>_Inputs for_ [_**BandEdgeRenderer::paint()**_](classQAccelPlot_1_1BandEdgeRenderer.md#function-paint) _, assembled while the GUI thread is blocked._ |
| class | [**BandEdgeRenderer**](classQAccelPlot_1_1BandEdgeRenderer.md) <br>_Internal renderer for the lower or upper edge line of a_ `BandSeries` _._ |
| class | [**BandEdges**](classQAccelPlot_1_1BandEdges.md) <br>_Controls the lines a_ `BandSeries` _draws along its lower and upper edges._ |
| class | [**BandMaterial**](classQAccelPlot_1_1BandMaterial.md) <br>_QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._ |
| class | [**BandSeries**](classQAccelPlot_1_1BandSeries.md) <br>_A hardware-accelerated QML item that fills the area between a low and a high value at each X._  |
| class | [**BarBorder**](classQAccelPlot_1_1BarBorder.md) <br>_The_ `border` _grouped property of_`BarSeries :` _outline color, width, and which bar edges it strokes._ |
| class | [**BarMaterial**](classQAccelPlot_1_1BarMaterial.md) <br>_QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._ |
| class | [**BarSeries**](classQAccelPlot_1_1BarSeries.md) <br>_A hardware-accelerated QML item that renders a bar chart._  |
| class | [**Border**](classQAccelPlot_1_1Border.md) <br>_Outline color and width, exposed as a_ `border` _grouped property, for example_`border.width: 1` _._ |
| class | [**CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) <br>_Material that draws candles from (x, open, high, low, close) data points in a data texture._  |
| class | [**CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) <br>_A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._  |
| class | [**Category**](classQAccelPlot_1_1Category.md) <br>_One category of a_ `BarSeries` _or_`RectangleSeries :` _a value, a name, a fill color, and a border color._ |
| class | [**ColorBar**](classQAccelPlot_1_1ColorBar.md) <br>_A continuous key that shows how a series'_ `Colormap` _maps values to colors._ |
| class | [**ColorPalette**](classQAccelPlot_1_1ColorPalette.md) <br>_A named set of theme colors shared by QML (via the_ `Colors` _singleton) and C++ defaults._ |
| class | [**Colormap**](classQAccelPlot_1_1Colormap.md) <br>_Maps data values to colors: a color ramp plus the rule that places a value on it._  |
| class | [**ColormapExtremes**](classQAccelPlot_1_1ColormapExtremes.md) <br>[_**Colors**_](classQAccelPlot_1_1Colors.md) _that override a colormap's ramp, and the thresholds that select them, grouped as the_[_**Colormap**_](classQAccelPlot_1_1Colormap.md) __`extremes` _property, e.g._`extremes {  overColor : "red"; overThreshold : 17; underColor : "blue"; invalidColor : "gray" }` _._ |
| class | [**ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) <br>_Base class for series that color their data points by value through a_ `Colormap` _._ |
| class | [**Colors**](classQAccelPlot_1_1Colors.md) <br>_QML singleton exposing QAccelPlot's built-in color palettes._  |
| struct | [**CurveChunk**](structQAccelPlot_1_1CurveChunk.md) <br>_Axis-aligned bounding box (AABB) for a contiguous block of curve points, used for hit-test culling._  |
| struct | [**CurveDataView**](structQAccelPlot_1_1CurveDataView.md) <br>_Read-only view over either interleaved float or double curve coordinates._  |
| struct | [**CurveHitTestParams**](structQAccelPlot_1_1CurveHitTestParams.md) <br>_All inputs required for a_ `contains()` _hit-test, bundled to reduce parameter count._ |
| class | [**DashLine**](classQAccelPlot_1_1DashLine.md) <br>_A line style that renders the curve as a customizable dashed line._  |
| struct | [**DashParameters**](structQAccelPlot_1_1DashParameters.md) <br>_Plain-data snapshot of dash rendering parameters._  |
| struct | [**DashedLineVertex**](structQAccelPlot_1_1DashedLineVertex.md) <br>_Vertex of a dashed line ribbon: a_ `LineVertex` _and the screen-space arc length the dash pattern follows._ |
| class | [**DataAnchor**](classQAccelPlot_1_1DataAnchor.md) <br>_A QQuickItem that tracks a data-coordinate rectangle in pixel space._  |
| struct | [**DataPointRun**](structQAccelPlot_1_1DataPointRun.md) <br>_Contiguous range of valid curve data points, used to break fills and hit tests at gaps._  |
| class | [**DataPointStore**](classQAccelPlot_1_1DataPointStore.md) <br>_Holds the data points of one series and derives everything that depends only on them._  |
| class | [**DataTexture**](classQAccelPlot_1_1DataTexture.md) <br>_Series data uploaded to the GPU as an RGBA8888 texture, one float per texel._  |
| class | [**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) <br>_Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._ |
| class | [**DataTransition**](classQAccelPlot_1_1DataTransition.md) <br>_Abstract base class for animated data transitions on plot series._  |
| class | [**DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) <br>_A tick label formatter that displays tick values as formatted date/time strings._  |
| class | [**DrawTransition**](classQAccelPlot_1_1DrawTransition.md) <br>_A transition that reveals items one after another, in index order._  |
| class | [**EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) <br>_Abstract base class for transitions that bring items in or take them out._  |
| class | [**ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) <br>_Material that draws error bars from (x, y, low, high) data points in a data texture._  |
| class | [**ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) <br>_A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._  |
| class | [**FadeTrail**](classQAccelPlot_1_1FadeTrail.md) <br>_Fades the oldest items of a series, like the trace of an oscilloscope._  |
| struct | [**FillSamples**](structQAccelPlot_1_1FillSamples.md) <br>_Outline of a gradient fill in data space: one group of points per run of valid data points, broken at gaps._  |
| class | [**Glow**](classQAccelPlot_1_1Glow.md) <br>_A soft halo around the lines and markers of a series._  |
| struct | [**GradientColorPayload**](structQAccelPlot_1_1GradientColorPayload.md) <br>_Render-thread snapshot of gradient stroke (line-color) parameters._  |
| class | [**GradientFill**](classQAccelPlot_1_1GradientFill.md) <br>_A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that fills the area under the curve with a color gradient._ |
| class | [**GradientFillMaterial**](classQAccelPlot_1_1GradientFillMaterial.md) <br>_Scene-graph material that evaluates fill gradients per fragment._  |
| struct | [**GradientFillPayload**](structQAccelPlot_1_1GradientFillPayload.md) <br>_Render-thread snapshot of gradient fill (area-under-curve) parameters._  |
| class | [**GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) <br>_Line material variant that samples a one-dimensional gradient texture._  |
| struct | [**GradientStopData**](structQAccelPlot_1_1GradientStopData.md) <br>_A single color stop within a gradient definition._  |
| class | [**GradientStroke**](classQAccelPlot_1_1GradientStroke.md) <br>_A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that replaces the solid line color with a color gradient._ |
| class | [**GradientTexture**](classQAccelPlot_1_1GradientTexture.md) <br>_Cached one-dimensional texture used by gradient materials._  |
| class | [**Grid**](classQAccelPlot_1_1Grid.md) <br>_Configuration object that controls the appearance of the plot grid._  |
| class | [**GridNode**](classQAccelPlot_1_1GridNode.md) <br>_Internal QSGNode responsible for rendering the plot grid into the scene graph._  |
| class | [**GrowTransition**](classQAccelPlot_1_1GrowTransition.md) <br>_A transition that grows item values from a baseline._  |
| class | [**HeatmapCellSelection**](classQAccelPlot_1_1HeatmapCellSelection.md) <br>_A selection of cells of one_ `HeatmapSeries` _, which the series draws._ |
| class | [**HeatmapMaterial**](classQAccelPlot_1_1HeatmapMaterial.md) <br>_Material that colors each fragment by the value of the heatmap cell under it._  |
| class | [**HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) <br>_A hardware-accelerated QML item that draws a grid of values as colored cells._  |
| class | [**Histogram**](classQAccelPlot_1_1Histogram.md) <br>_Samples counted into bins, convertible to_ `BarSeries` _data._ |
| class | [**HistogramFactory**](classQAccelPlot_1_1HistogramFactory.md) <br>_QML singleton_ `Histogram` _that creates_[_**Histogram**_](classQAccelPlot_1_1Histogram.md) _values from JavaScript arrays._ |
| struct | [**InspectionBracket**](structQAccelPlot_1_1InspectionBracket.md) <br>_The valid data points on either side of a position on one axis._  |
| struct | [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) <br>_One XY source data point returned by an inspection query._  |
| struct | [**InspectionPage**](structQAccelPlot_1_1InspectionPage.md) <br>_One page of source indices inside a region._  |
| struct | [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) <br>_A native record of a series that is not a plain XY series, such as a bar, rectangle, or band._  |
| struct | [**InspectionRow**](structQAccelPlot_1_1InspectionRow.md) <br>_Inspection result of one series, as shown by one row of an_ `InspectionRowModel` _._ |
| class | [**InspectionRowModel**](classQAccelPlot_1_1InspectionRowModel.md) <br>_List model with one stable row per inspected series._  |
| struct | [**InspectionSummary**](structQAccelPlot_1_1InspectionSummary.md) <br>_Data-point-weighted Y statistics over the valid data points inside a region._  |
| struct | [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) <br>_How a legend draws one row of a series: its label, symbol, color, line, and marker._  |
| class | [**LegendModel**](classQAccelPlot_1_1LegendModel.md) <br>_List model of the legend entries of a list of series._  |
| class | [**LineCurve**](classQAccelPlot_1_1LineCurve.md) <br>_A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._  |
| class | [**LineCurveGaps**](classQAccelPlot_1_1LineCurveGaps.md) <br>_Controls how a_ `LineCurve` _renders gaps in its data._ |
| class | [**LineCurveLineRenderer**](classQAccelPlot_1_1LineCurveLineRenderer.md) <br>_Internal renderer responsible for building and updating QSGNode line geometry for a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _._ |
| class | [**LineCurvePointRenderer**](classQAccelPlot_1_1LineCurvePointRenderer.md) <br>_Internal renderer responsible for building and updating QSGNode marker geometry for a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _._ |
| struct | [**LineCurveRenderParams**](structQAccelPlot_1_1LineCurveRenderParams.md) <br>_Input parameters for_ [_**LineCurveLineRenderer::paint()**_](classQAccelPlot_1_1LineCurveLineRenderer.md#function-paint) _, assembled on the main thread._ |
| class | [**LineCurveVertexCache**](classQAccelPlot_1_1LineCurveVertexCache.md) <br>_Owns a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _'s pre-built vertex bytes and the metadata required to use them safely._ |
| class | [**LineMaterial**](classQAccelPlot_1_1LineMaterial.md) <br>_QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._ |
| class | [**LineStyle**](classQAccelPlot_1_1LineStyle.md) <br>_Abstract base class for all line styles._  |
| struct | [**LineVertex**](structQAccelPlot_1_1LineVertex.md) <br>_Vertex of a solid line ribbon, shared with the main thread for pre-built vertex caches._  |
| class | [**MorphTransition**](classQAccelPlot_1_1MorphTransition.md) <br>_An update transition that interpolates each kept item from its old values to its new ones._  |
| class | [**NoLine**](classQAccelPlot_1_1NoLine.md) <br>_A line style that suppresses line rendering entirely, leaving only markers visible._  |
| class | [**NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md) <br>_The default tick label formatter — produces numeric labels with automatic decimal precision._  |
| class | [**PlotDragRect**](classQAccelPlot_1_1PlotDragRect.md) <br>_Rectangle dragged out inside the plot area, shared by rectangle zoom and data selection._  |
| class | [**PlotExporter**](classQAccelPlot_1_1PlotExporter.md) <br>_Exports a plot as a raster image: to a file, to the clipboard, or as a_ `QImage` _._ |
| class | [**PlotInspector**](classQAccelPlot_1_1PlotInspector.md) <br>_Inspects the visible XY series and heatmaps of a plot at a cursor and publishes one model row per series._  |
| class | [**PlotMouseEvent**](classQAccelPlot_1_1PlotMouseEvent.md) <br>_Carries mouse event data for the mouse signals._  |
| class | [**PlotRectangleZoom**](classQAccelPlot_1_1PlotRectangleZoom.md) <br>_Rectangle zoom configuration and selection state exposed by_ [_**PlotView**_](classQAccelPlot_1_1PlotView.md) _._ |
| class | [**PlotSeries**](classQAccelPlot_1_1PlotSeries.md) <br>_Common QML item contract for data series hosted by_ `PlotView` _._ |
| class | [**PlotView**](classQAccelPlot_1_1PlotView.md) <br>_The main plot canvas QML item — hosts axes, curves, and a grid._  |
| class | [**PointCloud**](classQAccelPlot_1_1PointCloud.md) <br>_A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._  |
| class | [**PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) <br>_QSGMaterial for_ `PointCloud` _rendering._ |
| struct | [**PointCurveRenderParams**](structQAccelPlot_1_1PointCurveRenderParams.md) <br>_Input parameters for_ [_**LineCurvePointRenderer::paint()**_](classQAccelPlot_1_1LineCurvePointRenderer.md#function-paint) _, assembled on the main thread._ |
| class | [**PointMaterial**](classQAccelPlot_1_1PointMaterial.md) <br>_QSGMaterial for_ `LineCurve` _marker rendering._ |
| class | [**PointSpatialIndex**](classQAccelPlot_1_1PointSpatialIndex.md) <br>_Uniform-grid spatial index for nearest-point queries over large point sets._  |
| struct | [**PointVertex**](structQAccelPlot_1_1PointVertex.md) <br>_Placeholder vertex of a marker quad, shared with the main thread for vertex caches._  |
| struct | [**Range**](structQAccelPlot_1_1Range.md) <br>_Interval of values along one dimension, from_ `min` _to_`max` _._ |
| class | [**RangeAccumulator**](classQAccelPlot_1_1RangeAccumulator.md) <br>_Collects values into the_ `Range` _that covers them._ |
| class | [**RectMaterial**](classQAccelPlot_1_1RectMaterial.md) <br>_QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._ |
| class | [**RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) <br>_A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._  |
| class | [**SelectionTool**](classQAccelPlot_1_1SelectionTool.md) <br>_Selects a data-space region by dragging, without changing the plot viewport._  |
| class | [**SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) <br>_Abstract base class for visual effects applied to a series._  |
| class | [**SeriesInspection**](classQAccelPlot_1_1SeriesInspection.md) <br>_Data queries for one series: nearest data points, brackets, region statistics, and index pages._  |
| class | [**SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md) <br>_Controls the markers a series draws at its data points._  |
| class | [**SolidLine**](classQAccelPlot_1_1SolidLine.md) <br>_The default line style — renders a continuous solid line with no gaps._  |
| class | [**SpatialGrid**](classQAccelPlot_1_1SpatialGrid.md) <br>_Uniform-grid spatial index with bounded per-rectangle storage._  |
| class | [**TextLabel**](classQAccelPlot_1_1TextLabel.md) <br>_Text, font, color, and padding of an axis label, grouped as the_ `label` _property of_[_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _and_[_**Axis**_](classQAccelPlot_1_1Axis.md) _._ |
| class | [**TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) <br>_A tick label formatter that maps integer tick indices to a user-supplied list of strings._  |
| class | [**TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) <br>_Abstract base class for tick label formatters._  |
| struct | [**TickRequest**](structQAccelPlot_1_1TickRequest.md) <br>_The visible range of a linear axis and its tick counts, passed to_ `TickLabelFormatter::tickValues()` _._ |
| struct | [**TickSet**](structQAccelPlot_1_1TickSet.md) <br>_The visible major ticks of one axis viewport, passed to_ `TickLabelFormatter::formatTicks()` _._ |
| struct | [**TickSetFormat**](structQAccelPlot_1_1TickSetFormat.md) <br>_What a formatter decided for a whole_ `TickSet` _that a single value formatted later must follow._ |
| struct | [**TickSetLabels**](structQAccelPlot_1_1TickSetLabels.md) <br>_The text a formatter returns for a_ `TickSet` _._ |
| class | [**TransitionRunner**](classQAccelPlot_1_1TransitionRunner.md) <br>_Runs the enter, update, and exit transitions of one item, such as a custom series._  |
| class | [**UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md) <br>_Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix._  |
| class | [**ZeroLine**](classQAccelPlot_1_1ZeroLine.md) <br>_Style of the line at Y = 0 or X = 0, exposed as the_ `Grid.horizontalZeroLine` _and_`Grid.verticalZeroLine` _grouped properties._ |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**InspectionNS::Status**](namespaceQAccelPlot_1_1InspectionNS.md#enum-status) | [**InspectionStatus**](#typedef-inspectionstatus)  <br> |
| typedef [**InteractionNS::Interaction**](namespaceQAccelPlot_1_1InteractionNS.md#enum-interaction) | [**Interaction**](#typedef-interaction)  <br> |
| typedef InteractionNS::Interactions | [**Interactions**](#typedef-interactions)  <br> |
| typedef [**MarkerShapeNS::Shape**](namespaceQAccelPlot_1_1MarkerShapeNS.md#enum-shape) | [**MarkerShape**](#typedef-markershape)  <br> |
| typedef [**NanGapModeNS::Mode**](namespaceQAccelPlot_1_1NanGapModeNS.md#enum-mode) | [**NanGapMode**](#typedef-nangapmode)  <br> |
| typedef [**StepModeNS::Mode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) | [**StepMode**](#typedef-stepmode)  <br> |
| typedef [**TickPlacementNS::Mode**](namespaceQAccelPlot_1_1TickPlacementNS.md#enum-mode) | [**TickPlacement**](#typedef-tickplacement)  <br> |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  int | [**kMaxDashPatternSize**](#variable-kmaxdashpatternsize)   = `8`<br>_Largest dash pattern the renderer can carry to the shader._  |
|  double | [**kNearlyEqualEpsilon**](#variable-knearlyequalepsilon)   = `2.0 \* std::numeric\_limits&lt;double&gt;::epsilon()`<br> |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  bool | [**isEmptyChunk**](#function-isemptychunk) (const [**CurveChunk**](structQAccelPlot_1_1CurveChunk.md) & chunk) <br>_Returns_ `true` _when__chunk_ _contains no valid data point and can be skipped by hit tests._ |
|  bool | [**isValidCoordinate**](#function-isvalidcoordinate) (double value, bool logScale) noexcept<br> |
|  bool | [**nearlyEqual**](#function-nearlyequal) (double a, double b, double relativeEpsilon=kNearlyEqualEpsilon, double absoluteEpsilon=0.0) noexcept<br> |
|  bool | [**nearlyEqualOrBothNaN**](#function-nearlyequalorbothnan) (double a, double b) noexcept<br> |
|  double | [**renderOriginForViewport**](#function-renderoriginforviewport) (double origin, const [**Range**](structQAccelPlot_1_1Range.md) & viewport) noexcept<br> |
|  bool | [**renderOriginTooFar**](#function-renderorigintoofar) (double origin, const [**Range**](structQAccelPlot_1_1Range.md) & viewport) noexcept<br> |




























## Public Types Documentation





### typedef InspectionStatus {#typedef-inspectionstatus}

```C++
using QAccelPlot::InspectionStatus =  InspectionNS::Status;
```




<hr>




### typedef Interaction {#typedef-interaction}

```C++
using QAccelPlot::Interaction =  InteractionNS::Interaction;
```




<hr>




### typedef Interactions {#typedef-interactions}

```C++
using QAccelPlot::Interactions =  InteractionNS::Interactions;
```




<hr>




### typedef MarkerShape {#typedef-markershape}

```C++
using QAccelPlot::MarkerShape =  MarkerShapeNS::Shape;
```




<hr>




### typedef NanGapMode {#typedef-nangapmode}

```C++
using QAccelPlot::NanGapMode =  NanGapModeNS::Mode;
```




<hr>




### typedef StepMode {#typedef-stepmode}

```C++
using QAccelPlot::StepMode =  StepModeNS::Mode;
```




<hr>




### typedef TickPlacement {#typedef-tickplacement}

```C++
using QAccelPlot::TickPlacement =  TickPlacementNS::Mode;
```




<hr>
## Public Attributes Documentation





### variable kMaxDashPatternSize {#variable-kmaxdashpatternsize}

_Largest dash pattern the renderer can carry to the shader._ 
```C++
int QAccelPlot::kMaxDashPatternSize;
```




<hr>




### variable kNearlyEqualEpsilon {#variable-knearlyequalepsilon}

```C++
double QAccelPlot::kNearlyEqualEpsilon;
```




<hr>
## Public Functions Documentation





### function isEmptyChunk {#function-isemptychunk}

_Returns_ `true` _when__chunk_ _contains no valid data point and can be skipped by hit tests._
```C++
inline bool QAccelPlot::isEmptyChunk (
    const CurveChunk & chunk
) 
```




<hr>




### function isValidCoordinate {#function-isvalidcoordinate}

```C++
inline bool QAccelPlot::isValidCoordinate (
    double value,
    bool logScale
) noexcept
```




<hr>




### function nearlyEqual {#function-nearlyequal}

```C++
inline bool QAccelPlot::nearlyEqual (
    double a,
    double b,
    double relativeEpsilon=kNearlyEqualEpsilon,
    double absoluteEpsilon=0.0
) noexcept
```




<hr>




### function nearlyEqualOrBothNaN {#function-nearlyequalorbothnan}

```C++
inline bool QAccelPlot::nearlyEqualOrBothNaN (
    double a,
    double b
) noexcept
```




<hr>




### function renderOriginForViewport {#function-renderoriginforviewport}

```C++
inline double QAccelPlot::renderOriginForViewport (
    double origin,
    const Range & viewport
) noexcept
```




<hr>




### function renderOriginTooFar {#function-renderorigintoofar}

```C++
inline bool QAccelPlot::renderOriginTooFar (
    double origin,
    const Range & viewport
) noexcept
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/annotations/DataAnchor.hpp`

