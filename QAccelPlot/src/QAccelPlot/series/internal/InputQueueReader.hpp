//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QObject>
#include <QTimer>

#include <functional>
#include <memory>

QT_FORWARD_DECLARE_CLASS(QQuickItem)

namespace QAccelPlot::Internal {

/// \brief Decides when a series reads its input queue: once per frame while data arrives, on a timer otherwise.
///
/// The producer can't signal new data without waiting, so the queue has to be checked. The series calls
/// \c read() from its \c updatePolish(), so the read data, and the axes that follow it, are drawn in the same frame.
class InputQueueReader : public QObject {
    Q_OBJECT

public:
    /// \brief Moves the unread items to the series. Returns \c false when there were none.
    using Drain = std::function<bool()>;

    /// \brief Constructs the reader for \a item, which becomes its parent.
    explicit InputQueueReader(QQuickItem* item);

    /// \brief Reads with \a drain from now on. An empty one stops reading.
    void setDrain(Drain drain);
    /// \brief Reads the queue now and schedules the next time.
    void read();

private:
    void scheduleNextRead(bool dataArrives);

    QQuickItem* item_;
    // Shared, so that a signal handler can replace the drain function while it runs.
    std::shared_ptr<Drain> drain_;
    QTimer timer_;
};

} // namespace QAccelPlot::Internal
