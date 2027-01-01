








# Class QAccelPlot::SeriesInspection



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**SeriesInspection**](classQAccelPlot_1_1SeriesInspection.md)



_Data queries for one series: nearest data points, brackets, region statistics, and index pages._ [More...](#detailed-description)

* `#include <SeriesInspection.hpp>`



Inherits the following classes: QObject




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1SeriesInspection["QAccelPlot::SeriesInspection"]

  external_base_classQAccelPlot_1_1SeriesInspection_1["QObject"]
  external_base_classQAccelPlot_1_1SeriesInspection_1 --> classQAccelPlot_1_1SeriesInspection

```
























## Public Properties

| Type | Name |
| ---: | :--- |
| property QML\_ANONYMOUSInspectionNS::Status | [**status**](classQAccelPlot_1_1SeriesInspection.md#property-status-12)  <br>_Readiness for data point queries:_ `Ready` _,_`Idle` _,_`Preparing` _,_`Unsupported` _, or_`Unavailable` _._ |




## Public Signals

| Type | Name |
| ---: | :--- |
| signal void | [**statusChanged**](classQAccelPlot_1_1SeriesInspection.md#signal-statuschanged)  <br>_Emitted when the readiness may have changed: after a data change, and when an index is requested or ready._  |




## Public Functions

| Type | Name |
| ---: | :--- |
|  Q\_INVOKABLE [**InspectionBracket**](structQAccelPlot_1_1InspectionBracket.md) | [**bracketByX**](#function-bracketbyx) (qreal pixelX) <br>_Returns the valid data points on either side of_ _pixelX_ _and the point between them._ |
|  Q\_INVOKABLE [**InspectionBracket**](structQAccelPlot_1_1InspectionBracket.md) | [**bracketByY**](#function-bracketbyy) (qreal pixelY) <br>_Returns the valid data points whose Y is on either side of_ _pixelY_ _and the point between them._ |
|  Q\_INVOKABLE [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**dataPointAt**](#function-datapointat) (int index) const<br>_Returns the record at_ _index_ _;_`NoMatch` _with its raw coordinates when the record is invalid._ |
|  Q\_INVOKABLE [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**dataPointAtPosition**](#function-datapointatposition) (const QPointF & position) const<br>_Returns the record drawn at the series-local_ _position_ _as a data point, such as the heatmap cell under it._ |
|  Q\_INVOKABLE quint64 | [**indexBytes**](#function-indexbytes) () const<br>_Returns the bytes held by query caches and indexes, excluding the series' own data._  |
|  Q\_INVOKABLE [**InspectionPage**](structQAccelPlot_1_1InspectionPage.md) | [**indices**](#function-indices) (qreal xMin, qreal xMax, qreal yMin, qreal yMax, int offset=0, int limit=4096, quint64 expectedRevision=0) <br>_Returns up to_ _limit_ _source indices inside the region, skipping the first__offset_ _matches._ |
|  Q\_INVOKABLE [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**nearest**](#function-nearest) (const QPointF & position, qreal radius=10) <br>_Returns the valid data point nearest to_ _position_ _within__radius_ _pixels on screen._ |
|  Q\_INVOKABLE [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**nearestByX**](#function-nearestbyx) (qreal pixelX, qreal radius=std::numeric\_limits&lt; qreal &gt;::infinity()) <br>_Returns the valid data point nearest to_ _pixelX_ _horizontally, within__radius_ _pixels._ |
|  Q\_INVOKABLE [**InspectionDataPoint**](structQAccelPlot_1_1InspectionDataPoint.md) | [**nearestByY**](#function-nearestbyy) (qreal pixelY, qreal radius=std::numeric\_limits&lt; qreal &gt;::infinity()) <br>_Returns the valid data point nearest to_ _pixelY_ _vertically, within__radius_ _pixels._ |
|  Q\_INVOKABLE void | [**prepare**](#function-prepare) () <br>_Starts building a query index when the series needs one; otherwise does nothing._  |
|  Q\_INVOKABLE [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**recordAt**](#function-recordat) (int index) const<br>_Returns the native record at_ _index_ _of a series other than_`LineCurve` _and_`PointCloud` _._ |
|  Q\_INVOKABLE [**InspectionRecord**](structQAccelPlot_1_1InspectionRecord.md) | [**recordAtPosition**](#function-recordatposition) (const QPointF & position) const<br>_Returns the native record drawn at the series-local_ _position_ _._ |
|  [**InspectionStatus**](namespaceQAccelPlot_1_1InspectionNS.md#enum-status) | [**status**](#function-status-22) () const<br>_Returns the readiness for data point queries._  |
|  Q\_INVOKABLE [**InspectionSummary**](structQAccelPlot_1_1InspectionSummary.md) | [**summarize**](#function-summarize) (qreal xMin, qreal xMax, qreal yMin, qreal yMax) <br>_Returns Y statistics of the valid data points inside the region._  |
|  Q\_INVOKABLE [**InspectionSummary**](structQAccelPlot_1_1InspectionSummary.md) | [**summarizeRange**](#function-summarizerange) (qreal xMin, qreal xMax) <br>_Returns Y statistics of the valid data points whose X lies in the interval._  |
|   | [**~SeriesInspection**](#function-seriesinspection) () override<br> |




























## Detailed Description


Available as `PlotSeries::inspection`. Call it on the series' thread. Pixel arguments are series-local logical pixels; regions are inclusive data-space limits, where an infinite limit leaves that side unbounded and reversed limits are swapped.


Queries cover every stored data point, also outside the viewport, and match data points rather than the line segments between them. Invalid data points never match, and equal distances resolve to the highest index. Statistics are data-point-weighted and use the original Y values.


`LineCurve` and `PointCloud` answer every query. Series whose X or Y values are finite and non-decreasing are searched in place, need no preparation, and stay queryable while records are appended; queries along one axis, such as `nearestByX()`, need that order along their own axis. Other series of up to 20,000 records are scanned per query. Larger ones are indexed on a worker thread first; until then queries return `Inspection.Preparing`. Requesting an index copies the series' buffer once on the calling thread, the index takes about 40 MB per million valid data points, and any data change other than replacing one valid data point with another discards it. Other series types expose native records through `recordAt()` and `recordAtPosition()` only; `HeatmapSeries` also answers `dataPointAtPosition()`.




**See also:** [**PlotInspector**](classQAccelPlot_1_1PlotInspector.md), [**SelectionTool**](classQAccelPlot_1_1SelectionTool.md) 



    
## Public Properties Documentation





### property status {#property-status-12}

_Readiness for data point queries:_ `Ready` _,_`Idle` _,_`Preparing` _,_`Unsupported` _, or_`Unavailable` _._
```C++
QML_ANONYMOUSInspectionNS::Status QAccelPlot::SeriesInspection::status;
```



Series with native records, such as bars, are `Ready` while available; the queries that do not apply to them return `Unsupported`. `Unsupported` only for a series that answers no query. 


        

<hr>
## Public Signals Documentation





### signal statusChanged {#signal-statuschanged}

_Emitted when the readiness may have changed: after a data change, and when an index is requested or ready._ 
```C++
void QAccelPlot::SeriesInspection::statusChanged;
```




<hr>
## Public Functions Documentation





### function bracketByX {#function-bracketbyx}

_Returns the valid data points on either side of_ _pixelX_ _and the point between them._
```C++
Q_INVOKABLE InspectionBracket QAccelPlot::SeriesInspection::bracketByX (
    qreal pixelX
) 
```




<hr>




### function bracketByY {#function-bracketbyy}

_Returns the valid data points whose Y is on either side of_ _pixelY_ _and the point between them._
```C++
Q_INVOKABLE InspectionBracket QAccelPlot::SeriesInspection::bracketByY (
    qreal pixelY
) 
```




<hr>




### function dataPointAt {#function-datapointat}

_Returns the record at_ _index_ _;_`NoMatch` _with its raw coordinates when the record is invalid._
```C++
Q_INVOKABLE InspectionDataPoint QAccelPlot::SeriesInspection::dataPointAt (
    int index
) const
```




<hr>




### function dataPointAtPosition {#function-datapointatposition}

_Returns the record drawn at the series-local_ _position_ _as a data point, such as the heatmap cell under it._
```C++
Q_INVOKABLE InspectionDataPoint QAccelPlot::SeriesInspection::dataPointAtPosition (
    const QPointF & position
) const
```



`Unsupported` for series that do not draw data points as areas. The data and pixel coordinates of a match are the record's center, and `distance` is measured from _position_ to it. 


        

<hr>




### function indexBytes {#function-indexbytes}

_Returns the bytes held by query caches and indexes, excluding the series' own data._ 
```C++
Q_INVOKABLE quint64 QAccelPlot::SeriesInspection::indexBytes () const
```




<hr>




### function indices {#function-indices}

_Returns up to_ _limit_ _source indices inside the region, skipping the first__offset_ _matches._
```C++
Q_INVOKABLE InspectionPage QAccelPlot::SeriesInspection::indices (
    qreal xMin,
    qreal xMax,
    qreal yMin,
    qreal yMax,
    int offset=0,
    int limit=4096,
    quint64 expectedRevision=0
) 
```



_limit_ must be positive and is capped at 4096, the default; the page's `limit` reports the size used. Request the next page with _offset_ advanced by the length of `indices` while `hasMore` is true.


A nonzero _expectedRevision_ that differs from the series' `dataRevision` returns `Stale`, so pages of one traversal never mix indices of different data. 


        

<hr>




### function nearest {#function-nearest}

_Returns the valid data point nearest to_ _position_ _within__radius_ _pixels on screen._
```C++
Q_INVOKABLE InspectionDataPoint QAccelPlot::SeriesInspection::nearest (
    const QPointF & position,
    qreal radius=10
) 
```




<hr>




### function nearestByX {#function-nearestbyx}

_Returns the valid data point nearest to_ _pixelX_ _horizontally, within__radius_ _pixels._
```C++
Q_INVOKABLE InspectionDataPoint QAccelPlot::SeriesInspection::nearestByX (
    qreal pixelX,
    qreal radius=std::numeric_limits< qreal >::infinity()
) 
```




<hr>




### function nearestByY {#function-nearestbyy}

_Returns the valid data point nearest to_ _pixelY_ _vertically, within__radius_ _pixels._
```C++
Q_INVOKABLE InspectionDataPoint QAccelPlot::SeriesInspection::nearestByY (
    qreal pixelY,
    qreal radius=std::numeric_limits< qreal >::infinity()
) 
```




<hr>




### function prepare {#function-prepare}

_Starts building a query index when the series needs one; otherwise does nothing._ 
```C++
Q_INVOKABLE void QAccelPlot::SeriesInspection::prepare () 
```




<hr>




### function recordAt {#function-recordat}

_Returns the native record at_ _index_ _of a series other than_`LineCurve` _and_`PointCloud` _._
```C++
Q_INVOKABLE InspectionRecord QAccelPlot::SeriesInspection::recordAt (
    int index
) const
```




<hr>




### function recordAtPosition {#function-recordatposition}

_Returns the native record drawn at the series-local_ _position_ _._
```C++
Q_INVOKABLE InspectionRecord QAccelPlot::SeriesInspection::recordAtPosition (
    const QPointF & position
) const
```




<hr>




### function status {#function-status-22}

_Returns the readiness for data point queries._ 
```C++
InspectionStatus QAccelPlot::SeriesInspection::status () const
```




<hr>




### function summarize {#function-summarize}

_Returns Y statistics of the valid data points inside the region._ 
```C++
Q_INVOKABLE InspectionSummary QAccelPlot::SeriesInspection::summarize (
    qreal xMin,
    qreal xMax,
    qreal yMin,
    qreal yMax
) 
```




<hr>




### function summarizeRange {#function-summarizerange}

_Returns Y statistics of the valid data points whose X lies in the interval._ 
```C++
Q_INVOKABLE InspectionSummary QAccelPlot::SeriesInspection::summarizeRange (
    qreal xMin,
    qreal xMax
) 
```




<hr>




### function ~SeriesInspection {#function-seriesinspection}

```C++
QAccelPlot::SeriesInspection::~SeriesInspection () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/inspection/SeriesInspection.hpp`

