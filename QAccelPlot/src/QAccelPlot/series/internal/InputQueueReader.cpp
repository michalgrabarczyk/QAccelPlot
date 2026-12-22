//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/InputQueueReader.hpp"

#include <QQuickItem>
#include <QQuickWindow>

#include <chrono>
#include <utility>

namespace QAccelPlot::Internal {

namespace {

// Longer than a frame at 60 Hz, so it doesn't fire between frames, but short enough to look immediate.
constexpr auto kIdleInterval = std::chrono::milliseconds{20};
// Reads without a frame when the requested one doesn't come, for example because the window was just hidden.
constexpr auto kFrameTimeout = std::chrono::milliseconds{100};

} // namespace

InputQueueReader::InputQueueReader(QQuickItem* item)
    : QObject(item)
    , item_(item)
{
    timer_.setSingleShot(true);
    connect(&timer_, &QTimer::timeout, this, &InputQueueReader::read);
}

void InputQueueReader::setDrain(Drain drain)
{
    if (!drain) {
        drain_.reset();
        timer_.stop();
        return;
    }
    drain_ = std::make_shared<Drain>(std::move(drain));
    scheduleNextRead(false);
}

void InputQueueReader::read()
{
    if (!drain_) {
        return;
    }
    const auto drain = drain_;
    const auto dataArrives = (*drain)();
    if (drain == drain_) {
        scheduleNextRead(dataArrives);
    }
}

void InputQueueReader::scheduleNextRead(const bool dataArrives)
{
    if (!dataArrives || !item_->isVisible()) {
        timer_.start(kIdleInterval);
        return;
    }
    // Queued, because polish() during updatePolish() would run in the current frame again.
    QMetaObject::invokeMethod(item_, &QQuickItem::polish, Qt::QueuedConnection);
    const auto* window = item_->window();
    timer_.start(window && window->isExposed() ? kFrameTimeout : kIdleInterval);
}

} // namespace QAccelPlot::Internal
