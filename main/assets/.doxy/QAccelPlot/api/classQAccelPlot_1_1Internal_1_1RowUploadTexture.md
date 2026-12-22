








# Class QAccelPlot::Internal::RowUploadTexture



[**ClassList**](annotated.md) **>** [**QAccelPlot**](namespaceQAccelPlot.md) **>** [**Internal**](namespaceQAccelPlot_1_1Internal.md) **>** [**RowUploadTexture**](classQAccelPlot_1_1Internal_1_1RowUploadTexture.md)



_RGBA8888 texture that uploads only the rows of its image that changed._ [More...](#detailed-description)

* `#include <RowUploadTexture.hpp>`



Inherits the following classes: QSGTexture




## Inheritance diagram

```mermaid
flowchart TB
  classQAccelPlot_1_1Internal_1_1RowUploadTexture["QAccelPlot::Internal::RowUploadTexture"]

  external_base_classQAccelPlot_1_1Internal_1_1RowUploadTexture_1["QSGTexture"]
  external_base_classQAccelPlot_1_1Internal_1_1RowUploadTexture_1 --> classQAccelPlot_1_1Internal_1_1RowUploadTexture

```
































## Public Functions

| Type | Name |
| ---: | :--- |
|   | [**RowUploadTexture**](#function-rowuploadtexture) () <br> |
|  void | [**commitTextureOperations**](#function-committextureoperations) (QRhi \* rhi, QRhiResourceUpdateBatch \* resourceUpdates) override<br> |
|  qint64 | [**comparisonKey**](#function-comparisonkey) () override const<br> |
|  bool | [**hasAlphaChannel**](#function-hasalphachannel) () override const<br> |
|  bool | [**hasMipmaps**](#function-hasmipmaps) () override const<br> |
|  QRhiTexture \* | [**rhiTexture**](#function-rhitexture) () override const<br> |
|  void | [**setImage**](#function-setimage) (const QImage & image, int firstRow, int rowCount) <br>_Replaces the image with_ _image_ _, in which__rowCount_ _rows from__firstRow_ _on changed since the last call._ |
|  QSize | [**textureSize**](#function-texturesize) () override const<br> |
|   | [**~RowUploadTexture**](#function-rowuploadtexture) () override<br> |




























## Detailed Description


Changes accumulate until the scene graph commits the texture, in any order and at any rows, such as at both ends of a ring. Only builds with the private Qt API define it. Like every `QSGTexture`, it is used and destroyed on the render thread. 


    
## Public Functions Documentation





### function RowUploadTexture {#function-rowuploadtexture}

```C++
QAccelPlot::Internal::RowUploadTexture::RowUploadTexture () 
```




<hr>




### function commitTextureOperations {#function-committextureoperations}

```C++
void QAccelPlot::Internal::RowUploadTexture::commitTextureOperations (
    QRhi * rhi,
    QRhiResourceUpdateBatch * resourceUpdates
) override
```




<hr>




### function comparisonKey {#function-comparisonkey}

```C++
qint64 QAccelPlot::Internal::RowUploadTexture::comparisonKey () override const
```




<hr>




### function hasAlphaChannel {#function-hasalphachannel}

```C++
bool QAccelPlot::Internal::RowUploadTexture::hasAlphaChannel () override const
```




<hr>




### function hasMipmaps {#function-hasmipmaps}

```C++
bool QAccelPlot::Internal::RowUploadTexture::hasMipmaps () override const
```




<hr>




### function rhiTexture {#function-rhitexture}

```C++
QRhiTexture * QAccelPlot::Internal::RowUploadTexture::rhiTexture () override const
```




<hr>




### function setImage {#function-setimage}

_Replaces the image with_ _image_ _, in which__rowCount_ _rows from__firstRow_ _on changed since the last call._
```C++
void QAccelPlot::Internal::RowUploadTexture::setImage (
    const QImage & image,
    int firstRow,
    int rowCount
) 
```



The other rows are not uploaded. After a change of the image size, their content on the GPU is undefined until they change too. 


        

<hr>




### function textureSize {#function-texturesize}

```C++
QSize QAccelPlot::Internal::RowUploadTexture::textureSize () override const
```




<hr>




### function ~RowUploadTexture {#function-rowuploadtexture}

```C++
QAccelPlot::Internal::RowUploadTexture::~RowUploadTexture () override
```




<hr>

------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/materials/internal/RowUploadTexture.hpp`

