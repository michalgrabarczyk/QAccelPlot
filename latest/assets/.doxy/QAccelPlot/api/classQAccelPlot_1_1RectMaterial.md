








# Class QAccelPlot::RectMaterial



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**RectMaterial**](classQAccelPlot_1_1RectMaterial.md)



_QSGMaterial for rectangle series rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with a rect-count uniform._

* `#include <RectMaterial.hpp>`



Inherits the following classes: [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)


Inherited by the following classes: [QAccelPlot::BarMaterial](classQAccelPlot_1_1BarMaterial.md)


## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1RectMaterial["QAccelPlot::RectMaterial"]

  classQAccelPlot_1_1DataTextureMaterial["QAccelPlot::DataTextureMaterial"]
  classQAccelPlot_1_1DataTextureMaterial --> classQAccelPlot_1_1RectMaterial
  click classQAccelPlot_1_1DataTextureMaterial "../classQAccelPlot_1_1DataTextureMaterial/" "Open QAccelPlot::DataTextureMaterial"

  external_base_classQAccelPlot_1_1DataTextureMaterial_1["QSGMaterial"]
  external_base_classQAccelPlot_1_1DataTextureMaterial_1 --> classQAccelPlot_1_1DataTextureMaterial

  classQAccelPlot_1_1BarMaterial["QAccelPlot::BarMaterial"]
  classQAccelPlot_1_1RectMaterial --> classQAccelPlot_1_1BarMaterial
  click classQAccelPlot_1_1BarMaterial "../classQAccelPlot_1_1BarMaterial/" "Open QAccelPlot::BarMaterial"

```




















## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**antialiasing**](#variable-antialiasing)   = `{0.0f}`<br>_1.0 to smooth the rectangle and outline edges._  |
|  QColor | [**borderColor**](#variable-bordercolor)   = `{Qt::black}`<br>_Outline color._  |
|  float | [**borderWidth**](#variable-borderwidth)   = `{0.0f}`<br>_Outline width in pixels, drawn inside each rectangle._  |
|  [**Internal::CategoryColorTexture**](classQAccelPlot_1_1Internal_1_1CategoryColorTexture.md) | [**categoryColors**](#variable-categorycolors)  <br>_Fill and border color of each category slot, sampled at binding 2 (binding 3 in_ `BarMaterial` _)._ |
|  QColor | [**hoverColor**](#variable-hovercolor)   = `{Qt::transparent}`<br>_Fill color of the highlighted rectangle._  |
|  float | [**hoveredIndex**](#variable-hoveredindex)   = `{-1.0f}`<br>_Index of the highlighted rectangle, or -1 for none._  |
|  QVector2D | [**minimumSize**](#variable-minimumsize)   = `{0.0f, 0.0f}`<br>_Minimum drawn rectangle width and height in pixels._  |
|  float | [**rectCount**](#variable-rectcount)   = `{0.0f}`<br>_Number of rectangles in the data texture (used to index the sampler)._  |


## Public Attributes inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
|  QColor | [**color**](classQAccelPlot_1_1DataTextureMaterial.md#variable-color)   = `{Qt::blue}`<br>_Line/fill color uniform._  |
|  std::shared\_ptr&lt; [**DataTexture**](classQAccelPlot_1_1DataTexture.md) &gt; | [**dataTexture**](classQAccelPlot_1_1DataTextureMaterial.md#variable-datatexture)  <br>_Data texture sampled by the shader. Materials drawing the same samples may share one._  |
|  QVector2D | [**domainMax**](classQAccelPlot_1_1DataTextureMaterial.md#variable-domainmax)   = `{1.0f, 1.0f}`<br>_Maximum data-space coordinate._  |
|  QVector2D | [**domainMin**](classQAccelPlot_1_1DataTextureMaterial.md#variable-domainmin)   = `{0.0f, 0.0f}`<br>_Minimum data-space coordinate._  |
|  [**Internal::GlowStyle**](structQAccelPlot_1_1Internal_1_1GlowStyle.md) | [**glow**](classQAccelPlot_1_1DataTextureMaterial.md#variable-glow)  <br>_Halo of a_ `Glow` _effect; none by default. Shaders without a halo ignore it._ |
|  [**Internal::ItemFade**](structQAccelPlot_1_1Internal_1_1ItemFade.md) | [**itemFade**](classQAccelPlot_1_1DataTextureMaterial.md#variable-itemfade)  <br>_Items a running transition fades; inactive by default. Shaders without item opacity ignore it._  |
|  [**Internal::ItemTrail**](structQAccelPlot_1_1Internal_1_1ItemTrail.md) | [**itemTrail**](classQAccelPlot_1_1DataTextureMaterial.md#variable-itemtrail)  <br>_Oldest items a_ `FadeTrail` _fades; none by default. Shaders without item opacity ignore it._ |
|  float | [**logScaleX**](classQAccelPlot_1_1DataTextureMaterial.md#variable-logscalex)   = `{0.0f}`<br>_1.0 when the X axis uses log scale (float for std140 UBO compatibility)._  |
|  float | [**logScaleY**](classQAccelPlot_1_1DataTextureMaterial.md#variable-logscaley)   = `{0.0f}`<br>_1.0 when the Y axis uses log scale (float for std140 UBO compatibility)._  |
|  float | [**useVertexColor**](classQAccelPlot_1_1DataTextureMaterial.md#variable-usevertexcolor)   = `{0.0f}`<br>_1.0 when per-vertex color overrides_ `color` _(float for std140 UBO compatibility)._ |
|  QVector2D | [**viewportSize**](classQAccelPlot_1_1DataTextureMaterial.md#variable-viewportsize)   = `{800.0f, 600.0f}`<br>_Viewport size in pixels._  |






























## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**RectMaterial**](#function-rectmaterial) () <br>_Constructs a_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with default uniform values._ |
|  QSGMaterialShader \* | [**createShader**](#function-createshader) (QSGRendererInterface::RenderMode) override const<br>_Creates and returns the rectangle shader program._  |
|  QSGMaterialType \* | [**type**](#function-type) () override const<br>_Returns the unique material type identifier for this class._  |


## Public Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
|   | [**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) () <br>_Constructs an empty_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _._ |
|  int | [**compare**](classQAccelPlot_1_1DataTextureMaterial.md#function-compare) (const QSGMaterial \* other) override const<br>_Compares shared uniform fields; delegates type-specific fields to_ `compareExtra()` _._ |
|  QSGTexture \* | [**sampledTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-sampledtexture) () const<br>_Returns the texture the shader samples, or_ `nullptr` _before_`dataTexture` _holds an upload._ |
|  void | [**uploadTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-uploadtexture) (QQuickWindow \* window, const float \* data, int floatCount, const [**Internal::DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md) & stream={}) <br>_Uploads_ _floatCount_ _raw floats from__data_ _into_`dataTexture` _, creating it when it is_`nullptr` _._ |
|   | [**~DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) () override<br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  const QSGGeometry::AttributeSet & | [**attributeSet**](#function-attributeset) () <br>_Returns the vertex attribute set:_ `{float` _id, float corner, float categorySlot} (12 bytes)._ |


## Public Static Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
|  void | [**commitTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-committexture) (QSGMaterialShader::RenderState & state, int binding, QSGTexture \*\* texture, const [**DataTexture**](classQAccelPlot_1_1DataTexture.md) \* data) <br>_Commits the texture of_ _data_ _to sampler__binding_ _(call from_`updateSampledImage` _). Does nothing before an upload._ |
|  const QSGGeometry::AttributeSet & | [**vertexIndexAttributeSet**](classQAccelPlot_1_1DataTextureMaterial.md#function-vertexindexattributeset) () <br>_Returns the attribute set of marker quads: one ignored_ `uchar4` _placeholder (4 bytes)._ |
|  bool | [**writeCommonUniforms**](classQAccelPlot_1_1DataTextureMaterial.md#function-writecommonuniforms) (char \* buf, int bufSize, const QMatrix4x4 & matrix, const [**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) \* mat) <br>_Writes the shared UBO prefix (transform + color + domain + flags) into_ _buf_ _._ |










































## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](#function-compareextra) (const QSGMaterial \* other) override const<br>_Compares the rectangle-specific uniforms after the base-class comparison succeeds._  |


## Protected Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra) (const QSGMaterial \* other) const<br>_Subclass hook for_ `compare()` _— called after the shared fields compare equal._ |






## Public Attributes Documentation





### variable antialiasing {#variable-antialiasing}

_1.0 to smooth the rectangle and outline edges._ 
```C++
float QAccelPlot::RectMaterial::antialiasing;
```




<hr>




### variable borderColor {#variable-bordercolor}

_Outline color._ 
```C++
QColor QAccelPlot::RectMaterial::borderColor;
```




<hr>




### variable borderWidth {#variable-borderwidth}

_Outline width in pixels, drawn inside each rectangle._ 
```C++
float QAccelPlot::RectMaterial::borderWidth;
```




<hr>




### variable categoryColors {#variable-categorycolors}

_Fill and border color of each category slot, sampled at binding 2 (binding 3 in_ `BarMaterial` _)._
```C++
Internal::CategoryColorTexture QAccelPlot::RectMaterial::categoryColors;
```




<hr>




### variable hoverColor {#variable-hovercolor}

_Fill color of the highlighted rectangle._ 
```C++
QColor QAccelPlot::RectMaterial::hoverColor;
```




<hr>




### variable hoveredIndex {#variable-hoveredindex}

_Index of the highlighted rectangle, or -1 for none._ 
```C++
float QAccelPlot::RectMaterial::hoveredIndex;
```




<hr>




### variable minimumSize {#variable-minimumsize}

_Minimum drawn rectangle width and height in pixels._ 
```C++
QVector2D QAccelPlot::RectMaterial::minimumSize;
```




<hr>




### variable rectCount {#variable-rectcount}

_Number of rectangles in the data texture (used to index the sampler)._ 
```C++
float QAccelPlot::RectMaterial::rectCount;
```




<hr>
## Public Functions Documentation





### function RectMaterial {#function-rectmaterial}

_Constructs a_ [_**RectMaterial**_](classQAccelPlot_1_1RectMaterial.md) _with default uniform values._
```C++
QAccelPlot::RectMaterial::RectMaterial () 
```




<hr>




### function createShader {#function-createshader}

_Creates and returns the rectangle shader program._ 
```C++
QSGMaterialShader * QAccelPlot::RectMaterial::createShader (
    QSGRendererInterface::RenderMode
) override const
```




<hr>




### function type {#function-type}

_Returns the unique material type identifier for this class._ 
```C++
QSGMaterialType * QAccelPlot::RectMaterial::type () override const
```




<hr>
## Public Static Functions Documentation





### function attributeSet {#function-attributeset}

_Returns the vertex attribute set:_ `{float` _id, float corner, float categorySlot} (12 bytes)._
```C++
static const QSGGeometry::AttributeSet & QAccelPlot::RectMaterial::attributeSet () 
```



Where `useVertexColor` is set, a rectangle with a nonzero category slot takes its colors from `categoryColors`; otherwise `color` and `borderColor` apply. 


        

<hr>
## Protected Functions Documentation





### function compareExtra {#function-compareextra}

_Compares the rectangle-specific uniforms after the base-class comparison succeeds._ 
```C++
virtual int QAccelPlot::RectMaterial::compareExtra (
    const QSGMaterial * other
) override const
```



Implements [*QAccelPlot::DataTextureMaterial::compareExtra*](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/RectMaterial.hpp`

