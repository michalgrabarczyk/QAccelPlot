//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief Style of the lines at X = 0 and Y = 0, exposed as the \c Grid.zeroLine grouped property.
///
/// A zero line replaces the grid line at 0 and is drawn above the other grid lines and below the plot
/// border and the series. It is drawn whenever 0 is in the axis' viewport range, bounds included, even
/// without a tick there or with the grid hidden. A logarithmic axis has none.
///
/// \sa Grid
class ZeroLine : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Whether the zero lines are drawn in their own style. Default: \c false.
    Q_PROPERTY(bool visible READ visible WRITE setVisible NOTIFY visibleChanged)
    /// \brief Color of the zero lines. Default: \c Colors.dark.zeroLine.
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    /// \brief Width in pixels of the zero lines, clamped to at least 0. A width of 0 hides the zero lines and the grid lines they replace. Default: 2.
    Q_PROPERTY(qreal width READ width WRITE setWidth NOTIFY widthChanged)
    /// \brief Whether the line at Y = 0 is a zero line. Default: \c true.
    Q_PROPERTY(bool horizontalVisible READ horizontalVisible WRITE setHorizontalVisible NOTIFY horizontalVisibleChanged)
    /// \brief Whether the line at X = 0 is a zero line. Default: \c true.
    Q_PROPERTY(bool verticalVisible READ verticalVisible WRITE setVerticalVisible NOTIFY verticalVisibleChanged)

public:
    /// \brief Constructs a ZeroLine with the given \a parent.
    explicit ZeroLine(QObject* parent = nullptr);

    /// \brief Returns \c true if the zero lines are drawn in their own style.
    bool visible() const;
    /// \brief Sets whether the zero lines are drawn in their own style to \a on.
    void setVisible(bool on);

    /// \brief Returns the zero line color.
    QColor color() const;
    /// \brief Sets the zero line color to \a color.
    void setColor(const QColor& color);

    /// \brief Returns the zero line width in pixels.
    qreal width() const;
    /// \brief Sets the zero line width to \a width pixels. Negative values are clamped to 0.
    void setWidth(qreal width);

    /// \brief Returns \c true if the line at Y = 0 is a zero line.
    bool horizontalVisible() const;
    /// \brief Sets whether the line at Y = 0 is a zero line to \a on.
    void setHorizontalVisible(bool on);

    /// \brief Returns \c true if the line at X = 0 is a zero line.
    bool verticalVisible() const;
    /// \brief Sets whether the line at X = 0 is a zero line to \a on.
    void setVerticalVisible(bool on);

signals:
    /// \brief Emitted when the visible property changes.
    void visibleChanged();
    /// \brief Emitted when the color property changes.
    void colorChanged();
    /// \brief Emitted when the width property changes.
    void widthChanged();
    /// \brief Emitted when the horizontalVisible property changes.
    void horizontalVisibleChanged();
    /// \brief Emitted when the verticalVisible property changes.
    void verticalVisibleChanged();

private:
    bool visible_{false};
    QColor color_{ColorPalette::dark().zeroLine};
    qreal width_{2.0};
    bool horizontalVisible_{true};
    bool verticalVisible_{true};
};

} // namespace QAccelPlot
