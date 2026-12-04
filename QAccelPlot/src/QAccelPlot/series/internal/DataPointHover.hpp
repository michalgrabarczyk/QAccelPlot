//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QColor>

#include <functional>

namespace QAccelPlot {

class PlotSeries;

namespace Internal {

/// \brief The hovered data point of a series that highlights single data points, and its hover color.
///
/// Owns the hover rules such series share. Setting the index updates the series' \c hovered
/// property, reports the change, and repaints the series when the change shows, that is when the
/// hover color is valid. An invalid hover color highlights no data point.
class DataPointHover {
public:
    /// \brief Creates the hover state of \a series, with no hovered data point and \a color as its hover color.
    ///
    /// \a indexChanged runs after every change of the index; the series emits its \c hoveredIndexChanged() there.
    DataPointHover(PlotSeries& series, std::function<void()> indexChanged, const QColor& color = {});

    /// \brief Returns the index of the hovered data point, or -1 when none is hovered.
    int index() const;
    /// \brief Sets the hovered data point to \a index, or to none when \a index is -1.
    void setIndex(int index);
    /// \brief Clears the hovered data point when a data change leaves the series with only \a count data points.
    void keepWithin(int count);

    /// \brief Returns the hover color.
    QColor color() const;
    /// \brief Sets the hover color to \a color and repaints the series. Returns whether the color changed.
    bool setColor(const QColor& color);

    /// \brief Returns the color the shader draws the hovered data point with: the hover color, or transparent when it is invalid.
    QColor shaderColor() const;
    /// \brief Returns the index the shader highlights: the hovered index, or -1 when the hover color is invalid.
    float shaderIndex() const;

private:
    PlotSeries& series_;
    std::function<void()> indexChanged_;
    QColor color_;
    int index_{-1};
};

} // namespace Internal
} // namespace QAccelPlot
