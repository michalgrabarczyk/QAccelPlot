

# File RectMaterial.hpp

[**File List**](files.md) **>** [**materials**](dir_c94e933d4aa9b037e187c1fb93a79d8a.md) **>** [**RectMaterial.hpp**](RectMaterial_8hpp.md)

[Go to the documentation of this file](RectMaterial_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/materials/DataTextureMaterial.hpp"
#include "QAccelPlot/materials/internal/CategoryColorTexture.hpp"

#include <QSGGeometry>

namespace QAccelPlot {

class RectMaterial : public DataTextureMaterial {
public:
    RectMaterial();

    QSGMaterialType* type() const override;
    QSGMaterialShader* createShader(QSGRendererInterface::RenderMode) const override;

    static const QSGGeometry::AttributeSet& attributeSet();

    float rectCount{0.0f};              
    QVector2D minimumSize{0.0f, 0.0f};  
    float borderWidth{0.0f};            
    QColor borderColor{Qt::black};      
    QColor hoverColor{Qt::transparent}; 
    float hoveredIndex{-1.0f};          
    float antialiasing{0.0f};           
    Internal::CategoryColorTexture categoryColors;

protected:
    int compareExtra(const QSGMaterial* other) const override;
};

} // namespace QAccelPlot
```


