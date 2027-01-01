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

/// \brief Style of the line at Y = 0 or X = 0, exposed as the \c Grid.horizontalZeroLine and
/// \c Grid.verticalZeroLine grouped properties.
///
/// A zero line replaces the grid line at 0 and is drawn above the other grid lines and below the plot
/// border and the series. It is drawn whenever 0 is in the axis' viewport range, bounds included, even
/// without a tick there or with the grid hidden. A logarithmic axis has none.
///
/// \sa Grid
class ZeroLine : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Whether the zero line is drawn. Default: \c false.
    Q_PROPERTY(bool visible READ visible WRITE setVisible NOTIFY visibleChanged)
    /// \brief Color of the zero line. Default: \c Colors.dark.zeroLine.
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    /// \brief Width in pixels of the zero line, clamped to at least 0. Default: 2.
    ///
    /// A width of 0 hides the zero line and the grid line it replaces.
    Q_PROPERTY(qreal width READ width WRITE setWidth NOTIFY widthChanged)

public:
    /// \brief Constructs a ZeroLine with the given \a parent.
    explicit ZeroLine(QObject* parent = nullptr);

    /// \brief Returns \c true if the zero line is drawn.
    bool visible() const;
    /// \brief Sets whether the zero line is drawn to \a on.
    void setVisible(bool on);

    /// \brief Returns the zero line color.
    QColor color() const;
    /// \brief Sets the zero line color to \a color.
    void setColor(const QColor& color);

    /// \brief Returns the zero line width in pixels.
    qreal width() const;
    /// \brief Sets the zero line width to \a width pixels. Negative values are clamped to 0.
    void setWidth(qreal width);

signals:
    /// \brief Emitted when the visible property changes.
    void visibleChanged();
    /// \brief Emitted when the color property changes.
    void colorChanged();
    /// \brief Emitted when the width property changes.
    void widthChanged();

private:
    bool visible_{false};
    QColor color_{ColorPalette::dark().zeroLine};
    qreal width_{2.0};
};

} // namespace QAccelPlot
