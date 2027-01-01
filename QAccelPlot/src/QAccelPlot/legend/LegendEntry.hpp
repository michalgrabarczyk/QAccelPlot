//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/linestyles/LineStyle.hpp"
#include "QAccelPlot/series/MarkerShape.hpp"
#include "QAccelPlot/series/PlotSeries.hpp"

#include <QColor>
#include <QObject>
#include <QString>

namespace QAccelPlot {

/// \brief How a legend draws one row of a series: its label, symbol, color, line, and marker.
///
/// Returned by \c PlotSeries::legendEntry() and \c PlotSeries::legendEntries(), and exposed by
/// \c LegendModel as the \c entry role.
/// The line fields apply to the \c Line symbol and the marker fields to \c Line and \c Marker.
///
/// \sa LegendModel, PlotSeries::legendEntries()
struct LegendEntry {
    Q_GADGET
    QML_ANONYMOUS
    /// \brief Row label, such as a category name. Empty labels the row with the series name.
    Q_PROPERTY(QString name MEMBER name CONSTANT)
    /// \brief Symbol style.
    Q_PROPERTY(PlotSeries::LegendSymbol symbol MEMBER symbol CONSTANT)
    /// \brief Color of the line, marker, or fill; of the up candle for the \c Candle symbol.
    Q_PROPERTY(QColor color MEMBER color CONSTANT)
    /// \brief Color of the down candle for the \c Candle symbol; unused by the other symbols.
    ///
    /// Reads as \c color when the series sets no down candle color.
    Q_PROPERTY(QColor secondaryColor READ downCandleColor CONSTANT)
    /// \brief Line width in pixels.
    Q_PROPERTY(qreal lineWidth MEMBER lineWidth CONSTANT)
    /// \brief Line style, or null for a solid line. Owned by the series.
    Q_PROPERTY(LineStyle* lineStyle MEMBER lineStyle CONSTANT)
    /// \brief Marker shape; \c None draws no marker.
    Q_PROPERTY(MarkerShape markerShape MEMBER markerShape CONSTANT)
    /// \brief Marker radius in pixels.
    Q_PROPERTY(qreal markerSize MEMBER markerSize CONSTANT)
    /// \brief Whether the marker is filled.
    Q_PROPERTY(bool markerFilled MEMBER markerFilled CONSTANT)
    /// \brief Outline width in pixels of a hollow marker.
    Q_PROPERTY(qreal markerStrokeWidth MEMBER markerStrokeWidth CONSTANT)
    /// \brief Whether the line and marker are antialiased.
    Q_PROPERTY(bool antialiasing MEMBER antialiasing CONSTANT)
    /// \brief Antialiasing feather width in pixels.
    Q_PROPERTY(qreal antialiasingFeather MEMBER antialiasingFeather CONSTANT)

public:
    QString name;                                                    ///< \brief Row label, or empty for the series name.
    PlotSeries::LegendSymbol symbol{PlotSeries::LegendSymbol::Line}; ///< \brief Symbol style.
    QColor color;                                                    ///< \brief Line, marker, fill, or up candle color.
    QColor secondaryColor;                                           ///< \brief Down candle color, or invalid for \c color.
    qreal lineWidth{1.0};                                            ///< \brief Line width in pixels.
    LineStyle* lineStyle{nullptr};                                   ///< \brief Line style, or null for solid.
    MarkerShape markerShape{MarkerShape::None};                      ///< \brief Marker shape.
    qreal markerSize{0.0};                                           ///< \brief Marker radius in pixels.
    bool markerFilled{true};                                         ///< \brief Whether the marker is filled.
    qreal markerStrokeWidth{1.0};                                    ///< \brief Hollow marker outline width.
    bool antialiasing{true};                                         ///< \brief Whether antialiasing is on.
    qreal antialiasingFeather{1.0};                                  ///< \brief Antialiasing feather width.

    /// \brief Returns \c secondaryColor, or \c color when \c secondaryColor is invalid.
    QColor downCandleColor() const;
};

} // namespace QAccelPlot
