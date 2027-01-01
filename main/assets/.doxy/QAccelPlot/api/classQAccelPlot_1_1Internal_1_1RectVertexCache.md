








# Class QAccelPlot::Internal::RectVertexCache



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**RectVertexCache**](classQAccelPlot_1_1Internal_1_1RectVertexCache.md)



_Vertices of a series that draws each rectangle as a quad positioned from a data texture._ [More...](#detailed-description)

* `#include <RectVertexCache.hpp>`



















## Public Types

| Type | Name |
| ---: | :--- |
| typedef std::function&lt; int(int index)&gt; | [**SlotFunction**](#typedef-slotfunction)  <br>_Returns the category slot of rectangle_ _index_ _, see_`CategoryTable::slot()` _._ |






## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  int | [**kBytesPerRect**](#variable-kbytesperrect)   = `{72}`<br>_Size of the vertices of one rectangle in bytes._  |
|  int | [**kVerticesPerRect**](#variable-kverticesperrect)   = `{6}`<br>_Number of vertices per rectangle._  |














## Public Functions

| Type | Name |
| ---: | :--- |
|  void | [**copyTo**](#function-copyto) (QSGGeometry & geometry) const<br>_Reallocates_ _geometry_ _to_`vertexCount` _vertices and copies the vertices into it._ |
|  void | [**invalidate**](#function-invalidate) () noexcept<br>_Marks the vertices stale, keeping their allocation for the next rebuild._  |
|  void | [**rebuild**](#function-rebuild) (int rectCount, const [**SlotFunction**](classQAccelPlot_1_1Internal_1_1RectVertexCache.md#typedef-slotfunction) & slotAt) <br>_Rebuilds the vertices of_ _rectCount_ _rectangles, keeping the allocation when it fits._ |
|  bool | [**valid**](#function-valid) () noexcept const<br>_Returns whether the vertices were rebuilt since the last_ `invalidate()` _._ |
|  int | [**vertexCount**](#function-vertexcount) () noexcept const<br>_Returns the number of cached vertices._  |




























## Detailed Description


Each rectangle has 6 vertices (two triangles) in the `RectMaterial::attributeSet()` layout: rectangle index, quad corner (0–5), and category slot. The vertices hold no coordinates or colors, so only a change of the rectangle count or of a rectangle's slot requires a rebuild. 


    
## Public Types Documentation





### typedef SlotFunction {#typedef-slotfunction}

_Returns the category slot of rectangle_ _index_ _, see_`CategoryTable::slot()` _._
```C++
using QAccelPlot::Internal::RectVertexCache::SlotFunction =  std::function<int(int index)>;
```




<hr>
## Public Static Attributes Documentation





### variable kBytesPerRect {#variable-kbytesperrect}

_Size of the vertices of one rectangle in bytes._ 
```C++
int QAccelPlot::Internal::RectVertexCache::kBytesPerRect;
```




<hr>




### variable kVerticesPerRect {#variable-kverticesperrect}

_Number of vertices per rectangle._ 
```C++
int QAccelPlot::Internal::RectVertexCache::kVerticesPerRect;
```




<hr>
## Public Functions Documentation





### function copyTo {#function-copyto}

_Reallocates_ _geometry_ _to_`vertexCount` _vertices and copies the vertices into it._
```C++
void QAccelPlot::Internal::RectVertexCache::copyTo (
    QSGGeometry & geometry
) const
```



_geometry_ must use the `RectMaterial::attributeSet()` layout. 


        

<hr>




### function invalidate {#function-invalidate}

_Marks the vertices stale, keeping their allocation for the next rebuild._ 
```C++
void QAccelPlot::Internal::RectVertexCache::invalidate () noexcept
```




<hr>




### function rebuild {#function-rebuild}

_Rebuilds the vertices of_ _rectCount_ _rectangles, keeping the allocation when it fits._
```C++
void QAccelPlot::Internal::RectVertexCache::rebuild (
    int rectCount,
    const SlotFunction & slotAt
) 
```



[**Category**](classQAccelPlot_1_1Category.md) slots come from _slotAt_, or are 0 (the series colors) when it is empty. 


        

<hr>




### function valid {#function-valid}

_Returns whether the vertices were rebuilt since the last_ `invalidate()` _._
```C++
bool QAccelPlot::Internal::RectVertexCache::valid () noexcept const
```




<hr>




### function vertexCount {#function-vertexcount}

_Returns the number of cached vertices._ 
```C++
int QAccelPlot::Internal::RectVertexCache::vertexCount () noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/RectVertexCache.hpp`

