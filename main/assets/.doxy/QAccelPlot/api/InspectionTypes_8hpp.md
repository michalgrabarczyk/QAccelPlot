








# File InspectionTypes.hpp



[**FileList**](files.md) **>** [**inspection**](dir_7c3af00b227ed418fdf47d7cd69e8a77.md) **>** [**internal**](dir_4814785cc4b3fb9ee4963645259310b2.md) **>** [**InspectionTypes.hpp**](InspectionTypes_8hpp.md)

[Go to the source code of this file](InspectionTypes_8hpp_source.md)



* `#include "QAccelPlot/axis/AxisMapping.hpp"`
* `#include "QAccelPlot/internal/NumberView.hpp"`
* `#include "QAccelPlot/series/StepMode.hpp"`
* `#include <QPointF>`
* `#include <limits>`















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**QAccelPlot**](namespaceQAccelPlot.md) <br> |
| namespace | [**Internal**](namespaceQAccelPlot_1_1Internal.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| struct | [**InspectionBounds**](structQAccelPlot_1_1Internal_1_1InspectionBounds.md) <br>_Inclusive data-space region; infinite limits leave a dimension unbounded._  |
| struct | [**InspectionHit**](structQAccelPlot_1_1Internal_1_1InspectionHit.md) <br>_Nearest-data-point result: source index and pixel distance, or index -1._  |
| struct | [**InspectionMetric**](structQAccelPlot_1_1Internal_1_1InspectionMetric.md) <br>_Pixel mapping of a series' plot area, used to measure on-screen distances._  |
| struct | [**InspectionNeighbors**](structQAccelPlot_1_1Internal_1_1InspectionNeighbors.md) <br>_Source indices of the valid data points on either side of an X value, or -1._  |
| struct | [**InspectionSource**](structQAccelPlot_1_1Internal_1_1InspectionSource.md) <br>_Read-only view over the XY records a series exposes to inspection queries._  |
| struct | [**SummaryAccumulator**](structQAccelPlot_1_1Internal_1_1SummaryAccumulator.md) <br>_Running data-point-weighted Y statistics that can be merged across disjoint data point sets._  |



















































------------------------------
The documentation for this class was generated from the following file `QAccelPlot/src/QAccelPlot/inspection/internal/InspectionTypes.hpp`

