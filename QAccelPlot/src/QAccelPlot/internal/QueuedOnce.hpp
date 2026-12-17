//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QMetaObject>
#include <QObject>

#include <utility>

namespace QAccelPlot::Internal {

/// \brief Calls \a function once control returns to the event loop of \a context, unless a call is already queued.
///
/// \a queued is true while a call waits; it is cleared before \a function runs, so \a function may queue the next
/// call. \a queued must live as long as \a context, such as a member of it. The call is dropped when \a context is
/// destroyed first.
template <typename Function> void invokeQueuedOnce(QObject* context, bool& queued, Function function)
{
    if (std::exchange(queued, true)) {
        return;
    }
    QMetaObject::invokeMethod(
        context,
        [&queued, function = std::move(function)]() mutable {
            queued = false;
            function();
        },
        Qt::QueuedConnection);
}

} // namespace QAccelPlot::Internal
