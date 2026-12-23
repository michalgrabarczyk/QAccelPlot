

# File CategoryColorTexture.hpp

[**File List**](files.md) **>** [**internal**](dir_3c3be61dbf90c69b9ad6cd32d23f3e24.md) **>** [**CategoryColorTexture.hpp**](CategoryColorTexture_8hpp.md)

[Go to the documentation of this file](CategoryColorTexture_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QSGMaterialShader>

#include <vector>

QT_FORWARD_DECLARE_CLASS(QQuickWindow)
QT_FORWARD_DECLARE_CLASS(QSGTexture)

namespace QAccelPlot::Internal {

class CategoryColorTexture {
public:
    struct SlotColors {
        QColor fill;   
        QColor border; 
    };

    CategoryColorTexture() = default;
    ~CategoryColorTexture();

    CategoryColorTexture(const CategoryColorTexture&) = delete;
    CategoryColorTexture& operator=(const CategoryColorTexture&) = delete;

    void upload(QQuickWindow* window, const std::vector<SlotColors>& slotColors);
    void commit(QSGMaterialShader::RenderState& state, QSGTexture** texture);
    qint64 comparisonKey() const;

private:
    QSGTexture* texture_{nullptr};
    // The uploaded colors, two per slot.
    std::vector<QRgb> texels_;
};

} // namespace QAccelPlot::Internal
```


