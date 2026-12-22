//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/DataTextureUpload.hpp"

#include <QImage>
#include <QQuickWindow>
#include <QSGTexture>

#if QACCELPLOT_USE_QT_PRIVATE_API
#include "QAccelPlot/materials/internal/RowUploadTexture.hpp"
#endif

namespace QAccelPlot::Internal {

bool partialDataTextureUploads()
{
    return QACCELPLOT_USE_QT_PRIVATE_API != 0;
}

void uploadDataTexture(
    std::unique_ptr<QSGTexture>& texture, QQuickWindow* window, const QImage& image, [[maybe_unused]] const int firstRow, [[maybe_unused]] const int rowCount)
{
    if (!window || image.isNull()) {
        return;
    }

#if QACCELPLOT_USE_QT_PRIVATE_API
    if (!texture) {
        texture = std::make_unique<RowUploadTexture>();
    }
    static_cast<RowUploadTexture*>(texture.get())->setImage(image, firstRow, rowCount);
#else
    texture.reset(window->createTextureFromImage(image));
#endif
}

} // namespace QAccelPlot::Internal
