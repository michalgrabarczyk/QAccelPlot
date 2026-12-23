








# Class QAccelPlot::HeatmapMaterial



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**HeatmapMaterial**](classQAccelPlot_1_1HeatmapMaterial.md)



_Material that colors each fragment by the value of the heatmap cell under it._ [More...](#detailed-description)

* `#include <HeatmapMaterial.hpp>`



Inherits the following classes: QSGMaterial




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1HeatmapMaterial["QAccelPlot::HeatmapMaterial"]

  external_base_classQAccelPlot_1_1HeatmapMaterial_1["QSGMaterial"]
  external_base_classQAccelPlot_1_1HeatmapMaterial_1 --> classQAccelPlot_1_1HeatmapMaterial

```
















## Public Attributes

| Type | Name |
| ---: | :--- |
|  QVector2D | [**cellOffset**](#variable-celloffset)   = `{0.0f, 0.0f}`<br>_Offset of the cell mapping along X and Y._  |
|  QVector2D | [**cellRate**](#variable-cellrate)   = `{0.0f, 0.0f}`<br>_Per-pixel rate of the non-affine cell mappings along X and Y._  |
|  QVector2D | [**cellScale**](#variable-cellscale)   = `{1.0f, 1.0f}`<br>_Factor of the cell mapping along X and Y._  |
|  QVector2D | [**cellShift**](#variable-cellshift)   = `{0.0f, 0.0f}`<br>`log1p` _argument at pixel 0 of the logarithmic cell mappings along X and Y._ |
|  [**GradientTexture**](classQAccelPlot_1_1GradientTexture.md) | [**colorMap**](#variable-colormap)  <br>[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _lookup texture sampled at binding 2._ |
|  int | [**columnMapping**](#variable-columnmapping)   = `{0}`<br>`Internal::HeatmapShaderMapping::Mode` _along X._ |
|  int | [**columns**](#variable-columns)   = `{0}`<br>_Cells per row._  |
|  [**Internal::ColormapExtremeSettings**](structQAccelPlot_1_1Internal_1_1ColormapExtremeSettings.md) | [**extremes**](#variable-extremes)  <br>[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _extremes; an unset invalid color leaves unmappable cells transparent._ |
|  bool | [**hasSelection**](#variable-hasselection)   = `{false}`<br>_True when_ `selection` _marks at least one cell; false skips the selection style._ |
|  int | [**ringSize**](#variable-ringsize)   = `{1}`<br>_Rows or columns that_ `values` _has room for; after the last place comes the first._ |
|  int | [**ringStart**](#variable-ringstart)   = `{0}`<br>_Place in the ring of row 0, or of column 0 when_ `storesColumns` _._ |
|  int | [**rowMapping**](#variable-rowmapping)   = `{0}`<br>`Internal::HeatmapShaderMapping::Mode` _along Y._ |
|  int | [**rows**](#variable-rows)   = `{0}`<br>_Number of rows._  |
|  [**DataTexture**](classQAccelPlot_1_1DataTexture.md) | [**selection**](#variable-selection)  <br>_Selection mask sampled at binding 3: one byte per cell, row by row, nonzero where selected._  |
|  QColor | [**selectionBorderColor**](#variable-selectionbordercolor)  <br>_Color of the selected region's outline._  |
|  qreal | [**selectionBorderWidth**](#variable-selectionborderwidth)   = `{0.0}`<br>_Width of the selected region's outline in item pixels; 0 draws none._  |
|  QColor | [**selectionFillColor**](#variable-selectionfillcolor)  <br>_Color mixed over the selected cells._  |
|  bool | [**splitValues**](#variable-splitvalues)   = `{false}`<br>_True when_ `values` _holds split-precision pairs, false for one float per cell._ |
|  bool | [**storesColumns**](#variable-storescolumns)   = `{false}`<br>_True when_ `values` _holds the cells column by column, false for row by row._ |
|  QColor | [**unselectedFillColor**](#variable-unselectedfillcolor)  <br>_Color mixed over the unselected cells._  |
|  float | [**valueLogScale**](#variable-valuelogscale)   = `{0.0f}`<br>_1.0 to place values on the ramp in log10 of their high parts instead of linearly._  |
|  QVector2D | [**valueMax**](#variable-valuemax)   = `{1.0f, 0.0f}`<br>_Split-precision (high, low) value mapped to colormap position 1._  |
|  QVector2D | [**valueMin**](#variable-valuemin)   = `{0.0f, 0.0f}`<br>_Split-precision (high, low) value mapped to colormap position 0._  |
|  [**DataTexture**](classQAccelPlot_1_1DataTexture.md) | [**values**](#variable-values)  <br>_Cell values, sampled at binding 1; a high and a low texel per cell when_ `splitValues` _._ |
















## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**HeatmapMaterial**](#function-heatmapmaterial) () <br>_Constructs a_ [_**HeatmapMaterial**_](classQAccelPlot_1_1HeatmapMaterial.md) _with blending enabled and batching disabled._ |
|  int | [**compare**](#function-compare) (const QSGMaterial \* other) override const<br>_Compares the uniforms and the texture identities._  |
|  QSGMaterialShader \* | [**createShader**](#function-createshader) (QSGRendererInterface::RenderMode) override const<br>_Creates and returns the heatmap shader program._  |
|  QSGMaterialType \* | [**type**](#function-type) () override const<br>_Returns the unique material type identifier for this class._  |




























## Detailed Description


Item-local pixels map to fractional cell coordinates per dimension, by the formula that `columnMapping` and `rowMapping` select from `Internal::HeatmapShaderMapping::Mode`. The fragment shader reads the cell value from `values` and looks up its color in `colorMap`, or takes a color of `extremes` when the colormap cannot map the value or it lies past the range or a threshold. While `hasSelection` is true, it mixes `selectionFillColor` over the cells that `selection` marks and `unselectedFillColor` over the others, and draws a `selectionBorderWidth` wide outline in `selectionBorderColor` inside the selected cells along the boundary of the selected region. 


    
## Public Attributes Documentation





### variable cellOffset {#variable-celloffset}

_Offset of the cell mapping along X and Y._ 
```C++
QVector2D QAccelPlot::HeatmapMaterial::cellOffset;
```




<hr>




### variable cellRate {#variable-cellrate}

_Per-pixel rate of the non-affine cell mappings along X and Y._ 
```C++
QVector2D QAccelPlot::HeatmapMaterial::cellRate;
```




<hr>




### variable cellScale {#variable-cellscale}

_Factor of the cell mapping along X and Y._ 
```C++
QVector2D QAccelPlot::HeatmapMaterial::cellScale;
```




<hr>




### variable cellShift {#variable-cellshift}

`log1p` _argument at pixel 0 of the logarithmic cell mappings along X and Y._
```C++
QVector2D QAccelPlot::HeatmapMaterial::cellShift;
```




<hr>




### variable colorMap {#variable-colormap}

[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _lookup texture sampled at binding 2._
```C++
GradientTexture QAccelPlot::HeatmapMaterial::colorMap;
```




<hr>




### variable columnMapping {#variable-columnmapping}

`Internal::HeatmapShaderMapping::Mode` _along X._
```C++
int QAccelPlot::HeatmapMaterial::columnMapping;
```




<hr>




### variable columns {#variable-columns}

_Cells per row._ 
```C++
int QAccelPlot::HeatmapMaterial::columns;
```




<hr>




### variable extremes {#variable-extremes}

[_**Colormap**_](classQAccelPlot_1_1Colormap.md) _extremes; an unset invalid color leaves unmappable cells transparent._
```C++
Internal::ColormapExtremeSettings QAccelPlot::HeatmapMaterial::extremes;
```




<hr>




### variable hasSelection {#variable-hasselection}

_True when_ `selection` _marks at least one cell; false skips the selection style._
```C++
bool QAccelPlot::HeatmapMaterial::hasSelection;
```




<hr>




### variable ringSize {#variable-ringsize}

_Rows or columns that_ `values` _has room for; after the last place comes the first._
```C++
int QAccelPlot::HeatmapMaterial::ringSize;
```




<hr>




### variable ringStart {#variable-ringstart}

_Place in the ring of row 0, or of column 0 when_ `storesColumns` _._
```C++
int QAccelPlot::HeatmapMaterial::ringStart;
```




<hr>




### variable rowMapping {#variable-rowmapping}

`Internal::HeatmapShaderMapping::Mode` _along Y._
```C++
int QAccelPlot::HeatmapMaterial::rowMapping;
```




<hr>




### variable rows {#variable-rows}

_Number of rows._ 
```C++
int QAccelPlot::HeatmapMaterial::rows;
```




<hr>




### variable selection {#variable-selection}

_Selection mask sampled at binding 3: one byte per cell, row by row, nonzero where selected._ 
```C++
DataTexture QAccelPlot::HeatmapMaterial::selection;
```




<hr>




### variable selectionBorderColor {#variable-selectionbordercolor}

_Color of the selected region's outline._ 
```C++
QColor QAccelPlot::HeatmapMaterial::selectionBorderColor;
```




<hr>




### variable selectionBorderWidth {#variable-selectionborderwidth}

_Width of the selected region's outline in item pixels; 0 draws none._ 
```C++
qreal QAccelPlot::HeatmapMaterial::selectionBorderWidth;
```




<hr>




### variable selectionFillColor {#variable-selectionfillcolor}

_Color mixed over the selected cells._ 
```C++
QColor QAccelPlot::HeatmapMaterial::selectionFillColor;
```




<hr>




### variable splitValues {#variable-splitvalues}

_True when_ `values` _holds split-precision pairs, false for one float per cell._
```C++
bool QAccelPlot::HeatmapMaterial::splitValues;
```




<hr>




### variable storesColumns {#variable-storescolumns}

_True when_ `values` _holds the cells column by column, false for row by row._
```C++
bool QAccelPlot::HeatmapMaterial::storesColumns;
```




<hr>




### variable unselectedFillColor {#variable-unselectedfillcolor}

_Color mixed over the unselected cells._ 
```C++
QColor QAccelPlot::HeatmapMaterial::unselectedFillColor;
```




<hr>




### variable valueLogScale {#variable-valuelogscale}

_1.0 to place values on the ramp in log10 of their high parts instead of linearly._ 
```C++
float QAccelPlot::HeatmapMaterial::valueLogScale;
```




<hr>




### variable valueMax {#variable-valuemax}

_Split-precision (high, low) value mapped to colormap position 1._ 
```C++
QVector2D QAccelPlot::HeatmapMaterial::valueMax;
```




<hr>




### variable valueMin {#variable-valuemin}

_Split-precision (high, low) value mapped to colormap position 0._ 
```C++
QVector2D QAccelPlot::HeatmapMaterial::valueMin;
```




<hr>




### variable values {#variable-values}

_Cell values, sampled at binding 1; a high and a low texel per cell when_ `splitValues` _._
```C++
DataTexture QAccelPlot::HeatmapMaterial::values;
```




<hr>
## Public Functions Documentation





### function HeatmapMaterial {#function-heatmapmaterial}

_Constructs a_ [_**HeatmapMaterial**_](classQAccelPlot_1_1HeatmapMaterial.md) _with blending enabled and batching disabled._
```C++
QAccelPlot::HeatmapMaterial::HeatmapMaterial () 
```




<hr>




### function compare {#function-compare}

_Compares the uniforms and the texture identities._ 
```C++
int QAccelPlot::HeatmapMaterial::compare (
    const QSGMaterial * other
) override const
```




<hr>




### function createShader {#function-createshader}

_Creates and returns the heatmap shader program._ 
```C++
QSGMaterialShader * QAccelPlot::HeatmapMaterial::createShader (
    QSGRendererInterface::RenderMode
) override const
```




<hr>




### function type {#function-type}

_Returns the unique material type identifier for this class._ 
```C++
QSGMaterialType * QAccelPlot::HeatmapMaterial::type () override const
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/HeatmapMaterial.hpp`

