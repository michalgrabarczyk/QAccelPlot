








# Class QAccelPlot::GradientLineMaterial



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**GradientLineMaterial**](classQAccelPlot_1_1GradientLineMaterial.md)



_Line material variant that samples a one-dimensional gradient texture._ 

* `#include <GradientLineMaterial.hpp>`



Inherits the following classes: [QAccelPlot::LineMaterial](classQAccelPlot_1_1LineMaterial.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1GradientLineMaterial["QAccelPlot::GradientLineMaterial"]

  classQAccelPlot_1_1LineMaterial["QAccelPlot::LineMaterial"]
  classQAccelPlot_1_1LineMaterial --> classQAccelPlot_1_1GradientLineMaterial
  click classQAccelPlot_1_1LineMaterial "../classQAccelPlot_1_1LineMaterial/" "Open QAccelPlot::LineMaterial"

  classQAccelPlot_1_1DataTextureMaterial["QAccelPlot::DataTextureMaterial"]
  classQAccelPlot_1_1DataTextureMaterial --> classQAccelPlot_1_1LineMaterial
  click classQAccelPlot_1_1DataTextureMaterial "../classQAccelPlot_1_1DataTextureMaterial/" "Open QAccelPlot::DataTextureMaterial"

  external_base_classQAccelPlot_1_1DataTextureMaterial_1["QSGMaterial"]
  external_base_classQAccelPlot_1_1DataTextureMaterial_1 --> classQAccelPlot_1_1DataTextureMaterial

```
























## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**gradientDirection**](#variable-gradientdirection)   = `{0.0f}`<br> |
|  [**GradientTexture**](classQAccelPlot_1_1GradientTexture.md) | [**gradientTexture**](#variable-gradienttexture)  <br> |
|  float | [**gradientValueMax**](#variable-gradientvaluemax)   = `{1.0f}`<br> |
|  float | [**gradientValueMin**](#variable-gradientvaluemin)   = `{0.0f}`<br> |


## Public Attributes inherited from QAccelPlot::LineMaterial

See [QAccelPlot::LineMaterial](classQAccelPlot_1_1LineMaterial.md)

| Type | Name |
| ---: | :--- |
|  float | [**antialiasingEnabled**](classQAccelPlot_1_1LineMaterial.md#variable-antialiasingenabled)   = `{1.0f}`<br>_1.0 when GPU anti-aliasing is active._  |
|  float | [**antialiasingFeather**](classQAccelPlot_1_1LineMaterial.md#variable-antialiasingfeather)   = `{1.0f}`<br>_Anti-aliasing feather width in pixels._  |
|  float | [**dashOffset**](classQAccelPlot_1_1LineMaterial.md#variable-dashoffset)   = `{0.0f}`<br>_Phase offset into the dash pattern._  |
|  float | [**dashPattern**](classQAccelPlot_1_1LineMaterial.md#variable-dashpattern)   = `{}`<br>_Alternating dash/gap lengths (up to 8 entries)._  |
|  int | [**dashPatternSize**](classQAccelPlot_1_1LineMaterial.md#variable-dashpatternsize)   = `{0}`<br>_Number of valid entries in_ `dashPattern` _._ |
|  float | [**dashPeriod**](classQAccelPlot_1_1LineMaterial.md#variable-dashperiod)   = `{0.0f}`<br>_Length of one dash cycle in pixels, covering_ `dashPattern` _twice when it is odd-length._ |
|  float | [**lineWidth**](classQAccelPlot_1_1LineMaterial.md#variable-linewidth)   = `{1.0f}`<br>_Rendered line width in pixels._  |
|  float | [**pointCount**](classQAccelPlot_1_1LineMaterial.md#variable-pointcount)   = `{0.0f}`<br>_Number of data points (used to index the data texture)._  |
|  float | [**ringStart**](classQAccelPlot_1_1LineMaterial.md#variable-ringstart)   = `{0.0f}`<br>_Data texture record of the first data point (std140 offset 184 in the UBO)._  |
|  float | [**stepMode**](classQAccelPlot_1_1LineMaterial.md#variable-stepmode)   = `{0.0f}`<br>`StepMode` _of the line, as a float (std140 offset 180 in the UBO)._ |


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
|   | [**GradientLineMaterial**](#function-gradientlinematerial) (bool dashed=false) <br>_Constructs a gradient line material, for dashed vertices when_ _dashed_ _._ |
|  QSGMaterialShader \* | [**createShader**](#function-createshader) (QSGRendererInterface::RenderMode) override const<br> |
|  QSGMaterialType \* | [**type**](#function-type) () override const<br> |


## Public Functions inherited from QAccelPlot::LineMaterial

See [QAccelPlot::LineMaterial](classQAccelPlot_1_1LineMaterial.md)

| Type | Name |
| ---: | :--- |
|   | [**LineMaterial**](classQAccelPlot_1_1LineMaterial.md#function-linematerial) (bool dashed=false) <br>_Constructs a_ [_**LineMaterial**_](classQAccelPlot_1_1LineMaterial.md) _with default uniform values, for dashed vertices (_`DashedLineVertex` _) when__dashed_ _._ |
|  QSGMaterialShader \* | [**createShader**](classQAccelPlot_1_1LineMaterial.md#function-createshader) (QSGRendererInterface::RenderMode) override const<br>_Creates and returns the line shader program._  |
|  bool | [**dashed**](classQAccelPlot_1_1LineMaterial.md#function-dashed) () const<br>_Returns whether the material draws dashed vertices, which carry arc lengths._  |
|  QSGMaterialType \* | [**type**](classQAccelPlot_1_1LineMaterial.md#function-type) () override const<br>_Returns the unique material type identifier for this subclass and vertex layout._  |


## Public Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
|   | [**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) () <br>_Constructs an empty_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _._ |
|  int | [**compare**](classQAccelPlot_1_1DataTextureMaterial.md#function-compare) (const QSGMaterial \* other) override const<br>_Compares shared uniform fields; delegates type-specific fields to_ `compareExtra()` _._ |
|  QSGTexture \* | [**sampledTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-sampledtexture) () const<br>_Returns the texture the shader samples, or_ `nullptr` _before_`dataTexture` _holds an upload._ |
|  void | [**uploadTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-uploadtexture) (QQuickWindow \* window, const float \* data, int floatCount, const [**Internal::DataTextureStream**](structQAccelPlot_1_1Internal_1_1DataTextureStream.md) & stream={}) <br>_Uploads_ _floatCount_ _raw floats from__data_ _into_`dataTexture` _, creating it when it is_`nullptr` _._ |
|   | [**~DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) () override<br> |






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
| virtual int | [**compareExtra**](#function-compareextra) (const QSGMaterial \* other) override const<br>_Subclass hook for_ `compare()` _— called after the shared fields compare equal._ |


## Protected Functions inherited from QAccelPlot::LineMaterial

See [QAccelPlot::LineMaterial](classQAccelPlot_1_1LineMaterial.md)

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](classQAccelPlot_1_1LineMaterial.md#function-compareextra) (const QSGMaterial \* other) override const<br>_Compares line-specific uniform fields after the base-class comparison succeeds._  |


## Protected Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra) (const QSGMaterial \* other) const<br>_Subclass hook for_ `compare()` _— called after the shared fields compare equal._ |




## Protected Static Functions inherited from QAccelPlot::LineMaterial

See [QAccelPlot::LineMaterial](classQAccelPlot_1_1LineMaterial.md)

| Type | Name |
| ---: | :--- |
|  QSGMaterialShader \* | [**createLineShader**](classQAccelPlot_1_1LineMaterial.md#function-createlineshader) (const QString & vertexShaderFileName) <br>_Returns the line shader program with vertex stage_ _vertexShaderFileName_ _and the line fragment stage._ |




## Public Attributes Documentation





### variable gradientDirection {#variable-gradientdirection}

```C++
float QAccelPlot::GradientLineMaterial::gradientDirection;
```




<hr>




### variable gradientTexture {#variable-gradienttexture}

```C++
GradientTexture QAccelPlot::GradientLineMaterial::gradientTexture;
```




<hr>




### variable gradientValueMax {#variable-gradientvaluemax}

```C++
float QAccelPlot::GradientLineMaterial::gradientValueMax;
```




<hr>




### variable gradientValueMin {#variable-gradientvaluemin}

```C++
float QAccelPlot::GradientLineMaterial::gradientValueMin;
```




<hr>
## Public Functions Documentation





### function GradientLineMaterial {#function-gradientlinematerial}

_Constructs a gradient line material, for dashed vertices when_ _dashed_ _._
```C++
explicit QAccelPlot::GradientLineMaterial::GradientLineMaterial (
    bool dashed=false
) 
```




<hr>




### function createShader {#function-createshader}

```C++
QSGMaterialShader * QAccelPlot::GradientLineMaterial::createShader (
    QSGRendererInterface::RenderMode
) override const
```




<hr>




### function type {#function-type}

```C++
QSGMaterialType * QAccelPlot::GradientLineMaterial::type () override const
```




<hr>
## Protected Functions Documentation





### function compareExtra {#function-compareextra}

_Subclass hook for_ `compare()` _— called after the shared fields compare equal._
```C++
virtual int QAccelPlot::GradientLineMaterial::compareExtra (
    const QSGMaterial * other
) override const
```



Implements [*QAccelPlot::DataTextureMaterial::compareExtra*](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/GradientLineMaterial.hpp`

