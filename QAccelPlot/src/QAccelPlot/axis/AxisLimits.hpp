//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief Range an axis' viewport range must stay inside, grouped as the Axis \c limits property, e.g.
/// <tt>limits.lowerBound: 0</tt>.
///
/// Each bound is optional; an unset bound doesn't limit its end. Every change of the viewport range is kept inside
/// the limits: panning stops at a bound keeping the span, and zooming out stops when the viewport range spans the
/// limits. A viewport range whose span fits within the limits keeps its span and is shifted inside them; one whose
/// span exceeds the limits becomes the limits. A viewport range set from code is clamped once control returns to the
/// event loop, so the order of the assignments doesn't matter, and the viewport range is clamped again whenever a
/// bound changes.
///
/// Bounds limit values whatever the axis direction: a reversed viewport range keeps its direction. Equal bounds pin
/// the viewport range to the range \c Axis::rescaleToData() shows for that value. A \c lowerBound above
/// \c upperBound makes both ineffective, with a warning. While the axis uses a log scale, a bound at or below zero is
/// ignored. To follow the data, bind a bound to a series' grid edges or to the axis' \c dataMin and \c dataMax; the
/// latter scans the series' records on each data update unless their data ranges are passed with the data. With an
/// aspect lock (\c Axis::aspectAxis), the limits win and the lock keeps its ratio: zooming out stops when the first
/// axis in the locked group spans its limits.
///
/// \sa Axis
class AxisLimits : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Smallest value the viewport range may show. Default: unset.
    ///
    /// Reads NaN while unset; assign \c undefined to unset it. Infinite values are rejected.
    Q_PROPERTY(qreal lowerBound READ lowerBound WRITE setLowerBound RESET resetLowerBound NOTIFY lowerBoundChanged)
    /// \brief Largest value the viewport range may show. Default: unset.
    ///
    /// Reads NaN while unset; assign \c undefined to unset it. Infinite values are rejected.
    Q_PROPERTY(qreal upperBound READ upperBound WRITE setUpperBound RESET resetUpperBound NOTIFY upperBoundChanged)

public:
    /// \brief Constructs unset limits owned by \a parent.
    explicit AxisLimits(QObject* parent = nullptr);

    /// \brief Returns the lower bound, or NaN while it is unset.
    qreal lowerBound() const;
    /// \brief Sets the lower bound to \a bound; NaN unsets it and an infinite value is rejected with a warning.
    void setLowerBound(qreal bound);
    /// \brief Unsets the lower bound.
    void resetLowerBound();

    /// \brief Returns the upper bound, or NaN while it is unset.
    qreal upperBound() const;
    /// \brief Sets the upper bound to \a bound; NaN unsets it and an infinite value is rejected with a warning.
    void setUpperBound(qreal bound);
    /// \brief Unsets the upper bound.
    void resetUpperBound();

    /// \brief Returns whether both bounds are set and \c lowerBound is above \c upperBound, which makes both ineffective.
    bool isInverted() const;

signals:
    /// \brief Emitted when the lowerBound property changes.
    void lowerBoundChanged();
    /// \brief Emitted when the upperBound property changes.
    void upperBoundChanged();

private:
    // Sets bound to value unless value is infinite; returns whether it changed.
    bool setBound(qreal& bound, qreal value, const char* name);
    // Warns when a change made the bounds inverted.
    void warnIfInverted(bool wasInverted) const;

    qreal lowerBound_;
    qreal upperBound_;
};

} // namespace QAccelPlot
