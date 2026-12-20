//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief Colors that override a colormap's ramp, and the thresholds that select them, grouped as
/// the Colormap \c extremes property, e.g.
/// <tt>extremes { overColor: "red"; overThreshold: 17; underColor: "blue"; invalidColor: "gray" }</tt>.
///
/// Each member is unset by default and independent of the others. A color value takes:
/// - \c invalidColor when the colormap cannot map it;
/// - otherwise \c underColor when it lies on the under side, then \c overColor when it lies on the
///   over side;
/// - otherwise the ramp color, clamped to the ends of the ramp.
///
/// A color without its threshold uses the bound on its side. The ramp position decides: past
/// \c Colormap::max (above 1) is the over side, past \c Colormap::min (below 0) the under side, and
/// a value exactly at a bound takes the ramp color. This follows the bounds as named, so with
/// \c min above \c max, values above \c min lie on the under side. An unset bound resolves from the
/// data, so no color value lies past it and its color never shows.
///
/// A set threshold replaces the bound on its side. Values strictly above \c overThreshold lie on
/// the over side, and values strictly below \c underThreshold on the under side, even inside the
/// value range. A value exactly at a threshold takes the ramp color, as does a value past a bound
/// but not past the threshold: it clamps to that end of the ramp. Thresholds compare values
/// numerically, whatever the direction of the value range, and stay put while \c min and \c max
/// change, such as when a \c ColorBar is dragged. When \c underThreshold lies above
/// \c overThreshold, a value past both takes \c underColor. A threshold without its color changes
/// nothing.
///
/// Under \c Colormap::logScale, values at or below zero take \c invalidColor whatever the thresholds.
/// Thresholds compare values, not their logarithms, so an \c underThreshold at or below zero matches
/// no mappable value, and an \c overThreshold there matches every one.
///
/// \c Colormap::reversed flips only the ramp's colors and moves neither side. \c HeatmapSeries,
/// \c PointCloud, and \c BarSeries honor these colors; a hover color still wins over them, and a
/// translucent color blends with what lies underneath. Heatmaps and point clouds compare double
/// values with the bounds and thresholds exactly; bars compare them at float precision, see
/// \c BarSeries. \c GradientFill and \c GradientStroke ignore these colors, and a \c ColorBar
/// doesn't show them.
///
/// \sa Colormap
class ColormapExtremes : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Color of color values on the over side: past \c Colormap::max, or above
    /// \c overThreshold while that is set. Unset by default: such values take the ramp color.
    ///
    /// Reads an invalid color while unset; assign \c undefined to unset it.
    Q_PROPERTY(QColor overColor READ overColor WRITE setOverColor RESET resetOverColor NOTIFY overColorChanged)
    /// \brief Value, in data units, above which color values take \c overColor instead of the
    /// bound \c Colormap::max. Unset by default.
    ///
    /// Reads NaN while unset; assign \c undefined to unset it.
    Q_PROPERTY(qreal overThreshold READ overThreshold WRITE setOverThreshold RESET resetOverThreshold NOTIFY overThresholdChanged)
    /// \brief Color of color values on the under side: past \c Colormap::min, or below
    /// \c underThreshold while that is set. Unset by default: such values take the ramp color.
    ///
    /// Reads an invalid color while unset; assign \c undefined to unset it.
    Q_PROPERTY(QColor underColor READ underColor WRITE setUnderColor RESET resetUnderColor NOTIFY underColorChanged)
    /// \brief Value, in data units, below which color values take \c underColor instead of the
    /// bound \c Colormap::min. Unset by default.
    ///
    /// Reads NaN while unset; assign \c undefined to unset it.
    Q_PROPERTY(qreal underThreshold READ underThreshold WRITE setUnderThreshold RESET resetUnderThreshold NOTIFY underThresholdChanged)
    /// \brief Color of every color value the colormap cannot map: non-finite values, and values at
    /// or below zero under \c Colormap::logScale. Unset by default: each series keeps its own fallback.
    ///
    /// While unset, a \c HeatmapSeries leaves such cells transparent, a \c PointCloud draws such
    /// points in its \c color, and a \c BarSeries keeps \c color or the bar's category color.
    /// Unmappable values never count toward an unset bound. Reads an invalid color while unset;
    /// assign \c undefined to unset it.
    Q_PROPERTY(QColor invalidColor READ invalidColor WRITE setInvalidColor RESET resetInvalidColor NOTIFY invalidColorChanged)

public:
    /// \brief Constructs unset extremes owned by \a parent.
    explicit ColormapExtremes(QObject* parent = nullptr);

    /// \brief Returns the color of values on the over side, or an invalid color while unset.
    QColor overColor() const;
    /// \brief Sets the color of values on the over side to \a color. An invalid color unsets it.
    void setOverColor(const QColor& color);
    /// \brief Unsets the color of values on the over side, so they take the ramp color again.
    void resetOverColor();

    /// \brief Returns the value above which values take the over color, or NaN while unset.
    qreal overThreshold() const;
    /// \brief Sets the value above which values take the over color to \a value. NaN unsets it.
    void setOverThreshold(qreal value);
    /// \brief Unsets the over threshold, so values past the maximum take the over color again.
    void resetOverThreshold();

    /// \brief Returns the color of values on the under side, or an invalid color while unset.
    QColor underColor() const;
    /// \brief Sets the color of values on the under side to \a color. An invalid color unsets it.
    void setUnderColor(const QColor& color);
    /// \brief Unsets the color of values on the under side, so they take the ramp color again.
    void resetUnderColor();

    /// \brief Returns the value below which values take the under color, or NaN while unset.
    qreal underThreshold() const;
    /// \brief Sets the value below which values take the under color to \a value. NaN unsets it.
    void setUnderThreshold(qreal value);
    /// \brief Unsets the under threshold, so values past the minimum take the under color again.
    void resetUnderThreshold();

    /// \brief Returns the color of unmappable values, or an invalid color while unset.
    QColor invalidColor() const;
    /// \brief Sets the color of unmappable values to \a color. An invalid color unsets it.
    void setInvalidColor(const QColor& color);
    /// \brief Unsets the color of unmappable values, so each series uses its own fallback again.
    void resetInvalidColor();

signals:
    /// \brief Emitted when the overColor property changes.
    void overColorChanged();
    /// \brief Emitted when the overThreshold property changes.
    void overThresholdChanged();
    /// \brief Emitted when the underColor property changes.
    void underColorChanged();
    /// \brief Emitted when the underThreshold property changes.
    void underThresholdChanged();
    /// \brief Emitted when the invalidColor property changes.
    void invalidColorChanged();

private:
    // Sets stored to color, an invalid color unsetting it; returns whether it changed.
    static bool assign(QColor& stored, const QColor& color);
    // Sets stored to value, NaN unsetting it; returns whether it changed. Compares exactly.
    static bool assign(qreal& stored, qreal value);

    QColor overColor_;
    qreal overThreshold_;
    QColor underColor_;
    qreal underThreshold_;
    QColor invalidColor_;
};

} // namespace QAccelPlot
