
# Class Hierarchy

This inheritance list is sorted roughly, but not completely, alphabetically:


* **class** [**QAccelPlot::AxisTickPainter**](classQAccelPlot_1_1AxisTickPainter.md) _Internal helper that computes and paints tick marks and labels for a single_ [_**Axis**_](classQAccelPlot_1_1Axis.md) _._
* **class** [**QAccelPlot::BandEdgeRenderer**](classQAccelPlot_1_1BandEdgeRenderer.md) _Internal renderer for the lower or upper edge line of a_ `BandSeries` _._
* **class** [**QAccelPlot::ColormappedSeries::ColorValueRange**](classQAccelPlot_1_1ColormappedSeries_1_1ColorValueRange.md) _Smallest and largest color value the colormap can map, which unset bounds resolve to._ 
* **class** [**QAccelPlot::DataPointStore**](classQAccelPlot_1_1DataPointStore.md) _Holds the data points of one series and derives everything that depends only on them._ 
* **class** [**QAccelPlot::DataTexture**](classQAccelPlot_1_1DataTexture.md) _Series data uploaded to the GPU as an RGBA8888 texture, one float per texel._ 
* **class** [**QAccelPlot::DataTransition::Run**](classQAccelPlot_1_1DataTransition_1_1Run.md) _One animation of a transition on one series._ 
* **class** [**QAccelPlot::GradientTexture**](classQAccelPlot_1_1GradientTexture.md) _Cached one-dimensional texture used by gradient materials._ 
* **class** [**QAccelPlot::Histogram**](classQAccelPlot_1_1Histogram.md) _Samples counted into bins, convertible to_ `BarSeries` _data._
* **class** [**QAccelPlot::Internal::BlockRanges**](classQAccelPlot_1_1Internal_1_1BlockRanges.md) [_**Ranges**_](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) _of a sliding history of data points, kept per block so that a few new or dropped data points need no full scan._
* **class** [**QAccelPlot::Internal::CategoryColorTexture**](classQAccelPlot_1_1Internal_1_1CategoryColorTexture.md) _Lookup texture of the fill and border color of each category slot, see_ `CategoryTable::slot()` _._
* **class** [**QAccelPlot::Internal::CategoryTable**](classQAccelPlot_1_1Internal_1_1CategoryTable.md) _A snapshot of the categories of a series, looked up by value or name._ 
* **class** [**QAccelPlot::Internal::CellValues**](classQAccelPlot_1_1Internal_1_1CellValues.md) _Cell values stored as floats or as doubles._ 
* **class** [**QAccelPlot::Internal::CoordinateReader**](classQAccelPlot_1_1Internal_1_1CoordinateReader.md) _Reads the coordinates in a QML list of data points, and logs a warning for the first unreadable one._ 
* **class** [**QAccelPlot::Internal::DataPointHover**](classQAccelPlot_1_1Internal_1_1DataPointHover.md) _The hovered data point of a series that highlights single data points, and its hover color._ 
* **class** [**QAccelPlot::Internal::EffectiveLimits**](classQAccelPlot_1_1Internal_1_1EffectiveLimits.md) _The limits of an axis as they act on its viewport range, resolved once from the bounds, the smallest span, and the scale._ 
* **class** [**QAccelPlot::Internal::FrontStarts**](classQAccelPlot_1_1Internal_1_1FrontStarts.md) _When an eased reveal front reaches each share of the items._ 
* **class** [**QAccelPlot::Internal::HeatmapCells**](classQAccelPlot_1_1Internal_1_1HeatmapCells.md) _The cells of a heatmap grid, to which rows or columns can be appended._ 
* **class** [**QAccelPlot::Internal::HoverIndexBudget**](classQAccelPlot_1_1Internal_1_1HoverIndexBudget.md) _Decides when queried data is worth a hover index._ 
* **class** [**QAccelPlot::Internal::InspectionCache::Host**](classQAccelPlot_1_1Internal_1_1InspectionCache_1_1Host.md) _Series-side callbacks; all are invoked on the series' thread._ 
* **class** [**QAccelPlot::Internal::InspectionIndex**](classQAccelPlot_1_1Internal_1_1InspectionIndex.md) _Immutable k-d tree over the valid data points of a series, with their order along each axis._ 
* **class** [**QAccelPlot::Internal::ItemClock**](classQAccelPlot_1_1Internal_1_1ItemClock.md) _The start time and movement of each item of one group at the frame._ 
* **class** [**QAccelPlot::Internal::LabelDelegateItem**](classQAccelPlot_1_1Internal_1_1LabelDelegateItem.md) _The instance of a_ `label.delegate` _, owned by the item whose label it replaces._
* **class** [**QAccelPlot::Internal::OpacityTimeline**](classQAccelPlot_1_1Internal_1_1OpacityTimeline.md) _The opacity of an item over the time since it started, built from opacity animations._ 
* **class** [**QAccelPlot::Internal::OverlayChildren**](classQAccelPlot_1_1Internal_1_1OverlayChildren.md) _Objects declared inside an inspection tool in QML._ 
* **class** [**QAccelPlot::Internal::RecordHitIndex**](classQAccelPlot_1_1Internal_1_1RecordHitIndex.md) _Finds the drawn record nearest to a pixel position, for series that draw one record per data point._ 
* **class** [**QAccelPlot::Internal::RectVertexCache**](classQAccelPlot_1_1Internal_1_1RectVertexCache.md) _Vertices of a series that draws each rectangle as a quad positioned from a data texture._ 
* **class** [**QAccelPlot::Internal::ResettableValue**](classQAccelPlot_1_1Internal_1_1ResettableValue.md) _A property value that is either set explicitly or follows a default._ 
* **class** [**QAccelPlot::Internal::ScopedPaintedItemTextures**](classQAccelPlot_1_1Internal_1_1ScopedPaintedItemTextures.md) _Rasterizes the painted items under a root item at a capture scale until destroyed._ 
* **class** [**QAccelPlot::Internal::SlidingBuffer**](classQAccelPlot_1_1Internal_1_1SlidingBuffer.md) _Contiguous buffer of numbers that grows at its end and drops elements from its front._ 
* **class** [**QAccelPlot::Internal::SourceInspection**](classQAccelPlot_1_1Internal_1_1SourceInspection.md) _Inspection queries that read a series' own buffer whose records are ordered along one axis._ 
* **class** [**QAccelPlot::Internal::StoreTransition**](classQAccelPlot_1_1Internal_1_1StoreTransition.md) _Shows the runs of a_ `TransitionRunner` _as the drawn data points of a_`DataPointStore` _._
* **class** [**QAccelPlot::LineCurveLineRenderer**](classQAccelPlot_1_1LineCurveLineRenderer.md) _Internal renderer responsible for building and updating QSGNode line geometry for a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _._
* **class** [**QAccelPlot::LineCurvePointRenderer**](classQAccelPlot_1_1LineCurvePointRenderer.md) _Internal renderer responsible for building and updating QSGNode marker geometry for a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _._
* **class** [**QAccelPlot::LineCurveVertexCache**](classQAccelPlot_1_1LineCurveVertexCache.md) _Owns a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _'s pre-built vertex bytes and the metadata required to use them safely._
* **class** [**QAccelPlot::PlotDragRect**](classQAccelPlot_1_1PlotDragRect.md) _Rectangle dragged out inside the plot area, shared by rectangle zoom and data selection._ 
* **class** [**QAccelPlot::PointSpatialIndex**](classQAccelPlot_1_1PointSpatialIndex.md) _Uniform-grid spatial index for nearest-point queries over large point sets._ 
* **class** [**QAccelPlot::RangeAccumulator**](classQAccelPlot_1_1RangeAccumulator.md) _Collects values into the_ `Range` _that covers them._
* **class** [**QAccelPlot::SpatialGrid**](classQAccelPlot_1_1SpatialGrid.md) _Uniform-grid spatial index with bounded per-rectangle storage._ 
* **struct** [**QAccelPlot::AxisMapping**](structQAccelPlot_1_1AxisMapping.md) _Snapshot of an axis viewport that maps between data values and pixel positions._ 
* **struct** [**QAccelPlot::AxisTick**](structQAccelPlot_1_1AxisTick.md) _A single major tick: its data-space value and its formatted label._ 
* **struct** [**QAccelPlot::AxisTickPainter::PaintContext**](structQAccelPlot_1_1AxisTickPainter_1_1PaintContext.md) _Groups the QPainter context arguments passed into sub-painting helpers._ 
* **struct** [**QAccelPlot::AxisTickPainter::Params**](structQAccelPlot_1_1AxisTickPainter_1_1Params.md) _All style inputs required for a single paint call, bundled to reduce parameter count._ 
* **struct** [**QAccelPlot::AxisTickValues**](structQAccelPlot_1_1AxisTickValues.md) _The visible tick and subtick values for one axis viewport, without labels._ 
* **struct** [**QAccelPlot::AxisTicks**](structQAccelPlot_1_1AxisTicks.md) _The visible tick and subtick values, with formatted labels, for one axis viewport._ 
* **struct** [**QAccelPlot::BandEdgeRenderParams**](structQAccelPlot_1_1BandEdgeRenderParams.md) _Inputs for_ [_**BandEdgeRenderer::paint()**_](classQAccelPlot_1_1BandEdgeRenderer.md#function-paint) _, assembled while the GUI thread is blocked._
* **struct** [**QAccelPlot::BandMaterial::Vertex**](structQAccelPlot_1_1BandMaterial_1_1Vertex.md) [_**Vertex**_](structQAccelPlot_1_1BandMaterial_1_1Vertex.md) _layout of the band triangle strip: two vertices per data point._
* **struct** [**QAccelPlot::CurveChunk**](structQAccelPlot_1_1CurveChunk.md) _Axis-aligned bounding box (AABB) for a contiguous block of curve points, used for hit-test culling._ 
* **struct** [**QAccelPlot::CurveDataView**](structQAccelPlot_1_1CurveDataView.md) _Read-only view over either interleaved float or double curve coordinates._ 
* **struct** [**QAccelPlot::CurveHitTestParams**](structQAccelPlot_1_1CurveHitTestParams.md) _All inputs required for a_ `contains()` _hit-test, bundled to reduce parameter count._
* **struct** [**QAccelPlot::DashParameters**](structQAccelPlot_1_1DashParameters.md) _Plain-data snapshot of dash rendering parameters._ 
* **struct** [**QAccelPlot::DashedLineVertex**](structQAccelPlot_1_1DashedLineVertex.md) _Vertex of a dashed line ribbon: a_ `LineVertex` _and the screen-space arc length the dash pattern follows._
* **struct** [**QAccelPlot::DataPointRun**](structQAccelPlot_1_1DataPointRun.md) _Contiguous range of valid curve data points, used to break fills and hit tests at gaps._ 
* **struct** [**QAccelPlot::DataPointStore::DimensionState**](structQAccelPlot_1_1DataPointStore_1_1DimensionState.md) _Scale and viewport of one dimension, as its axis currently shows it._ 
* **struct** [**QAccelPlot::DataPointStore::Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) _Shape of a data point._ 
* **struct** [**QAccelPlot::DataPointStore::View**](structQAccelPlot_1_1DataPointStore_1_1View.md) _Read-only view over interleaved data points stored as doubles or as floats._ 
* **struct** [**QAccelPlot::FillSamples**](structQAccelPlot_1_1FillSamples.md) _Outline of a gradient fill in data space: one group of points per run of valid data points, broken at gaps._ 
* **struct** [**QAccelPlot::GradientColorPayload**](structQAccelPlot_1_1GradientColorPayload.md) _Render-thread snapshot of gradient stroke (line-color) parameters._ 
* **struct** [**QAccelPlot::GradientFillPayload**](structQAccelPlot_1_1GradientFillPayload.md) _Render-thread snapshot of gradient fill (area-under-curve) parameters._ 
* **struct** [**QAccelPlot::GradientStopData**](structQAccelPlot_1_1GradientStopData.md) _A single color stop within a gradient definition._ 
* **struct** [**QAccelPlot::InspectionBracket**](structQAccelPlot_1_1InspectionBracket.md) _The valid data points on either side of a position on one axis._ 
* **struct** [**QAccelPlot::InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) _One XY source data point returned by an inspection query._ 
* **struct** [**QAccelPlot::InspectionPage**](structQAccelPlot_1_1InspectionPage.md) _One page of source indices inside a region._ 
* **struct** [**QAccelPlot::InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) _A native record of a series that is not a plain XY series, such as a bar, rectangle, or band._ 
* **struct** [**QAccelPlot::InspectionRow**](structQAccelPlot_1_1InspectionRow.md) _Inspection result of one series, as shown by one row of an_ `InspectionRowModel` _._
* **struct** [**QAccelPlot::InspectionSummary**](structQAccelPlot_1_1InspectionSummary.md) _Data-point-weighted Y statistics over the valid data points inside a region._ 
* **struct** [**QAccelPlot::Internal::AspectLockGroup**](structQAccelPlot_1_1Internal_1_1AspectLockGroup.md) _An anchor axis and the perpendicular axes locked to it._ 
* **struct** [**QAccelPlot::Internal::AxisLabelLayoutParams**](structQAccelPlot_1_1Internal_1_1AxisLabelLayoutParams.md) _Inputs that place an axis label relative to the axis baseline._ 
* **struct** [**QAccelPlot::Internal::BlockRanges::Ranges**](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) [_**Ranges**_](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) _in both dimensions; a dimension without a valid coordinate has none._
* **struct** [**QAccelPlot::Internal::CalendarTickParams**](structQAccelPlot_1_1Internal_1_1CalendarTickParams.md) _Inputs that place calendar ticks._ 
* **struct** [**QAccelPlot::Internal::CategoryColorTexture::SlotColors**](structQAccelPlot_1_1Internal_1_1CategoryColorTexture_1_1SlotColors.md) _Fill and border color of one slot._ 
* **struct** [**QAccelPlot::Internal::CategoryTable::Entry**](structQAccelPlot_1_1Internal_1_1CategoryTable_1_1Entry.md) _One category: the value data points carry, an optional name, and optional colors._ 
* **struct** [**QAccelPlot::Internal::ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) _The colors a colormap gives besides its ramp and their thresholds, as a material keeps them._ 
* **struct** [**QAccelPlot::Internal::ColormapExtremeUniforms**](structQAccelPlot_1_1Internal_1_1ColormapExtremeUniforms.md) _The std140 uniform members that colormap\_extremes.glsl reads, at a 16-byte aligned offset._ 
* **struct** [**QAccelPlot::Internal::DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md) _How a data texture takes data that grows at its end and loses its oldest items._ 
* **struct** [**QAccelPlot::Internal::DataTextureUploadTotals**](structQAccelPlot_1_1Internal_1_1DataTextureUploadTotals.md) _How many data textures were uploaded since the last reset, and how many bytes they held._ 
* **struct** [**QAccelPlot::Internal::FitRoom**](structQAccelPlot_1_1Internal_1_1FitRoom.md) _The ends of a data range that a fit leaves room beyond._ 
* **struct** [**QAccelPlot::Internal::GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) _How the shaders draw a_ `Glow` _halo; see shaders/glow.glsl._
* **struct** [**QAccelPlot::Internal::GlowUniforms**](structQAccelPlot_1_1Internal_1_1GlowUniforms.md) _The std140 uniform members of a_ `Glow` _halo,_`glowColor` _and_`glowParams` _, at a 16-byte aligned offset._
* **struct** [**QAccelPlot::Internal::GrabSize**](structQAccelPlot_1_1Internal_1_1GrabSize.md) _Sizes of one item grab._ 
* **struct** [**QAccelPlot::Internal::GrowRange**](structQAccelPlot_1_1Internal_1_1GrowRange.md) _The visible range of the axis items grow along, which places a baseline the axis cannot show._ 
* **struct** [**QAccelPlot::Internal::HeatmapGridDimension**](structQAccelPlot_1_1Internal_1_1HeatmapGridDimension.md) _One dimension of a heatmap grid:_ `count` _cells between the edges_`from` _and_`to` _._
* **struct** [**QAccelPlot::Internal::HeatmapScroll**](structQAccelPlot_1_1Internal_1_1HeatmapScroll.md) _Edges of a heatmap grid that scrolls: it moves by whole cells as rows or columns are appended and dropped._ 
* **struct** [**QAccelPlot::Internal::HeatmapShaderMapping**](structQAccelPlot_1_1Internal_1_1HeatmapShaderMapping.md) _How heatmap.frag maps an item-local pixel position_ _p_ _to a fractional cell coordinate along one dimension._
* **struct** [**QAccelPlot::Internal::InspectionBounds**](structQAccelPlot_1_1Internal_1_1InspectionBounds.md) _Inclusive data-space region; infinite limits leave a dimension unbounded._ 
* **struct** [**QAccelPlot::Internal::InspectionHit**](structQAccelPlot_1_1Internal_1_1InspectionHit.md) _Nearest-data-point result: source index and pixel distance, or index -1._ 
* **struct** [**QAccelPlot::Internal::InspectionIndex::Point**](structQAccelPlot_1_1Internal_1_1InspectionIndex_1_1Point.md) 
* **struct** [**QAccelPlot::Internal::InspectionMetric**](structQAccelPlot_1_1Internal_1_1InspectionMetric.md) _Pixel mapping of a series' plot area, used to measure on-screen distances._ 
* **struct** [**QAccelPlot::Internal::InspectionNeighbors**](structQAccelPlot_1_1Internal_1_1InspectionNeighbors.md) _Source indices of the valid data points on either side of an X value, or -1._ 
* **struct** [**QAccelPlot::Internal::InspectionSource**](structQAccelPlot_1_1Internal_1_1InspectionSource.md) _Read-only view over the XY records a series exposes to inspection queries._ 
* **struct** [**QAccelPlot::Internal::ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) _The transition groups of a frame whose opacity the shaders animate._ 
* **struct** [**QAccelPlot::Internal::ItemFadeGroup**](structQAccelPlot_1_1Internal_1_1ItemFadeGroup.md) _The items of one transition group whose opacity the shaders animate._ 
* **struct** [**QAccelPlot::Internal::ItemFadeGroupUniforms**](structQAccelPlot_1_1Internal_1_1ItemFadeGroupUniforms.md) _The std140 uniform members of one fading transition group, see_ `ItemFadeGroup` _._
* **struct** [**QAccelPlot::Internal::ItemOpacityUniforms**](structQAccelPlot_1_1Internal_1_1ItemOpacityUniforms.md) _The std140 uniform members that shaders/item\_opacity.glsl reads, at a 16-byte aligned offset._ 
* **struct** [**QAccelPlot::Internal::ItemTiming**](structQAccelPlot_1_1Internal_1_1ItemTiming.md) _The timing of the items of one group, as shares of the transition duration._ 
* **struct** [**QAccelPlot::Internal::ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) _How the shaders fade the oldest items under a_ `FadeTrail` _effect._
* **struct** [**QAccelPlot::Internal::LockedRange**](structQAccelPlot_1_1Internal_1_1LockedRange.md) _A viewport range of a locked axis with the pixel length it is drawn on._ 
* **struct** [**QAccelPlot::Internal::LogGradientMapping**](structQAccelPlot_1_1Internal_1_1LogGradientMapping.md) _Converts an interpolated x = log10(value / reference) to the palette coordinate scale \* (10^x - 1) + offset._ 
* **struct** [**QAccelPlot::Internal::NumberView**](structQAccelPlot_1_1Internal_1_1NumberView.md) _Read-only strided view over numbers stored as doubles or as floats; at most one pointer is set._ 
* **struct** [**QAccelPlot::Internal::OpacitySegment**](structQAccelPlot_1_1Internal_1_1OpacitySegment.md) _One animation of item opacity, on the timeline of an item._ 
* **struct** [**QAccelPlot::Internal::RecordFrame**](structQAccelPlot_1_1Internal_1_1RecordFrame.md) _What a series that draws one record per data point draws in a frame._ 
* **struct** [**QAccelPlot::Internal::RecordHitIndex::Query**](structQAccelPlot_1_1Internal_1_1RecordHitIndex_1_1Query.md) _A record lookup around a pixel position._ 
* **struct** [**QAccelPlot::Internal::RectUbo**](structQAccelPlot_1_1Internal_1_1RectUbo.md) _Mirrors the std140 uniform block of rect.vert._ 
* **struct** [**QAccelPlot::Internal::SplitPrecisionUniforms**](structQAccelPlot_1_1Internal_1_1SplitPrecisionUniforms.md) _The std140 uniform members_ `splitValues` _and_`splitPrecisionOne` _, at a 4-byte aligned offset._
* **struct** [**QAccelPlot::Internal::SplitPrecisionValue**](structQAccelPlot_1_1Internal_1_1SplitPrecisionValue.md) _A double carried to the GPU as two floats,_ `high` _+_`low` _._
* **struct** [**QAccelPlot::Internal::SplitValueRangeUniforms**](structQAccelPlot_1_1Internal_1_1SplitValueRangeUniforms.md) _The std140 uniform members_ `valueMin` _and_`valueMax` _that split\_precision.glsl reads, at an 8-byte aligned offset._
* **struct** [**QAccelPlot::Internal::SummaryAccumulator**](structQAccelPlot_1_1Internal_1_1SummaryAccumulator.md) _Running data-point-weighted Y statistics that can be merged across disjoint data point sets._ 
* **struct** [**QAccelPlot::Internal::TransitionFrameInput**](structQAccelPlot_1_1Internal_1_1TransitionFrameInput.md) _The two sides of a transition and the steps of its slots at one frame._ 
* **struct** [**QAccelPlot::Internal::TransitionItems**](structQAccelPlot_1_1Internal_1_1TransitionItems.md) _Items on one side of a transition,_ `TransitionLayout::stride` _values each._
* **struct** [**QAccelPlot::Internal::TransitionLayout**](structQAccelPlot_1_1Internal_1_1TransitionLayout.md) _How a series' items animate._ 
* **struct** [**QAccelPlot::Internal::TransitionSlots**](structQAccelPlot_1_1Internal_1_1TransitionSlots.md) _Slots a data change animates._ 
* **struct** [**QAccelPlot::Internal::TransitionStep**](structQAccelPlot_1_1Internal_1_1TransitionStep.md) _The state of one slot's transition at the frame._ 
* **struct** [**QAccelPlot::Internal::UnitPrefix**](structQAccelPlot_1_1Internal_1_1UnitPrefix.md) _An SI unit prefix: its output symbol and its power of ten._ 
* **struct** [**QAccelPlot::Internal::ViewportRequest**](structQAccelPlot_1_1Internal_1_1ViewportRequest.md) _A viewport range to set on an axis._ 
* **struct** [**QAccelPlot::LegendEntry**](structQAccelPlot_1_1LegendEntry.md) _How a legend draws one row of a series: its label, symbol, color, line, and marker._ 
* **struct** [**QAccelPlot::LineCurveRenderParams**](structQAccelPlot_1_1LineCurveRenderParams.md) _Input parameters for_ [_**LineCurveLineRenderer::paint()**_](classQAccelPlot_1_1LineCurveLineRenderer.md#function-paint) _, assembled on the main thread._
* **struct** [**QAccelPlot::LineStroke::Uniforms**](structQAccelPlot_1_1LineStroke_1_1Uniforms.md) [_**Uniforms**_](structQAccelPlot_1_1LineStroke_1_1Uniforms.md) _of a line material that do not depend on its shader variant._
* **struct** [**QAccelPlot::LineVertex**](structQAccelPlot_1_1LineVertex.md) _Vertex of a solid line ribbon, shared with the main thread for pre-built vertex caches._ 
* **struct** [**QAccelPlot::PlotSeries::DataBounds**](structQAccelPlot_1_1PlotSeries_1_1DataBounds.md) _Ranges of a data update that the caller already knows._ 
* **struct** [**QAccelPlot::PlotSeries::DataPointInput**](structQAccelPlot_1_1PlotSeries_1_1DataPointInput.md) _Data points passed to_ `setData()` _or_`setDataF()` _, already checked._
* **struct** [**QAccelPlot::PlotSeries::DataPointWording**](structQAccelPlot_1_1PlotSeries_1_1DataPointWording.md) _Words used in the warnings about rejected data arguments._ 
* **struct** [**QAccelPlot::PlotSeries::DataRanges**](structQAccelPlot_1_1PlotSeries_1_1DataRanges.md) _Ranges of a series in both dimensions._ 
* **struct** [**QAccelPlot::PlotSeries::DataUpdate**](structQAccelPlot_1_1PlotSeries_1_1DataUpdate.md) _A change of the data points, as passed to_ `updateDataRangeInputs()` _and_`onDataPointsChanged()` _._
* **struct** [**QAccelPlot::PointCurveRenderParams**](structQAccelPlot_1_1PointCurveRenderParams.md) _Input parameters for_ [_**LineCurvePointRenderer::paint()**_](classQAccelPlot_1_1LineCurvePointRenderer.md#function-paint) _, assembled on the main thread._
* **struct** [**QAccelPlot::PointSpatialIndex::Mapping**](structQAccelPlot_1_1PointSpatialIndex_1_1Mapping.md) _Coordinate mapping applied before indexing._ 
* **struct** [**QAccelPlot::PointVertex**](structQAccelPlot_1_1PointVertex.md) _Placeholder vertex of a marker quad, shared with the main thread for vertex caches._ 
* **struct** [**QAccelPlot::Range**](structQAccelPlot_1_1Range.md) _Interval of values along one dimension, from_ `min` _to_`max` _._
* **struct** [**QAccelPlot::TickRequest**](structQAccelPlot_1_1TickRequest.md) _The visible range of a linear axis and its tick counts, passed to_ `TickLabelFormatter::tickValues()` _._
* **struct** [**QAccelPlot::TickSet**](structQAccelPlot_1_1TickSet.md) _The visible major ticks of one axis viewport, passed to_ `TickLabelFormatter::formatTicks()` _._
* **struct** [**QAccelPlot::TickSetFormat**](structQAccelPlot_1_1TickSetFormat.md) _What a formatter decided for a whole_ `TickSet` _that a single value formatted later must follow._
* **struct** [**QAccelPlot::TickSetLabels**](structQAccelPlot_1_1TickSetLabels.md) _The text a formatter returns for a_ `TickSet` _._
* **struct** [**QAccelPlot::Axis::DataRangeSource**](structQAccelPlot_1_1Axis_1_1DataRangeSource.md) 
* **struct** [**QAccelPlot::BandEdgeRenderer::ArcLengthScale**](structQAccelPlot_1_1BandEdgeRenderer_1_1ArcLengthScale.md) 
* **struct** [**QAccelPlot::BandSeries::RenderView**](structQAccelPlot_1_1BandSeries_1_1RenderView.md) 
* **struct** [**QAccelPlot::BarSeries::BarRanges**](structQAccelPlot_1_1BarSeries_1_1BarRanges.md) 
* **struct** [**QAccelPlot::BarSeries::Bars**](structQAccelPlot_1_1BarSeries_1_1Bars.md) 
* **struct** [**QAccelPlot::CandlestickSeries::AutoSpacing**](structQAccelPlot_1_1CandlestickSeries_1_1AutoSpacing.md) 
* **struct** [**QAccelPlot::CandlestickSeries::CandleBoxes**](structQAccelPlot_1_1CandlestickSeries_1_1CandleBoxes.md) 
* **struct** [**QAccelPlot::CandlestickSeries::PixelBox**](structQAccelPlot_1_1CandlestickSeries_1_1PixelBox.md) 
* **struct** [**QAccelPlot::ColorBar::Layout**](structQAccelPlot_1_1ColorBar_1_1Layout.md) 
* **struct** [**QAccelPlot::DataPointStore::Compacted**](structQAccelPlot_1_1DataPointStore_1_1Compacted.md) 
* **struct** [**QAccelPlot::DataPointStore::Origin**](structQAccelPlot_1_1DataPointStore_1_1Origin.md) 
* **struct** [**QAccelPlot::ErrorBarSeries::DataBar**](structQAccelPlot_1_1ErrorBarSeries_1_1DataBar.md) 
* **struct** [**QAccelPlot::GridNode::GridLineCollectionParams**](structQAccelPlot_1_1GridNode_1_1GridLineCollectionParams.md) 
* **struct** [**QAccelPlot::GridNode::GridLines**](structQAccelPlot_1_1GridNode_1_1GridLines.md) 
* **struct** [**QAccelPlot::HeatmapSeries::EdgeRole**](structQAccelPlot_1_1HeatmapSeries_1_1EdgeRole.md) _One of the four grid edges._ 
* **struct** [**QAccelPlot::HeatmapSeries::Edges**](structQAccelPlot_1_1HeatmapSeries_1_1Edges.md) [_**Grid**_](classQAccelPlot_1_1Grid.md) _edges. In_`edges_` _an unset edge is NaN;_`resolvedEdges()` _resolves it._
* **struct** [**QAccelPlot::HeatmapSeries::GridState**](structQAccelPlot_1_1HeatmapSeries_1_1GridState.md) _The properties that a change of the cells or edges can affect._ 
* **struct** [**QAccelPlot::HeatmapSeries::SelectionStyle**](structQAccelPlot_1_1HeatmapSeries_1_1SelectionStyle.md) [_**Colors**_](classQAccelPlot_1_1Colors.md) _and outline the series draws over its cells while any cell is selected._
* **struct** [**QAccelPlot::HeatmapSeries::UploadedStrips**](structQAccelPlot_1_1HeatmapSeries_1_1UploadedStrips.md) _Values the GPU texture holds, as a ring of strips._ 
* **struct** [**QAccelPlot::Internal::InspectionCache::Job**](structQAccelPlot_1_1Internal_1_1InspectionCache_1_1Job.md) 
* **struct** [**QAccelPlot::Internal::InspectionIndex::Node**](structQAccelPlot_1_1Internal_1_1InspectionIndex_1_1Node.md) 
* **struct** [**QAccelPlot::Internal::OpacityTimeline::Resolved**](structQAccelPlot_1_1Internal_1_1OpacityTimeline_1_1Resolved.md) _A segment with its start opacity resolved._ 
* **struct** [**QAccelPlot::Internal::RectVertexCache::Vertex**](structQAccelPlot_1_1Internal_1_1RectVertexCache_1_1Vertex.md) 
* **struct** [**QAccelPlot::Internal::RowUploadTexture::Rows**](structQAccelPlot_1_1Internal_1_1RowUploadTexture_1_1Rows.md) 
* **struct** [**QAccelPlot::Internal::ScopedPaintedItemTextures::SavedTexture**](structQAccelPlot_1_1Internal_1_1ScopedPaintedItemTextures_1_1SavedTexture.md) 
* **struct** [**QAccelPlot::Internal::SourceInspection::Block**](structQAccelPlot_1_1Internal_1_1SourceInspection_1_1Block.md) 
* **struct** [**QAccelPlot::LegendModel::Row**](structQAccelPlot_1_1LegendModel_1_1Row.md) 
* **struct** [**QAccelPlot::LineCurveLineRenderer::FillSampleCache**](structQAccelPlot_1_1LineCurveLineRenderer_1_1FillSampleCache.md) 
* **struct** [**QAccelPlot::PlotInspector::PinnedDataPoint**](structQAccelPlot_1_1PlotInspector_1_1PinnedDataPoint.md) 
* **struct** [**QAccelPlot::PointCloud::HoverQuery**](structQAccelPlot_1_1PointCloud_1_1HoverQuery.md) _A hover query in the spatial index's coordinates. With the data, it decides the answer._ 
* **struct** [**QAccelPlot::PointCloud::Points**](structQAccelPlot_1_1PointCloud_1_1Points.md) _Points of_ `stride` _doubles each: (x, y), or (x, y, value)._
* **struct** [**QAccelPlot::PointSpatialIndex::IndexedPoint**](structQAccelPlot_1_1PointSpatialIndex_1_1IndexedPoint.md) 
* **struct** [**QAccelPlot::RectangleSeries::HitTestInputs**](structQAccelPlot_1_1RectangleSeries_1_1HitTestInputs.md) 
* **struct** [**QAccelPlot::SelectionTool::Region**](structQAccelPlot_1_1SelectionTool_1_1Region.md) 
* **struct** [**QAccelPlot::SpatialGrid::ItemBounds**](structQAccelPlot_1_1SpatialGrid_1_1ItemBounds.md) 
* **class** **QQuickPaintedItem**    
    * **class** [**QAccelPlot::Axis**](classQAccelPlot_1_1Axis.md) _A visual axis item that maps a data-space range to pixel coordinates and renders tick marks and labels._ 
    * **class** [**QAccelPlot::ColorBar**](classQAccelPlot_1_1ColorBar.md) _A continuous key that shows how a series'_ `Colormap` _maps values to colors._
* **class** **QObject**    
    * **class** [**QAccelPlot::AxisAutoScroll**](classQAccelPlot_1_1AxisAutoScroll.md) _Scrolling of an axis with the newest data, grouped as the_ [_**Axis**_](classQAccelPlot_1_1Axis.md) __`autoScroll` _property, e.g._`autoScroll.span: 20` _._
    * **class** [**QAccelPlot::TextLabel**](classQAccelPlot_1_1TextLabel.md) _Text, font, color, and padding of an axis label, grouped as the_ `label` _property of_[_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _and_[_**Axis**_](classQAccelPlot_1_1Axis.md) _._    
        * **class** [**QAccelPlot::AxisLabel**](classQAccelPlot_1_1AxisLabel.md) [_**Axis**_](classQAccelPlot_1_1Axis.md) _label and its placement, grouped as the_`label` _property of an_[_**Axis**_](classQAccelPlot_1_1Axis.md) _or a_[_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _, e.g._`label.text: "Time (s)"` _._
    * **class** [**QAccelPlot::AxisLimits**](classQAccelPlot_1_1AxisLimits.md) [_**Range**_](structQAccelPlot_1_1Range.md) _an axis' viewport range must stay inside, grouped as the_[_**Axis**_](classQAccelPlot_1_1Axis.md) __`limits` _property, e.g._`limits.lowerBound: 0` _._
    * **class** [**QAccelPlot::AxisTicker**](classQAccelPlot_1_1AxisTicker.md) _Controls the visual appearance of ticks, sub-ticks, and tick labels on an_ `Axis` _._
    * **class** [**QAccelPlot::BandEdges**](classQAccelPlot_1_1BandEdges.md) _Controls the lines a_ `BandSeries` _draws along its lower and upper edges._
    * **class** [**QAccelPlot::Border**](classQAccelPlot_1_1Border.md) _Outline color and width, exposed as a_ `border` _grouped property, for example_`border.width: 1` _._    
        * **class** [**QAccelPlot::BarBorder**](classQAccelPlot_1_1BarBorder.md) _The_ `border` _grouped property of_`BarSeries :` _outline color, width, and which bar edges it strokes._
    * **class** [**QAccelPlot::Border**](classQAccelPlot_1_1Border.md) _Outline color and width, exposed as a_ `border` _grouped property, for example_`border.width: 1` _._    
        * **class** [**QAccelPlot::BarBorder**](classQAccelPlot_1_1BarBorder.md) _The_ `border` _grouped property of_`BarSeries :` _outline color, width, and which bar edges it strokes._
    * **class** [**QAccelPlot::Category**](classQAccelPlot_1_1Category.md) _One category of a_ `BarSeries` _or_`RectangleSeries :` _a value, a name, a fill color, and a border color._
    * **class** [**QAccelPlot::ColorPalette**](classQAccelPlot_1_1ColorPalette.md) _A named set of theme colors shared by QML (via the_ `Colors` _singleton) and C++ defaults._
    * **class** [**QAccelPlot::Colormap**](classQAccelPlot_1_1Colormap.md) _Maps data values to colors: a color ramp plus the rule that places a value on it._ 
    * **class** [**QAccelPlot::ColormapExtremes**](classQAccelPlot_1_1ColormapExtremes.md) [_**Colors**_](classQAccelPlot_1_1Colors.md) _that override a colormap's ramp, and the thresholds that select them, grouped as the_[_**Colormap**_](classQAccelPlot_1_1Colormap.md) __`extremes` _property, e.g._`extremes {  overColor : "red"; overThreshold : 17; underColor : "blue"; invalidColor : "gray" }` _._
    * **class** [**QAccelPlot::Colors**](classQAccelPlot_1_1Colors.md) _QML singleton exposing QAccelPlot's built-in color palettes._ 
    * **class** [**QAccelPlot::LineStyle**](classQAccelPlot_1_1LineStyle.md) _Abstract base class for all line styles._     
        * **class** [**QAccelPlot::DashLine**](classQAccelPlot_1_1DashLine.md) _A line style that renders the curve as a customizable dashed line._ 
        * **class** [**QAccelPlot::NoLine**](classQAccelPlot_1_1NoLine.md) _A line style that suppresses line rendering entirely, leaving only markers visible._ 
        * **class** [**QAccelPlot::SolidLine**](classQAccelPlot_1_1SolidLine.md) _The default line style — renders a continuous solid line with no gaps._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) _Abstract base class for tick label formatters._     
        * **class** [**QAccelPlot::DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _A tick label formatter that displays tick values as formatted date/time strings._ 
        * **class** [**QAccelPlot::NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md) _The default tick label formatter — produces numeric labels with automatic decimal precision._ 
        * **class** [**QAccelPlot::TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) _A tick label formatter that maps integer tick indices to a user-supplied list of strings._ 
        * **class** [**QAccelPlot::UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md) _Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) _Abstract base class for visual effects applied to a series._     
        * **class** [**QAccelPlot::FadeTrail**](classQAccelPlot_1_1FadeTrail.md) _Fades the oldest items of a series, like the trace of an oscilloscope._ 
        * **class** [**QAccelPlot::Glow**](classQAccelPlot_1_1Glow.md) _A soft halo around the lines and markers of a series._ 
        * **class** [**QAccelPlot::GradientFill**](classQAccelPlot_1_1GradientFill.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that fills the area under the curve with a color gradient._
        * **class** [**QAccelPlot::GradientStroke**](classQAccelPlot_1_1GradientStroke.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that replaces the solid line color with a color gradient._
    * **class** [**QAccelPlot::SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) _Abstract base class for visual effects applied to a series._     
        * **class** [**QAccelPlot::FadeTrail**](classQAccelPlot_1_1FadeTrail.md) _Fades the oldest items of a series, like the trace of an oscilloscope._ 
        * **class** [**QAccelPlot::Glow**](classQAccelPlot_1_1Glow.md) _A soft halo around the lines and markers of a series._ 
        * **class** [**QAccelPlot::GradientFill**](classQAccelPlot_1_1GradientFill.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that fills the area under the curve with a color gradient._
        * **class** [**QAccelPlot::GradientStroke**](classQAccelPlot_1_1GradientStroke.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that replaces the solid line color with a color gradient._
    * **class** [**QAccelPlot::SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) _Abstract base class for visual effects applied to a series._     
        * **class** [**QAccelPlot::FadeTrail**](classQAccelPlot_1_1FadeTrail.md) _Fades the oldest items of a series, like the trace of an oscilloscope._ 
        * **class** [**QAccelPlot::Glow**](classQAccelPlot_1_1Glow.md) _A soft halo around the lines and markers of a series._ 
        * **class** [**QAccelPlot::GradientFill**](classQAccelPlot_1_1GradientFill.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that fills the area under the curve with a color gradient._
        * **class** [**QAccelPlot::GradientStroke**](classQAccelPlot_1_1GradientStroke.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that replaces the solid line color with a color gradient._
    * **class** [**QAccelPlot::SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) _Abstract base class for visual effects applied to a series._     
        * **class** [**QAccelPlot::FadeTrail**](classQAccelPlot_1_1FadeTrail.md) _Fades the oldest items of a series, like the trace of an oscilloscope._ 
        * **class** [**QAccelPlot::Glow**](classQAccelPlot_1_1Glow.md) _A soft halo around the lines and markers of a series._ 
        * **class** [**QAccelPlot::GradientFill**](classQAccelPlot_1_1GradientFill.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that fills the area under the curve with a color gradient._
        * **class** [**QAccelPlot::GradientStroke**](classQAccelPlot_1_1GradientStroke.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that replaces the solid line color with a color gradient._
    * **class** [**QAccelPlot::Grid**](classQAccelPlot_1_1Grid.md) _Configuration object that controls the appearance of the plot grid._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::HeatmapCellSelection**](classQAccelPlot_1_1HeatmapCellSelection.md) _A selection of cells of one_ `HeatmapSeries` _, which the series draws._
    * **class** [**QAccelPlot::HistogramFactory**](classQAccelPlot_1_1HistogramFactory.md) _QML singleton_ `Histogram` _that creates_[_**Histogram**_](classQAccelPlot_1_1Histogram.md) _values from JavaScript arrays._
    * **class** [**QAccelPlot::Internal::CategoryList**](classQAccelPlot_1_1Internal_1_1CategoryList.md) _The_ `categories` _list of a series: the_`Category` _objects and a lookup table that follows their edits._
    * **class** [**QAccelPlot::Internal::InspectionCache**](classQAccelPlot_1_1Internal_1_1InspectionCache.md) _Builds an_ `InspectionIndex` _on a worker thread from a snapshot of a series' records._
    * **class** [**QAccelPlot::Internal::PointerTracker**](classQAccelPlot_1_1Internal_1_1PointerTracker.md) _Tracks the pointer over a plot from the plot's mouse and hover events._ 
    * **class** [**QAccelPlot::Internal::SeriesEffectList**](classQAccelPlot_1_1Internal_1_1SeriesEffectList.md) _The_ `effects` _list of one series._
    * **class** [**QAccelPlot::LineCurveGaps**](classQAccelPlot_1_1LineCurveGaps.md) _Controls how a_ `LineCurve` _renders gaps in its data._
    * **class** [**QAccelPlot::LineStyle**](classQAccelPlot_1_1LineStyle.md) _Abstract base class for all line styles._     
        * **class** [**QAccelPlot::DashLine**](classQAccelPlot_1_1DashLine.md) _A line style that renders the curve as a customizable dashed line._ 
        * **class** [**QAccelPlot::NoLine**](classQAccelPlot_1_1NoLine.md) _A line style that suppresses line rendering entirely, leaving only markers visible._ 
        * **class** [**QAccelPlot::SolidLine**](classQAccelPlot_1_1SolidLine.md) _The default line style — renders a continuous solid line with no gaps._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::LineStyle**](classQAccelPlot_1_1LineStyle.md) _Abstract base class for all line styles._     
        * **class** [**QAccelPlot::DashLine**](classQAccelPlot_1_1DashLine.md) _A line style that renders the curve as a customizable dashed line._ 
        * **class** [**QAccelPlot::NoLine**](classQAccelPlot_1_1NoLine.md) _A line style that suppresses line rendering entirely, leaving only markers visible._ 
        * **class** [**QAccelPlot::SolidLine**](classQAccelPlot_1_1SolidLine.md) _The default line style — renders a continuous solid line with no gaps._ 
    * **class** [**QAccelPlot::TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) _Abstract base class for tick label formatters._     
        * **class** [**QAccelPlot::DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _A tick label formatter that displays tick values as formatted date/time strings._ 
        * **class** [**QAccelPlot::NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md) _The default tick label formatter — produces numeric labels with automatic decimal precision._ 
        * **class** [**QAccelPlot::TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) _A tick label formatter that maps integer tick indices to a user-supplied list of strings._ 
        * **class** [**QAccelPlot::UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md) _Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix._ 
    * **class** [**QAccelPlot::PlotExporter**](classQAccelPlot_1_1PlotExporter.md) _Exports a plot as a raster image: to a file, to the clipboard, or as a_ `QImage` _._
    * **class** [**QAccelPlot::PlotInspector**](classQAccelPlot_1_1PlotInspector.md) _Inspects the visible XY series and heatmaps of a plot at a cursor and publishes one model row per series._ 
    * **class** [**QAccelPlot::PlotMouseEvent**](classQAccelPlot_1_1PlotMouseEvent.md) _Carries mouse event data for the mouse signals._ 
    * **class** [**QAccelPlot::PlotRectangleZoom**](classQAccelPlot_1_1PlotRectangleZoom.md) _Rectangle zoom configuration and selection state exposed by_ [_**PlotView**_](classQAccelPlot_1_1PlotView.md) _._
    * **class** [**QAccelPlot::SelectionTool**](classQAccelPlot_1_1SelectionTool.md) _Selects a data-space region by dragging, without changing the plot viewport._ 
    * **class** [**QAccelPlot::SeriesEffect**](classQAccelPlot_1_1SeriesEffect.md) _Abstract base class for visual effects applied to a series._     
        * **class** [**QAccelPlot::FadeTrail**](classQAccelPlot_1_1FadeTrail.md) _Fades the oldest items of a series, like the trace of an oscilloscope._ 
        * **class** [**QAccelPlot::Glow**](classQAccelPlot_1_1Glow.md) _A soft halo around the lines and markers of a series._ 
        * **class** [**QAccelPlot::GradientFill**](classQAccelPlot_1_1GradientFill.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that fills the area under the curve with a color gradient._
        * **class** [**QAccelPlot::GradientStroke**](classQAccelPlot_1_1GradientStroke.md) _A_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _effect that replaces the solid line color with a color gradient._
    * **class** [**QAccelPlot::SeriesInspection**](classQAccelPlot_1_1SeriesInspection.md) _Data queries for one series: nearest data points, brackets, region statistics, and index pages._ 
    * **class** [**QAccelPlot::SeriesMarker**](classQAccelPlot_1_1SeriesMarker.md) _Controls the markers a series draws at its data points._ 
    * **class** [**QAccelPlot::LineStyle**](classQAccelPlot_1_1LineStyle.md) _Abstract base class for all line styles._     
        * **class** [**QAccelPlot::DashLine**](classQAccelPlot_1_1DashLine.md) _A line style that renders the curve as a customizable dashed line._ 
        * **class** [**QAccelPlot::NoLine**](classQAccelPlot_1_1NoLine.md) _A line style that suppresses line rendering entirely, leaving only markers visible._ 
        * **class** [**QAccelPlot::SolidLine**](classQAccelPlot_1_1SolidLine.md) _The default line style — renders a continuous solid line with no gaps._ 
    * **class** [**QAccelPlot::TextLabel**](classQAccelPlot_1_1TextLabel.md) _Text, font, color, and padding of an axis label, grouped as the_ `label` _property of_[_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _and_[_**Axis**_](classQAccelPlot_1_1Axis.md) _._    
        * **class** [**QAccelPlot::AxisLabel**](classQAccelPlot_1_1AxisLabel.md) [_**Axis**_](classQAccelPlot_1_1Axis.md) _label and its placement, grouped as the_`label` _property of an_[_**Axis**_](classQAccelPlot_1_1Axis.md) _or a_[_**ColorBar**_](classQAccelPlot_1_1ColorBar.md) _, e.g._`label.text: "Time (s)"` _._
    * **class** [**QAccelPlot::TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) _Abstract base class for tick label formatters._     
        * **class** [**QAccelPlot::DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _A tick label formatter that displays tick values as formatted date/time strings._ 
        * **class** [**QAccelPlot::NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md) _The default tick label formatter — produces numeric labels with automatic decimal precision._ 
        * **class** [**QAccelPlot::TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) _A tick label formatter that maps integer tick indices to a user-supplied list of strings._ 
        * **class** [**QAccelPlot::UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md) _Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix._ 
    * **class** [**QAccelPlot::TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) _Abstract base class for tick label formatters._     
        * **class** [**QAccelPlot::DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _A tick label formatter that displays tick values as formatted date/time strings._ 
        * **class** [**QAccelPlot::NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md) _The default tick label formatter — produces numeric labels with automatic decimal precision._ 
        * **class** [**QAccelPlot::TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) _A tick label formatter that maps integer tick indices to a user-supplied list of strings._ 
        * **class** [**QAccelPlot::UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md) _Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix._ 
    * **class** [**QAccelPlot::TransitionRunner**](classQAccelPlot_1_1TransitionRunner.md) _Runs the enter, update, and exit transitions of one item, such as a custom series._ 
    * **class** [**QAccelPlot::TickLabelFormatter**](classQAccelPlot_1_1TickLabelFormatter.md) _Abstract base class for tick label formatters._     
        * **class** [**QAccelPlot::DateTimeTickLabelFormatter**](classQAccelPlot_1_1DateTimeTickLabelFormatter.md) _A tick label formatter that displays tick values as formatted date/time strings._ 
        * **class** [**QAccelPlot::NumericTickLabelFormatter**](classQAccelPlot_1_1NumericTickLabelFormatter.md) _The default tick label formatter — produces numeric labels with automatic decimal precision._ 
        * **class** [**QAccelPlot::TextTickLabelFormatter**](classQAccelPlot_1_1TextTickLabelFormatter.md) _A tick label formatter that maps integer tick indices to a user-supplied list of strings._ 
        * **class** [**QAccelPlot::UnitTickLabelFormatter**](classQAccelPlot_1_1UnitTickLabelFormatter.md) _Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix._ 
    * **class** [**QAccelPlot::ZeroLine**](classQAccelPlot_1_1ZeroLine.md) _Style of the line at Y = 0 or X = 0, exposed as the_ `Grid.horizontalZeroLine` _and_`Grid.verticalZeroLine` _grouped properties._
* **class** **QSGMaterial**    
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::GradientFillMaterial**](classQAccelPlot_1_1GradientFillMaterial.md) _Scene-graph material that evaluates fill gradients per fragment._ 
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::HeatmapMaterial**](classQAccelPlot_1_1HeatmapMaterial.md) _Material that colors each fragment by the value of the heatmap cell under it._ 
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
    * **class** [**QAccelPlot::DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md) _Base QSGMaterial that samples series data from a_ `DataTexture` _and exposes shared shader uniforms._    
        * **class** [**QAccelPlot::BandMaterial**](classQAccelPlot_1_1BandMaterial.md) _QSGMaterial that fills a band between the low and high values of_ `(x, low, high)` _data points._
        * **class** [**QAccelPlot::CandlestickMaterial**](classQAccelPlot_1_1CandlestickMaterial.md) _Material that draws candles from (x, open, high, low, close) data points in a data texture._ 
        * **class** [**QAccelPlot::ErrorBarMaterial**](classQAccelPlot_1_1ErrorBarMaterial.md) _Material that draws error bars from (x, y, low, high) data points in a data texture._ 
        * **class** [**QAccelPlot::LineMaterial**](classQAccelPlot_1_1LineMaterial.md) _QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._    
            * **class** [**QAccelPlot::BandEdgeMaterial**](classQAccelPlot_1_1BandEdgeMaterial.md) _Line material for the lower or upper edge line of a band, reading_ `(x, low, high)` _data points._
            * **class** [**QAccelPlot::GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md) _Line material variant that samples a one-dimensional gradient texture._ 
        * **class** [**QAccelPlot::PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md) _QSGMaterial for_ `PointCloud` _rendering._
        * **class** [**QAccelPlot::PointMaterial**](classQAccelPlot_1_1PointMaterial.md) _QSGMaterial for_ `LineCurve` _marker rendering._
        * **class** [**QAccelPlot::RectMaterial**](classQAccelPlot_1_1RectMaterial.md) _QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._    
            * **class** [**QAccelPlot::BarMaterial**](classQAccelPlot_1_1BarMaterial.md) _QSGMaterial for bar series rendering, extending_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with the bar geometry and colormap uniforms._
* **class** **QQuickItem**    
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::DataAnchor**](classQAccelPlot_1_1DataAnchor.md) _A QQuickItem that tracks a data-coordinate rectangle in pixel space._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::Internal::OutlinedRectangle**](classQAccelPlot_1_1Internal_1_1OutlinedRectangle.md) _Item that fills its bounds and outlines them inside its edges._     
        * **class** [**QAccelPlot::Internal::RectangleZoomOverlay**](classQAccelPlot_1_1Internal_1_1RectangleZoomOverlay.md) 
    * **class** [**QAccelPlot::Internal::OutlinedRectangle**](classQAccelPlot_1_1Internal_1_1OutlinedRectangle.md) _Item that fills its bounds and outlines them inside its edges._     
        * **class** [**QAccelPlot::Internal::RectangleZoomOverlay**](classQAccelPlot_1_1Internal_1_1RectangleZoomOverlay.md) 
    * **class** [**QAccelPlot::Internal::SelectionRectangle**](classQAccelPlot_1_1Internal_1_1SelectionRectangle.md) _Draws the gesture or the selected region of a_ [_**SelectionTool**_](classQAccelPlot_1_1SelectionTool.md) _, clipped to the plot area._
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotView**](classQAccelPlot_1_1PlotView.md) _The main plot canvas QML item — hosts axes, curves, and a grid._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
    * **class** [**QAccelPlot::PlotSeries**](classQAccelPlot_1_1PlotSeries.md) _Common QML item contract for data series hosted by_ `PlotView` _._    
        * **class** [**QAccelPlot::BandSeries**](classQAccelPlot_1_1BandSeries.md) _A hardware-accelerated QML item that fills the area between a low and a high value at each X._ 
        * **class** [**QAccelPlot::CandlestickSeries**](classQAccelPlot_1_1CandlestickSeries.md) _A hardware-accelerated QML item that draws candles: the open, high, low, and close of each data point._ 
        * **class** [**QAccelPlot::ColormappedSeries**](classQAccelPlot_1_1ColormappedSeries.md) _Base class for series that color their data points by value through a_ `Colormap` _._    
            * **class** [**QAccelPlot::BarSeries**](classQAccelPlot_1_1BarSeries.md) _A hardware-accelerated QML item that renders a bar chart._ 
            * **class** [**QAccelPlot::HeatmapSeries**](classQAccelPlot_1_1HeatmapSeries.md) _A hardware-accelerated QML item that draws a grid of values as colored cells._ 
            * **class** [**QAccelPlot::PointCloud**](classQAccelPlot_1_1PointCloud.md) _A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers._ 
        * **class** [**QAccelPlot::ErrorBarSeries**](classQAccelPlot_1_1ErrorBarSeries.md) _A hardware-accelerated QML item that draws error bars: a line from a low to a high bound at each data point, capped at both ends._ 
        * **class** [**QAccelPlot::LineCurve**](classQAccelPlot_1_1LineCurve.md) _A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects._ 
        * **class** [**QAccelPlot::RectangleSeries**](classQAccelPlot_1_1RectangleSeries.md) _A hardware-accelerated QML item that renders a large list of axis-aligned rectangles._ 
* **class** **QQmlParserStatus**    
    * **class** [**QAccelPlot::Colormap**](classQAccelPlot_1_1Colormap.md) _Maps data values to colors: a color ramp plus the rule that places a value on it._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
    * **class** [**QAccelPlot::DataTransition**](classQAccelPlot_1_1DataTransition.md) _Abstract base class for animated data transitions on plot series._     
        * **class** [**QAccelPlot::EnterExitTransition**](classQAccelPlot_1_1EnterExitTransition.md) _Abstract base class for transitions that bring items in or take them out._     
            * **class** [**QAccelPlot::DrawTransition**](classQAccelPlot_1_1DrawTransition.md) _A transition that reveals items one after another, in index order._ 
            * **class** [**QAccelPlot::GrowTransition**](classQAccelPlot_1_1GrowTransition.md) _A transition that grows item values from a baseline._ 
        * **class** [**QAccelPlot::MorphTransition**](classQAccelPlot_1_1MorphTransition.md) _An update transition that interpolates each kept item from its old values to its new ones._ 
* **class** **QSGNode**    
    * **class** [**QAccelPlot::GridNode**](classQAccelPlot_1_1GridNode.md) _Internal QSGNode responsible for rendering the plot grid into the scene graph._ 
* **class** **QAbstractListModel**    
    * **class** [**QAccelPlot::InspectionRowModel**](classQAccelPlot_1_1InspectionRowModel.md) _List model with one stable row per inspected series._ 
    * **class** [**QAccelPlot::LegendModel**](classQAccelPlot_1_1LegendModel.md) _List model of the legend entries of a list of series._ 
* **class** **QSGTexture**    
    * **class** [**QAccelPlot::Internal::RowUploadTexture**](classQAccelPlot_1_1Internal_1_1RowUploadTexture.md) _RGBA8888 texture that uploads only the rows of its image that changed._ 

