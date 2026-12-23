

# File BarMaterial.hpp

[**File List**](files.md) **>** [**materials**](dir_c94e933d4aa9b037e187c1fb93a79d8a.md) **>** [**BarMaterial.hpp**](BarMaterial_8hpp.md)

[Go to the documentation of this file](BarMaterial_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/GradientTexture.hpp"
#include "QAccelPlot/materials/RectMaterial.hpp"
#include "QAccelPlot/materials/internal/ColormapExtremeUniforms.hpp"
#include "QAccelPlot/series/BarSeries.hpp"

#include <QColor>

namespace QAccelPlot {

class BarMaterial : public RectMaterial {
public:
    BarMaterial();

    QSGMaterialType* type() const override;
    QSGMaterialShader* createShader(QSGRendererInterface::RenderMode) const override;

    float barWidth{0.8f};   
    float barOffset{0.0f};  
    float baseline{0.0f};   
    float horizontal{0.0f}; 
    float ranged{0.0f};     
    float colorSource{0.0f};
    float valueMin{0.0f};      
    float valueMax{1.0f};      
    float valueOrigin{0.0f};   
    float valueLogScale{0.0f}; 
    Internal::ColormapExtremeSettings
        extremes;              
    float edges{static_cast<float>(BarSeries::Edge::AllEdges)};
    GradientTexture colorMap; 

protected:
    int compareExtra(const QSGMaterial* other) const override;
};

} // namespace QAccelPlot
```


