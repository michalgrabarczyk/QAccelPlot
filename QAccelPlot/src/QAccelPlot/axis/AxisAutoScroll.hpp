//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief Scrolling of an axis with the newest data, grouped as the Axis \c autoScroll property, e.g.
/// <tt>autoScroll.span: 20</tt>.
///
/// While \c span is set and \c paused is \c false, the viewport range ends at the newest value, the largest of the
/// axis' data range, and moves there on every data update, whatever the series and however its data was set. It does
/// so before the data covers a full span too. A viewport range set from code, also by \c Axis::rescaleToData(), is
/// replaced on the next data update. A reversed viewport range stays reversed. Without data, the viewport is kept.
///
/// \c Axis::rangePadding leaves a gap after the newest value, a fraction of the visible span of data and added to it.
///
/// Panning and a rectangle zoom, also through \c PlotView::zoomToRect(), set \c paused. The mouse wheel changes the
/// visible span of data, and the gap with it, and keeps scrolling. A double-click clears \c paused and restores
/// \c span instead of fitting the data. While the user drags a zoom rectangle, the viewport waits.
///
/// Wins over \c Axis::autoRescale, also while paused, and logs a warning when both are set. Has no effect on an axis
/// with a log scale, which logs a warning too. The \c Axis::limits still apply, so the viewport range may end before
/// or after the newest value. A gap past a bound is dropped without moving the older end.
///
/// \sa Axis
class AxisAutoScroll : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Visible span of data in data units; setting it turns scrolling on. Default: unset.
    ///
    /// Not changed by zooming. Reads NaN while unset; assign \c undefined to unset it, which keeps the viewport. Zero,
    /// negative, and infinite values are rejected.
    Q_PROPERTY(qreal span READ span WRITE setSpan RESET resetSpan NOTIFY spanChanged)
    /// \brief Whether the viewport stays where it is instead of following the newest data. Default: \c false.
    ///
    /// Clearing it moves the viewport to the newest value at once, with the visible span it had before the pause.
    Q_PROPERTY(bool paused READ paused WRITE setPaused NOTIFY pausedChanged)

public:
    /// \brief Constructs an object with an unset span owned by \a parent.
    explicit AxisAutoScroll(QObject* parent = nullptr);

    /// \brief Returns the configured visible span, or NaN while it is unset.
    qreal span() const;
    /// \brief Sets the visible span to \a span; NaN unsets it and a value that is not positive and finite is rejected with a warning.
    void setSpan(qreal span);
    /// \brief Unsets the span, which turns scrolling off.
    void resetSpan();

    /// \brief Returns whether scrolling is paused.
    bool paused() const;
    /// \brief Pauses or resumes scrolling.
    void setPaused(bool paused);

signals:
    /// \brief Emitted when the span property changes.
    void spanChanged();
    /// \brief Emitted when the paused property changes.
    void pausedChanged();

private:
    qreal span_;
    bool paused_{false};
};

} // namespace QAccelPlot
