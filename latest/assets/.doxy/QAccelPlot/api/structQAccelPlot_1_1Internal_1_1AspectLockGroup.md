








# Struct QAccelPlot::Internal::AspectLockGroup



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**AspectLockGroup**](structQAccelPlot_1_1Internal_1_1AspectLockGroup.md)



_An anchor axis and the perpendicular axes locked to it._ 

* `#include <AspectLock.hpp>`























## Public Attributes

| Type | Name |
| ---: | :--- |
|  [**Axis**](classQAccelPlot_1_1Axis.md) \* | [**anchor**](#variable-anchor)   = `{nullptr}`<br>_The axis the members are locked to._  |
|  QList&lt; [**Axis**](classQAccelPlot_1_1Axis.md) \* &gt; | [**members**](#variable-members)  <br>_The axes whose_ `aspectAxis` _is_`anchor` _._ |
















## Public Functions

| Type | Name |
| ---: | :--- |
|  QList&lt; [**Axis**](classQAccelPlot_1_1Axis.md) \* &gt; | [**axes**](#function-axes) () const<br>_Returns the members followed by the anchor._  |




























## Public Attributes Documentation





### variable anchor {#variable-anchor}

_The axis the members are locked to._ 
```C++
Axis* QAccelPlot::Internal::AspectLockGroup::anchor;
```




<hr>




### variable members {#variable-members}

_The axes whose_ `aspectAxis` _is_`anchor` _._
```C++
QList<Axis*> QAccelPlot::Internal::AspectLockGroup::members;
```




<hr>
## Public Functions Documentation





### function axes {#function-axes}

_Returns the members followed by the anchor._ 
```C++
QList< Axis * > QAccelPlot::Internal::AspectLockGroup::axes () const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/internal/AspectLock.hpp`

