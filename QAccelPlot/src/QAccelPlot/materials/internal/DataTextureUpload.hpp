//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtCore/qglobal.h>

#include <memory>

QT_FORWARD_DECLARE_CLASS(QImage)
QT_FORWARD_DECLARE_CLASS(QQuickWindow)
QT_FORWARD_DECLARE_CLASS(QSGTexture)

namespace QAccelPlot::Internal {

/// \brief Returns whether this build can upload some rows of a data texture, which needs the private Qt API.
bool partialDataTextureUploads();

/// \brief Uploads \a rowCount rows of \a image from \a firstRow on to the live-data texture using the configured Qt API path.
///
/// The other rows keep their content on the GPU, which is undefined after the image size changed.
/// Without partial uploads, the whole image is uploaded.
void uploadDataTexture(std::unique_ptr<QSGTexture>& texture, QQuickWindow* window, const QImage& image, int firstRow, int rowCount);

} // namespace QAccelPlot::Internal
