








# Class QAccelPlot::LineMaterial



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**LineMaterial**](classQAccelPlot_1_1LineMaterial.md)



_QSGMaterial for line rendering, extending_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _with line-specific uniforms._[More...](#detailed-description)

* `#include <LineMaterial.hpp>`



Inherits the following classes: [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)


Inherited by the following classes: [QAccelPlot::BandEdgeMaterial](classQAccelPlot_1_1BandEdgeMaterial.md),  [QAccelPlot::GradientLineMaterial](classQAccelPlot_1_1GradientLineMaterial.md)


## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1LineMaterial["QAccelPlot::LineMaterial"]

  classQAccelPlot_1_1DataTextureMaterial["QAccelPlot::DataTextureMaterial"]
  classQAccelPlot_1_1DataTextureMaterial --> classQAccelPlot_1_1LineMaterial
  click classQAccelPlot_1_1DataTextureMaterial "../classQAccelPlot_1_1DataTextureMaterial/" "Open QAccelPlot::DataTextureMaterial"

  external_base_classQAccelPlot_1_1DataTextureMaterial_1["QSGMaterial"]
  external_base_classQAccelPlot_1_1DataTextureMaterial_1 --> classQAccelPlot_1_1DataTextureMaterial

  classQAccelPlot_1_1BandEdgeMaterial["QAccelPlot::BandEdgeMaterial"]
  classQAccelPlot_1_1LineMaterial --> classQAccelPlot_1_1BandEdgeMaterial
  click classQAccelPlot_1_1BandEdgeMaterial "../classQAccelPlot_1_1BandEdgeMaterial/" "Open QAccelPlot::BandEdgeMaterial"

  classQAccelPlot_1_1GradientLineMaterial["QAccelPlot::GradientLineMaterial"]
  classQAccelPlot_1_1LineMaterial --> classQAccelPlot_1_1GradientLineMaterial
  click classQAccelPlot_1_1GradientLineMaterial "../classQAccelPlot_1_1GradientLineMaterial/" "Open QAccelPlot::GradientLineMaterial"

```




















## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**antialiasingEnabled**](#variable-antialiasingenabled)   = `{1.0f}`<br>_1.0 when GPU anti-aliasing is active._  |
|  float | [**antialiasingFeather**](#variable-antialiasingfeather)   = `{1.0f}`<br>_Anti-aliasing feather width in pixels._  |
|  float | [**dashOffset**](#variable-dashoffset)   = `{0.0f}`<br>_Phase offset into the dash pattern._  |
|  float | [**dashPattern**](#variable-dashpattern)   = `{}`<br>_Alternating dash/gap lengths (up to 8 entries)._  |
|  int | [**dashPatternSize**](#variable-dashpatternsize)   = `{0}`<br>_Number of valid entries in_ `dashPattern` _._ |
|  float | [**dashPeriod**](#variable-dashperiod)   = `{0.0f}`<br>_Length of one dash cycle in pixels, covering_ `dashPattern` _twice when it is odd-length._ |
|  float | [**lineWidth**](#variable-linewidth)   = `{1.0f}`<br>_Rendered line width in pixels._  |
|  float | [**pointCount**](#variable-pointcount)   = `{0.0f}`<br>_Number of data points (used to index the data texture)._  |
|  float | [**ringStart**](#variable-ringstart)   = `{0.0f}`<br>_Data texture record of the first data point (std140 offset 184 in the UBO)._  |
|  float | [**stepMode**](#variable-stepmode)   = `{0.0f}`<br>`StepMode` _of the line, as a float (std140 offset 180 in the UBO)._ |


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
|   | [**LineMaterial**](#function-linematerial) (bool dashed=false) <br>_Constructs a_ [_**LineMaterial**_](classQAccelPlot_1_1LineMaterial.md) _with default uniform values, for dashed vertices (_`DashedLineVertex` _) when__dashed_ _._ |
|  QSGMaterialShader \* | [**createShader**](#function-createshader) (QSGRendererInterface::RenderMode) override const<br>_Creates and returns the line shader program._  |
|  bool | [**dashed**](#function-dashed) () const<br>_Returns whether the material draws dashed vertices, which carry arc lengths._  |
|  QSGMaterialType \* | [**type**](#function-type) () override const<br>_Returns the unique material type identifier for this subclass and vertex layout._  |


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
| virtual int | [**compareExtra**](#function-compareextra) (const QSGMaterial \* other) override const<br>_Compares line-specific uniform fields after the base-class comparison succeeds._  |


## Protected Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra) (const QSGMaterial \* other) const<br>_Subclass hook for_ `compare()` _— called after the shared fields compare equal._ |


## Protected Static Functions

| Type | Name |
| ---: | :--- |
|  QSGMaterialShader \* | [**createLineShader**](#function-createlineshader) (const QString & vertexShaderFileName) <br>_Returns the line shader program with vertex stage_ _vertexShaderFileName_ _and the line fragment stage._ |




## Detailed Description


Supplies line width, point count, anti-aliasing parameters, and dash pattern data to the line shaders (std140 offsets 104–183 in the UBO; 176–179 holds the inherited item opacity). 


    
## Public Attributes Documentation





### variable antialiasingEnabled {#variable-antialiasingenabled}

_1.0 when GPU anti-aliasing is active._ 
```C++
float QAccelPlot::LineMaterial::antialiasingEnabled;
```




<hr>




### variable antialiasingFeather {#variable-antialiasingfeather}

_Anti-aliasing feather width in pixels._ 
```C++
float QAccelPlot::LineMaterial::antialiasingFeather;
```




<hr>




### variable dashOffset {#variable-dashoffset}

_Phase offset into the dash pattern._ 
```C++
float QAccelPlot::LineMaterial::dashOffset;
```




<hr>




### variable dashPattern {#variable-dashpattern}

_Alternating dash/gap lengths (up to 8 entries)._ 
```C++
float QAccelPlot::LineMaterial::dashPattern[8];
```




<hr>




### variable dashPatternSize {#variable-dashpatternsize}

_Number of valid entries in_ `dashPattern` _._
```C++
int QAccelPlot::LineMaterial::dashPatternSize;
```




<hr>




### variable dashPeriod {#variable-dashperiod}

_Length of one dash cycle in pixels, covering_ `dashPattern` _twice when it is odd-length._
```C++
float QAccelPlot::LineMaterial::dashPeriod;
```




<hr>




### variable lineWidth {#variable-linewidth}

_Rendered line width in pixels._ 
```C++
float QAccelPlot::LineMaterial::lineWidth;
```




<hr>




### variable pointCount {#variable-pointcount}

_Number of data points (used to index the data texture)._ 
```C++
float QAccelPlot::LineMaterial::pointCount;
```




<hr>




### variable ringStart {#variable-ringstart}

_Data texture record of the first data point (std140 offset 184 in the UBO)._ 
```C++
float QAccelPlot::LineMaterial::ringStart;
```



The `pointCount` records form a ring: the data points continue at record 0 after the last one. 


        

<hr>




### variable stepMode {#variable-stepmode}

`StepMode` _of the line, as a float (std140 offset 180 in the UBO)._
```C++
float QAccelPlot::LineMaterial::stepMode;
```




<hr>
## Public Functions Documentation





### function LineMaterial {#function-linematerial}

_Constructs a_ [_**LineMaterial**_](classQAccelPlot_1_1LineMaterial.md) _with default uniform values, for dashed vertices (_`DashedLineVertex` _) when__dashed_ _._
```C++
explicit QAccelPlot::LineMaterial::LineMaterial (
    bool dashed=false
) 
```




<hr>




### function createShader {#function-createshader}

_Creates and returns the line shader program._ 
```C++
QSGMaterialShader * QAccelPlot::LineMaterial::createShader (
    QSGRendererInterface::RenderMode
) override const
```




<hr>




### function dashed {#function-dashed}

_Returns whether the material draws dashed vertices, which carry arc lengths._ 
```C++
bool QAccelPlot::LineMaterial::dashed () const
```




<hr>




### function type {#function-type}

_Returns the unique material type identifier for this subclass and vertex layout._ 
```C++
QSGMaterialType * QAccelPlot::LineMaterial::type () override const
```




<hr>
## Protected Functions Documentation





### function compareExtra {#function-compareextra}

_Compares line-specific uniform fields after the base-class comparison succeeds._ 
```C++
virtual int QAccelPlot::LineMaterial::compareExtra (
    const QSGMaterial * other
) override const
```



Implements [*QAccelPlot::DataTextureMaterial::compareExtra*](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra)


<hr>
## Protected Static Functions Documentation





### function createLineShader {#function-createlineshader}

_Returns the line shader program with vertex stage_ _vertexShaderFileName_ _and the line fragment stage._
```C++
static QSGMaterialShader * QAccelPlot::LineMaterial::createLineShader (
    const QString & vertexShaderFileName
) 
```



The vertex stage must declare the same uniform block as `line.vert`. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/LineMaterial.hpp`

