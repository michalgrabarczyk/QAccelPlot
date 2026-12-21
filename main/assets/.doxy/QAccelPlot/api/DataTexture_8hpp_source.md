

# File DataTexture.hpp

[**File List**](files.md) **>** [**materials**](dir_c94e933d4aa9b037e187c1fb93a79d8a.md) **>** [**DataTexture.hpp**](DataTexture_8hpp.md)

[Go to the documentation of this file](DataTexture_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QImage>
#include <QSGTexture>

#include <cstddef>
#include <cstdint>
#include <memory>

QT_FORWARD_DECLARE_CLASS(QQuickWindow)

namespace QAccelPlot {

class DataTexture {
public:
    DataTexture() = default;
    explicit DataTexture(std::unique_ptr<QSGTexture> texture);

    void upload(QQuickWindow* window, const float* data, int floatCount);
    void uploadBytes(QQuickWindow* window, const std::uint8_t* data, int byteCount);

    QSGTexture* texture() const;

private:
    // Uploads byteCount bytes from data into texels of four bytes each.
    void uploadTexels(QQuickWindow* window, const void* data, std::size_t byteCount);

    std::unique_ptr<QSGTexture> texture_;
    QImage imageBuffer_;
    bool warnedAboutTextureSize_{false};
};

} // namespace QAccelPlot
```


