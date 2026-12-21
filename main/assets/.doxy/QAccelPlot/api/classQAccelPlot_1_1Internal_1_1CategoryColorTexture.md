








# Class QAccelPlot::Internal::CategoryColorTexture



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**CategoryColorTexture**](classQAccelPlot_1_1Internal_1_1CategoryColorTexture.md)



_Lookup texture of the fill and border color of each category slot, see_ `CategoryTable::slot()` _._[More...](#detailed-description)

* `#include <CategoryColorTexture.hpp>`

















## Classes

| Type | Name |
| ---: | :--- |
| struct | [**SlotColors**](structQAccelPlot_1_1Internal_1_1CategoryColorTexture_1_1SlotColors.md) <br>_Fill and border color of one slot._  |






















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**CategoryColorTexture**](#function-categorycolortexture-12) () = default<br> |
|   | [**CategoryColorTexture**](#function-categorycolortexture-22) (const CategoryColorTexture &) = delete<br> |
|  void | [**commit**](#function-commit) (QSGMaterialShader::RenderState & state, QSGTexture \*\* texture) <br>_Commits the texture for the sampler being updated._  |
|  qint64 | [**comparisonKey**](#function-comparisonkey) () const<br>_Returns the scene-graph comparison key for the uploaded texture, or zero when no texture exists._  |
|  CategoryColorTexture & | [**operator=**](#function-operator) (const CategoryColorTexture &) = delete<br> |
|  void | [**upload**](#function-upload) (QQuickWindow \* window, const std::vector&lt; [**SlotColors**](structQAccelPlot_1_1Internal_1_1CategoryColorTexture_1_1SlotColors.md) &gt; & slotColors) <br>_Replaces the texture when_ _slotColors_ _, the colors of slots 0 onward, changed._ |
|   | [**~CategoryColorTexture**](#function-categorycolortexture) () <br> |




























## Detailed Description


Slot `s` holds its fill color in texel `2s` and its border color in texel `2s+1`, in rows as wide as the GPU allows; rect\_geometry.glsl reads it. Changing the colors replaces only this texture, never the vertices that carry the slots. 


    
## Public Functions Documentation





### function CategoryColorTexture {#function-categorycolortexture-12}

```C++
QAccelPlot::Internal::CategoryColorTexture::CategoryColorTexture () = default
```




<hr>




### function CategoryColorTexture {#function-categorycolortexture-22}

```C++
QAccelPlot::Internal::CategoryColorTexture::CategoryColorTexture (
    const CategoryColorTexture &
) = delete
```




<hr>




### function commit {#function-commit}

_Commits the texture for the sampler being updated._ 
```C++
void QAccelPlot::Internal::CategoryColorTexture::commit (
    QSGMaterialShader::RenderState & state,
    QSGTexture ** texture
) 
```




<hr>




### function comparisonKey {#function-comparisonkey}

_Returns the scene-graph comparison key for the uploaded texture, or zero when no texture exists._ 
```C++
qint64 QAccelPlot::Internal::CategoryColorTexture::comparisonKey () const
```




<hr>




### function operator= {#function-operator}

```C++
CategoryColorTexture & QAccelPlot::Internal::CategoryColorTexture::operator= (
    const CategoryColorTexture &
) = delete
```




<hr>




### function upload {#function-upload}

_Replaces the texture when_ _slotColors_ _, the colors of slots 0 onward, changed._
```C++
void QAccelPlot::Internal::CategoryColorTexture::upload (
    QQuickWindow * window,
    const std::vector< SlotColors > & slotColors
) 
```



An empty _slotColors_ uploads slot 0 alone in white, which keeps the sampler valid. Slots beyond the GPU texture limit are dropped; the shader draws them in the series colors. 


        

<hr>




### function ~CategoryColorTexture {#function-categorycolortexture}

```C++
QAccelPlot::Internal::CategoryColorTexture::~CategoryColorTexture () 
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/CategoryColorTexture.hpp`

