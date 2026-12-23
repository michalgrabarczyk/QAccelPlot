








# Class QAccelPlot::DataPointStore



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**DataPointStore**](classQAccelPlot_1_1DataPointStore.md)



_Holds the data points of one series and derives everything that depends only on them._ [More...](#detailed-description)

* `#include <DataPointStore.hpp>`

















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**DimensionState**](structQAccelPlot_1_1DataPointStore_1_1DimensionState.md) <br>_Scale and viewport of one dimension, as its axis currently shows it._  |
| struct | [**Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) <br>_Shape of a data point._  |
| struct | [**View**](structQAccelPlot_1_1DataPointStore_1_1View.md) <br>_Read-only view over interleaved data points stored as doubles or as floats._  |


## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**Dimension**](#enum-dimension)  <br>_Plot dimension a coordinate column belongs to._  |
| enum  | [**RangeRule**](#enum-rangerule)  <br>_Which coordinates count toward the ranges._  |
| typedef [**Internal::BlockRanges::Ranges**](structQAccelPlot_1_1Internal_1_1BlockRanges_1_1Ranges.md) | [**Ranges**](#typedef-ranges)  <br>[_**Ranges**_](classQAccelPlot_1_1DataPointStore.md#typedef-ranges) _in both dimensions; a dimension without a valid coordinate has none._ |




















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**DataPointStore**](#function-datapointstore) ([**Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) layout) <br>_Creates an empty store whose data points have_ _layout_ _._ |
|  void | [**append**](#function-append) (const double \* coordinates, int count=1) <br>_Appends_ _count_ _double data points of_`columnCount()` _coordinates each; promotes float data first._ |
|  void | [**appendFloats**](#function-appendfloats) (const float \* coordinates, int count) <br>_Appends_ _count_ _float data points of_`columnCount()` _coordinates each._ |
|  void | [**assignDouble**](#function-assigndouble) (const double \* coordinates, int count) <br>_Replaces the data points with_ _count_ _double data points copied from__coordinates_ _._ |
|  void | [**assignFloat**](#function-assignfloat) (const float \* coordinates, int count) <br>_Replaces the data points with_ _count_ _float data points copied from__coordinates_ _, reusing the allocation._ |
|  double | [**attribute**](#function-attribute) (int index, int which=0) noexcept const<br>_Returns attribute_ _which_ _of data point__index_ _without narrowing it; NaN without attributes._ |
|  [**Internal::NumberView**](structQAccelPlot_1_1Internal_1_1NumberView.md) | [**attributes**](#function-attributes) () noexcept const<br>_Returns the stored attributes: doubles for double data points, floats for float ones; empty without attributes._  |
|  int | [**capacity**](#function-capacity) () noexcept const<br>_Returns the largest number of data points kept, or 0 without a limit._  |
|  const std::vector&lt; int &gt; & | [**categories**](#function-categories) () noexcept const<br>_Returns the stored categories: empty, or one per data point, -1 for those without a category._  |
|  std::optional&lt; int &gt; | [**category**](#function-category) (int index) noexcept const<br>_Returns the category of data point_ _index_ _, or_`std::nullopt` _when it has none._ |
|  void | [**clear**](#function-clear) () <br>_Removes all data points, attributes, and categories._  |
|  void | [**clearCategory**](#function-clearcategory) (int index) <br>_Leaves data point_ _index_ _without a category._ |
|  void | [**clearDrawn**](#function-cleardrawn) () <br>_Draws the stored data points again._  |
|  int | [**columnCount**](#function-columncount) () noexcept const<br>_Returns the number of coordinate columns per data point._  |
|  int | [**count**](#function-count) () noexcept const<br>_Returns the number of data points._  |
|  int | [**dataPointStride**](#function-datapointstride) () noexcept const<br>_Returns the values per stored or drawn data point: its coordinates, then its attributes._  |
|  const [**DimensionState**](structQAccelPlot_1_1DataPointStore_1_1DimensionState.md) & | [**dimensionState**](#function-dimensionstate) ([**Dimension**](classQAccelPlot_1_1DataPointStore.md#enum-dimension) dimension) noexcept const<br>_Returns the scale and viewport last given for_ _dimension_ _._ |
|  [**View**](structQAccelPlot_1_1DataPointStore_1_1View.md) | [**drawnView**](#function-drawnview) () const<br>_Returns the data points that are drawn: the drawn ones, or the stored ones._  |
|  int | [**droppedByAppending**](#function-droppedbyappending) (int count) noexcept const<br>_Returns how many of the stored data points, the oldest ones, are dropped when_ _count_ _are appended._ |
|  bool | [**hasAttributes**](#function-hasattributes) () noexcept const<br>_Returns whether the data points carry attributes._  |
|  bool | [**hasCategories**](#function-hascategories) () noexcept const<br>_Returns whether the data points carry categories._  |
|  bool | [**hasDrawn**](#function-hasdrawn) () noexcept const<br>_Returns whether drawn data points replace the stored ones._  |
|  bool | [**isDouble**](#function-isdouble) () noexcept const<br>_Returns whether the data points are stored as doubles._  |
|  int | [**keptCount**](#function-keptcount) (int count) noexcept const<br>_Returns how many of_ _count_ _data points set or appended at once are kept._ |
|  const [**Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) & | [**layout**](#function-layout) () noexcept const<br>_Returns the data point layout._  |
|  bool | [**onlyAppendedSince**](#function-onlyappendedsince) (std::uint64\_t revision) noexcept const<br>_Returns whether the render data only grew at its end, and lost data points at its front, since_ `renderRevision()` _was__revision_ _._ |
|  void | [**promoteToDouble**](#function-promotetodouble) () <br>_Converts float data points to double, so later updates keep their precision. Does nothing for double data._  |
|  [**Ranges**](classQAccelPlot_1_1DataPointStore.md#typedef-ranges) | [**ranges**](#function-ranges) (bool logScaleX, bool logScaleY, int first=0, int last=-1) const<br>_Returns the ranges of data points [_ _first_ _,__last_ _) under the layout's range rule._ |
|  void | [**remapColumns**](#function-remapcolumns) (std::vector&lt; [**Dimension**](classQAccelPlot_1_1DataPointStore.md#enum-dimension) &gt; columns) <br>_Ties the coordinate columns to_ _columns_ _, one dimension per column, keeping the data points._ |
|  int | [**renderCount**](#function-rendercount) () const<br>_Returns the number of data points in the render data._  |
|  const [**Internal::SlidingBuffer**](classQAccelPlot_1_1Internal_1_1SlidingBuffer.md)&lt; float &gt; & | [**renderData**](#function-renderdata) () const<br>_Returns the float render data, rebuilding it first when stale._  |
|  qint64 | [**renderDroppedCount**](#function-renderdroppedcount) () noexcept const<br>_Returns how many data points the render data lost at its front since it was last rebuilt._  |
|  double | [**renderOrigin**](#function-renderorigin) ([**Dimension**](classQAccelPlot_1_1DataPointStore.md#enum-dimension) dimension) const<br>_Returns the render origin of_ _dimension_ _, rebuilding the render data first when stale._ |
|  std::uint64\_t | [**renderRevision**](#function-renderrevision) () noexcept const<br>_Returns a number that changes whenever the render data changes._  |
|  int | [**renderStride**](#function-renderstride) () noexcept const<br>_Returns the floats per data point in the render data._  |
|  bool | [**rendered**](#function-rendered) (int index) const<br>_Returns whether_ `renderedView()` _holds drawn data point__index_ _._ |
|  int | [**renderedCount**](#function-renderedcount) (int count) const<br>_Returns how many of the first_ _count_ _drawn data points_`renderedView()` _holds._ |
|  [**Ranges**](classQAccelPlot_1_1DataPointStore.md#typedef-ranges) | [**renderedRanges**](#function-renderedranges) (bool logScaleX, bool logScaleY, int first=0, int last=-1) const<br>_Returns the ranges of data points [_ _first_ _,__last_ _) of_`renderedView()` _under the layout's range rule._ |
|  [**View**](structQAccelPlot_1_1DataPointStore_1_1View.md) | [**renderedView**](#function-renderedview) () const<br>_Returns the data points the render data is built from:_ `drawnView()` _, without the invalid data points when_`skipInvalid()` _is set._ |
|  void | [**replace**](#function-replace) (int index, const double \* coordinates) <br>_Replaces the coordinates of data point_ _index_ _with_`columnCount()` _doubles; promotes float data first._ |
|  void | [**setAttributes**](#function-setattributes) (std::vector&lt; double &gt; && attributes) <br>_Replaces the attributes: empty, or_ `attributeCount` _doubles per data point._ |
|  void | [**setCapacity**](#function-setcapacity) (int capacity) <br>_Limits the store to its newest_ _capacity_ _data points, or removes the limit when it is 0._ |
|  void | [**setCategories**](#function-setcategories) (std::vector&lt; int &gt; && categories, std::vector&lt; bool &gt; && uncategorized={}) <br>_Replaces the categories: empty, or one per data point._  |
|  void | [**setCategory**](#function-setcategory) (int index, int category) <br>_Sets the category of data point_ _index_ _to__category_ _; the others have none when there were no categories._ |
|  void | [**setDimensionState**](#function-setdimensionstate) ([**Dimension**](classQAccelPlot_1_1DataPointStore.md#enum-dimension) dimension, const [**DimensionState**](structQAccelPlot_1_1DataPointStore_1_1DimensionState.md) & state) <br>_Updates the scale and viewport of_ _dimension_ _._ |
|  void | [**setDouble**](#function-setdouble) (std::vector&lt; double &gt; && coordinates, int count, std::vector&lt; double &gt; && attributes={}) <br>_Replaces the data points with_ _count_ _double data points moved from__coordinates_ _._ |
|  std::vector&lt; double &gt; | [**setDrawn**](#function-setdrawn) (std::vector&lt; double &gt; && dataPoints, int count) <br>_Draws_ _count_ _data points moved from__dataPoints_ _instead of the stored ones._ |
|  void | [**setFloat**](#function-setfloat) (std::vector&lt; float &gt; && coordinates, int count, std::vector&lt; float &gt; && attributes={}) <br>_Replaces the data points with_ _count_ _float data points moved from__coordinates_ _._ |
|  void | [**setLayout**](#function-setlayout) ([**Layout**](structQAccelPlot_1_1DataPointStore_1_1Layout.md) layout) <br>_Clears the store and switches to_ _layout_ _._ |
|  void | [**setSkipInvalid**](#function-setskipinvalid) (bool skip) <br>_Leaves invalid data points out of the render data and_ `renderedView()` _._ |
|  bool | [**skipInvalid**](#function-skipinvalid) () noexcept const<br>_Returns whether invalid data points are left out of the render data._  |
|  bool | [**splitsAttributes**](#function-splitsattributes) () noexcept const<br>_Returns whether the render data holds each attribute as a split-precision high and low float._  |
|  const std::vector&lt; bool &gt; & | [**uncategorized**](#function-uncategorized) () noexcept const<br>_Returns the flags of the data points without a category: empty, or one per data point._  |
|  double | [**value**](#function-value) (int index, int column) noexcept const<br>_Returns coordinate_ _column_ _of stored data point__index_ _._ |
|  [**View**](structQAccelPlot_1_1DataPointStore_1_1View.md) | [**view**](#function-view) () noexcept const<br>_Returns the stored data points._  |




























## Detailed Description


A data point is a fixed number of coordinate columns, each tied to the X or Y dimension, plus optional attributes and an optional integer category. The store keeps the coordinates and the attributes at the precision they were given in and derives:



* the ranges of the valid coordinates under one of three range rules;
* the float render data uploaded to the GPU. Float input is its own render data. Double input is uploaded relative to a render origin per dimension, which moves to the viewport center when the viewport gets too far from it. Logarithmic dimensions are never shifted. Double attributes are uploaded as split-precision values, a float high part and the float remainder.




Render data is rebuilt lazily, the first time it is read after something it depends on changed, so even its const readers may rebuild it. With a capacity, the store keeps only the newest data points; index 0 is always the oldest one kept. The store is not thread-safe: use it from the series' thread, or from `updatePaintNode()` while that thread is blocked. 


    
## Public Types Documentation





### enum Dimension {#enum-dimension}

_Plot dimension a coordinate column belongs to._ 
```C++
enum QAccelPlot::DataPointStore::Dimension {
    X,
    Y
};
```




<hr>




### enum RangeRule {#enum-rangerule}

_Which coordinates count toward the ranges._ 
```C++
enum QAccelPlot::DataPointStore::RangeRule {
    EachCoordinate,
    WholeDataPoint,
    SkipOnNaN
};
```



A coordinate is valid when it is finite and, on a logarithmic dimension, positive. 


        

<hr>




### typedef Ranges {#typedef-ranges}

[_**Ranges**_](classQAccelPlot_1_1DataPointStore.md#typedef-ranges) _in both dimensions; a dimension without a valid coordinate has none._
```C++
using QAccelPlot::DataPointStore::Ranges =  Internal::BlockRanges::Ranges;
```




<hr>
## Public Functions Documentation





### function DataPointStore {#function-datapointstore}

_Creates an empty store whose data points have_ _layout_ _._
```C++
explicit QAccelPlot::DataPointStore::DataPointStore (
    Layout layout
) 
```




<hr>




### function append {#function-append}

_Appends_ _count_ _double data points of_`columnCount()` _coordinates each; promotes float data first._
```C++
void QAccelPlot::DataPointStore::append (
    const double * coordinates,
    int count=1
) 
```



The render data grows in place when nothing else it depends on has changed. 


        

<hr>




### function appendFloats {#function-appendfloats}

_Appends_ _count_ _float data points of_`columnCount()` _coordinates each._
```C++
void QAccelPlot::DataPointStore::appendFloats (
    const float * coordinates,
    int count
) 
```



An empty store then holds floats. Stored doubles stay doubles. 


        

<hr>




### function assignDouble {#function-assigndouble}

_Replaces the data points with_ _count_ _double data points copied from__coordinates_ _._
```C++
void QAccelPlot::DataPointStore::assignDouble (
    const double * coordinates,
    int count
) 
```




<hr>




### function assignFloat {#function-assignfloat}

_Replaces the data points with_ _count_ _float data points copied from__coordinates_ _, reusing the allocation._
```C++
void QAccelPlot::DataPointStore::assignFloat (
    const float * coordinates,
    int count
) 
```




<hr>




### function attribute {#function-attribute}

_Returns attribute_ _which_ _of data point__index_ _without narrowing it; NaN without attributes._
```C++
double QAccelPlot::DataPointStore::attribute (
    int index,
    int which=0
) noexcept const
```




<hr>




### function attributes {#function-attributes}

_Returns the stored attributes: doubles for double data points, floats for float ones; empty without attributes._ 
```C++
Internal::NumberView QAccelPlot::DataPointStore::attributes () noexcept const
```



Only valid until the next change of the store. 


        

<hr>




### function capacity {#function-capacity}

_Returns the largest number of data points kept, or 0 without a limit._ 
```C++
int QAccelPlot::DataPointStore::capacity () noexcept const
```




<hr>




### function categories {#function-categories}

_Returns the stored categories: empty, or one per data point, -1 for those without a category._ 
```C++
const std::vector< int > & QAccelPlot::DataPointStore::categories () noexcept const
```



-1 can also be a real category; `category()` tells them apart. 


        

<hr>




### function category {#function-category}

_Returns the category of data point_ _index_ _, or_`std::nullopt` _when it has none._
```C++
std::optional< int > QAccelPlot::DataPointStore::category (
    int index
) noexcept const
```




<hr>




### function clear {#function-clear}

_Removes all data points, attributes, and categories._ 
```C++
void QAccelPlot::DataPointStore::clear () 
```




<hr>




### function clearCategory {#function-clearcategory}

_Leaves data point_ _index_ _without a category._
```C++
void QAccelPlot::DataPointStore::clearCategory (
    int index
) 
```




<hr>




### function clearDrawn {#function-cleardrawn}

_Draws the stored data points again._ 
```C++
void QAccelPlot::DataPointStore::clearDrawn () 
```




<hr>




### function columnCount {#function-columncount}

_Returns the number of coordinate columns per data point._ 
```C++
int QAccelPlot::DataPointStore::columnCount () noexcept const
```




<hr>




### function count {#function-count}

_Returns the number of data points._ 
```C++
int QAccelPlot::DataPointStore::count () noexcept const
```




<hr>




### function dataPointStride {#function-datapointstride}

_Returns the values per stored or drawn data point: its coordinates, then its attributes._ 
```C++
int QAccelPlot::DataPointStore::dataPointStride () noexcept const
```




<hr>




### function dimensionState {#function-dimensionstate}

_Returns the scale and viewport last given for_ _dimension_ _._
```C++
const DimensionState & QAccelPlot::DataPointStore::dimensionState (
    Dimension dimension
) noexcept const
```




<hr>




### function drawnView {#function-drawnview}

_Returns the data points that are drawn: the drawn ones, or the stored ones._ 
```C++
View QAccelPlot::DataPointStore::drawnView () const
```




<hr>




### function droppedByAppending {#function-droppedbyappending}

_Returns how many of the stored data points, the oldest ones, are dropped when_ _count_ _are appended._
```C++
int QAccelPlot::DataPointStore::droppedByAppending (
    int count
) noexcept const
```




<hr>




### function hasAttributes {#function-hasattributes}

_Returns whether the data points carry attributes._ 
```C++
bool QAccelPlot::DataPointStore::hasAttributes () noexcept const
```




<hr>




### function hasCategories {#function-hascategories}

_Returns whether the data points carry categories._ 
```C++
bool QAccelPlot::DataPointStore::hasCategories () noexcept const
```




<hr>




### function hasDrawn {#function-hasdrawn}

_Returns whether drawn data points replace the stored ones._ 
```C++
bool QAccelPlot::DataPointStore::hasDrawn () noexcept const
```




<hr>




### function isDouble {#function-isdouble}

_Returns whether the data points are stored as doubles._ 
```C++
bool QAccelPlot::DataPointStore::isDouble () noexcept const
```




<hr>




### function keptCount {#function-keptcount}

_Returns how many of_ _count_ _data points set or appended at once are kept._
```C++
int QAccelPlot::DataPointStore::keptCount (
    int count
) noexcept const
```




<hr>




### function layout {#function-layout}

_Returns the data point layout._ 
```C++
const Layout & QAccelPlot::DataPointStore::layout () noexcept const
```




<hr>




### function onlyAppendedSince {#function-onlyappendedsince}

_Returns whether the render data only grew at its end, and lost data points at its front, since_ `renderRevision()` _was__revision_ _._
```C++
bool QAccelPlot::DataPointStore::onlyAppendedSince (
    std::uint64_t revision
) noexcept const
```




<hr>




### function promoteToDouble {#function-promotetodouble}

_Converts float data points to double, so later updates keep their precision. Does nothing for double data._ 
```C++
void QAccelPlot::DataPointStore::promoteToDouble () 
```




<hr>




### function ranges {#function-ranges}

_Returns the ranges of data points [_ _first_ _,__last_ _) under the layout's range rule._
```C++
Ranges QAccelPlot::DataPointStore::ranges (
    bool logScaleX,
    bool logScaleY,
    int first=0,
    int last=-1
) const
```



_last_ of -1 means the end. _logScaleX_ and _logScaleY_ decide which coordinates are valid. 


        

<hr>




### function remapColumns {#function-remapcolumns}

_Ties the coordinate columns to_ _columns_ _, one dimension per column, keeping the data points._
```C++
void QAccelPlot::DataPointStore::remapColumns (
    std::vector< Dimension > columns
) 
```




<hr>




### function renderCount {#function-rendercount}

_Returns the number of data points in the render data._ 
```C++
int QAccelPlot::DataPointStore::renderCount () const
```




<hr>




### function renderData {#function-renderdata}

_Returns the float render data, rebuilding it first when stale._ 
```C++
const Internal::SlidingBuffer < float > & QAccelPlot::DataPointStore::renderData () const
```



Each data point is its coordinates relative to `renderOrigin()`, then its attributes: narrowed to float, or as a high and a low float each when `splitsAttributes()`. 


        

<hr>




### function renderDroppedCount {#function-renderdroppedcount}

_Returns how many data points the render data lost at its front since it was last rebuilt._ 
```C++
qint64 QAccelPlot::DataPointStore::renderDroppedCount () noexcept const
```



Not 0 only while the store is filled to its capacity. 


        

<hr>




### function renderOrigin {#function-renderorigin}

_Returns the render origin of_ _dimension_ _, rebuilding the render data first when stale._
```C++
double QAccelPlot::DataPointStore::renderOrigin (
    Dimension dimension
) const
```



It is 0 for float data and logarithmic dimensions. 


        

<hr>




### function renderRevision {#function-renderrevision}

_Returns a number that changes whenever the render data changes._ 
```C++
std::uint64_t QAccelPlot::DataPointStore::renderRevision () noexcept const
```




<hr>




### function renderStride {#function-renderstride}

_Returns the floats per data point in the render data._ 
```C++
int QAccelPlot::DataPointStore::renderStride () noexcept const
```




<hr>




### function rendered {#function-rendered}

_Returns whether_ `renderedView()` _holds drawn data point__index_ _._
```C++
bool QAccelPlot::DataPointStore::rendered (
    int index
) const
```




<hr>




### function renderedCount {#function-renderedcount}

_Returns how many of the first_ _count_ _drawn data points_`renderedView()` _holds._
```C++
int QAccelPlot::DataPointStore::renderedCount (
    int count
) const
```




<hr>




### function renderedRanges {#function-renderedranges}

_Returns the ranges of data points [_ _first_ _,__last_ _) of_`renderedView()` _under the layout's range rule._
```C++
Ranges QAccelPlot::DataPointStore::renderedRanges (
    bool logScaleX,
    bool logScaleY,
    int first=0,
    int last=-1
) const
```



Like `ranges()`, but over the data points that are drawn, such as a running transition's frame, with _first_ and _last_ indexing `renderedView()`. 


        

<hr>




### function renderedView {#function-renderedview}

_Returns the data points the render data is built from:_ `drawnView()` _, without the invalid data points when_`skipInvalid()` _is set._
```C++
View QAccelPlot::DataPointStore::renderedView () const
```




<hr>




### function replace {#function-replace}

_Replaces the coordinates of data point_ _index_ _with_`columnCount()` _doubles; promotes float data first._
```C++
void QAccelPlot::DataPointStore::replace (
    int index,
    const double * coordinates
) 
```



Attributes and categories are kept. The render data is updated in place when nothing else it depends on has changed. 


        

<hr>




### function setAttributes {#function-setattributes}

_Replaces the attributes: empty, or_ `attributeCount` _doubles per data point._
```C++
void QAccelPlot::DataPointStore::setAttributes (
    std::vector< double > && attributes
) 
```



Non-empty _attributes_ promote float data points to double first, so they keep their precision. 


        

<hr>




### function setCapacity {#function-setcapacity}

_Limits the store to its newest_ _capacity_ _data points, or removes the limit when it is 0._
```C++
void QAccelPlot::DataPointStore::setCapacity (
    int capacity
) 
```



Older data points are dropped now, and whenever data points are set or appended. Only for data points without attributes and categories. 


        

<hr>




### function setCategories {#function-setcategories}

_Replaces the categories: empty, or one per data point._ 
```C++
void QAccelPlot::DataPointStore::setCategories (
    std::vector< int > && categories,
    std::vector< bool > && uncategorized={}
) 
```



_uncategorized_ is empty when every data point has its category, or holds one flag per data point, set for those without one. Replacing the data points drops the categories; an appended data point has no category. 


        

<hr>




### function setCategory {#function-setcategory}

_Sets the category of data point_ _index_ _to__category_ _; the others have none when there were no categories._
```C++
void QAccelPlot::DataPointStore::setCategory (
    int index,
    int category
) 
```




<hr>




### function setDimensionState {#function-setdimensionstate}

_Updates the scale and viewport of_ _dimension_ _._
```C++
void QAccelPlot::DataPointStore::setDimensionState (
    Dimension dimension,
    const DimensionState & state
) 
```



Marks the render data stale when the scale changes, or when the viewport moves too far from the render origin to keep float precision. 


        

<hr>




### function setDouble {#function-setdouble}

_Replaces the data points with_ _count_ _double data points moved from__coordinates_ _._
```C++
void QAccelPlot::DataPointStore::setDouble (
    std::vector< double > && coordinates,
    int count,
    std::vector< double > && attributes={}
) 
```



_attributes_ is empty, or holds `attributeCount` doubles per data point. The sizes must match. 


        

<hr>




### function setDrawn {#function-setdrawn}

_Draws_ _count_ _data points moved from__dataPoints_ _instead of the stored ones._
```C++
std::vector< double > QAccelPlot::DataPointStore::setDrawn (
    std::vector< double > && dataPoints,
    int count
) 
```



Used by a running transition for the frame it shows. _dataPoints_ holds `dataPointStride()` values per data point: `columnCount()` coordinates, followed by `attributeCount` attributes when the stored data points have attributes. The stored data points, their ranges, and `view()` are unchanged. Returns the previous drawn buffer, so a caller drawing frame after frame reuses its allocation. Replacing the stored data points with ones of another stride draws them again. 


        

<hr>




### function setFloat {#function-setfloat}

_Replaces the data points with_ _count_ _float data points moved from__coordinates_ _._
```C++
void QAccelPlot::DataPointStore::setFloat (
    std::vector< float > && coordinates,
    int count,
    std::vector< float > && attributes={}
) 
```



Without attributes the moved buffer becomes the render data as is. With attributes, it is interleaved with them once. 


        

<hr>




### function setLayout {#function-setlayout}

_Clears the store and switches to_ _layout_ _._
```C++
void QAccelPlot::DataPointStore::setLayout (
    Layout layout
) 
```




<hr>




### function setSkipInvalid {#function-setskipinvalid}

_Leaves invalid data points out of the render data and_ `renderedView()` _._
```C++
void QAccelPlot::DataPointStore::setSkipInvalid (
    bool skip
) 
```



A data point is invalid when any coordinate is invalid on the current scale. 


        

<hr>




### function skipInvalid {#function-skipinvalid}

_Returns whether invalid data points are left out of the render data._ 
```C++
bool QAccelPlot::DataPointStore::skipInvalid () noexcept const
```




<hr>




### function splitsAttributes {#function-splitsattributes}

_Returns whether the render data holds each attribute as a split-precision high and low float._ 
```C++
bool QAccelPlot::DataPointStore::splitsAttributes () noexcept const
```



True for double data points with attributes. 


        

<hr>




### function uncategorized {#function-uncategorized}

_Returns the flags of the data points without a category: empty, or one per data point._ 
```C++
const std::vector< bool > & QAccelPlot::DataPointStore::uncategorized () noexcept const
```




<hr>




### function value {#function-value}

_Returns coordinate_ _column_ _of stored data point__index_ _._
```C++
double QAccelPlot::DataPointStore::value (
    int index,
    int column
) noexcept const
```




<hr>




### function view {#function-view}

_Returns the stored data points._ 
```C++
View QAccelPlot::DataPointStore::view () noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/DataPointStore.hpp`

