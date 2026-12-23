

# File RowUploadTexture.hpp

[**File List**](files.md) **>** [**internal**](dir_3c3be61dbf90c69b9ad6cd32d23f3e24.md) **>** [**RowUploadTexture.hpp**](RowUploadTexture_8hpp.md)

[Go to the documentation of this file](RowUploadTexture_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QImage>
#include <QSGTexture>

#include <memory>
#include <vector>

namespace QAccelPlot::Internal {

class RowUploadTexture final : public QSGTexture {
public:
    RowUploadTexture();
    ~RowUploadTexture() override;

    void setImage(const QImage& image, int firstRow, int rowCount);

    qint64 comparisonKey() const override;
    QRhiTexture* rhiTexture() const override;
    QSize textureSize() const override;
    bool hasAlphaChannel() const override;
    bool hasMipmaps() const override;
    void commitTextureOperations(QRhi* rhi, QRhiResourceUpdateBatch* resourceUpdates) override;

private:
    // Rows [first, last) that changed.
    struct Rows {
        int first;
        int last;
    };

    // Brings the GPU texture to the size of the image. Returns false when the GPU can't create it.
    bool ensureTexture(QRhi* rhi);

    std::unique_ptr<QRhiTexture> texture_;
    QSize size_;
    // Held only until the next commit, so that its owner can then write to it without copying it.
    QImage image_;
    std::vector<Rows> changedRows_;
};

} // namespace QAccelPlot::Internal
```


