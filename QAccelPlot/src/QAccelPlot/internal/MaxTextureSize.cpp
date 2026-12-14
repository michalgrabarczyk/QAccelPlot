//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/MaxTextureSize.hpp"

#include <QQuickWindow>
#include <QSGRendererInterface>

// QRhi is semi-public from Qt 6.6 and private before, but its header is only on the include path
// through the private Qt modules either way.
#if QACCELPLOT_USE_QT_PRIVATE_API
#define QACCELPLOT_CAN_QUERY_RHI 1
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
#include <rhi/qrhi.h>
#else
#include <QtGui/private/qrhi_p.h>
#endif
#else
#define QACCELPLOT_CAN_QUERY_RHI 0
#endif

#if !QACCELPLOT_CAN_QUERY_RHI && QT_CONFIG(opengl)
#define QACCELPLOT_CAN_QUERY_OPENGL 1
#include <QOpenGLContext>
#include <QOpenGLFunctions>

#include <atomic>
#else
#define QACCELPLOT_CAN_QUERY_OPENGL 0
#endif

#include <algorithm>

namespace QAccelPlot::Internal {

namespace {

constexpr auto kFallbackMaxTextureSize = 8192;

#if QACCELPLOT_CAN_QUERY_OPENGL
/// \brief Returns the OpenGL texture limit of \a window, or 0 if it is not known yet.
///
/// OpenGL can only be asked on the render thread, while the window's context is current, as it is
/// during updatePaintNode(). Other threads get the limit last read there.
int openGlMaxTextureSize(QQuickWindow* window, QSGRendererInterface* rendererInterface)
{
    static auto lastLimit = std::atomic<int>{0};
    const auto* windowContext = static_cast<QOpenGLContext*>(rendererInterface->getResource(window, QSGRendererInterface::OpenGLContextResource));
    auto* currentContext = QOpenGLContext::currentContext();
    if (windowContext && windowContext == currentContext) {
        auto limit = GLint{0};
        currentContext->functions()->glGetIntegerv(GL_MAX_TEXTURE_SIZE, &limit);
        if (limit > 0) {
            lastLimit.store(limit, std::memory_order_relaxed);
            return limit;
        }
    }
    return lastLimit.load(std::memory_order_relaxed);
}
#endif

int gpuMaxTextureSize(QQuickWindow* window)
{
    auto* rendererInterface = window ? window->rendererInterface() : nullptr;
    if (!rendererInterface) {
        return kFallbackMaxTextureSize;
    }
#if QACCELPLOT_CAN_QUERY_RHI
    if (const auto* rhi = static_cast<QRhi*>(rendererInterface->getResource(window, QSGRendererInterface::RhiResource))) {
        return rhi->resourceLimit(QRhi::TextureSizeMax);
    }
#elif QACCELPLOT_CAN_QUERY_OPENGL
    if (rendererInterface->graphicsApi() == QSGRendererInterface::OpenGL) {
        if (const auto limit = openGlMaxTextureSize(window, rendererInterface); limit > 0) {
            return limit;
        }
    }
#endif
    return kFallbackMaxTextureSize;
}

} // namespace

int maxTextureSize(QQuickWindow* window)
{
    static const auto overrideSize = qEnvironmentVariableIntValue("QACCELPLOT_MAX_TEXTURE_SIZE");
    const auto gpuSize = gpuMaxTextureSize(window);
    return overrideSize > 0 ? std::min(overrideSize, gpuSize) : gpuSize;
}

} // namespace QAccelPlot::Internal
