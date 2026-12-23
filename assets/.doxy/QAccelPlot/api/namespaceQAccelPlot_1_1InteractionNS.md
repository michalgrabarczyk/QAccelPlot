








# Namespace QAccelPlot::InteractionNS



[**Namespace List**](namespaces.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**InteractionNS**](namespaceQAccelPlot_1_1InteractionNS.md)



_Namespace exposing the mouse interaction flags to QML as_ `Interaction` _._




















## Public Types

| Type | Name |
| ---: | :--- |
| enum  | [**Interaction**](#enum-interaction)  <br>_Mouse gesture that changes a range: an axis's viewport range or a color bar's value range._  |
















































## Public Types Documentation





### enum Interaction {#enum-interaction}

_Mouse gesture that changes a range: an axis's viewport range or a color bar's value range._ 
```C++
enum QAccelPlot::InteractionNS::Interaction {
    None = 0x0,
    Pan = 0x1,
    Zoom = 0x2,
    Rescale = 0x4,
    All = Pan | Zoom | Rescale
};
```



Combine values with ``\| and `&` ~, for example `Interaction.All & ~Interaction.Rescale`. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/Interaction.hpp`

