//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief Colors that override a colormap's ramp, grouped as the Colormap \c extremes property, e.g.
/// <tt>extremes { over: "red"; under: "blue"; invalid: "gray" }</tt>.
///
/// The names follow matplotlib's over, under, and bad colors. Each color is unset by default and
/// independent of the others: an unset \c over or \c under keeps the color at the nearer end of the
/// ramp on its side, and an unset \c invalid keeps each series' own fallback.
///
/// The ramp position of a color value decides which color it takes: above 1 (past \c Colormap::max)
/// it takes \c over, below 0 (past \c Colormap::min) it takes \c under. A value exactly at a bound
/// takes the ramp color, so the bounds belong to the value range. The rule follows the bounds as
/// named, so with \c min above \c max, values above \c min take \c under and values below \c max take
/// \c over. \c Colormap::reversed flips only the ramp's colors and leaves this rule alone. Under
/// \c Colormap::logScale, \c under covers the positive values below \c min, and values at or below
/// zero take \c invalid.
///
/// An unset bound resolves from the data, so no color value lies past it and its color never shows:
/// to color values above a threshold, fix \c Colormap::max at the threshold and set \c over.
///
/// \c HeatmapSeries, \c PointCloud, and \c BarSeries honor these colors; a hover color still wins over
/// them. Colors are drawn as given, and a translucent color blends with what lies underneath.
/// \c GradientFill and \c GradientStroke use only the ramp and ignore them. A \c ColorBar doesn't
/// show them.
///
/// \sa Colormap
class ColormapExtremes : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Color of color values past \c Colormap::max. Unset by default: such values take the
    /// color at that end of the ramp.
    ///
    /// Reads an invalid color while unset; assign \c undefined to unset it.
    Q_PROPERTY(QColor over READ over WRITE setOver RESET resetOver NOTIFY overChanged)
    /// \brief Color of color values past \c Colormap::min. Unset by default: such values take the
    /// color at that end of the ramp.
    ///
    /// Under \c Colormap::logScale it covers the positive values below \c min only. Reads an invalid
    /// color while unset; assign \c undefined to unset it.
    Q_PROPERTY(QColor under READ under WRITE setUnder RESET resetUnder NOTIFY underChanged)
    /// \brief Color of every color value the colormap cannot map: non-finite values, and values at
    /// or below zero under \c Colormap::logScale. Unset by default: each series keeps its own fallback.
    ///
    /// While unset, a \c HeatmapSeries leaves such cells transparent, a \c PointCloud draws such
    /// points in its \c color, and a \c BarSeries keeps \c color or the bar's category color.
    /// Unmappable values never count toward an unset bound. Reads an invalid color while unset;
    /// assign \c undefined to unset it.
    Q_PROPERTY(QColor invalid READ invalid WRITE setInvalid RESET resetInvalid NOTIFY invalidChanged)

public:
    /// \brief Constructs unset extreme colors owned by \a parent.
    explicit ColormapExtremes(QObject* parent = nullptr);

    /// \brief Returns the color of values past the maximum, or an invalid color while unset.
    QColor over() const;
    /// \brief Sets the color of values past the maximum to \a color. An invalid color unsets it.
    void setOver(const QColor& color);
    /// \brief Unsets the color of values past the maximum, so they take the ramp end again.
    void resetOver();

    /// \brief Returns the color of values past the minimum, or an invalid color while unset.
    QColor under() const;
    /// \brief Sets the color of values past the minimum to \a color. An invalid color unsets it.
    void setUnder(const QColor& color);
    /// \brief Unsets the color of values past the minimum, so they take the ramp end again.
    void resetUnder();

    /// \brief Returns the color of unmappable values, or an invalid color while unset.
    QColor invalid() const;
    /// \brief Sets the color of unmappable values to \a color. An invalid color unsets it.
    void setInvalid(const QColor& color);
    /// \brief Unsets the color of unmappable values, so each series uses its own fallback again.
    void resetInvalid();

signals:
    /// \brief Emitted when the over property changes.
    void overChanged();
    /// \brief Emitted when the under property changes.
    void underChanged();
    /// \brief Emitted when the invalid property changes.
    void invalidChanged();

private:
    // Sets stored to color, an invalid color unsetting it; returns whether it changed.
    static bool assign(QColor& stored, const QColor& color);

    QColor over_;
    QColor under_;
    QColor invalid_;
};

} // namespace QAccelPlot
