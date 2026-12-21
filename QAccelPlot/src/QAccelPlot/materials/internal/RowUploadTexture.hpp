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

/// \brief RGBA8888 texture that uploads only the rows of its image that changed.
///
/// Changes accumulate until the scene graph commits the texture, in any order and at any rows, such
/// as at both ends of a ring. Only builds with the private Qt API define it. Like every
/// \c QSGTexture, it is used and destroyed on the render thread.
class RowUploadTexture final : public QSGTexture {
public:
    RowUploadTexture();
    ~RowUploadTexture() override;

    /// \brief Replaces the image with \a image, in which \a rowCount rows from \a firstRow on changed since the last call.
    ///
    /// The other rows are not uploaded. After a change of the image size, their content on the GPU is
    /// undefined until they change too.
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
