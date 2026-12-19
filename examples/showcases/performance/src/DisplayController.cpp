//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "DisplayController.hpp"

#include "DisplayOptions.hpp"

#include <QQmlProperty>
#include <QQuickWindow>
#include <QScreen>
#include <QSurfaceFormat>

namespace QAccelPlotExample {

DisplayController::DisplayController(QQuickWindow* window, QObject* root)
    : QObject(window)
    , window_(window)
    , root_(root)
    , refreshPeriodNanoseconds_(QAccelPlotExample::refreshPeriodNanoseconds(window->screen() ? window->screen()->refreshRate() : 0.0))
    , vsync_(root->property("vsync").toBool())
{
    QQmlProperty(root, QStringLiteral("vsync")).connectNotifySignal(this, SLOT(onRootVsyncChanged()));
    watchScreen(window->screen());
    connect(window, &QWindow::screenChanged, this, [this](QScreen* screen) {
        watchScreen(screen);
        updateRefreshPeriod();
    });
}

bool DisplayController::vsync() const
{
    return vsync_;
}

std::int64_t DisplayController::refreshPeriodNanoseconds() const
{
    return refreshPeriodNanoseconds_;
}

void DisplayController::onRootVsyncChanged()
{
    const auto vsync = root_->property("vsync").toBool();
    if (vsync == vsync_) {
        return;
    }
    // The change arrives while the window delivers the switch's mouse release. Destroying the
    // native window inside its own event handler is unsafe, so apply it once that returns.
    QMetaObject::invokeMethod(this, [this, vsync]() { applyVsync(vsync); }, Qt::QueuedConnection);
}

void DisplayController::applyVsync(const bool vsync)
{
    if (vsync == vsync_ || vsync != root_->property("vsync").toBool()) {
        return;
    }
    // Qt reads the swap interval only when it creates the window's swap chain, and it creates
    // one per native window. Re-creating the native window keeps the scene graph, so the series
    // keep their GPU buffers.
    auto format = window_->requestedFormat();
    format.setSwapInterval(vsync ? 1 : 0);
    const auto visibility = window_->visibility();
    window_->destroy();
    window_->setFormat(format);
    window_->setVisibility(visibility);
    vsync_ = vsync;
    emit vsyncChanged(vsync);
}

void DisplayController::watchScreen(QScreen* screen)
{
    if (screen_) {
        disconnect(screen_, &QScreen::refreshRateChanged, this, nullptr);
    }
    screen_ = screen;
    if (screen_) {
        connect(screen_, &QScreen::refreshRateChanged, this, &DisplayController::updateRefreshPeriod);
    }
}

void DisplayController::updateRefreshPeriod()
{
    const auto period = QAccelPlotExample::refreshPeriodNanoseconds(screen_ ? screen_->refreshRate() : 0.0);
    if (period != refreshPeriodNanoseconds_) {
        refreshPeriodNanoseconds_ = period;
        emit refreshPeriodChanged(period);
    }
}

} // namespace QAccelPlotExample
