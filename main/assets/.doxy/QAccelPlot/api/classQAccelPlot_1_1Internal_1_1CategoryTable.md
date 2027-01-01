








# Class QAccelPlot::Internal::CategoryTable



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**CategoryTable**](classQAccelPlot_1_1Internal_1_1CategoryTable.md)



_A snapshot of the categories of a series, looked up by value or name._ 

* `#include <CategoryTable.hpp>`

















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**Entry**](structQAccelPlot_1_1Internal_1_1CategoryTable_1_1Entry.md) <br>_One category: the value data points carry, an optional name, and optional colors._  |






















## Public Functions

| Type | Name |
| ---: | :--- |
|  QColor | [**borderColor**](#function-bordercolor) (int value) const<br>_Returns the border color of the category with_ _value_ _, or an invalid color when it has none._ |
|  QColor | [**color**](#function-color) (int value) const<br>_Returns the color of the category with_ _value_ _, or an invalid color when it has none._ |
|  std::optional&lt; int &gt; | [**dataPointCategory**](#function-datapointcategory) (const QVariant & value, const char \* seriesName, qsizetype index) const<br>_Returns the category in_ _value_ _, the_`category` _of the QML data point at__index_ _._ |
|  bool | [**empty**](#function-empty) () const<br>_Returns true when there are no categories._  |
|  const std::vector&lt; [**Entry**](structQAccelPlot_1_1Internal_1_1CategoryTable_1_1Entry.md) &gt; & | [**entries**](#function-entries) () const<br>_Returns the categories in list order._  |
|  QList&lt; [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) &gt; | [**legendEntries**](#function-legendentries) (const [**LegendEntry**](structQAccelPlot_1_1LegendEntry.md) & seriesEntry) const<br>_Returns one legend entry per category:_ _seriesEntry_ _with the category's name and color._ |
|  QString | [**name**](#function-name) (int value) const<br>_Returns the name of the category with_ _value_ _, or an empty string when it has none._ |
|  const QStringList & | [**problems**](#function-problems) () const<br>_Returns a description of each category the snapshot skipped or could not name._  |
|  bool | [**sameSlots**](#function-sameslots) (const [**CategoryTable**](classQAccelPlot_1_1Internal_1_1CategoryTable.md) & other) const<br>_Returns whether every category has the same slot in_ _other_ _._ |
|  int | [**slot**](#function-slot) (std::optional&lt; int &gt; category) const<br>_Returns the lookup slot of_ _category:_ _its position in the list plus one, or 0 when it is_`std::nullopt` _or not listed._ |
|  int | [**slotCount**](#function-slotcount) () const<br>_Returns the number of slots, slot 0 included._  |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**CategoryTable**](classQAccelPlot_1_1Internal_1_1CategoryTable.md) | [**fromCategories**](#function-fromcategories) (const QList&lt; [**Category**](classQAccelPlot_1_1Category.md) \* &gt; & categories) <br>_Takes a snapshot of_ _categories_ _, skipping null entries._ |


























## Public Functions Documentation





### function borderColor {#function-bordercolor}

_Returns the border color of the category with_ _value_ _, or an invalid color when it has none._
```C++
QColor QAccelPlot::Internal::CategoryTable::borderColor (
    int value
) const
```




<hr>




### function color {#function-color}

_Returns the color of the category with_ _value_ _, or an invalid color when it has none._
```C++
QColor QAccelPlot::Internal::CategoryTable::color (
    int value
) const
```




<hr>




### function dataPointCategory {#function-datapointcategory}

_Returns the category in_ _value_ _, the_`category` _of the QML data point at__index_ _._
```C++
std::optional< int > QAccelPlot::Internal::CategoryTable::dataPointCategory (
    const QVariant & value,
    const char * seriesName,
    qsizetype index
) const
```



A number must be a whole number; a string is a category name. Returns `std::nullopt` for a missing or null _value_, and for any other value, which logs a warning naming _seriesName_. 


        

<hr>




### function empty {#function-empty}

_Returns true when there are no categories._ 
```C++
bool QAccelPlot::Internal::CategoryTable::empty () const
```




<hr>




### function entries {#function-entries}

_Returns the categories in list order._ 
```C++
const std::vector< Entry > & QAccelPlot::Internal::CategoryTable::entries () const
```




<hr>




### function legendEntries {#function-legendentries}

_Returns one legend entry per category:_ _seriesEntry_ _with the category's name and color._
```C++
QList< LegendEntry > QAccelPlot::Internal::CategoryTable::legendEntries (
    const LegendEntry & seriesEntry
) const
```



A category without a name is labeled with its value; one without a color keeps the series color. 


        

<hr>




### function name {#function-name}

_Returns the name of the category with_ _value_ _, or an empty string when it has none._
```C++
QString QAccelPlot::Internal::CategoryTable::name (
    int value
) const
```




<hr>




### function problems {#function-problems}

_Returns a description of each category the snapshot skipped or could not name._ 
```C++
const QStringList & QAccelPlot::Internal::CategoryTable::problems () const
```




<hr>




### function sameSlots {#function-sameslots}

_Returns whether every category has the same slot in_ _other_ _._
```C++
bool QAccelPlot::Internal::CategoryTable::sameSlots (
    const CategoryTable & other
) const
```




<hr>




### function slot {#function-slot}

_Returns the lookup slot of_ _category:_ _its position in the list plus one, or 0 when it is_`std::nullopt` _or not listed._
```C++
int QAccelPlot::Internal::CategoryTable::slot (
    std::optional< int > category
) const
```



Renderers draw slot 0 in the series colors and look up the colors of every other slot. 


        

<hr>




### function slotCount {#function-slotcount}

_Returns the number of slots, slot 0 included._ 
```C++
int QAccelPlot::Internal::CategoryTable::slotCount () const
```




<hr>
## Public Static Functions Documentation





### function fromCategories {#function-fromcategories}

_Takes a snapshot of_ _categories_ _, skipping null entries._
```C++
static CategoryTable QAccelPlot::Internal::CategoryTable::fromCategories (
    const QList< Category * > & categories
) 
```



Skips a category whose value an earlier one has. A name shared by several categories refers to the first of them. `problems()` describes each later category. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/series/internal/CategoryTable.hpp`

