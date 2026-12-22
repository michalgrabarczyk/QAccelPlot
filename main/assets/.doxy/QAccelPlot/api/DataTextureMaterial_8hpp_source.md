

# File DataTextureMaterial.hpp

[**File List**](files.md) **>** [**materials**](dir_c94e933d4aa9b037e187c1fb93a79d8a.md) **>** [**DataTextureMaterial.hpp**](DataTextureMaterial_8hpp.md)

[Go to the documentation of this file](DataTextureMaterial_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/internal/GlowStyle.hpp"
#include "QAccelPlot/internal/ItemFade.hpp"
#include "QAccelPlot/materials/DataTexture.hpp"
#include "QAccelPlot/materials/internal/DataTextureStream.hpp"

#include <QColor>
#include <QMatrix4x4>
#include <QQuickWindow>
#include <QSGMaterial>
#include <QSGTexture>
#include <QVector2D>

#include <memory>

namespace QAccelPlot {

class DataTextureMaterial : public QSGMaterial {
public:
    DataTextureMaterial();
    ~DataTextureMaterial() override = default;

    int compare(const QSGMaterial* other) const override;

    static bool writeCommonUniforms(char* buf, int bufSize, const QMatrix4x4& matrix, const DataTextureMaterial* mat);

    void uploadTexture(QQuickWindow* window, const float* data, int floatCount, const Internal::DataTextureStream& stream = {});

    static void commitTexture(QSGMaterialShader::RenderState& state, int binding, QSGTexture** texture, const DataTexture* data);

    static const QSGGeometry::AttributeSet& vertexIndexAttributeSet();

    QSGTexture* sampledTexture() const;

private:
    // Uploads the changed floats of stream into the ring. Returns false when all data must be uploaded.
    bool writeChangedFloats(QQuickWindow* window, const float* data, int floatCount, const Internal::DataTextureStream& stream) const;

protected:
    virtual int compareExtra(const QSGMaterial* other) const;

public:
    QColor color{Qt::blue};                 
    QVector2D domainMin{0.0f, 0.0f};        
    QVector2D domainMax{1.0f, 1.0f};        
    QVector2D viewportSize{800.0f, 600.0f}; 
    float logScaleX{0.0f};                  
    float logScaleY{0.0f};                  
    float useVertexColor{0.0f};             
    std::shared_ptr<DataTexture> dataTexture;
    Internal::ItemFade itemFade;
    Internal::ItemTrail itemTrail;
    Internal::GlowStyle glow;
};

} // namespace QAccelPlot
```


