//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

QT_FORWARD_DECLARE_CLASS(QQuickWindow)

namespace QAccelPlot::Internal {

/// \brief Returns the largest texture width and height, in pixels, that \a window's GPU supports.
///
/// Asks Qt's RHI in builds with the private Qt API. Without it, asks OpenGL on the render thread
/// while the window's context is current, and returns the limit last read there on other threads.
/// Falls back to 8192 on other backends, or before OpenGL was first asked.
/// \c QACCELPLOT_MAX_TEXTURE_SIZE lowers the result, for example to exercise capacity limits.
int maxTextureSize(QQuickWindow* window);

} // namespace QAccelPlot::Internal
