








# Class QAccelPlot::Internal::HeatmapCells



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**HeatmapCells**](classQAccelPlot_1_1Internal_1_1HeatmapCells.md)



_The cells of a heatmap grid, to which rows or columns can be appended._ [More...](#detailed-description)

* `#include <HeatmapCells.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|  int | [**append**](#function-append) (const std::vector&lt; T &gt; & values, int count, Qt::Orientation direction, int capacity) <br>_Appends_ _count_ _rows or columns of__values_ _along__direction_ _and keeps the newest__capacity_ _, or all when it is 0._ |
|  void | [**assign**](#function-assign-12) (std::vector&lt; float &gt; && values, int columns) <br>_Replaces the values with_ _values_ _, row by row,__columns_ _per row._ |
|  void | [**assign**](#function-assign-22) (std::vector&lt; double &gt; && values, int columns) <br>_Replaces the values with_ _values_ _, row by row,__columns_ _per row._ |
|  double | [**at**](#function-at) (int row, int column) noexcept const<br>_Returns the value of the cell at_ _row_ _and__column_ _, which must lie in the grid._ |
|  int | [**columns**](#function-columns) () noexcept const<br>_Returns the number of cells per row._  |
|  int | [**count**](#function-count) () noexcept const<br>_Returns the number of cells._  |
|  int | [**countAlong**](#function-countalong) (Qt::Orientation direction) noexcept const<br>_Returns the number of rows or columns along_ _direction_ _, 0 for a grid without cells._ |
|  void | [**dropOldest**](#function-dropoldest) (int count, Qt::Orientation direction) <br>_Removes the_ _count_ _oldest rows or columns along__direction_ _._ |
|  qint64 | [**firstStrip**](#function-firststrip) () noexcept const<br>_Returns the number of the oldest strip kept._  |
|  Qt::Orientation | [**order**](#function-order) () noexcept const<br>_Returns_ `Qt::Vertical` _while the strips are rows and_`Qt::Horizontal` _while they are columns._ |
|  std::uint64\_t | [**revision**](#function-revision) () noexcept const<br>_Returns a revision that changes unless strips were only appended and dropped to make room for them._  |
|  int | [**rows**](#function-rows) () noexcept const<br>_Returns the number of complete rows._  |
|  void | [**setColumns**](#function-setcolumns) (int columns) <br>_Keeps the values in their order row by row and splits them into rows of_ _columns_ _._ |
|  int | [**stripCount**](#function-stripcount) () noexcept const<br>_Returns the number of strips._  |
|  int | [**stripSize**](#function-stripsize) () noexcept const<br>_Returns the number of cells per strip._  |
|  const [**CellValues**](classQAccelPlot_1_1Internal_1_1CellValues.md) & | [**values**](#function-values) () noexcept const<br>_Returns the values, strip by strip._  |




























## Detailed Description


The values are stored contiguously, one strip after another. A strip is a row, or a column once columns were appended, so an appended strip always comes last. A scroll direction is given as `Qt::Vertical` for appended rows and `Qt::Horizontal` for appended columns.


Strips are numbered from the first one ever stored, so a strip keeps its number while the oldest ones are dropped. 


    
## Public Functions Documentation





### function append {#function-append}

_Appends_ _count_ _rows or columns of__values_ _along__direction_ _and keeps the newest__capacity_ _, or all when it is 0._
```C++
template<typename T>
int QAccelPlot::Internal::HeatmapCells::append (
    const std::vector< T > & values,
    int count,
    Qt::Orientation direction,
    int capacity
) 
```



The number of values must be a multiple of _count_, and match the other dimension of the grid unless the grid is empty. An empty grid takes the precision of _values_; stored doubles stay doubles. Returns how many of the previous rows or columns were dropped. 


        

<hr>




### function assign {#function-assign-12}

_Replaces the values with_ _values_ _, row by row,__columns_ _per row._
```C++
void QAccelPlot::Internal::HeatmapCells::assign (
    std::vector< float > && values,
    int columns
) 
```



Values of an incomplete last row are kept, but are in no cell. 


        

<hr>




### function assign {#function-assign-22}

_Replaces the values with_ _values_ _, row by row,__columns_ _per row._
```C++
void QAccelPlot::Internal::HeatmapCells::assign (
    std::vector< double > && values,
    int columns
) 
```




<hr>




### function at {#function-at}

_Returns the value of the cell at_ _row_ _and__column_ _, which must lie in the grid._
```C++
double QAccelPlot::Internal::HeatmapCells::at (
    int row,
    int column
) noexcept const
```




<hr>




### function columns {#function-columns}

_Returns the number of cells per row._ 
```C++
int QAccelPlot::Internal::HeatmapCells::columns () noexcept const
```




<hr>




### function count {#function-count}

_Returns the number of cells._ 
```C++
int QAccelPlot::Internal::HeatmapCells::count () noexcept const
```




<hr>




### function countAlong {#function-countalong}

_Returns the number of rows or columns along_ _direction_ _, 0 for a grid without cells._
```C++
int QAccelPlot::Internal::HeatmapCells::countAlong (
    Qt::Orientation direction
) noexcept const
```




<hr>




### function dropOldest {#function-dropoldest}

_Removes the_ _count_ _oldest rows or columns along__direction_ _._
```C++
void QAccelPlot::Internal::HeatmapCells::dropOldest (
    int count,
    Qt::Orientation direction
) 
```




<hr>




### function firstStrip {#function-firststrip}

_Returns the number of the oldest strip kept._ 
```C++
qint64 QAccelPlot::Internal::HeatmapCells::firstStrip () noexcept const
```




<hr>




### function order {#function-order}

_Returns_ `Qt::Vertical` _while the strips are rows and_`Qt::Horizontal` _while they are columns._
```C++
Qt::Orientation QAccelPlot::Internal::HeatmapCells::order () noexcept const
```




<hr>




### function revision {#function-revision}

_Returns a revision that changes unless strips were only appended and dropped to make room for them._ 
```C++
std::uint64_t QAccelPlot::Internal::HeatmapCells::revision () noexcept const
```




<hr>




### function rows {#function-rows}

_Returns the number of complete rows._ 
```C++
int QAccelPlot::Internal::HeatmapCells::rows () noexcept const
```




<hr>




### function setColumns {#function-setcolumns}

_Keeps the values in their order row by row and splits them into rows of_ _columns_ _._
```C++
void QAccelPlot::Internal::HeatmapCells::setColumns (
    int columns
) 
```




<hr>




### function stripCount {#function-stripcount}

_Returns the number of strips._ 
```C++
int QAccelPlot::Internal::HeatmapCells::stripCount () noexcept const
```




<hr>




### function stripSize {#function-stripsize}

_Returns the number of cells per strip._ 
```C++
int QAccelPlot::Internal::HeatmapCells::stripSize () noexcept const
```




<hr>




### function values {#function-values}

_Returns the values, strip by strip._ 
```C++
const CellValues & QAccelPlot::Internal::HeatmapCells::values () noexcept const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/HeatmapCells.hpp`

