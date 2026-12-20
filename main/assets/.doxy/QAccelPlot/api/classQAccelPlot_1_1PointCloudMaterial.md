








# Class QAccelPlot::PointCloudMaterial



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**PointCloudMaterial**](classQAccelPlot_1_1PointCloudMaterial.md)



_QSGMaterial for_ `PointCloud` _rendering._[More...](#detailed-description)

* `#include <PointCloudMaterial.hpp>`



Inherits the following classes: [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1PointCloudMaterial["QAccelPlot::PointCloudMaterial"]

  classQAccelPlot_1_1DataTextureMaterial["QAccelPlot::DataTextureMaterial"]
  classQAccelPlot_1_1DataTextureMaterial --> classQAccelPlot_1_1PointCloudMaterial
  click classQAccelPlot_1_1DataTextureMaterial "../classQAccelPlot_1_1DataTextureMaterial/" "Open QAccelPlot::DataTextureMaterial"

  external_base_classQAccelPlot_1_1DataTextureMaterial_1["QSGMaterial"]
  external_base_classQAccelPlot_1_1DataTextureMaterial_1 --> classQAccelPlot_1_1DataTextureMaterial

```




















## Public Attributes

| Type | Name |
| ---: | :--- |
|  float | [**antialiasingEnabled**](#variable-antialiasingenabled)   = `{1.0f}`<br>_1.0 when GPU anti-aliasing is active._  |
|  float | [**antialiasingFeather**](#variable-antialiasingfeather)   = `{1.0f}`<br>_Anti-aliasing feather width in pixels._  |
|  [**GradientTexture**](classQAccelPlot_1_1GradientTexture.md) | [**colorMap**](#variable-colormap)  <br>[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _lookup texture sampled at binding 2._ |
|  [**Internal::ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) | [**extremes**](#variable-extremes)  <br>[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _extremes; an unset invalid color leaves unmappable points in the uniform color._ |
|  QColor | [**hoverColor**](#variable-hovercolor)   = `{Qt::transparent}`<br>_Color of the highlighted point._  |
|  float | [**hoveredIndex**](#variable-hoveredindex)   = `{-1.0f}`<br>_Index of the highlighted point, or -1 for none._  |
|  float | [**markerFilled**](#variable-markerfilled)   = `{1.0f}`<br>_1.0 for filled markers, 0.0 for hollow outlines._  |
|  float | [**markerSize**](#variable-markersize)   = `{3.0f}`<br>_Marker radius in pixels._  |
|  float | [**markerStrokeWidth**](#variable-markerstrokewidth)   = `{1.0f}`<br>_Outline width in pixels for hollow markers._  |
|  int | [**shapeType**](#variable-shapetype)   = `{0}`<br>_Marker shape:_ `MarkerShape` _value minus one (0 = Circle)._ |
|  bool | [**splitValues**](#variable-splitvalues)   = `{false}`<br>_True when each value takes a high and a low float in the data texture._  |
|  float | [**stride**](#variable-stride)   = `{2.0f}`<br>_Floats per point in the data texture: 2 (x, y), 3 (x, y, value), or 4 (x, y, high, low)._  |
|  float | [**valueLogScale**](#variable-valuelogscale)   = `{0.0f}`<br>_1.0 to place values on the ramp in log10 of their high parts instead of linearly._  |
|  QVector2D | [**valueMax**](#variable-valuemax)   = `{1.0f, 0.0f}`<br>_Split-precision (high, low) value mapped to colormap position 1._  |
|  QVector2D | [**valueMin**](#variable-valuemin)   = `{0.0f, 0.0f}`<br>_Split-precision (high, low) value mapped to colormap position 0._  |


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
|   | [**PointCloudMaterial**](#function-pointcloudmaterial) () <br>_Constructs a_ [_**PointCloudMaterial**_](classQAccelPlot_1_1PointCloudMaterial.md) _with default uniform values._ |
|  QSGMaterialShader \* | [**createShader**](#function-createshader) (QSGRendererInterface::RenderMode) override const<br>_Creates and returns the point cloud shader program._  |
|  QSGMaterialType \* | [**type**](#function-type) () override const<br>_Returns the unique material type identifier for this class._  |


## Public Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
|   | [**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) () <br>_Constructs an empty_ [_**DataTextureMaterial**_](classQAccelPlot_1_1DataTextureMaterial.md) _._ |
|  int | [**compare**](classQAccelPlot_1_1DataTextureMaterial.md#function-compare) (const QSGMaterial \* other) override const<br>_Compares shared uniform fields; delegates type-specific fields to_ `compareExtra()` _._ |
|  QSGTexture \* | [**sampledTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-sampledtexture) () const<br>_Returns the texture the shader samples, or_ `nullptr` _before_`dataTexture` _holds an upload._ |
|  void | [**uploadTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-uploadtexture) (QQuickWindow \* window, const float \* data, int floatCount) <br>_Uploads_ _floatCount_ _raw floats from__data_ _into_`dataTexture` _, creating it when it is_`nullptr` _._ |
|   | [**~DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) () override<br> |




## Public Static Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
|  const QSGGeometry::AttributeSet & | [**attributeSet**](classQAccelPlot_1_1DataTextureMaterial.md#function-attributeset) () <br>_Returns the shared vertex attribute set:_ `{float` _id, float param, uchar4 color} (12 bytes)._ |
|  void | [**commitTexture**](classQAccelPlot_1_1DataTextureMaterial.md#function-committexture) (QSGMaterialShader::RenderState & state, int binding, QSGTexture \*\* texture, const [**DataTexture**](classQAccelPlot_1_1DataTexture.md) \* data) <br>_Commits the texture of_ _data_ _to sampler__binding_ _(call from_`updateSampledImage` _). Does nothing before an upload._ |
|  const QSGGeometry::AttributeSet & | [**vertexIndexAttributeSet**](classQAccelPlot_1_1DataTextureMaterial.md#function-vertexindexattributeset) () <br>_Returns the attribute set of marker quads: one ignored_ `uchar4` _placeholder (4 bytes)._ |
|  bool | [**writeCommonUniforms**](classQAccelPlot_1_1DataTextureMaterial.md#function-writecommonuniforms) (char \* buf, int bufSize, const QMatrix4x4 & matrix, const [**DataTextureMaterial**](classQAccelPlot_1_1DataTextureMaterial.md#function-datatexturematerial) \* mat) <br>_Writes the shared UBO prefix (transform + color + domain + flags) into_ _buf_ _._ |










































## Protected Functions

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](#function-compareextra) (const QSGMaterial \* other) override const<br>_Compares point-cloud-specific uniforms and the colormap texture identity._  |


## Protected Functions inherited from QAccelPlot::DataTextureMaterial

See [QAccelPlot::DataTextureMaterial](classQAccelPlot_1_1DataTextureMaterial.md)

| Type | Name |
| ---: | :--- |
| virtual int | [**compareExtra**](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra) (const QSGMaterial \* other) const<br>_Subclass hook for_ `compare()` _— called after the shared fields compare equal._ |






## Detailed Description


Point positions (and optional per-point values) are read from the inherited data texture with `stride` floats per point. In value-color mode (`useVertexColor` == 1) the vertex shader places each value on `colorMap`, at split precision when `splitValues`; a value the colormap cannot map, or that lies past its range or a threshold, takes a color of `extremes` when set.




**
**


* 116–119 float markerSize
* 120–123 float antialiasingEnabled
* 124–127 float antialiasingFeather
* 128–143 [**Internal::SplitValueRangeUniforms**](structQAccelPlot_1_1Internal_1_1SplitValueRangeUniforms.md) valueRange (valueMin, valueMax: split-precision high, low)
* 144–147 float stride
* 148–151 int shapeType
* 152–155 float markerStrokeWidth
* 156–159 float markerFilled
* 160–163 float valueLogScale
* 164–167 float opacity (inherited item opacity from the render state)
* 168–175 [**Internal::SplitPrecisionUniforms**](structQAccelPlot_1_1Internal_1_1SplitPrecisionUniforms.md) splitPrecision (splitValues, splitPrecisionOne, see split\_precision.glsl)
* 176–703 [**Internal::ItemOpacityUniforms**](structQAccelPlot_1_1Internal_1_1ItemOpacityUniforms.md) itemOpacity (item fade groups and trail, see item\_opacity.glsl)
* 704–735 [**Internal::GlowUniforms**](structQAccelPlot_1_1Internal_1_1GlowUniforms.md) glow (glowColor, glowParams, see glow.glsl)
* 736–751 vec4 hoverColor
* 752–831 [**Internal::ColormapExtremeUniforms**](structQAccelPlot_1_1Internal_1_1ColormapExtremeUniforms.md) extremes (colors and thresholds, see colormap\_extremes.glsl)
* 832–835 float hoveredIndex 







    
## Public Attributes Documentation





### variable antialiasingEnabled {#variable-antialiasingenabled}

_1.0 when GPU anti-aliasing is active._ 
```C++
float QAccelPlot::PointCloudMaterial::antialiasingEnabled;
```




<hr>




### variable antialiasingFeather {#variable-antialiasingfeather}

_Anti-aliasing feather width in pixels._ 
```C++
float QAccelPlot::PointCloudMaterial::antialiasingFeather;
```




<hr>




### variable colorMap {#variable-colormap}

[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _lookup texture sampled at binding 2._
```C++
GradientTexture QAccelPlot::PointCloudMaterial::colorMap;
```




<hr>




### variable extremes {#variable-extremes}

[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _extremes; an unset invalid color leaves unmappable points in the uniform color._
```C++
Internal::ColormapExtremeSettings QAccelPlot::PointCloudMaterial::extremes;
```




<hr>




### variable hoverColor {#variable-hovercolor}

_Color of the highlighted point._ 
```C++
QColor QAccelPlot::PointCloudMaterial::hoverColor;
```




<hr>




### variable hoveredIndex {#variable-hoveredindex}

_Index of the highlighted point, or -1 for none._ 
```C++
float QAccelPlot::PointCloudMaterial::hoveredIndex;
```




<hr>




### variable markerFilled {#variable-markerfilled}

_1.0 for filled markers, 0.0 for hollow outlines._ 
```C++
float QAccelPlot::PointCloudMaterial::markerFilled;
```




<hr>




### variable markerSize {#variable-markersize}

_Marker radius in pixels._ 
```C++
float QAccelPlot::PointCloudMaterial::markerSize;
```




<hr>




### variable markerStrokeWidth {#variable-markerstrokewidth}

_Outline width in pixels for hollow markers._ 
```C++
float QAccelPlot::PointCloudMaterial::markerStrokeWidth;
```




<hr>




### variable shapeType {#variable-shapetype}

_Marker shape:_ `MarkerShape` _value minus one (0 = Circle)._
```C++
int QAccelPlot::PointCloudMaterial::shapeType;
```




<hr>




### variable splitValues {#variable-splitvalues}

_True when each value takes a high and a low float in the data texture._ 
```C++
bool QAccelPlot::PointCloudMaterial::splitValues;
```




<hr>




### variable stride {#variable-stride}

_Floats per point in the data texture: 2 (x, y), 3 (x, y, value), or 4 (x, y, high, low)._ 
```C++
float QAccelPlot::PointCloudMaterial::stride;
```




<hr>




### variable valueLogScale {#variable-valuelogscale}

_1.0 to place values on the ramp in log10 of their high parts instead of linearly._ 
```C++
float QAccelPlot::PointCloudMaterial::valueLogScale;
```




<hr>




### variable valueMax {#variable-valuemax}

_Split-precision (high, low) value mapped to colormap position 1._ 
```C++
QVector2D QAccelPlot::PointCloudMaterial::valueMax;
```




<hr>




### variable valueMin {#variable-valuemin}

_Split-precision (high, low) value mapped to colormap position 0._ 
```C++
QVector2D QAccelPlot::PointCloudMaterial::valueMin;
```




<hr>
## Public Functions Documentation





### function PointCloudMaterial {#function-pointcloudmaterial}

_Constructs a_ [_**PointCloudMaterial**_](classQAccelPlot_1_1PointCloudMaterial.md) _with default uniform values._
```C++
QAccelPlot::PointCloudMaterial::PointCloudMaterial () 
```




<hr>




### function createShader {#function-createshader}

_Creates and returns the point cloud shader program._ 
```C++
QSGMaterialShader * QAccelPlot::PointCloudMaterial::createShader (
    QSGRendererInterface::RenderMode
) override const
```




<hr>




### function type {#function-type}

_Returns the unique material type identifier for this class._ 
```C++
QSGMaterialType * QAccelPlot::PointCloudMaterial::type () override const
```




<hr>
## Protected Functions Documentation





### function compareExtra {#function-compareextra}

_Compares point-cloud-specific uniforms and the colormap texture identity._ 
```C++
virtual int QAccelPlot::PointCloudMaterial::compareExtra (
    const QSGMaterial * other
) override const
```



Implements [*QAccelPlot::DataTextureMaterial::compareExtra*](classQAccelPlot_1_1DataTextureMaterial.md#function-compareextra)


<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/PointCloudMaterial.hpp`

