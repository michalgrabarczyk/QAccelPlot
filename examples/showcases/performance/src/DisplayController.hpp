//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QObject>

#include <cstdint>

class QQuickWindow;
class QScreen;

namespace QAccelPlotExample {

/// \brief Applies the lab's vsync setting to its window and reports the screen's refresh period.
///
/// Follows the \c vsync property of the QML root: a change re-creates the native window, so
/// that Qt builds a new swap chain with the new swap interval.
class DisplayController final : public QObject {
    Q_OBJECT

public:
    /// \brief Watches \a root's \c vsync property and applies it to \a window.
    ///
    /// \a window must already present with the root's current setting.
    DisplayController(QQuickWindow* window, QObject* root);

    /// \brief Returns whether the window presents in step with the display's refresh.
    bool vsync() const;

    /// \brief Returns the time between two refreshes of the window's screen, in nanoseconds.
    std::int64_t refreshPeriodNanoseconds() const;

signals:
    /// \brief Emitted after the window starts presenting with the new setting \a vsync.
    void vsyncChanged(bool vsync);

    /// \brief Emitted when the window moves to a screen with another refresh rate, or the
    /// screen's rate changes.
    void refreshPeriodChanged(std::int64_t refreshPeriodNanoseconds);

private slots:
    void onRootVsyncChanged();

private:
    void applyVsync(bool vsync);
    void watchScreen(QScreen* screen);
    void updateRefreshPeriod();

    QQuickWindow* window_;
    QObject* root_;
    QScreen* screen_{nullptr};
    std::int64_t refreshPeriodNanoseconds_;
    bool vsync_;
};

} // namespace QAccelPlotExample
