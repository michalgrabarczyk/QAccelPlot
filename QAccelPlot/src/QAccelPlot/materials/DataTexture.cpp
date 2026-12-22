//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/DataTexture.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/internal/MaxTextureSize.hpp"
#include "QAccelPlot/materials/internal/DataTextureLayout.hpp"
#include "QAccelPlot/materials/internal/DataTextureUpload.hpp"
#include "QAccelPlot/materials/internal/DataTextureUploadTotals.hpp"

#include <QColorSpace>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace QAccelPlot {

DataTexture::DataTexture(std::unique_ptr<QSGTexture> texture)
    : texture_(std::move(texture))
{
}

void DataTexture::upload(QQuickWindow* window, const float* data, const int floatCount, const int reservedFloatCount, const int ringStart)
{
    if (floatCount <= 0) {
        return;
    }
    uploadTexels(window, data, static_cast<std::size_t>(floatCount) * sizeof(float), reservedFloatCount, ringStart);
}

void DataTexture::uploadBytes(QQuickWindow* window, const std::uint8_t* data, const int byteCount)
{
    if (byteCount <= 0) {
        return;
    }
    uploadTexels(window, data, static_cast<std::size_t>(byteCount), 0, 0);
}

bool DataTexture::write(QQuickWindow* window, const int firstFloat, const float* data, const int floatCount)
{
    const auto width = imageBuffer_.width();
    const auto capacity = static_cast<qint64>(width) * imageBuffer_.height();
    if (!window || !texture_ || !Internal::partialDataTextureUploads() || firstFloat < 0 || floatCount < 0
        || static_cast<qint64>(firstFloat) + floatCount > capacity) {
        return false;
    }
    if (floatCount == 0) {
        return true;
    }

    memcpy(imageBuffer_.bits() + static_cast<std::size_t>(firstFloat) * sizeof(float), data, static_cast<std::size_t>(floatCount) * sizeof(float));
    const auto firstRow = firstFloat / width;
    const auto rowCount = (firstFloat + floatCount - 1) / width - firstRow + 1;
    Internal::uploadDataTexture(texture_, window, imageBuffer_, firstRow, rowCount);
    Internal::recordDataTextureUpload(static_cast<std::int64_t>(rowCount) * imageBuffer_.bytesPerLine());
    return true;
}

QSGTexture* DataTexture::texture() const
{
    return texture_.get();
}

void DataTexture::uploadTexels(QQuickWindow* window, const void* data, const std::size_t byteCount, const int reservedTexelCount, const int ringStart)
{
    if (!window) {
        return;
    }

    const auto texelCount = static_cast<int>((byteCount + sizeof(float) - 1) / sizeof(float));
    const auto maxSize = Internal::maxTextureSize(window);
    const auto texWidth = Internal::dataTextureWidth(maxSize);
    const auto dataRows = Internal::dataTextureHeight(texelCount, texWidth);
    const auto reservedRows = Internal::partialDataTextureUploads() ? Internal::dataTextureHeight(reservedTexelCount, texWidth) : 0;
    const auto texHeight = std::max(dataRows, std::min(reservedRows, maxSize));
    if (texHeight > maxSize && !warnedAboutTextureSize_) {
        warnedAboutTextureSize_ = true;
        qCWarning(lcQAccelPlot) << "DataTexture: data texture height" << texHeight << "(for" << texelCount << "texels) exceeds the GPU limit of" << maxSize
                                << "; the series may render incorrectly. Reduce the number of points or rectangles.";
    }

    // Reuse QImage storage across frames. The upload helper either updates the
    // scene-graph texture in place or recreates it through public Qt API,
    // depending on the configured build mode.
    const auto dimensionsChanged = imageBuffer_.width() != texWidth || imageBuffer_.height() != texHeight;
    if (dimensionsChanged) {
        imageBuffer_ = QImage(texWidth, texHeight, QImage::Format_RGBA8888_Premultiplied);
        imageBuffer_.setColorSpace(QColorSpace());
    }

    if (imageBuffer_.isNull()) {
        return;
    }

    const auto* bytes = static_cast<const std::uint8_t*>(data);
    const auto wrappedBytes = static_cast<std::size_t>(ringStart) * sizeof(float);
    memcpy(imageBuffer_.bits() + wrappedBytes, bytes, byteCount - wrappedBytes);
    memcpy(imageBuffer_.bits(), bytes + (byteCount - wrappedBytes), wrappedBytes);

    if (dimensionsChanged) {
        const auto tailBytes = imageBuffer_.sizeInBytes() - static_cast<qsizetype>(byteCount);
        if (tailBytes > 0) {
            memset(imageBuffer_.bits() + byteCount, 0, static_cast<size_t>(tailBytes));
        }
    }

    Internal::uploadDataTexture(texture_, window, imageBuffer_, 0, dataRows);
    Internal::recordDataTextureUpload(static_cast<std::int64_t>(byteCount));
}

} // namespace QAccelPlot
