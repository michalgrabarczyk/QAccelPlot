








# Namespace QAccelPlot::Internal



[**Namespace List**](namespaces.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md)




















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**InspectionScan**](namespaceQAccelPlot_1_1Internal_1_1InspectionScan.md) <br>_Inspection queries that scan every record; used for small series that are not ordered along the queried axis._  |


## Classes

| Type | Name |
| ---: | :--- |
| struct | [**AspectLockGroup**](structQAccelPlot_1_1Internal_1_1AspectLockGroup.md) <br>_An anchor axis and the perpendicular axes locked to it._  |
| struct | [**AxisLabelLayoutParams**](structQAccelPlot_1_1Internal_1_1AxisLabelLayoutParams.md) <br>_Inputs that place an axis label relative to the axis baseline._  |
| class | [**BlockRanges**](classQAccelPlot_1_1Internal_1_1BlockRanges.md) <br>[_**Ranges**_](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) _of a sliding history of data points, kept per block so that a few new or dropped data points need no full scan._ |
| struct | [**CalendarTickParams**](structQAccelPlot_1_1Internal_1_1CalendarTickParams.md) <br>_Inputs that place calendar ticks._  |
| class | [**CategoryColorTexture**](classQAccelPlot_1_1Internal_1_1CategoryColorTexture.md) <br>_Lookup texture of the fill and border color of each category slot, see_ `CategoryTable::slot()` _._ |
| class | [**CategoryList**](classQAccelPlot_1_1Internal_1_1CategoryList.md) <br>_The_ `categories` _list of a series: the_`Category` _objects and a lookup table that follows their edits._ |
| class | [**CategoryTable**](classQAccelPlot_1_1Internal_1_1CategoryTable.md) <br>_A snapshot of the categories of a series, looked up by value or name._  |
| class | [**CellValues**](classQAccelPlot_1_1Internal_1_1CellValues.md) <br>_Cell values stored as floats or as doubles._  |
| struct | [**ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) <br>_The colors a colormap gives besides its ramp and their thresholds, as a material keeps them._  |
| struct | [**ColormapExtremeUniforms**](structQAccelPlot_1_1Internal_1_1ColormapExtremeUniforms.md) <br>_The std140 uniform members that colormap\_extremes.glsl reads, at a 16-byte aligned offset._  |
| class | [**CoordinateReader**](classQAccelPlot_1_1Internal_1_1CoordinateReader.md) <br>_Reads the coordinates in a QML list of data points, and logs a warning for the first unreadable one._  |
| class | [**DataPointHover**](classQAccelPlot_1_1Internal_1_1DataPointHover.md) <br>_The hovered data point of a series that highlights single data points, and its hover color._  |
| struct | [**DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md) <br>_How a data texture takes data that grows at its end and loses its oldest items._  |
| struct | [**DataTextureUploadTotals**](structQAccelPlot_1_1Internal_1_1DataTextureUploadTotals.md) <br>_How many data textures were uploaded since the last reset, and how many bytes they held._  |
| class | [**EffectiveLimits**](classQAccelPlot_1_1Internal_1_1EffectiveLimits.md) <br>_The limits of an axis as they act on its viewport range, resolved once from the bounds, the smallest span, and the scale._  |
| struct | [**FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) <br>_The ends of a data range that a fit leaves room beyond._  |
| class | [**FrontStarts**](classQAccelPlot_1_1Internal_1_1FrontStarts.md) <br>_When an eased reveal front reaches each share of the items._  |
| struct | [**GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) <br>_How the shaders draw a_ `Glow` _halo; see shaders/glow.glsl._ |
| struct | [**GlowUniforms**](structQAccelPlot_1_1Internal_1_1GlowUniforms.md) <br>_The std140 uniform members of a_ `Glow` _halo,_`glowColor` _and_`glowParams` _, at a 16-byte aligned offset._ |
| struct | [**GrabSize**](structQAccelPlot_1_1Internal_1_1GrabSize.md) <br>_Sizes of one item grab._  |
| struct | [**GrowRange**](structQAccelPlot_1_1Internal_1_1GrowRange.md) <br>_The visible range of the axis items grow along, which places a baseline the axis cannot show._  |
| class | [**HeatmapCells**](classQAccelPlot_1_1Internal_1_1HeatmapCells.md) <br>_The cells of a heatmap grid, to which rows or columns can be appended._  |
| struct | [**HeatmapGridDimension**](structQAccelPlot_1_1Internal_1_1HeatmapGridDimension.md) <br>_One dimension of a heatmap grid:_ `count` _cells between the edges_`from` _and_`to` _._ |
| struct | [**HeatmapScroll**](structQAccelPlot_1_1Internal_1_1HeatmapScroll.md) <br>_Edges of a heatmap grid that scrolls: it moves by whole cells as rows or columns are appended and dropped._  |
| struct | [**HeatmapShaderMapping**](structQAccelPlot_1_1Internal_1_1HeatmapShaderMapping.md) <br>_How heatmap.frag maps an item-local pixel position_ _p_ _to a fractional cell coordinate along one dimension._ |
| class | [**HoverIndexBudget**](classQAccelPlot_1_1Internal_1_1HoverIndexBudget.md) <br>_Decides when queried data is worth a hover index._  |
| struct | [**InspectionBounds**](structQAccelPlot_1_1Internal_1_1InspectionBounds.md) <br>_Inclusive data-space region; infinite limits leave a dimension unbounded._  |
| class | [**InspectionCache**](classQAccelPlot_1_1Internal_1_1InspectionCache.md) <br>_Builds an_ `InspectionIndex` _on a worker thread from a snapshot of a series' records._ |
| struct | [**InspectionHit**](structQAccelPlot_1_1Internal_1_1InspectionHit.md) <br>_Nearest-data-point result: source index and pixel distance, or index -1._  |
| class | [**InspectionIndex**](classQAccelPlot_1_1Internal_1_1InspectionIndex.md) <br>_Immutable k-d tree over the valid data points of a series, with their order along each axis._  |
| struct | [**InspectionMetric**](structQAccelPlot_1_1Internal_1_1InspectionMetric.md) <br>_Pixel mapping of a series' plot area, used to measure on-screen distances._  |
| struct | [**InspectionNeighbors**](structQAccelPlot_1_1Internal_1_1InspectionNeighbors.md) <br>_Source indices of the valid data points on either side of an X value, or -1._  |
| struct | [**InspectionSource**](structQAccelPlot_1_1Internal_1_1InspectionSource.md) <br>_Read-only view over the XY records a series exposes to inspection queries._  |
| class | [**ItemClock**](classQAccelPlot_1_1Internal_1_1ItemClock.md) <br>_The start time and movement of each item of one group at the frame._  |
| struct | [**ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) <br>_The transition groups of a frame whose opacity the shaders animate._  |
| struct | [**ItemFadeGroup**](structQAccelPlot_1_1Internal_1_1ItemFadeGroup.md) <br>_The items of one transition group whose opacity the shaders animate._  |
| struct | [**ItemFadeGroupUniforms**](structQAccelPlot_1_1Internal_1_1ItemFadeGroupUniforms.md) <br>_The std140 uniform members of one fading transition group, see_ `ItemFadeGroup` _._ |
| struct | [**ItemOpacityUniforms**](structQAccelPlot_1_1Internal_1_1ItemOpacityUniforms.md) <br>_The std140 uniform members that shaders/item\_opacity.glsl reads, at a 16-byte aligned offset._  |
| struct | [**ItemTiming**](structQAccelPlot_1_1Internal_1_1ItemTiming.md) <br>_The timing of the items of one group, as shares of the transition duration._  |
| struct | [**ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) <br>_How the shaders fade the oldest items under a_ `FadeTrail` _effect._ |
| class | [**LabelDelegateItem**](classQAccelPlot_1_1Internal_1_1LabelDelegateItem.md) <br>_The instance of a_ `label.delegate` _, owned by the item whose label it replaces._ |
| struct | [**LockedRange**](structQAccelPlot_1_1Internal_1_1LockedRange.md) <br>_A viewport range of a locked axis with the pixel length it is drawn on._  |
| struct | [**LogGradientMapping**](structQAccelPlot_1_1Internal_1_1LogGradientMapping.md) <br>_Converts an interpolated x = log10(value / reference) to the palette coordinate scale \* (10^x - 1) + offset._  |
| struct | [**NumberView**](structQAccelPlot_1_1Internal_1_1NumberView.md) <br>_Read-only strided view over numbers stored as doubles or as floats; at most one pointer is set._  |
| struct | [**OpacitySegment**](structQAccelPlot_1_1Internal_1_1OpacitySegment.md) <br>_One animation of item opacity, on the timeline of an item._  |
| class | [**OpacityTimeline**](classQAccelPlot_1_1Internal_1_1OpacityTimeline.md) <br>_The opacity of an item over the time since it started, built from opacity animations._  |
| class | [**OutlinedRectangle**](classQAccelPlot_1_1Internal_1_1OutlinedRectangle.md) <br>_Item that fills its bounds and outlines them inside its edges._  |
| class | [**OverlayChildren**](classQAccelPlot_1_1Internal_1_1OverlayChildren.md) <br>_Objects declared inside an inspection tool in QML._  |
| class | [**PointerTracker**](classQAccelPlot_1_1Internal_1_1PointerTracker.md) <br>_Tracks the pointer over a plot from the plot's mouse and hover events._  |
| struct | [**RecordFrame**](structQAccelPlot_1_1Internal_1_1RecordFrame.md) <br>_What a series that draws one record per data point draws in a frame._  |
| class | [**RecordHitIndex**](classQAccelPlot_1_1Internal_1_1RecordHitIndex.md) <br>_Finds the drawn record nearest to a pixel position, for series that draw one record per data point._  |
| struct | [**RectUbo**](structQAccelPlot_1_1Internal_1_1RectUbo.md) <br>_Mirrors the std140 uniform block of rect.vert._  |
| class | [**RectVertexCache**](classQAccelPlot_1_1Internal_1_1RectVertexCache.md) <br>_Vertices of a series that draws each rectangle as a quad positioned from a data texture._  |
| class | [**RectangleZoomOverlay**](classQAccelPlot_1_1Internal_1_1RectangleZoomOverlay.md) <br> |
| class | [**ResettableValue**](classQAccelPlot_1_1Internal_1_1ResettableValue.md) &lt;typename T&gt;<br>_A property value that is either set explicitly or follows a default._  |
| class | [**RowUploadTexture**](classQAccelPlot_1_1Internal_1_1RowUploadTexture.md) <br>_RGBA8888 texture that uploads only the rows of its image that changed._  |
| class | [**ScopedPaintedItemTextures**](classQAccelPlot_1_1Internal_1_1ScopedPaintedItemTextures.md) <br>_Rasterizes the painted items under a root item at a capture scale until destroyed._  |
| class | [**SelectionRectangle**](classQAccelPlot_1_1Internal_1_1SelectionRectangle.md) <br>_Draws the gesture or the selected region of a_ [_**SelectionTool**_](classQAccelPlot_1_1SelectionTool.md) _, clipped to the plot area._ |
| class | [**SeriesEffectList**](classQAccelPlot_1_1Internal_1_1SeriesEffectList.md) <br>_The_ `effects` _list of one series._ |
| class | [**SlidingBuffer**](classQAccelPlot_1_1Internal_1_1SlidingBuffer.md) &lt;typename T&gt;<br>_Contiguous buffer of numbers that grows at its end and drops elements from its front._  |
| class | [**SourceInspection**](classQAccelPlot_1_1Internal_1_1SourceInspection.md) <br>_Inspection queries that read a series' own buffer whose records are ordered along one axis._  |
| struct | [**SplitPrecisionUniforms**](structQAccelPlot_1_1Internal_1_1SplitPrecisionUniforms.md) <br>_The std140 uniform members_ `splitValues` _and_`splitPrecisionOne` _, at a 4-byte aligned offset._ |
| struct | [**SplitPrecisionValue**](structQAccelPlot_1_1Internal_1_1SplitPrecisionValue.md) <br>_A double carried to the GPU as two floats,_ `high` _+_`low` _._ |
| struct | [**SplitValueRangeUniforms**](structQAccelPlot_1_1Internal_1_1SplitValueRangeUniforms.md) <br>_The std140 uniform members_ `valueMin` _and_`valueMax` _that split\_precision.glsl reads, at an 8-byte aligned offset._ |
| class | [**StoreTransition**](classQAccelPlot_1_1Internal_1_1StoreTransition.md) <br>_Shows the runs of a_ `TransitionRunner` _as the drawn data points of a_`DataPointStore` _._ |
| struct | [**SummaryAccumulator**](structQAccelPlot_1_1Internal_1_1SummaryAccumulator.md) <br>_Running data-point-weighted Y statistics that can be merged across disjoint data point sets._  |
| struct | [**TransitionFrameInput**](structQAccelPlot_1_1Internal_1_1TransitionFrameInput.md) <br>_The two sides of a transition and the steps of its slots at one frame._  |
| struct | [**TransitionItems**](structQAccelPlot_1_1Internal_1_1TransitionItems.md) <br>_Items on one side of a transition,_ `TransitionLayout::stride` _values each._ |
| struct | [**TransitionLayout**](structQAccelPlot_1_1Internal_1_1TransitionLayout.md) <br>_How a series' items animate._  |
| struct | [**TransitionSlots**](structQAccelPlot_1_1Internal_1_1TransitionSlots.md) <br>_Slots a data change animates._  |
| struct | [**TransitionStep**](structQAccelPlot_1_1Internal_1_1TransitionStep.md) <br>_The state of one slot's transition at the frame._  |
| struct | [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) <br>_An SI unit prefix: its output symbol and its power of ten._  |
| struct | [**ViewportRequest**](structQAccelPlot_1_1Internal_1_1ViewportRequest.md) <br>_A viewport range to set on an axis._  |


## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**AspectLinkStatus**](#enum-aspectlinkstatus)  <br>_Whether the link from an axis to its_ `aspectAxis` _is in effect, and why not._ |
| enum  | [**InspectionAxis**](#enum-inspectionaxis)  <br>_Data dimension a query measures along, or along which a series' records are ordered._  |
| enum  | [**InspectionMatching**](#enum-inspectionmatching)  <br>_How_ `PlotInspector` _and_`SelectionTool` _match a series' data points to a position._ |
| enum  | [**TransitionKind**](#enum-transitionkind)  <br>_How a transition moves its items: one value per transition class._  |
| enum  | [**ViewportChange**](#enum-viewportchange)  <br>_What a call that sets viewport ranges does to the requests the locked axes remember._  |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  auto | [**kCellClickDistance**](#variable-kcellclickdistance)   = `qreal{4.0}`<br>_Farthest a click on a heatmap cell may move, in logical pixels._  |
|  auto | [**kCenterPivot**](#variable-kcenterpivot)   = `0.5`<br>_The pivot at a range's center, 0 being its min and 1 its max: the default pivot._  |
|  auto | [**kDayMs**](#variable-kdayms)   = `24 \* kHourMs`<br> |
|  auto | [**kDefaultHoverRadius**](#variable-kdefaulthoverradius)   = `qreal{6.0}`<br>_Default_ `hoverRadius` _of the series and annotations that pick marks: pixels beyond the drawn edge._ |
|  int | [**kFadeCurveSamples**](#variable-kfadecurvesamples)   = `32`<br>_Number of opacity samples over the timeline of an item._  |
|  int | [**kFadeGroupCount**](#variable-kfadegroupcount)   = `2`<br>_Most transition groups that fade at once: the kept items, and the added or removed ones._  |
|  int | [**kFadeStartSamples**](#variable-kfadestartsamples)   = `16`<br>_Number of samples of the start times of the items along an eased reveal front._  |
|  auto | [**kHourMs**](#variable-khourms)   = `60 \* kMinuteMs`<br> |
|  int | [**kMaxDataTextureWidth**](#variable-kmaxdatatexturewidth)   = `{8192}`<br>_Largest number of floats stored per data texture row, one float per RGBA8 texel._  |
|  auto | [**kMinuteMs**](#variable-kminutems)   = `60 \* kSecondMs`<br> |
|  auto | [**kMonthMs**](#variable-kmonthms)   = `30 \* kDayMs`<br> |
|  auto | [**kRectangleZoomMinimumSize**](#variable-krectanglezoomminimumsize)   = `qreal{6.0}`<br>_Default_ `PlotRectangleZoom::minimumSize` _, in logical pixels._ |
|  auto | [**kSecondMs**](#variable-ksecondms)   = `qint64{1000}`<br>_Lengths of clock and calendar units in milliseconds, as tick steps count them: 30 days per month, 365 per year._  |
|  int | [**kTrailEasingSamples**](#variable-ktraileasingsamples)   = `16`<br>_Number of samples of the_ `FadeTrail` _easing curve._ |
|  auto | [**kVerticalLabelRotation**](#variable-kverticallabelrotation)   = `qreal{90.0}`<br>_Default rotation in degrees of a label beside a vertical axis or color strip, reading top to bottom._  |
|  auto | [**kYearMs**](#variable-kyearms)   = `365 \* kDayMs`<br> |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**allocateRecordVertices**](#function-allocaterecordvertices) (QSGGeometryNode & node, const [**RecordFrame**](structQAccelPlot_1_1Internal_1_1RecordFrame.md) & frame) <br>_Sizes the vertex buffer of_ _node_ _for_`reservedRecordCount()` _records of__frame_ _._ |
|  bool | [**areInvertedBounds**](#function-areinvertedbounds) (double lowerBound, double upperBound) <br>_Returns whether_ _lowerBound_ _is above__upperBound_ _, which makes both bounds of limits ineffective._ |
|  AspectLinkStatus | [**aspectLinkStatus**](#function-aspectlinkstatus) (const [**Axis**](classQAccelPlot_1_1Axis.md) \* axis, const QList&lt; [**Axis**](classQAccelPlot_1_1Axis.md) \* &gt; & attached) <br>_Returns the status of the link from_ _axis_ _to its_`aspectAxis` _among the axes__attached_ _to one plot._ |
|  const char \* | [**aspectLinkWarning**](#function-aspectlinkwarning) (AspectLinkStatus status) <br>_Returns the warning that explains a rejected_ _status_ _, or_`nullptr` _when__status_ _warns about nothing._ |
|  [**AspectLockGroup**](structQAccelPlot_1_1Internal_1_1AspectLockGroup.md) | [**aspectLockGroupOf**](#function-aspectlockgroupof) (const QList&lt; [**Axis**](classQAccelPlot_1_1Axis.md) \* &gt; & attached, [**Axis**](classQAccelPlot_1_1Axis.md) \* axis) <br>_Returns the locked group among the axes_ _attached_ _to one plot that__axis_ _anchors or belongs to._ |
|  QList&lt; [**AspectLockGroup**](structQAccelPlot_1_1Internal_1_1AspectLockGroup.md) &gt; | [**aspectLockGroups**](#function-aspectlockgroups) (const QList&lt; [**Axis**](classQAccelPlot_1_1Axis.md) \* &gt; & attached) <br>_Returns the locked groups formed by the active links among the axes_ _attached_ _to one plot._ |
|  bool | [**assignNonNegative**](#function-assignnonnegative) (qreal & member, qreal requested) <br>_Stores_ _requested_ _, clamped to 0 or more, in__member_ _and returns_`true` _when that changes it._ |
|  QPointF | [**axisLabelCenter**](#function-axislabelcenter) (const [**AxisLabelLayoutParams**](structQAccelPlot_1_1Internal_1_1AxisLabelLayoutParams.md) & params) <br>_Returns the center of the axis label described by_ _params_ _, in item coordinates._ |
|  std::optional&lt; [**AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) &gt; | [**calendarTickValues**](#function-calendartickvalues) (const [**CalendarTickParams**](structQAccelPlot_1_1Internal_1_1CalendarTickParams.md) & params) <br>_Returns the visible ticks at round clock times and calendar dates._  |
|  std::vector&lt; [**CategoryColorTexture::SlotColors**](structQAccelPlot_1_1Internal_1_1CategoryColorTexture_1_1SlotColors.md) &gt; | [**categorySlotColors**](#function-categoryslotcolors) (const [**CategoryTable**](classQAccelPlot_1_1Internal_1_1CategoryTable.md) & table, const QColor & seriesFill, const QColor & seriesBorder) <br>_Returns the colors of every slot of_ _table_ _, see_`CategoryTable::slot()` _: slot 0 in__seriesFill_ _and__seriesBorder_ _, and each category in its colors, falling back to the series colors where it sets none._ |
|  qreal | [**clampAntialiasingFeather**](#function-clampantialiasingfeather) (qreal feather) <br>_Returns_ _feather_ _clamped to the [0, 10] pixel range of the series'_`antialiasingFeather` _properties._ |
|  [**ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) | [**colormapExtremeSettings**](#function-colormapextremesettings) (const [**Colormap**](classQAccelPlot_1_1Colormap.md) \* colormap, double origin=0.0) <br>_Returns the extreme settings of_ _colormap_ _, with its thresholds less__origin_ _, or unset settings when__colormap_ _is null._ |
|  [**ColormapExtremeUniforms**](structQAccelPlot_1_1Internal_1_1ColormapExtremeUniforms.md) | [**colormapExtremeUniforms**](#function-colormapextremeuniforms) (const [**ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) & settings) <br>_Returns the uniforms that draw color values by_ _settings_ _._ |
|  [**ItemFadeGroup**](structQAccelPlot_1_1Internal_1_1ItemFadeGroup.md) | [**compactedFadeGroup**](#function-compactedfadegroup) (const [**ItemFadeGroup**](structQAccelPlot_1_1Internal_1_1ItemFadeGroup.md) & group, int first, const std::vector&lt; int &gt; & kept) <br>_Returns_ _group_ _after some of its items are left out of the drawn items; it starts at drawn index__first_ _._ |
|  int | [**compareColormapExtremeSettings**](#function-comparecolormapextremesettings) (const [**ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) & left, const [**ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) & right) <br>_Orders the extreme settings_ _left_ _and__right_ _of two materials: 0 when they draw alike, otherwise -1 or 1._ |
|  int | [**compareGlowStyles**](#function-compareglowstyles) (const [**GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) & left, const [**GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) & right) noexcept<br>_Orders_ _left_ _and__right_ _for_`QSGMaterial::compare()` _: negative, 0, or positive._ |
|  int | [**compareItemFades**](#function-compareitemfades) (const [**ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) & left, const [**ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) & right) noexcept<br>_Orders_ _left_ _and__right_ _for_`QSGMaterial::compare()` _: negative, 0, or positive._ |
|  int | [**compareItemTrails**](#function-compareitemtrails) (const [**ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) & left, const [**ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) & right) noexcept<br>_Orders_ _left_ _and__right_ _for_`QSGMaterial::compare()` _: negative, 0, or positive._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**containLockedRanges**](#function-containlockedranges) (const [**LockedRange**](structQAccelPlot_1_1Internal_1_1LockedRange.md) & anchor, QList&lt; [**LockedRange**](structQAccelPlot_1_1Internal_1_1LockedRange.md) &gt; & members) <br>_Applies the contain policy to a locked group._  |
|  QSGGeometryNode \* | [**createRecordNode**](#function-createrecordnode) (const QSGGeometry::AttributeSet & attributes, QSGMaterial \* material) <br>_Returns an empty triangle node of_ _attributes_ _that owns its geometry and__material_ _._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**dataFitRange**](#function-datafitrange) (const [**Range**](structQAccelPlot_1_1Range.md) & dataRange, bool logScale, const [**FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) & room={}, double padding=0.0) <br>_Returns the viewport range that fits_ _dataRange_ _on an axis with__logScale_ _, with__room_ _and__padding_ _._ |
|  double | [**dataLengthOf**](#function-datalengthof) (const [**Range**](structQAccelPlot_1_1Range.md) & range) <br>_Returns how many data units_ _range_ _covers, whatever its direction._ |
|  int | [**dataTextureHeight**](#function-datatextureheight) (const int floatCount, const int width) <br>_Returns the number of rows of_ _width_ _floats needed to store__floatCount_ _floats._ |
|  qint64 | [**dataTextureItemCapacity**](#function-datatextureitemcapacity) (const int maxTextureSize, const int floatsPerItem) <br>_Returns how many items of_ _floatsPerItem_ _floats fit in a data texture on a GPU with texture limit__maxTextureSize_ _._ |
|  [**DataTextureUploadTotals**](structQAccelPlot_1_1Internal_1_1DataTextureUploadTotals.md) | [**dataTextureUploadTotals**](#function-datatextureuploadtotals) () <br>_Returns the totals since the last reset. Thread-safe._  |
|  int | [**dataTextureWidth**](#function-datatexturewidth) (const int maxTextureSize) <br>_Returns the floats per data texture row on a GPU with texture limit_ _maxTextureSize_ _._ |
|  const QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; & | [**defaultUnitPrefixes**](#function-defaultunitprefixes) () <br>_Returns every power-of-1000 prefix from quecto to quetta, including the bare unit, by ascending exponent._  |
|  qreal | [**distanceToBox**](#function-distancetobox) (qreal x, qreal y, const std::pair&lt; qreal, qreal &gt; & xs, const std::pair&lt; qreal, qreal &gt; & ys) <br>_Returns the pixel distance from (_ _x_ _,__y_ _) to the box spanning__xs_ _and__ys_ _; 0 inside._ |
|  double | [**distanceToInterval**](#function-distancetointerval) (double position, double a, double b) noexcept<br>_Returns the signed distance from_ _position_ _to the closed interval between__a_ _and__b_ _._ |
|  qreal | [**edgePixel**](#function-edgepixel) (double value, const [**Axis**](classQAccelPlot_1_1Axis.md) & axis, qreal length) <br>_Maps_ _value_ _on__axis_ _to item pixels along an item side__length_ _pixels long._ |
|  qreal | [**explicitTickStep**](#function-explicittickstep) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet) <br>_Returns the step shared by the explicit ticks of_ _tickSet_ _on a linear axis._ |
|  qreal | [**finiteEdgePixel**](#function-finiteedgepixel) (double value, const [**Axis**](classQAccelPlot_1_1Axis.md) & axis, qreal length) <br>_Maps_ _value_ _like_`edgePixel()` _, but places an out-of-domain value at the plot edge, 0 or__length_ _._ |
|  [**GlowUniforms**](structQAccelPlot_1_1Internal_1_1GlowUniforms.md) | [**glowUniforms**](#function-glowuniforms) (const [**GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) & style) <br>_Returns the uniforms that draw_ _style_ _._ |
|  [**GrabSize**](structQAccelPlot_1_1Internal_1_1GrabSize.md) | [**grabSizeFor**](#function-grabsizefor) (const QSize & pixels, qreal devicePixelRatio) <br>_Returns the grab whose image is closest to_ _pixels_ _in a window at__devicePixelRatio_ _._ |
|  double | [**growBaseline**](#function-growbaseline) (double baseline, const [**Axis**](classQAccelPlot_1_1Axis.md) \* valueAxis) <br>_Returns the value that items drawn from_ _baseline_ _on__valueAxis_ _grow from._ |
|  [**GrowRange**](structQAccelPlot_1_1Internal_1_1GrowRange.md) | [**growRange**](#function-growrange) (const [**Axis**](classQAccelPlot_1_1Axis.md) \* valueAxis) <br>_Returns the visible range of_ _valueAxis_ _that places grow baselines; without an axis, both bounds are 0._ |
|  bool | [**hoverAllowedByEnvironment**](#function-hoverallowedbyenvironment) () <br>_Returns whether items may accept hover events:_ `false` _only when_`QACCELPLOT_HOVER_ENABLED` _is 0._ |
|  QByteArray | [**imageFormatForPath**](#function-imageformatforpath) (const QString & path) <br>_Returns the lowercase_ `QImageWriter` _format for__path's_ _suffix, or an empty array when none can write it._ |
|  std::vector&lt; double &gt; | [**interleave**](#function-interleave) (std::initializer\_list&lt; std::reference\_wrapper&lt; const QList&lt; qreal &gt; &gt; &gt; columns) <br>_Interleaves the first values of_ _columns_ _, as many as the shortest column holds, into data points of one value per column._ |
|  std::vector&lt; double &gt; | [**interleave**](#function-interleave) (std::initializer\_list&lt; std::reference\_wrapper&lt; const std::vector&lt; double &gt; &gt; &gt; columns) <br>`std::vector` _overload of_`interleave` _(__columns_ _)._ |
|  void | [**invokeQueuedOnce**](#function-invokequeuedonce) (QObject \* context, bool & queued, Function function) <br>_Calls_ _function_ _once control returns to the event loop of__context_ _, unless a call is already queued._ |
|  [**ItemOpacityUniforms**](structQAccelPlot_1_1Internal_1_1ItemOpacityUniforms.md) | [**itemOpacityUniforms**](#function-itemopacityuniforms) (const [**ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) & fade, const [**ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) & trail) <br>_Returns the uniforms that fade the items of_ _fade_ _and__trail_ _._ |
|  [**ItemTiming**](structQAccelPlot_1_1Internal_1_1ItemTiming.md) | [**itemTiming**](#function-itemtiming) (const [**TransitionStep**](structQAccelPlot_1_1Internal_1_1TransitionStep.md) & step, int itemCount) <br>_Returns the timing of a group of_ _itemCount_ _items under__step_ _._ |
|  bool | [**keptItemsChanged**](#function-keptitemschanged) (const [**TransitionItems**](structQAccelPlot_1_1Internal_1_1TransitionItems.md) & from, const [**TransitionItems**](structQAccelPlot_1_1Internal_1_1TransitionItems.md) & to, int stride) <br>_Returns_ `true` _when an item below both counts of__from_ _and__to_ _,__stride_ _values each, changes._ |
|  [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) | [**largestMagnitudePrefix**](#function-largestmagnitudeprefix) (qreal magnitude, const QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; & prefixes) <br>_Returns the prefix of_ _prefixes_ _with the largest exponent at which__magnitude_ _is still at least 1._ |
|  std::optional&lt; QPointF &gt; | [**linePathPoint**](#function-linepathpoint) (const [**CurveDataView**](structQAccelPlot_1_1CurveDataView.md) & data, int pointCount, int index, int corner, [**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) mode, bool logScaleX, bool logScaleY) <br>_Returns path point_ _corner_ _of data point__index_ _on the drawn line of__pointCount_ _data points._ |
|  QString | [**localFilePath**](#function-localfilepath) (const QString & pathOrUrl) <br>_Returns_ _pathOrUrl_ _as a local file path; a_`file:` _URL, as a QML file dialog returns, is converted._ |
|  QTimeZone | [**localTimeZone**](#function-localtimezone) () <br>_Returns the time zone of the system, in which date-time tick labels are written._  |
|  [**LogGradientMapping**](structQAccelPlot_1_1Internal_1_1LogGradientMapping.md) | [**logGradientMapping**](#function-loggradientmapping) (const Qt::Orientation direction, const qreal minimum, const qreal maximum) <br>_Returns the mapping of a gradient running from_ _minimum_ _to__maximum_ _along a log axis._ |
|  float | [**logGradientValue**](#function-loggradientvalue) (const qreal value, const qreal reference) <br>_Returns log10(_ _value_ _/__reference_ _), the value to interpolate across a log axis._ |
|  QString | [**logTickLabel**](#function-logticklabel) (qreal value) <br>_Returns a decade_ _value_ _as a superscript power of ten, such as "10²" or "10⁻³"._ |
|  qreal | [**maxImageResolution**](#function-maximageresolution) () <br>_Returns the largest resolution in dots per inch that_ `setImageResolution()` _can store._ |
|  int | [**maxTextureSize**](#function-maxtexturesize) (QQuickWindow \* window) <br>_Returns the largest texture width and height, in pixels, that_ _window's_ _GPU supports._ |
|  [**ViewportRequest**](structQAccelPlot_1_1Internal_1_1ViewportRequest.md) | [**movedRequest**](#function-movedrequest) (const [**ViewportRequest**](structQAccelPlot_1_1Internal_1_1ViewportRequest.md) & request, const [**Range**](structQAccelPlot_1_1Range.md) & before, const [**Range**](structQAccelPlot_1_1Range.md) & after, qreal unwidenedPivot) <br>_Returns_ _request_ _moved and scaled as its axis' viewport range changes from__before_ _to__after_ _._ |
|  QString | [**numericLabel**](#function-numericlabel) (qreal value, qreal tickStep, int decimals=-1) <br>_Returns_ _value_ _with__decimals_ _decimal places, or, while__decimals_ _is negative, with the decimal places needed to write__tickStep_ _exactly._ |
|  qreal | [**ownPrefixTickLabelStep**](#function-ownprefixticklabelstep) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet, qsizetype index) <br>_Returns the step for the label of the tick at_ _index_ _in__tickSet_ _when it has a unit prefix of its own._ |
|  void | [**paintAxisLabel**](#function-paintaxislabel) (QPainter \* painter, const [**AxisLabel**](classQAccelPlot_1_1AxisLabel.md) & label, const QRectF & dataRect, qreal baseline, Qt::Edge outward, const QColor & color) <br>_Paints the text of_ _label_ _in__color_ _, placed by its alignment, rotation, padding, and offset._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**pannedRange**](#function-pannedrange) (const [**Range**](structQAccelPlot_1_1Range.md) & range, qreal fraction, bool logarithmic) <br>_Returns_ _range_ _shifted by__fraction_ _of its span; a positive__fraction_ _moves it toward_`max` _._ |
|  bool | [**partialDataTextureUploads**](#function-partialdatatextureuploads) () <br>_Returns whether this build can upload some rows of a data texture, which needs the private Qt API._  |
|  double | [**placeGrowBaseline**](#function-placegrowbaseline) (double baseline, const [**GrowRange**](structQAccelPlot_1_1Internal_1_1GrowRange.md) & growRange) <br>_Returns the value that items drawn from_ _baseline_ _grow from in__growRange_ _._ |
|  [**TransitionSlots**](structQAccelPlot_1_1Internal_1_1TransitionSlots.md) | [**plannedSlots**](#function-plannedslots) (int fromCount, int toCount, bool keptChanged, std::optional&lt; TransitionKind &gt; enter, std::optional&lt; TransitionKind &gt; update, std::optional&lt; TransitionKind &gt; exit) <br>_Returns the slots that animate a change from_ _fromCount_ _to__toCount_ _items._ |
|  std::optional&lt; int &gt; | [**powerOfTenExponent**](#function-poweroftenexponent) (qreal value) <br>_Returns the exponent of_ _value_ _when it is a power of ten, within floating-point rounding error._ |
|  [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) | [**prefixWithExponent**](#function-prefixwithexponent) (int exponent, const QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; & prefixes) <br>_Returns the prefix of_ _prefixes_ _whose power of ten is__exponent_ _, or the bare unit when none matches._ |
|  std::optional&lt; std::vector&lt; double &gt; &gt; | [**readCoordinateLists**](#function-readcoordinatelists) (const char \* seriesName, const QJSValue & xs, const QJSValue & ys) <br>_Returns the QML lists_ _xs_ _and__ys_ _as interleaved XY doubles, like_`readPointList()` _._ |
|  std::vector&lt; [**GradientStopData**](structQAccelPlot_1_1GradientStopData.md) &gt; | [**readEffectStops**](#function-readeffectstops) (const [**Colormap**](classQAccelPlot_1_1Colormap.md) \* colormap, QObject \* gradient) <br>_Returns the color stops of a gradient effect: the_ _colormap_ _ramp when set, otherwise the stops of the QML_`Gradient` ___gradient_ _._ |
|  std::vector&lt; [**GradientStopData**](structQAccelPlot_1_1GradientStopData.md) &gt; | [**readGradientStopList**](#function-readgradientstoplist) (const QVariantList & stopObjects) <br>_Reads a list of stop objects, each exposing_ `position` _and_`color` _, into position order._ |
|  [**OpacityTimeline**](classQAccelPlot_1_1Internal_1_1OpacityTimeline.md) | [**readOpacityAnimations**](#function-readopacityanimations) (const QList&lt; QObject \* &gt; & animations, QStringList \* problems=nullptr) <br>_Reads the Qt Quick animations of_ `"opacity"` _among__animations_ _, which run together, as one timeline._ |
|  std::optional&lt; std::vector&lt; double &gt; &gt; | [**readPointList**](#function-readpointlist) (const char \* seriesName, const QJSValue & points) <br>_Returns the QML list_ _points_ _as interleaved XY doubles, or_`std::nullopt` _when it is not a list._ |
|  int | [**recordCapacity**](#function-recordcapacity) (QQuickWindow \* window, int floatsPerRecord, int vertexBytesPerRecord) <br>_Returns how many records a series draws that reads them from the data texture by a float vertex id._  |
|  void | [**recordDataTextureUpload**](#function-recorddatatextureupload) (std::int64\_t bytes) <br>_Adds one upload of_ _bytes_ _to the totals. Thread-safe._ |
|  bool | [**recordFrameDrawn**](#function-recordframedrawn) (const [**RecordFrame**](structQAccelPlot_1_1Internal_1_1RecordFrame.md) & frame, bool & softwareWarned) <br>_Returns whether_ _frame_ _is drawn; warns once through__softwareWarned_ _when the backend cannot run custom shaders._ |
|  int | [**reservedItemCount**](#function-reserveditemcount) (const int count, const int limit, const int minimum=1) <br>_Returns how many items to make room for as data of_ _count_ _items grows: at least__minimum_ _, at most__limit_ _unless__count_ _is more._ |
|  int | [**reservedRecordCount**](#function-reservedrecordcount) (int drawnCount) <br>_Returns how many data points the vertex buffer of a record node holds room for, given_ _drawnCount_ _drawn ones._ |
|  void | [**resetDataTextureUploadTotals**](#function-resetdatatextureuploadtotals) () <br>_Sets the totals back to zero. Thread-safe._  |
|  void | [**resolveGradientValueRange**](#function-resolvegradientvaluerange) (Payload & payload, const [**Range**](structQAccelPlot_1_1Range.md) & dataRange) <br>_Fills each unset gradient value bound of_ _payload_ _from__dataRange_ _._ |
|  QSizeF | [**rotatedBoundingSize**](#function-rotatedboundingsize) (const QSizeF & size, qreal degrees) <br>_Returns the size of the box that holds_ _size_ _rotated by__degrees_ _._ |
|  void | [**setImageResolution**](#function-setimageresolution) (QImage & image, qreal dpi) <br>_Sets the resolution stored with_ _image_ _to__dpi_ _dots per inch, at most_`maxImageResolution()` _._ |
|  std::size\_t | [**shortestLength**](#function-shortestlength) (const Lists &... lists) <br>_Returns the size of the shortest of_ _lists_ _._ |
|  const QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; & | [**siUnitPrefixes**](#function-siunitprefixes) () <br>_Returns every SI prefix from quecto to quetta, including the bare unit, by ascending exponent._  |
|  [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) | [**snappedUnitPrefix**](#function-snappedunitprefix) (int exponent, const QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; & prefixes) <br>_Returns the prefix of_ _prefixes_ _with the largest exponent not above__exponent_ _._ |
|  QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; | [**sortedUnitPrefixes**](#function-sortedunitprefixes) (QList&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; prefixes) <br>_Returns_ _prefixes_ _sorted by ascending exponent, without duplicates._ |
|  [**SplitPrecisionValue**](structQAccelPlot_1_1Internal_1_1SplitPrecisionValue.md) | [**splitPrecision**](#function-splitprecision) (double value) <br>_Returns_ _value_ _split into a float high part and the float remainder._ |
|  QVector2D | [**splitPrecisionUniform**](#function-splitprecisionuniform) (double value) <br>_Returns_ _value_ _split by_`splitPrecision()` _as the (high, low) pair of a shader uniform._ |
|  [**SplitPrecisionUniforms**](structQAccelPlot_1_1Internal_1_1SplitPrecisionUniforms.md) | [**splitPrecisionUniforms**](#function-splitprecisionuniforms) (bool splitValues) <br>_Returns the uniforms that read each value as a high and a low float when_ _splitValues_ _._ |
|  std::vector&lt; float &gt; | [**splitPrecisionValues**](#function-splitprecisionvalues) (const double \* values, std::size\_t count) <br>_Returns_ _count_ _values from__values_ _split by_`splitPrecision()` _, interleaved as high, low._ |
|  [**SplitValueRangeUniforms**](structQAccelPlot_1_1Internal_1_1SplitValueRangeUniforms.md) | [**splitValueRangeUniforms**](#function-splitvaluerangeuniforms) (const QVector2D & min, const QVector2D & max) <br>_Returns the uniforms that map the split-precision (high, low) values_ _min_ _and__max_ _to the colormap ends._ |
|  std::optional&lt; QPointF &gt; | [**stepCorner**](#function-stepcorner) (const [**CurveDataView**](structQAccelPlot_1_1CurveDataView.md) & data, int from, int to, int corner, [**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) mode, bool logScaleX, bool logScaleY) <br>_Returns corner_ _corner_ _of the step from data point__from_ _to data point__to_ _, in data space._ |
|  int | [**stepCornerCount**](#function-stepcornercount) ([**StepMode**](namespaceQAccelPlot_1_1StepModeNS.md#enum-mode) mode) noexcept<br>_Returns the number of line path points per data point for_ _mode:_ _the data point and the step corners after it._ |
|  bool | [**supportsCustomShaderRendering**](#function-supportscustomshaderrendering) (const QQuickWindow \* window) <br>_Returns_ `true` _when__window_ _renders through a hardware scene graph backend that runs custom shaders._ |
|  qreal | [**tickLabelStep**](#function-ticklabelstep) (const [**TickSet**](structQAccelPlot_1_1TickSet.md) & tickSet, qsizetype index) <br>_Returns the step that the label of the tick at_ _index_ _in__tickSet_ _resolves to._ |
|  qreal | [**toPrefix**](#function-toprefix) (qreal value, const [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) & prefix) <br>_Returns_ _value_ _, given in the base unit, expressed in__prefix_ _._ |
|  float | [**unboundedGradientCoordinate**](#function-unboundedgradientcoordinate) (const Qt::Orientation direction, const qreal value, const qreal minimum, const qreal maximum) <br>_Returns an unbounded palette coordinate for a data-space_ _value_ _._ |
|  std::optional&lt; [**UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) &gt; | [**unitPrefixFromSymbol**](#function-unitprefixfromsymbol) (const QString & symbol) <br>_Returns the SI prefix written as_ _symbol_ _, or_`std::nullopt` _when__symbol_ _is not an SI prefix._ |
|  QSGGeometryNode \* | [**updateRecordNode**](#function-updaterecordnode) (QSGNode \* oldNode, const [**RecordFrame**](structQAccelPlot_1_1Internal_1_1RecordFrame.md) & frame, const [**DataPointStore**](classQAccelPlot_1_1DataPointStore.md) & store, std::uint64\_t & uploadedRevision, UpdateMaterial && updateMaterial) <br>_Returns the node that draws_ _frame_ _with a__Material_ _, reusing__oldNode_ _, or_`nullptr` _when__frame_ _is not drawn._ |
|  void | [**uploadDataTexture**](#function-uploaddatatexture) (std::unique\_ptr&lt; QSGTexture &gt; & texture, QQuickWindow \* window, const QImage & image, int firstRow, int rowCount) <br>_Uploads_ _rowCount_ _rows of__image_ _from__firstRow_ _on to the live-data texture using the configured Qt API path._ |
|  void | [**uploadRecordData**](#function-uploadrecorddata) ([**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) & material, const [**RecordFrame**](structQAccelPlot_1_1Internal_1_1RecordFrame.md) & frame, const [**DataPointStore**](classQAccelPlot_1_1DataPointStore.md) & store, std::uint64\_t & uploadedRevision, bool newMaterial) <br>_Uploads the render data of_ _store_ _to__material_ _unless__uploadedRevision_ _is its render revision._ |
|  std::optional&lt; qreal &gt; | [**valueIfSet**](#function-valueifset) (const qreal value) <br>_Returns_ _value_ _, or_`std::nullopt` _when it is NaN, the unset state of an effect property._ |
|  qreal | [**wheelZoomFactor**](#function-wheelzoomfactor) (qreal zoomScaleFactor, bool zoomingIn, qreal steps=1.0) <br>_Returns the span multiplier for mouse-wheel zoom with a_ _zoomScaleFactor_ _in (0, 1)._ |
|  std::pair&lt; qreal, qreal &gt; | [**widenedSpan**](#function-widenedspan) (qreal a, qreal b, qreal minimumSize) <br>_Returns the pixel span between edges_ _a_ _and__b_ _, widened around its center to at least__minimumSize_ _._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**withoutRoundingCreep**](#function-withoutroundingcreep) (const [**Range**](structQAccelPlot_1_1Range.md) & requested, const [**Range**](structQAccelPlot_1_1Range.md) & result, const [**Range**](structQAccelPlot_1_1Range.md) & current) <br>_Returns_ _current_ _when__result_ _widened__requested_ _and differs from__current_ _by no more than rounding._ |
|  QString | [**writeImageFile**](#function-writeimagefile) (const QImage & image, const QString & path, const QByteArray & format, int quality) <br>_Writes_ _image_ _to__path_ _in__format_ _and returns an error message, or an empty string on success._ |
|  void | [**writeRectUniforms**](#function-writerectuniforms) ([**RectUbo**](structQAccelPlot_1_1Internal_1_1RectUbo.md) & ubo, const QSGMaterialShader::RenderState & state, const [**RectMaterial**](classQAccelPlot_1_1RectMaterial.md) & material) <br>_Fills_ _ubo_ _from__material_ _and the matrix and opacity of the render__state_ _._ |
|  int | [**writeTransitionFrame**](#function-writetransitionframe) (const [**TransitionFrameInput**](structQAccelPlot_1_1Internal_1_1TransitionFrameInput.md) & input, std::vector&lt; double &gt; & out, [**ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) & fade) <br>_Writes the frame of_ _input_ _into__out_ _and the items it fades into__fade_ _._ |
|  [**Range**](structQAccelPlot_1_1Range.md) | [**zoomedRange**](#function-zoomedrange) (const [**Range**](structQAccelPlot_1_1Range.md) & range, qreal factor, qreal pivot, bool logarithmic) <br>_Returns_ _range_ _with its span multiplied by__factor_ _, keeping the value at__pivot_ _in place._ |




























## Public Types Documentation





### enum AspectLinkStatus {#enum-aspectlinkstatus}

_Whether the link from an axis to its_ `aspectAxis` _is in effect, and why not._
```C++
enum QAccelPlot::Internal::AspectLinkStatus {
    Unlocked,
    Active,
    Pending,
    LogScale,
    Chain,
    SameOrientation,
    OtherPlot
};
```




<hr>




### enum InspectionAxis {#enum-inspectionaxis}

_Data dimension a query measures along, or along which a series' records are ordered._ 
```C++
enum QAccelPlot::Internal::InspectionAxis {
    X,
    Y
};
```




<hr>




### enum InspectionMatching {#enum-inspectionmatching}

_How_ `PlotInspector` _and_`SelectionTool` _match a series' data points to a position._
```C++
enum QAccelPlot::Internal::InspectionMatching {
    None,
    Nearest,
    Containing
};
```




<hr>




### enum TransitionKind {#enum-transitionkind}

_How a transition moves its items: one value per transition class._ 
```C++
enum QAccelPlot::Internal::TransitionKind {
    Morph,
    Draw,
    Grow
};
```




<hr>




### enum ViewportChange {#enum-viewportchange}

_What a call that sets viewport ranges does to the requests the locked axes remember._ 
```C++
enum QAccelPlot::Internal::ViewportChange {
    Request,
    Gesture,
    Refresh
};
```



Except during a gesture, the view of a locked group is computed from the requests, so it does not depend on the plot area's earlier shapes. 


        

<hr>
## Public Attributes Documentation





### variable kCellClickDistance {#variable-kcellclickdistance}

_Farthest a click on a heatmap cell may move, in logical pixels._ 
```C++
auto QAccelPlot::Internal::kCellClickDistance;
```



Below `kRectangleZoomMinimumSize`, so a toggle click doesn't zoom. 


        

<hr>




### variable kCenterPivot {#variable-kcenterpivot}

_The pivot at a range's center, 0 being its min and 1 its max: the default pivot._ 
```C++
auto QAccelPlot::Internal::kCenterPivot;
```



Every change of a viewport range widens or resizes around its center, except a wheel zoom, whose pivot is the value under the cursor. 


        

<hr>




### variable kDayMs {#variable-kdayms}

```C++
auto QAccelPlot::Internal::kDayMs;
```




<hr>




### variable kDefaultHoverRadius {#variable-kdefaulthoverradius}

_Default_ `hoverRadius` _of the series and annotations that pick marks: pixels beyond the drawn edge._
```C++
auto QAccelPlot::Internal::kDefaultHoverRadius;
```




<hr>




### variable kFadeCurveSamples {#variable-kfadecurvesamples}

_Number of opacity samples over the timeline of an item._ 
```C++
int QAccelPlot::Internal::kFadeCurveSamples;
```




<hr>




### variable kFadeGroupCount {#variable-kfadegroupcount}

_Most transition groups that fade at once: the kept items, and the added or removed ones._ 
```C++
int QAccelPlot::Internal::kFadeGroupCount;
```




<hr>




### variable kFadeStartSamples {#variable-kfadestartsamples}

_Number of samples of the start times of the items along an eased reveal front._ 
```C++
int QAccelPlot::Internal::kFadeStartSamples;
```




<hr>




### variable kHourMs {#variable-khourms}

```C++
auto QAccelPlot::Internal::kHourMs;
```




<hr>




### variable kMaxDataTextureWidth {#variable-kmaxdatatexturewidth}

_Largest number of floats stored per data texture row, one float per RGBA8 texel._ 
```C++
int QAccelPlot::Internal::kMaxDataTextureWidth;
```




<hr>




### variable kMinuteMs {#variable-kminutems}

```C++
auto QAccelPlot::Internal::kMinuteMs;
```




<hr>




### variable kMonthMs {#variable-kmonthms}

```C++
auto QAccelPlot::Internal::kMonthMs;
```




<hr>




### variable kRectangleZoomMinimumSize {#variable-krectanglezoomminimumsize}

_Default_ `PlotRectangleZoom::minimumSize` _, in logical pixels._
```C++
auto QAccelPlot::Internal::kRectangleZoomMinimumSize;
```




<hr>




### variable kSecondMs {#variable-ksecondms}

_Lengths of clock and calendar units in milliseconds, as tick steps count them: 30 days per month, 365 per year._ 
```C++
auto QAccelPlot::Internal::kSecondMs;
```




<hr>




### variable kTrailEasingSamples {#variable-ktraileasingsamples}

_Number of samples of the_ `FadeTrail` _easing curve._
```C++
int QAccelPlot::Internal::kTrailEasingSamples;
```




<hr>




### variable kVerticalLabelRotation {#variable-kverticallabelrotation}

_Default rotation in degrees of a label beside a vertical axis or color strip, reading top to bottom._ 
```C++
auto QAccelPlot::Internal::kVerticalLabelRotation;
```




<hr>




### variable kYearMs {#variable-kyearms}

```C++
auto QAccelPlot::Internal::kYearMs;
```




<hr>
## Public Functions Documentation





### function allocateRecordVertices {#function-allocaterecordvertices}

_Sizes the vertex buffer of_ _node_ _for_`reservedRecordCount()` _records of__frame_ _._
```C++
void QAccelPlot::Internal::allocateRecordVertices (
    QSGGeometryNode & node,
    const RecordFrame & frame
) 
```




<hr>




### function areInvertedBounds {#function-areinvertedbounds}

_Returns whether_ _lowerBound_ _is above__upperBound_ _, which makes both bounds of limits ineffective._
```C++
bool QAccelPlot::Internal::areInvertedBounds (
    double lowerBound,
    double upperBound
) 
```



A NaN bound never inverts the limits, and nearly equal bounds pin the viewport range instead. 


        

<hr>




### function aspectLinkStatus {#function-aspectlinkstatus}

_Returns the status of the link from_ _axis_ _to its_`aspectAxis` _among the axes__attached_ _to one plot._
```C++
AspectLinkStatus QAccelPlot::Internal::aspectLinkStatus (
    const Axis * axis,
    const QList< Axis * > & attached
) 
```




<hr>




### function aspectLinkWarning {#function-aspectlinkwarning}

_Returns the warning that explains a rejected_ _status_ _, or_`nullptr` _when__status_ _warns about nothing._
```C++
const char * QAccelPlot::Internal::aspectLinkWarning (
    AspectLinkStatus status
) 
```




<hr>




### function aspectLockGroupOf {#function-aspectlockgroupof}

_Returns the locked group among the axes_ _attached_ _to one plot that__axis_ _anchors or belongs to._
```C++
AspectLockGroup QAccelPlot::Internal::aspectLockGroupOf (
    const QList< Axis * > & attached,
    Axis * axis
) 
```



An axis outside every locked group gets a group of its own, with _axis_ as the anchor and no members. 


        

<hr>




### function aspectLockGroups {#function-aspectlockgroups}

_Returns the locked groups formed by the active links among the axes_ _attached_ _to one plot._
```C++
QList< AspectLockGroup > QAccelPlot::Internal::aspectLockGroups (
    const QList< Axis * > & attached
) 
```




<hr>




### function assignNonNegative {#function-assignnonnegative}

_Stores_ _requested_ _, clamped to 0 or more, in__member_ _and returns_`true` _when that changes it._
```C++
bool QAccelPlot::Internal::assignNonNegative (
    qreal & member,
    qreal requested
) 
```



A non-finite _requested_, or one nearly equal to _member_, leaves _member_ unchanged. 


        

<hr>




### function axisLabelCenter {#function-axislabelcenter}

_Returns the center of the axis label described by_ _params_ _, in item coordinates._
```C++
QPointF QAccelPlot::Internal::axisLabelCenter (
    const AxisLabelLayoutParams & params
) 
```



The rotated text box is kept flush with the axis ends: at fraction 0 or 1 its edge meets the end of `dataRect`. On vertical axes the minimum-value end is the bottom. 


        

<hr>




### function calendarTickValues {#function-calendartickvalues}

_Returns the visible ticks at round clock times and calendar dates._ 
```C++
std::optional< AxisTickValues > QAccelPlot::Internal::calendarTickValues (
    const CalendarTickParams & params
) 
```



The step is the smallest of these that is at least the span divided by the tick count, and `minimumStep:` 1, 2, 5 x 10^n ms; 1, 2, 5, 10, 15, 30 s or min; 1, 2, 3, 6, 12 h; 1, 2, 3, 7, 14 days, whole weeks starting on Mondays; 1, 2, 3, 6 months; 1, 2, 5 x 10^n years. `AxisTickValues::step` counts 30 days per month and 365 per year.


Ticks up to an hour apart stay evenly spaced when the clock changes, so a repeated hour is ticked twice; after a change that is no multiple of the step, they continue at the next round time. Longer steps skip clock times that do not exist, and a day without a midnight starts at its first moment.


Returns `std::nullopt` for a range beyond 100 million days from the epoch and for an invalid time zone. 


        

<hr>




### function categorySlotColors {#function-categoryslotcolors}

_Returns the colors of every slot of_ _table_ _, see_`CategoryTable::slot()` _: slot 0 in__seriesFill_ _and__seriesBorder_ _, and each category in its colors, falling back to the series colors where it sets none._
```C++
std::vector< CategoryColorTexture::SlotColors > QAccelPlot::Internal::categorySlotColors (
    const CategoryTable & table,
    const QColor & seriesFill,
    const QColor & seriesBorder
) 
```




<hr>




### function clampAntialiasingFeather {#function-clampantialiasingfeather}

_Returns_ _feather_ _clamped to the [0, 10] pixel range of the series'_`antialiasingFeather` _properties._
```C++
qreal QAccelPlot::Internal::clampAntialiasingFeather (
    qreal feather
) 
```




<hr>




### function colormapExtremeSettings {#function-colormapextremesettings}

_Returns the extreme settings of_ _colormap_ _, with its thresholds less__origin_ _, or unset settings when__colormap_ _is null._
```C++
ColormapExtremeSettings QAccelPlot::Internal::colormapExtremeSettings (
    const Colormap * colormap,
    double origin=0.0
) 
```




<hr>




### function colormapExtremeUniforms {#function-colormapextremeuniforms}

_Returns the uniforms that draw color values by_ _settings_ _._
```C++
ColormapExtremeUniforms QAccelPlot::Internal::colormapExtremeUniforms (
    const ColormapExtremeSettings & settings
) 
```




<hr>




### function compactedFadeGroup {#function-compactedfadegroup}

_Returns_ _group_ _after some of its items are left out of the drawn items; it starts at drawn index__first_ _._
```C++
ItemFadeGroup QAccelPlot::Internal::compactedFadeGroup (
    const ItemFadeGroup & group,
    int first,
    const std::vector< int > & kept
) 
```



_kept_ lists, in order, the positions in _group_ of the remaining items. They keep their start times through `starts`, which holds them at `kFadeStartSamples` evenly spaced shares of the remaining items; items between two samples start at an interpolated time. 


        

<hr>




### function compareColormapExtremeSettings {#function-comparecolormapextremesettings}

_Orders the extreme settings_ _left_ _and__right_ _of two materials: 0 when they draw alike, otherwise -1 or 1._
```C++
int QAccelPlot::Internal::compareColormapExtremeSettings (
    const ColormapExtremeSettings & left,
    const ColormapExtremeSettings & right
) 
```




<hr>




### function compareGlowStyles {#function-compareglowstyles}

_Orders_ _left_ _and__right_ _for_`QSGMaterial::compare()` _: negative, 0, or positive._
```C++
int QAccelPlot::Internal::compareGlowStyles (
    const GlowStyle & left,
    const GlowStyle & right
) noexcept
```




<hr>




### function compareItemFades {#function-compareitemfades}

_Orders_ _left_ _and__right_ _for_`QSGMaterial::compare()` _: negative, 0, or positive._
```C++
int QAccelPlot::Internal::compareItemFades (
    const ItemFade & left,
    const ItemFade & right
) noexcept
```




<hr>




### function compareItemTrails {#function-compareitemtrails}

_Orders_ _left_ _and__right_ _for_`QSGMaterial::compare()` _: negative, 0, or positive._
```C++
int QAccelPlot::Internal::compareItemTrails (
    const ItemTrail & left,
    const ItemTrail & right
) noexcept
```




<hr>




### function containLockedRanges {#function-containlockedranges}

_Applies the contain policy to a locked group._ 
```C++
Range QAccelPlot::Internal::containLockedRanges (
    const LockedRange & anchor,
    QList< LockedRange > & members
) 
```



Widens the shorter of each member's and the _anchor's_ ranges around its `pivot` until every member in _members_ has its `ratio` to the anchor. The limits win: when the widened ranges don't fit inside every range's `limits`, all of them shrink around their `pivot` to the largest ranges with the ratios that fit, so the first range to span its limits stops the group. Each range is then shifted inside its limits, keeping its span. Without limits, no range shrinks. Updates _members_ in place and returns the anchor's range. Keeps the direction of reversed ranges. When a range or pixel length is not usable, only shifts each range inside its limits. 


        

<hr>




### function createRecordNode {#function-createrecordnode}

_Returns an empty triangle node of_ _attributes_ _that owns its geometry and__material_ _._
```C++
QSGGeometryNode * QAccelPlot::Internal::createRecordNode (
    const QSGGeometry::AttributeSet & attributes,
    QSGMaterial * material
) 
```



For series whose shader derives every vertex from its index and reads the data points from the data texture. The vertex buffer is in static GPU memory, as it only changes with `reservedRecordCount()`. 


        

<hr>




### function dataFitRange {#function-datafitrange}

_Returns the viewport range that fits_ _dataRange_ _on an axis with__logScale_ _, with__room_ _and__padding_ _._
```C++
Range QAccelPlot::Internal::dataFitRange (
    const Range & dataRange,
    bool logScale,
    const FitRoom & room={},
    double padding=0.0
) 
```



A log scale raises a bound that is not positive. Flat data, where `min` equals `max`, gets a small range around its value instead of a zero span. Room is a tenth of the data range's span, or a decade on a log scale. _padding_ is the space beyond both ends as a fraction of the span, in `log10` space on a log scale; at an end with room, the larger one counts. The range around flat data already has space, so it gets neither. The range is finite for any finite _padding_ from 0 up. 


        

<hr>




### function dataLengthOf {#function-datalengthof}

_Returns how many data units_ _range_ _covers, whatever its direction._
```C++
double QAccelPlot::Internal::dataLengthOf (
    const Range & range
) 
```




<hr>




### function dataTextureHeight {#function-datatextureheight}

_Returns the number of rows of_ _width_ _floats needed to store__floatCount_ _floats._
```C++
int QAccelPlot::Internal::dataTextureHeight (
    const int floatCount,
    const int width
) 
```




<hr>




### function dataTextureItemCapacity {#function-datatextureitemcapacity}

_Returns how many items of_ _floatsPerItem_ _floats fit in a data texture on a GPU with texture limit__maxTextureSize_ _._
```C++
qint64 QAccelPlot::Internal::dataTextureItemCapacity (
    const int maxTextureSize,
    const int floatsPerItem
) 
```




<hr>




### function dataTextureUploadTotals {#function-datatextureuploadtotals}

_Returns the totals since the last reset. Thread-safe._ 
```C++
DataTextureUploadTotals QAccelPlot::Internal::dataTextureUploadTotals () 
```




<hr>




### function dataTextureWidth {#function-datatexturewidth}

_Returns the floats per data texture row on a GPU with texture limit_ _maxTextureSize_ _._
```C++
int QAccelPlot::Internal::dataTextureWidth (
    const int maxTextureSize
) 
```



data\_texture.glsl reads the width from the bound texture, so it follows this value. 


        

<hr>




### function defaultUnitPrefixes {#function-defaultunitprefixes}

_Returns every power-of-1000 prefix from quecto to quetta, including the bare unit, by ascending exponent._ 
```C++
const QList< UnitPrefix > & QAccelPlot::Internal::defaultUnitPrefixes () 
```




<hr>




### function distanceToBox {#function-distancetobox}

_Returns the pixel distance from (_ _x_ _,__y_ _) to the box spanning__xs_ _and__ys_ _; 0 inside._
```C++
qreal QAccelPlot::Internal::distanceToBox (
    qreal x,
    qreal y,
    const std::pair< qreal, qreal > & xs,
    const std::pair< qreal, qreal > & ys
) 
```




<hr>




### function distanceToInterval {#function-distancetointerval}

_Returns the signed distance from_ _position_ _to the closed interval between__a_ _and__b_ _._
```C++
double QAccelPlot::Internal::distanceToInterval (
    double position,
    double a,
    double b
) noexcept
```




<hr>




### function edgePixel {#function-edgepixel}

_Maps_ _value_ _on__axis_ _to item pixels along an item side__length_ _pixels long._
```C++
qreal QAccelPlot::Internal::edgePixel (
    double value,
    const Axis & axis,
    qreal length
) 
```



An out-of-domain value, infinite or non-positive on a log axis, maps to infinity on the side of the values beyond it, as axis\_pixel.glsl extends it past the plot edge. `Axis::coordToPixel()` maps a non-positive value to pixel 0 instead, which on a vertical axis is the edge of the largest values. 


        

<hr>




### function explicitTickStep {#function-explicittickstep}

_Returns the step shared by the explicit ticks of_ _tickSet_ _on a linear axis._
```C++
qreal QAccelPlot::Internal::explicitTickStep (
    const TickSet & tickSet
) 
```



The largest power of ten of which each of them is a whole multiple, within rounding error, but no finer than a tenth of the step of a bound label. Ticks at zero alone give 1. Returns 0 without explicit ticks. 


        

<hr>




### function finiteEdgePixel {#function-finiteedgepixel}

_Maps_ _value_ _like_`edgePixel()` _, but places an out-of-domain value at the plot edge, 0 or__length_ _._
```C++
qreal QAccelPlot::Internal::finiteEdgePixel (
    double value,
    const Axis & axis,
    qreal length
) 
```



A value the axis can place may still lie outside the plot area. NaN stays NaN while the axis has a valid viewport range; without one, `Axis::coordToPixel()` returns 0 for it. 


        

<hr>




### function glowUniforms {#function-glowuniforms}

_Returns the uniforms that draw_ _style_ _._
```C++
GlowUniforms QAccelPlot::Internal::glowUniforms (
    const GlowStyle & style
) 
```




<hr>




### function grabSizeFor {#function-grabsizefor}

_Returns the grab whose image is closest to_ _pixels_ _in a window at__devicePixelRatio_ _._
```C++
GrabSize QAccelPlot::Internal::grabSizeFor (
    const QSize & pixels,
    qreal devicePixelRatio
) 
```



Qt 6.2 renders the target size in pixels. Later versions multiply it by the device pixel ratio and round, so some pixel counts cannot be rendered and the image can differ from _pixels_ by a pixel; a tie picks the smaller image. 


        

<hr>




### function growBaseline {#function-growbaseline}

_Returns the value that items drawn from_ _baseline_ _on__valueAxis_ _grow from._
```C++
double QAccelPlot::Internal::growBaseline (
    double baseline,
    const Axis * valueAxis
) 
```



It is _baseline_, or the visible bound the items are drawn from when _valueAxis_ cannot place it: an infinite baseline, or one at or below 0 on a log axis. Without an axis, an infinite baseline gives 0. 


        

<hr>




### function growRange {#function-growrange}

_Returns the visible range of_ _valueAxis_ _that places grow baselines; without an axis, both bounds are 0._
```C++
GrowRange QAccelPlot::Internal::growRange (
    const Axis * valueAxis
) 
```




<hr>




### function hoverAllowedByEnvironment {#function-hoverallowedbyenvironment}

_Returns whether items may accept hover events:_ `false` _only when_`QACCELPLOT_HOVER_ENABLED` _is 0._
```C++
bool QAccelPlot::Internal::hoverAllowedByEnvironment () 
```




<hr>




### function imageFormatForPath {#function-imageformatforpath}

_Returns the lowercase_ `QImageWriter` _format for__path's_ _suffix, or an empty array when none can write it._
```C++
QByteArray QAccelPlot::Internal::imageFormatForPath (
    const QString & path
) 
```




<hr>




### function interleave {#function-interleave}

_Interleaves the first values of_ _columns_ _, as many as the shortest column holds, into data points of one value per column._
```C++
std::vector< double > QAccelPlot::Internal::interleave (
    std::initializer_list< std::reference_wrapper< const QList< qreal > > > columns
) 
```




<hr>




### function interleave {#function-interleave}

`std::vector` _overload of_`interleave` _(__columns_ _)._
```C++
std::vector< double > QAccelPlot::Internal::interleave (
    std::initializer_list< std::reference_wrapper< const std::vector< double > > > columns
) 
```




<hr>




### function invokeQueuedOnce {#function-invokequeuedonce}

_Calls_ _function_ _once control returns to the event loop of__context_ _, unless a call is already queued._
```C++
template<typename Function>
void QAccelPlot::Internal::invokeQueuedOnce (
    QObject * context,
    bool & queued,
    Function function
) 
```



_queued_ is true while a call waits; it is cleared before _function_ runs, so _function_ may queue the next call. _queued_ must live as long as _context_, such as a member of it. The call is dropped when _context_ is destroyed first. 


        

<hr>




### function itemOpacityUniforms {#function-itemopacityuniforms}

_Returns the uniforms that fade the items of_ _fade_ _and__trail_ _._
```C++
ItemOpacityUniforms QAccelPlot::Internal::itemOpacityUniforms (
    const ItemFade & fade,
    const ItemTrail & trail
) 
```




<hr>




### function itemTiming {#function-itemtiming}

_Returns the timing of a group of_ _itemCount_ _items under__step_ _._
```C++
ItemTiming QAccelPlot::Internal::itemTiming (
    const TransitionStep & step,
    int itemCount
) 
```




<hr>




### function keptItemsChanged {#function-keptitemschanged}

_Returns_ `true` _when an item below both counts of__from_ _and__to_ _,__stride_ _values each, changes._
```C++
bool QAccelPlot::Internal::keptItemsChanged (
    const TransitionItems & from,
    const TransitionItems & to,
    int stride
) 
```



Invalid values that stay invalid do not count as a change. 


        

<hr>




### function largestMagnitudePrefix {#function-largestmagnitudeprefix}

_Returns the prefix of_ _prefixes_ _with the largest exponent at which__magnitude_ _is still at least 1._
```C++
UnitPrefix QAccelPlot::Internal::largestMagnitudePrefix (
    qreal magnitude,
    const QList< UnitPrefix > & prefixes
) 
```



_prefixes_ must be sorted by ascending exponent. Falls back to the smallest prefix when none qualifies, and to the bare unit when _prefixes_ is empty. A zero or non-finite _magnitude_ is treated as 1. 


        

<hr>




### function linePathPoint {#function-linepathpoint}

_Returns path point_ _corner_ _of data point__index_ _on the drawn line of__pointCount_ _data points._
```C++
std::optional< QPointF > QAccelPlot::Internal::linePathPoint (
    const CurveDataView & data,
    int pointCount,
    int index,
    int corner,
    StepMode mode,
    bool logScaleX,
    bool logScaleY
) 
```



The last data point has no step after it, so its corners repeat it. Matches the vertices of the line shader. 


        

<hr>




### function localFilePath {#function-localfilepath}

_Returns_ _pathOrUrl_ _as a local file path; a_`file:` _URL, as a QML file dialog returns, is converted._
```C++
QString QAccelPlot::Internal::localFilePath (
    const QString & pathOrUrl
) 
```




<hr>




### function localTimeZone {#function-localtimezone}

_Returns the time zone of the system, in which date-time tick labels are written._ 
```C++
QTimeZone QAccelPlot::Internal::localTimeZone () 
```




<hr>




### function logGradientMapping {#function-loggradientmapping}

_Returns the mapping of a gradient running from_ _minimum_ _to__maximum_ _along a log axis._
```C++
inline LogGradientMapping QAccelPlot::Internal::logGradientMapping (
    const Qt::Orientation direction,
    const qreal minimum,
    const qreal maximum
) 
```




<hr>




### function logGradientValue {#function-loggradientvalue}

_Returns log10(_ _value_ _/__reference_ _), the value to interpolate across a log axis._
```C++
inline float QAccelPlot::Internal::logGradientValue (
    const qreal value,
    const qreal reference
) 
```




<hr>




### function logTickLabel {#function-logticklabel}

_Returns a decade_ _value_ _as a superscript power of ten, such as "10²" or "10⁻³"._
```C++
QString QAccelPlot::Internal::logTickLabel (
    qreal value
) 
```



A value that is not a positive power of ten falls back to `numericLabel(value, value)`. 


        

<hr>




### function maxImageResolution {#function-maximageresolution}

_Returns the largest resolution in dots per inch that_ `setImageResolution()` _can store._
```C++
qreal QAccelPlot::Internal::maxImageResolution () 
```



Images store it as `int` dots per meter. 


        

<hr>




### function maxTextureSize {#function-maxtexturesize}

_Returns the largest texture width and height, in pixels, that_ _window's_ _GPU supports._
```C++
int QAccelPlot::Internal::maxTextureSize (
    QQuickWindow * window
) 
```



Asks Qt's RHI in builds with the private Qt API. Without it, asks OpenGL on the render thread while the window's context is current, and returns the limit last read there on other threads. Falls back to 8192 on other backends, or before OpenGL was first asked. `QACCELPLOT_MAX_TEXTURE_SIZE` lowers the result, for example to exercise capacity limits. 


        

<hr>




### function movedRequest {#function-movedrequest}

_Returns_ _request_ _moved and scaled as its axis' viewport range changes from__before_ _to__after_ _._
```C++
ViewportRequest QAccelPlot::Internal::movedRequest (
    const ViewportRequest & request,
    const Range & before,
    const Range & after,
    qreal unwidenedPivot
) 
```



Its pivot is chosen so that widening the result to the span of _after_ gives _after_, or is _unwidenedPivot_ when _before_ was not widened. A part of _request_ that _before_ does not show, because the limits didn't allow it, is dropped. Returns _request_ when _after_ differs from _before_ by no more than rounding. 


        

<hr>




### function numericLabel {#function-numericlabel}

_Returns_ _value_ _with__decimals_ _decimal places, or, while__decimals_ _is negative, with the decimal places needed to write__tickStep_ _exactly._
```C++
QString QAccelPlot::Internal::numericLabel (
    qreal value,
    qreal tickStep,
    int decimals=-1
) 
```



Steps 1, 2, 5, and 10 get no decimals, 0.5 and 0.1 get one, 0.25 and 0.05 get two. A non-finite or non-positive step gets one. A value that rounds to zero is written without a minus sign. 


        

<hr>




### function ownPrefixTickLabelStep {#function-ownprefixticklabelstep}

_Returns the step for the label of the tick at_ _index_ _in__tickSet_ _when it has a unit prefix of its own._
```C++
qreal QAccelPlot::Internal::ownPrefixTickLabelStep (
    const TickSet & tickSet,
    qsizetype index
) 
```



`tickLabelStep()`, or, for an explicit tick on a linear axis, the step of the last digit its value needs, at most the third, when that is finer. An explicit tick far smaller than the visible span is thus not rounded to zero. 


        

<hr>




### function paintAxisLabel {#function-paintaxislabel}

_Paints the text of_ _label_ _in__color_ _, placed by its alignment, rotation, padding, and offset._
```C++
void QAccelPlot::Internal::paintAxisLabel (
    QPainter * painter,
    const AxisLabel & label,
    const QRectF & dataRect,
    qreal baseline,
    Qt::Edge outward,
    const QColor & color
) 
```



The label is aligned along _dataRect_, and its padding is measured from _baseline_ toward _outward_. Paints nothing when the label has no text. 


        

<hr>




### function pannedRange {#function-pannedrange}

_Returns_ _range_ _shifted by__fraction_ _of its span; a positive__fraction_ _moves it toward_`max` _._
```C++
Range QAccelPlot::Internal::pannedRange (
    const Range & range,
    qreal fraction,
    bool logarithmic
) 
```



_range_ may be reversed, as a viewport range on a reversed axis. With _logarithmic_ set, the shift is applied in `log10` space, so both bounds are scaled by the same ratio. A range that is not positive is shifted linearly instead. Returns _range_ unchanged when a bound would leave the range of a double or both bounds would round to the same value. 


        

<hr>




### function partialDataTextureUploads {#function-partialdatatextureuploads}

_Returns whether this build can upload some rows of a data texture, which needs the private Qt API._ 
```C++
bool QAccelPlot::Internal::partialDataTextureUploads () 
```




<hr>




### function placeGrowBaseline {#function-placegrowbaseline}

_Returns the value that items drawn from_ _baseline_ _grow from in__growRange_ _._
```C++
double QAccelPlot::Internal::placeGrowBaseline (
    double baseline,
    const GrowRange & growRange
) 
```



It is _baseline_, or the bound of the visible range the items are drawn from when the axis cannot place it: an infinite baseline, or one at or below 0 on a log axis. 


        

<hr>




### function plannedSlots {#function-plannedslots}

_Returns the slots that animate a change from_ _fromCount_ _to__toCount_ _items._
```C++
TransitionSlots QAccelPlot::Internal::plannedSlots (
    int fromCount,
    int toCount,
    bool keptChanged,
    std::optional< TransitionKind > enter,
    std::optional< TransitionKind > update,
    std::optional< TransitionKind > exit
) 
```



Each kind is that of the slot's enabled transition, or `std::nullopt` without one. The update slot runs only when _keptChanged:_ a change that only adds or removes items leaves the kept ones alone. A `DrawTransition` or `GrowTransition` in the update slot redraws all items, so only the update slot runs. 


        

<hr>




### function powerOfTenExponent {#function-poweroftenexponent}

_Returns the exponent of_ _value_ _when it is a power of ten, within floating-point rounding error._
```C++
std::optional< int > QAccelPlot::Internal::powerOfTenExponent (
    qreal value
) 
```




<hr>




### function prefixWithExponent {#function-prefixwithexponent}

_Returns the prefix of_ _prefixes_ _whose power of ten is__exponent_ _, or the bare unit when none matches._
```C++
UnitPrefix QAccelPlot::Internal::prefixWithExponent (
    int exponent,
    const QList< UnitPrefix > & prefixes
) 
```




<hr>




### function readCoordinateLists {#function-readcoordinatelists}

_Returns the QML lists_ _xs_ _and__ys_ _as interleaved XY doubles, like_`readPointList()` _._
```C++
std::optional< std::vector< double > > QAccelPlot::Internal::readCoordinateLists (
    const char * seriesName,
    const QJSValue & xs,
    const QJSValue & ys
) 
```



If their lengths differ, the shorter one is used. 


        

<hr>




### function readEffectStops {#function-readeffectstops}

_Returns the color stops of a gradient effect: the_ _colormap_ _ramp when set, otherwise the stops of the QML_`Gradient` ___gradient_ _._
```C++
std::vector< GradientStopData > QAccelPlot::Internal::readEffectStops (
    const Colormap * colormap,
    QObject * gradient
) 
```



_gradient_ stops are read from its `stops` list property, falling back to child objects, and normalized like `readGradientStopList()`. Returns an empty vector when both are null.




**See also:** [**GradientFill**](classQAccelPlot_1_1GradientFill.md), [**GradientStroke**](classQAccelPlot_1_1GradientStroke.md) 



        

<hr>




### function readGradientStopList {#function-readgradientstoplist}

_Reads a list of stop objects, each exposing_ `position` _and_`color` _, into position order._
```C++
std::vector< GradientStopData > QAccelPlot::Internal::readGradientStopList (
    const QVariantList & stopObjects
) 
```



A single stop is duplicated, and the first and last colors are extended to positions 0 and 1. Entries that are not stop-like or have a NaN position are skipped.




**See also:** [**Colormap**](classQAccelPlot_1_1Colormap.md) 



        

<hr>




### function readOpacityAnimations {#function-readopacityanimations}

_Reads the Qt Quick animations of_ `"opacity"` _among__animations_ _, which run together, as one timeline._
```C++
OpacityTimeline QAccelPlot::Internal::readOpacityAnimations (
    const QList< QObject * > & animations,
    QStringList * problems=nullptr
) 
```



The animations are read, never run. `PropertyAnimation` and its numeric subtypes, `PropertyAction`, `PauseAnimation`, `SequentialAnimation`, and `ParallelAnimation` are supported, with `loops`. A missing `from` continues from the opacity reached so far, and a missing `to` is 1. Other animations, and animations of other properties, add only their duration.




**Parameters:**


* `problems` When not null, receives one message for each part of _animations_ that is ignored. 




        

<hr>




### function readPointList {#function-readpointlist}

_Returns the QML list_ _points_ _as interleaved XY doubles, or_`std::nullopt` _when it is not a list._
```C++
std::optional< std::vector< double > > QAccelPlot::Internal::readPointList (
    const char * seriesName,
    const QJSValue & points
) 
```



A data point is `[x, y]`, a `QPointF`, or anything else with an `x` and a `y`. A null data point or coordinate is NaN; so is an unreadable one, and the first of those logs a warning that starts with _seriesName_. An argument that is not a list logs a warning too. 


        

<hr>




### function recordCapacity {#function-recordcapacity}

_Returns how many records a series draws that reads them from the data texture by a float vertex id._ 
```C++
int QAccelPlot::Internal::recordCapacity (
    QQuickWindow * window,
    int floatsPerRecord,
    int vertexBytesPerRecord
) 
```



A record takes _floatsPerRecord_ floats of the data texture and _vertexBytesPerRecord_ bytes of vertices. The count is limited by the texture size of _window's_ GPU, by the 2^24 ids a float holds exactly, and by `QSGGeometry`, which sizes its vertex buffer in `int` bytes. 


        

<hr>




### function recordDataTextureUpload {#function-recorddatatextureupload}

_Adds one upload of_ _bytes_ _to the totals. Thread-safe._
```C++
void QAccelPlot::Internal::recordDataTextureUpload (
    std::int64_t bytes
) 
```




<hr>




### function recordFrameDrawn {#function-recordframedrawn}

_Returns whether_ _frame_ _is drawn; warns once through__softwareWarned_ _when the backend cannot run custom shaders._
```C++
bool QAccelPlot::Internal::recordFrameDrawn (
    const RecordFrame & frame,
    bool & softwareWarned
) 
```




<hr>




### function reservedItemCount {#function-reserveditemcount}

_Returns how many items to make room for as data of_ _count_ _items grows: at least__minimum_ _, at most__limit_ _unless__count_ _is more._
```C++
int QAccelPlot::Internal::reservedItemCount (
    const int count,
    const int limit,
    const int minimum=1
) 
```



Doubling the room keeps the number of reallocations low. 


        

<hr>




### function reservedRecordCount {#function-reservedrecordcount}

_Returns how many data points the vertex buffer of a record node holds room for, given_ _drawnCount_ _drawn ones._
```C++
int QAccelPlot::Internal::reservedRecordCount (
    int drawnCount
) 
```



It is the next power of two, at least 256, so appending one data point at a time reallocates the buffer only when the count crosses one. 


        

<hr>




### function resetDataTextureUploadTotals {#function-resetdatatextureuploadtotals}

_Sets the totals back to zero. Thread-safe._ 
```C++
void QAccelPlot::Internal::resetDataTextureUploadTotals () 
```




<hr>




### function resolveGradientValueRange {#function-resolvegradientvaluerange}

_Fills each unset gradient value bound of_ _payload_ _from__dataRange_ _._
```C++
template<typename Payload>
void QAccelPlot::Internal::resolveGradientValueRange (
    Payload & payload,
    const Range & dataRange
) 
```



A set bound is kept. An unset bound stops at the set one, so a bound beyond the data makes a step instead of reversing the ramp. 


        

<hr>




### function rotatedBoundingSize {#function-rotatedboundingsize}

_Returns the size of the box that holds_ _size_ _rotated by__degrees_ _._
```C++
QSizeF QAccelPlot::Internal::rotatedBoundingSize (
    const QSizeF & size,
    qreal degrees
) 
```




<hr>




### function setImageResolution {#function-setimageresolution}

_Sets the resolution stored with_ _image_ _to__dpi_ _dots per inch, at most_`maxImageResolution()` _._
```C++
void QAccelPlot::Internal::setImageResolution (
    QImage & image,
    qreal dpi
) 
```




<hr>




### function shortestLength {#function-shortestlength}

_Returns the size of the shortest of_ _lists_ _._
```C++
template<typename... Lists>
std::size_t QAccelPlot::Internal::shortestLength (
    const Lists &... lists
) 
```




<hr>




### function siUnitPrefixes {#function-siunitprefixes}

_Returns every SI prefix from quecto to quetta, including the bare unit, by ascending exponent._ 
```C++
const QList< UnitPrefix > & QAccelPlot::Internal::siUnitPrefixes () 
```




<hr>




### function snappedUnitPrefix {#function-snappedunitprefix}

_Returns the prefix of_ _prefixes_ _with the largest exponent not above__exponent_ _._
```C++
UnitPrefix QAccelPlot::Internal::snappedUnitPrefix (
    int exponent,
    const QList< UnitPrefix > & prefixes
) 
```



_prefixes_ must be sorted by ascending exponent. Falls back to the smallest prefix when none qualifies, and to the bare unit when _prefixes_ is empty. 


        

<hr>




### function sortedUnitPrefixes {#function-sortedunitprefixes}

_Returns_ _prefixes_ _sorted by ascending exponent, without duplicates._
```C++
QList< UnitPrefix > QAccelPlot::Internal::sortedUnitPrefixes (
    QList< UnitPrefix > prefixes
) 
```




<hr>




### function splitPrecision {#function-splitprecision}

_Returns_ _value_ _split into a float high part and the float remainder._
```C++
SplitPrecisionValue QAccelPlot::Internal::splitPrecision (
    double value
) 
```



A value that is not finite as a float (NaN, infinite, or beyond the float range) keeps that high part and a zero low part. 


        

<hr>




### function splitPrecisionUniform {#function-splitprecisionuniform}

_Returns_ _value_ _split by_`splitPrecision()` _as the (high, low) pair of a shader uniform._
```C++
QVector2D QAccelPlot::Internal::splitPrecisionUniform (
    double value
) 
```




<hr>




### function splitPrecisionUniforms {#function-splitprecisionuniforms}

_Returns the uniforms that read each value as a high and a low float when_ _splitValues_ _._
```C++
SplitPrecisionUniforms QAccelPlot::Internal::splitPrecisionUniforms (
    bool splitValues
) 
```




<hr>




### function splitPrecisionValues {#function-splitprecisionvalues}

_Returns_ _count_ _values from__values_ _split by_`splitPrecision()` _, interleaved as high, low._
```C++
std::vector< float > QAccelPlot::Internal::splitPrecisionValues (
    const double * values,
    std::size_t count
) 
```




<hr>




### function splitValueRangeUniforms {#function-splitvaluerangeuniforms}

_Returns the uniforms that map the split-precision (high, low) values_ _min_ _and__max_ _to the colormap ends._
```C++
SplitValueRangeUniforms QAccelPlot::Internal::splitValueRangeUniforms (
    const QVector2D & min,
    const QVector2D & max
) 
```




<hr>




### function stepCorner {#function-stepcorner}

_Returns corner_ _corner_ _of the step from data point__from_ _to data point__to_ _, in data space._
```C++
std::optional< QPointF > QAccelPlot::Internal::stepCorner (
    const CurveDataView & data,
    int from,
    int to,
    int corner,
    StepMode mode,
    bool logScaleX,
    bool logScaleY
) 
```



Corner 0 is data point _from_. A step corner holds the Y of the data point whose flat step it ends or starts, and is drawn when that data point is valid and the X values placing the corner are usable. Returns `std::nullopt` for a corner that is not drawn. Matches the line shader. 


        

<hr>




### function stepCornerCount {#function-stepcornercount}

_Returns the number of line path points per data point for_ _mode:_ _the data point and the step corners after it._
```C++
int QAccelPlot::Internal::stepCornerCount (
    StepMode mode
) noexcept
```




<hr>




### function supportsCustomShaderRendering {#function-supportscustomshaderrendering}

_Returns_ `true` _when__window_ _renders through a hardware scene graph backend that runs custom shaders._
```C++
bool QAccelPlot::Internal::supportsCustomShaderRendering (
    const QQuickWindow * window
) 
```




<hr>




### function tickLabelStep {#function-ticklabelstep}

_Returns the step that the label of the tick at_ _index_ _in__tickSet_ _resolves to._
```C++
qreal QAccelPlot::Internal::tickLabelStep (
    const TickSet & tickSet,
    qsizetype index
) 
```



On a linear axis all labels share one step:
* Without bound ticks, `TickSet::step`.
* With bound ticks, the finer of `TickSet::step` and the step of the third significant digit of the visible span, such as 0.1 for a span of 10.




With `TickSet::logScale` each label has its own step:
* A power of ten: its own value.
* Any other explicit tick: the last digit its value needs, at most the third.
* A bound tick: its third digit. 




        

<hr>




### function toPrefix {#function-toprefix}

_Returns_ _value_ _, given in the base unit, expressed in__prefix_ _._
```C++
qreal QAccelPlot::Internal::toPrefix (
    qreal value,
    const UnitPrefix & prefix
) 
```




<hr>




### function unboundedGradientCoordinate {#function-unboundedgradientcoordinate}

_Returns an unbounded palette coordinate for a data-space_ _value_ _._
```C++
inline float QAccelPlot::Internal::unboundedGradientCoordinate (
    const Qt::Orientation direction,
    const qreal value,
    const qreal minimum,
    const qreal maximum
) 
```



Coordinates outside [0, 1] are intentionally preserved for interpolation. Renderers must clamp only after interpolation, immediately before sampling the gradient, so values beyond the configured range retain endpoint colors. A _minimum_ above _maximum_ reverses the ramp; equal bounds make a step at that value. 


        

<hr>




### function unitPrefixFromSymbol {#function-unitprefixfromsymbol}

_Returns the SI prefix written as_ _symbol_ _, or_`std::nullopt` _when__symbol_ _is not an SI prefix._
```C++
std::optional< UnitPrefix > QAccelPlot::Internal::unitPrefixFromSymbol (
    const QString & symbol
) 
```



An empty _symbol_ is the bare unit. "µ" (U+00B5), "μ" (U+03BC), and "u" all give micro with the symbol "µ" (U+00B5). 


        

<hr>




### function updateRecordNode {#function-updaterecordnode}

_Returns the node that draws_ _frame_ _with a__Material_ _, reusing__oldNode_ _, or_`nullptr` _when__frame_ _is not drawn._
```C++
template<typename Material, typename UpdateMaterial>
QSGGeometryNode * QAccelPlot::Internal::updateRecordNode (
    QSGNode * oldNode,
    const RecordFrame & frame,
    const DataPointStore & store,
    std::uint64_t & uploadedRevision,
    UpdateMaterial && updateMaterial
) 
```



Deletes _oldNode_ when returning `nullptr`. Otherwise sizes the vertex buffer, uploads the render data of _store_ when it changed since _uploadedRevision_, and passes the material to _updateMaterial_ to set its uniforms. 


        

<hr>




### function uploadDataTexture {#function-uploaddatatexture}

_Uploads_ _rowCount_ _rows of__image_ _from__firstRow_ _on to the live-data texture using the configured Qt API path._
```C++
void QAccelPlot::Internal::uploadDataTexture (
    std::unique_ptr< QSGTexture > & texture,
    QQuickWindow * window,
    const QImage & image,
    int firstRow,
    int rowCount
) 
```



The other rows keep their content on the GPU, which is undefined after the image size changed. Without partial uploads, the whole image is uploaded. 


        

<hr>




### function uploadRecordData {#function-uploadrecorddata}

_Uploads the render data of_ _store_ _to__material_ _unless__uploadedRevision_ _is its render revision._
```C++
void QAccelPlot::Internal::uploadRecordData (
    DataTextureMaterial & material,
    const RecordFrame & frame,
    const DataPointStore & store,
    std::uint64_t & uploadedRevision,
    bool newMaterial
) 
```



Set _newMaterial_ for a material that has never been uploaded to. 


        

<hr>




### function valueIfSet {#function-valueifset}

_Returns_ _value_ _, or_`std::nullopt` _when it is NaN, the unset state of an effect property._
```C++
inline std::optional< qreal > QAccelPlot::Internal::valueIfSet (
    const qreal value
) 
```




<hr>




### function wheelZoomFactor {#function-wheelzoomfactor}

_Returns the span multiplier for mouse-wheel zoom with a_ _zoomScaleFactor_ _in (0, 1)._
```C++
qreal QAccelPlot::Internal::wheelZoomFactor (
    qreal zoomScaleFactor,
    bool zoomingIn,
    qreal steps=1.0
) 
```



Zooming in multiplies the span by the factor and zooming out by its reciprocal. A factor of 0 or below counts as 0.01 and a factor of 1 or above as 0.99, so a step always zooms and never collapses the range. Fractional step counts scale partial wheel notches proportionally. 


        

<hr>




### function widenedSpan {#function-widenedspan}

_Returns the pixel span between edges_ _a_ _and__b_ _, widened around its center to at least__minimumSize_ _._
```C++
std::pair< qreal, qreal > QAccelPlot::Internal::widenedSpan (
    qreal a,
    qreal b,
    qreal minimumSize
) 
```



Matches `widenedSpan()` in axis\_pixel.glsl, so hit tests use the drawn size. 


        

<hr>




### function withoutRoundingCreep {#function-withoutroundingcreep}

_Returns_ _current_ _when__result_ _widened__requested_ _and differs from__current_ _by no more than rounding._
```C++
Range QAccelPlot::Internal::withoutRoundingCreep (
    const Range & requested,
    const Range & result,
    const Range & current
) 
```



Otherwise returns _result_. Keeps a view at its smallest span from moving by a few ULPs on each zoom-in step. Contain widens ranges too, so in an aspect-locked group it also drops a change of a widened range by less than 1e-9 of its span, with or without a smallest span. 


        

<hr>




### function writeImageFile {#function-writeimagefile}

_Writes_ _image_ _to__path_ _in__format_ _and returns an error message, or an empty string on success._
```C++
QString QAccelPlot::Internal::writeImageFile (
    const QImage & image,
    const QString & path,
    const QByteArray & format,
    int quality
) 
```



_quality_ is passed to `QImageWriter::setQuality()`. Formats without an alpha channel get the image composited over white. The file is replaced atomically, so a failed write leaves an existing file intact. Safe to call from a worker thread. 


        

<hr>




### function writeRectUniforms {#function-writerectuniforms}

_Fills_ _ubo_ _from__material_ _and the matrix and opacity of the render__state_ _._
```C++
void QAccelPlot::Internal::writeRectUniforms (
    RectUbo & ubo,
    const QSGMaterialShader::RenderState & state,
    const RectMaterial & material
) 
```




<hr>




### function writeTransitionFrame {#function-writetransitionframe}

_Writes the frame of_ _input_ _into__out_ _and the items it fades into__fade_ _._
```C++
int QAccelPlot::Internal::writeTransitionFrame (
    const TransitionFrameInput & input,
    std::vector< double > & out,
    ItemFade & fade
) 
```



The frame holds the kept items, then the shown added or removed items. The first group of _fade_ describes the update slot, the second the enter or exit slot. 

**Returns:**

The number of items in the frame. 





        

<hr>




### function zoomedRange {#function-zoomedrange}

_Returns_ _range_ _with its span multiplied by__factor_ _, keeping the value at__pivot_ _in place._
```C++
Range QAccelPlot::Internal::zoomedRange (
    const Range & range,
    qreal factor,
    qreal pivot,
    bool logarithmic
) 
```



_pivot_ is a position inside the range: 0 at `min` and 1 at `max`. With _logarithmic_ set, the span is measured in `log10` space. A range that is not positive is zoomed linearly instead. Returns _range_ unchanged when a bound would leave the range of a double: it would not be finite, or in `log10` space it would reach zero. Also returns _range_ unchanged when a zoom-in would shrink the span below 1e-12 of the larger bound, where double precision would soon collapse the bounds and keep a zoom-out from moving them. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/Axis.hpp`

