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

/// \brief Series data uploaded to the GPU as an RGBA8888 texture, one float per texel.
///
/// Materials hold it through a \c std::shared_ptr, so several nodes of one series can sample the
/// same upload. It is created and destroyed on the render thread, like the materials holding it.
class DataTexture {
public:
    /// \brief Constructs an empty data texture; \c texture() stays \c nullptr until the first upload.
    DataTexture() = default;
    /// \brief Wraps the existing \a texture, for example in tests.
    explicit DataTexture(std::unique_ptr<QSGTexture> texture);

    /// \brief Uploads \a floatCount raw floats from \a data, reusing GPU and CPU buffers where possible.
    ///
    /// Does nothing when \a window is \c nullptr or \a floatCount is not positive. The texture gets room for
    /// \a reservedFloatCount floats when that is more, so that \c write() can add floats after the uploaded ones.
    /// Without partial uploads, there is no room to use and the reservation is ignored.
    ///
    /// The texture can hold the floats as a ring: they start at texel \a ringStart, less than \a floatCount,
    /// and continue at texel 0 after texel \a floatCount - 1.
    void upload(QQuickWindow* window, const float* data, int floatCount, int reservedFloatCount = 0, int ringStart = 0);
    /// \brief Uploads \a byteCount bytes from \a data, four per texel, in the layout of \c upload().
    ///
    /// Does nothing when \a window is \c nullptr or \a byteCount is not positive.
    void uploadBytes(QQuickWindow* window, const std::uint8_t* data, int byteCount);

    /// \brief Overwrites the \a floatCount texels from \a firstFloat on with \a data and uploads the texture rows they touch.
    ///
    /// Returns \c false, changing nothing, when the floats don't fit the texture or the build has no partial
    /// uploads; the caller then uploads all data. Several writes between two frames upload each touched row once.
    bool write(QQuickWindow* window, int firstFloat, const float* data, int floatCount);

    /// \brief Returns the texture the shaders sample, or \c nullptr before the first successful upload.
    QSGTexture* texture() const;

private:
    // Uploads byteCount bytes from data into texels of four bytes each, with room for reservedTexelCount texels.
    // The first byte goes to texel ringStart, as in upload().
    void uploadTexels(QQuickWindow* window, const void* data, std::size_t byteCount, int reservedTexelCount, int ringStart);

    std::unique_ptr<QSGTexture> texture_;
    QImage imageBuffer_;
    bool warnedAboutTextureSize_{false};
};

} // namespace QAccelPlot
