//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/internal/RowUploadTexture.hpp"

#if QACCELPLOT_USE_QT_PRIVATE_API

#include "QAccelPlot/QAccelPlotLogging.hpp"

#include <QByteArray>

// QRhi is semi-public from Qt 6.6 and private before.
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
#include <rhi/qrhi.h>
#else
#include <QtGui/private/qrhi_p.h>
#endif

#include <algorithm>

namespace QAccelPlot::Internal {

namespace {

// Describes the upload of rows [first, last) of image to the same rows of a texture of its size.
QRhiTextureUploadEntry rowsUpload(const QImage& image, const int first, const int last)
{
    const auto rowCount = last - first;
    if (rowCount == image.height()) {
        return {0, 0, QRhiTextureSubresourceUploadDescription{image}};
    }
    // The bytes are copied, because an upload that keeps a reference to the image would make the
    // owner's next write to it copy all rows.
    const auto* bytes = reinterpret_cast<const char*>(image.constScanLine(first));
    auto description = QRhiTextureSubresourceUploadDescription{QByteArray{bytes, static_cast<qsizetype>(rowCount) * image.bytesPerLine()}};
    description.setSourceSize({image.width(), rowCount});
    description.setDestinationTopLeft({0, first});
    return {0, 0, description};
}

} // namespace

RowUploadTexture::RowUploadTexture() = default;

RowUploadTexture::~RowUploadTexture() = default;

void RowUploadTexture::setImage(const QImage& image, const int firstRow, const int rowCount)
{
    if (image.size() != size_) {
        changedRows_.clear();
        size_ = image.size();
    }
    image_ = image;

    // Joins the changed rows with those they touch, so no row is uploaded twice.
    auto rows = Rows{firstRow, firstRow + rowCount};
    const auto joined = std::remove_if(changedRows_.begin(), changedRows_.end(), [&rows](const Rows& other) {
        if (other.last < rows.first || other.first > rows.last) {
            return false;
        }
        rows = {std::min(rows.first, other.first), std::max(rows.last, other.last)};
        return true;
    });
    changedRows_.erase(joined, changedRows_.end());
    changedRows_.push_back(rows);
}

qint64 RowUploadTexture::comparisonKey() const
{
    return qint64(this);
}

QRhiTexture* RowUploadTexture::rhiTexture() const
{
    return texture_.get();
}

QSize RowUploadTexture::textureSize() const
{
    return size_;
}

bool RowUploadTexture::hasAlphaChannel() const
{
    return true;
}

bool RowUploadTexture::hasMipmaps() const
{
    return false;
}

void RowUploadTexture::commitTextureOperations(QRhi* rhi, QRhiResourceUpdateBatch* resourceUpdates)
{
    if (changedRows_.empty()) {
        return;
    }
    if (ensureTexture(rhi)) {
        auto entries = std::vector<QRhiTextureUploadEntry>{};
        for (const auto& rows : changedRows_) {
            entries.push_back(rowsUpload(image_, rows.first, rows.last));
        }
        auto description = QRhiTextureUploadDescription{};
        description.setEntries(entries.cbegin(), entries.cend());
        resourceUpdates->uploadTexture(texture_.get(), description);
    }
    changedRows_.clear();
    image_ = QImage{};
}

bool RowUploadTexture::ensureTexture(QRhi* rhi)
{
    if (texture_ && texture_->pixelSize() == size_) {
        return true;
    }
    if (texture_) {
        texture_->setPixelSize(size_);
    } else {
        texture_.reset(rhi->newTexture(QRhiTexture::RGBA8, size_));
    }
    if (!texture_->create()) {
        qCWarning(lcQAccelPlot) << "Failed to create a data texture of" << size_;
        texture_.reset();
        return false;
    }
    return true;
}

} // namespace QAccelPlot::Internal

#endif
