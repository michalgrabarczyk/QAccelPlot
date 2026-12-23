








# Struct QAccelPlot::Internal::DataTextureStream



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md)



_How a data texture takes data that grows at its end and loses its oldest items._ [More...](#detailed-description)

* `#include <DataTextureStream.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  int | [**firstChanged**](#variable-firstchanged)   = `{0}`<br>_First item changed since the last upload; the items before it are skipped when possible._  |
|  int | [**reserved**](#variable-reserved)   = `{0}`<br>_Number of items to make room for when more than there are._  |
|  int | [**ringStart**](#variable-ringstart)   = `{0}`<br>_Place in the texture of the first item; the items form a ring._  |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  [**DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md) | [**inFloats**](#function-infloats) (const int floatsPerItem) const<br>_Returns the stream counted in floats, for items of_ _floatsPerItem_ _floats._ |




























## Detailed Description


Counted in items, such as data points, or in floats. The defaults upload all data. 


    
## Public Attributes Documentation





### variable firstChanged {#variable-firstchanged}

_First item changed since the last upload; the items before it are skipped when possible._ 
```C++
int QAccelPlot::Internal::DataTextureStream::firstChanged;
```




<hr>




### variable reserved {#variable-reserved}

_Number of items to make room for when more than there are._ 
```C++
int QAccelPlot::Internal::DataTextureStream::reserved;
```




<hr>




### variable ringStart {#variable-ringstart}

_Place in the texture of the first item; the items form a ring._ 
```C++
int QAccelPlot::Internal::DataTextureStream::ringStart;
```




<hr>
## Public Functions Documentation





### function inFloats {#function-infloats}

_Returns the stream counted in floats, for items of_ _floatsPerItem_ _floats._
```C++
inline DataTextureStream QAccelPlot::Internal::DataTextureStream::inFloats (
    const int floatsPerItem
) const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/DataTextureStream.hpp`

