








# Class QAccelPlot::Internal::LabelDelegateItem



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**LabelDelegateItem**](classQAccelPlot_1_1Internal_1_1LabelDelegateItem.md)



_The instance of a_ `label.delegate` _, owned by the item whose label it replaces._

* `#include <LabelDelegateItem.hpp>`







































## Public Functions

| Type | Name |
| ---: | :--- |
|  QQuickItem \* | [**item**](#function-item) () const<br>_Returns the current instance, or_ `nullptr` _when there is none._ |
|  void | [**recreate**](#function-recreate) (QQmlComponent \* delegate, QQuickItem \* owner, const char \* ownerType) <br>_Replaces the instance with one created from_ _delegate_ _as a child item of__owner_ _._ |




























## Public Functions Documentation





### function item {#function-item}

_Returns the current instance, or_ `nullptr` _when there is none._
```C++
QQuickItem * QAccelPlot::Internal::LabelDelegateItem::item () const
```




<hr>




### function recreate {#function-recreate}

_Replaces the instance with one created from_ _delegate_ _as a child item of__owner_ _._
```C++
void QAccelPlot::Internal::LabelDelegateItem::recreate (
    QQmlComponent * delegate,
    QQuickItem * owner,
    const char * ownerType
) 
```



The previous instance is hidden and deleted later. `parent` is passed to the new instance as an initial property, so its anchors and bindings see _owner_ on first evaluation. A `nullptr` _delegate_ leaves no instance. Warns, naming _ownerType_, and leaves no instance when there is no QML context or _delegate_ doesn't create an Item. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/axis/internal/LabelDelegateItem.hpp`

