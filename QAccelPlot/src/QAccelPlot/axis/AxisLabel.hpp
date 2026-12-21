//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/TextLabel.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"

#include <QPointF>
#include <QPointer>
#include <QQmlComponent>

namespace QAccelPlot {

/// \brief Axis label and its placement, grouped as the \c label property of an Axis or a ColorBar, e.g.
/// <tt>label.text: "Time (s)"</tt>.
///
/// The axis label is painted inside its owner and clipped to it. On a ColorBar it is placed against the color strip
/// instead of an axis line. \c delegate replaces the label of an Axis or a ColorBar with a QML item.
///
/// \sa Axis, ColorBar
class AxisLabel : public TextLabel {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Position of the axis label along the axis or color strip. Default: \c Axis.Center.
    Q_PROPERTY(Axis::LabelAlignment alignment READ alignment WRITE setAlignment NOTIFY alignmentChanged)
    /// \brief Clockwise rotation of the axis label in degrees.
    ///
    /// Defaults to the owner's rotation: 0 on horizontal axes and color bars, -90 on a left axis, and 90 on a right
    /// axis and a vertical color bar. Assign \c undefined to return to it.
    Q_PROPERTY(qreal rotation READ rotation WRITE setRotation RESET resetRotation NOTIFY rotationChanged)
    /// \brief Pixel offset added to the axis label position after alignment and padding. Default: (0, 0).
    Q_PROPERTY(QPointF offset READ offset WRITE setOffset NOTIFY offsetChanged)
    /// \brief Optional component that replaces the painted axis label. Default: \c null.
    ///
    /// The owning Axis or ColorBar creates one instance as its child item, so \c parent is the owner and anchors,
    /// \c x, \c y, and \c rotation position it. The instance may extend beyond the owner. While a delegate is set,
    /// the owner paints no axis label and ignores \c alignment, \c rotation, \c offset, and \c padding.
    Q_PROPERTY(QQmlComponent* delegate READ delegate WRITE setDelegate NOTIFY delegateChanged)

public:
    /// \brief Constructs an axis label owned by \a parent.
    explicit AxisLabel(QObject* parent = nullptr);
    /// \brief Constructs an axis label with the owner's default \a color and \a padding, owned by \a parent.
    AxisLabel(const QColor& color, qreal padding, QObject* parent = nullptr);

    /// \brief Returns the position of the axis label along the axis.
    Axis::LabelAlignment alignment() const;
    /// \brief Sets the position of the axis label along the axis to \a alignment.
    void setAlignment(Axis::LabelAlignment alignment);

    /// \brief Returns the axis label rotation in degrees, including the side's default rotation.
    qreal rotation() const;
    /// \brief Sets the axis label rotation to \a degrees. A non-finite value restores the side's default rotation.
    void setRotation(qreal degrees);
    /// \brief Restores the side's default axis label rotation.
    void resetRotation();
    /// \brief Sets the rotation used while none is set to \a degrees. Called by the owning Axis when its side changes.
    void setDefaultRotation(qreal degrees);

    /// \brief Returns the pixel offset of the axis label.
    QPointF offset() const;
    /// \brief Sets the pixel offset of the axis label to \a offset.
    void setOffset(const QPointF& offset);

    /// \brief Returns the component that replaces the painted axis label, or \c nullptr.
    QQmlComponent* delegate() const;
    /// \brief Sets the component that replaces the painted axis label to \a delegate. \c nullptr restores the painted
    /// axis label.
    void setDelegate(QQmlComponent* delegate);

signals:
    /// \brief Emitted when the alignment property changes.
    void alignmentChanged();
    /// \brief Emitted when the rotation property changes.
    void rotationChanged();
    /// \brief Emitted when the offset property changes.
    void offsetChanged();
    /// \brief Emitted when the delegate property changes.
    void delegateChanged();

private:
    Axis::LabelAlignment alignment_{Axis::Center};
    Internal::ResettableValue<qreal> rotation_{0.0};
    QPointF offset_;
    QPointer<QQmlComponent> delegate_;
};

} // namespace QAccelPlot
