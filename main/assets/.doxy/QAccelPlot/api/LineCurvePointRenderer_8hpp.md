








# File LineCurvePointRenderer.hpp



[**FileList**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**renderers**](dir_a5593d4bbe882811c43c55c842f746b7.md) **>** [**LineCurvePointRenderer.hpp**](LineCurvePointRenderer_8hpp.md)

[Go to the source code of this file](LineCurvePointRenderer_8hpp_source.md)



* `#include "QAccelPlot/effects/GradientColorTypes.hpp"`
* `#include "QAccelPlot/internal/GlowStyle.hpp"`
* `#include "QAccelPlot/internal/ItemFade.hpp"`
* `#include "QAccelPlot/materials/internal/DataTextureStream.hpp"`
* `#include "QAccelPlot/renderers/CurveRendererParams.hpp"`
* `#include <QColor>`
* `#include <QPointF>`
* `#include <QSGNode>`
* `#include <QVector2D>`
* `#include <cstddef>`
* `#include <memory>`
* `#include <vector>`















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**QAccelPlot**](namespaceQAccelPlot.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**LineCurvePointRenderer**](classQAccelPlot_1_1LineCurvePointRenderer.md) <br>_Internal renderer responsible for building and updating QSGNode marker geometry for a_ [_**LineCurve**_](classQAccelPlot_1_1LineCurve.md) _._ |
| struct | [**PointCurveRenderParams**](structQAccelPlot_1_1PointCurveRenderParams.md) <br>_Input parameters for_ [_**LineCurvePointRenderer::paint()**_](classQAccelPlot_1_1LineCurvePointRenderer.md#function-paint) _, assembled on the main thread._ |
| struct | [**PointVertex**](structQAccelPlot_1_1PointVertex.md) <br>_Placeholder vertex of a marker quad, shared with the main thread for vertex caches._  |



















































------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/renderers/LineCurvePointRenderer.hpp`

