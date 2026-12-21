//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Border.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QObject>
#include <QPointer>
#include <QVariantList>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

#include <cstdint>
#include <vector>

namespace QAccelPlot {

/// \brief A selection of cells of one \c HeatmapSeries, which the series draws.
///
/// Attach it with \c series. A series takes one selection; attaching a second one logs a warning
/// and leaves it detached. Cells are addressed as <tt>(row, column)</tt>, the order of
/// \c HeatmapSeries::valueAt().
///
/// \code
/// QAccelPlot.HeatmapCellSelection {
///     series: heatmap
///     onSelectionChanged: console.log(count, "cells selected")
/// }
/// \endcode
///
/// The selection survives value updates that keep \c columns and \c rows, and changes of the grid
/// edges and spacing. A change of the shape, \c HeatmapSeries::clearData(), a change of \c series,
/// and the destruction of the series clear it. While any cell is selected, the series mixes
/// \c fillColor over the selected cells and \c unselectedFillColor over the others, and draws
/// \c border on the boundary of the selected region, inside the selected cells.
///
/// \sa HeatmapSeries
class HeatmapCellSelection : public QObject {
    Q_OBJECT
    QML_NAMED_ELEMENT(HeatmapCellSelection)
    /// \brief Heatmap whose cells are selected. Changing it clears the selection.
    Q_PROPERTY(HeatmapSeries* series READ series WRITE setSeries NOTIFY seriesChanged)
    /// \brief Read-only: number of selected cells.
    Q_PROPERTY(int count READ count NOTIFY selectionChanged)
    /// \brief Read-only: the selected cells as objects with \c row and \c column fields, row by row.
    Q_PROPERTY(QVariantList selectedCells READ selectedCells NOTIFY selectionChanged)
    /// \brief Color mixed over the selected cells. Default: \c Colors.dark.selectionFill. Assign \c undefined to return to it.
    Q_PROPERTY(QColor fillColor READ fillColor WRITE setFillColor RESET resetFillColor NOTIFY fillColorChanged)
    /// \brief Outline of the selected region, inside its boundary cells. Default: \c Colors.dark.selectionBorder, width 1.
    Q_PROPERTY(Border* border READ border CONSTANT)
    /// \brief Color mixed over the unselected cells while any cell is selected. Default: transparent. Assign \c undefined to return to it.
    Q_PROPERTY(
        QColor unselectedFillColor READ unselectedFillColor WRITE setUnselectedFillColor RESET resetUnselectedFillColor NOTIFY unselectedFillColorChanged)

public:
    /// \brief Constructs a selection without a series.
    explicit HeatmapCellSelection(QObject* parent = nullptr);
    /// \brief Detaches from the series.
    ~HeatmapCellSelection() override;

    HeatmapCellSelection(const HeatmapCellSelection&) = delete;
    HeatmapCellSelection& operator=(const HeatmapCellSelection&) = delete;
    HeatmapCellSelection(HeatmapCellSelection&&) = delete;
    HeatmapCellSelection& operator=(HeatmapCellSelection&&) = delete;

    /// \brief Returns the attached heatmap.
    HeatmapSeries* series() const;
    /// \brief Attaches to \a series and clears the selection; null detaches.
    ///
    /// Logs a warning and changes nothing when \a series already has another selection.
    void setSeries(HeatmapSeries* series);
    /// \brief Returns the number of selected cells.
    int count() const;
    /// \brief Returns the selected cells as maps with \c row and \c column, row by row.
    QVariantList selectedCells() const;
    /// \brief Returns the color mixed over the selected cells.
    QColor fillColor() const;
    /// \brief Sets the color mixed over the selected cells to \a color; an invalid color restores the default.
    void setFillColor(const QColor& color);
    /// \brief Restores the default fill color, \c Colors.dark.selectionFill.
    void resetFillColor();
    /// \brief Returns the outline of the selected region.
    Border* border() const;
    /// \brief Returns the color mixed over the unselected cells while any cell is selected.
    QColor unselectedFillColor() const;
    /// \brief Sets the color mixed over the unselected cells to \a color; an invalid color restores the default.
    void setUnselectedFillColor(const QColor& color);
    /// \brief Restores the default unselected fill color, transparent.
    void resetUnselectedFillColor();

    /// \brief Returns the selection as one byte per cell, row by row, nonzero where selected; empty while none is.
    const std::vector<std::uint8_t>& mask() const;
    /// \brief Replaces the selection with \a mask, one byte per cell, row by row, nonzero where selected.
    ///
    /// The mask must hold \c rows × \c columns bytes of the series; otherwise it logs a warning and
    /// changes nothing. An empty mask clears the selection.
    void setMask(std::vector<std::uint8_t> mask);

    /// \brief Returns whether the cell at \a row and \a column is selected; false outside the grid.
    Q_INVOKABLE bool isSelected(int row, int column) const;
    /// \brief Adds the cell at \a row and \a column to the selection; ignored outside the grid.
    Q_INVOKABLE void select(int row, int column);
    /// \brief Removes the cell at \a row and \a column from the selection.
    Q_INVOKABLE void deselect(int row, int column);
    /// \brief Adds the block of cells between two corner cells, inclusive, to the selection.
    ///
    /// The corners may be given in any order and are clamped to the grid.
    Q_INVOKABLE void selectBlock(int row0, int column0, int row1, int column1);
    /// \brief Deselects all cells.
    Q_INVOKABLE void clearSelection();

signals:
    /// \brief Emitted when the series property changes.
    void seriesChanged();
    /// \brief Emitted once per call or change of the series that changes the selected cells.
    void selectionChanged();
    /// \brief Emitted when the fillColor property changes.
    void fillColorChanged();
    /// \brief Emitted when the unselectedFillColor property changes.
    void unselectedFillColorChanged();

private:
    int columns() const;
    int rows() const;
    int cellIndex(int row, int column) const;
    // Sets the selected state of one cell; returns whether it changed.
    bool setCell(int index, bool selected);
    // Tells the series to redraw and emits selectionChanged().
    void finishChange();
    void detachSeries();
    // Redraws the series after a style change.
    void updateSeries();

    QPointer<HeatmapSeries> series_;
    // Empty while no cell is selected, otherwise rows * columns bytes of the series' shape.
    std::vector<std::uint8_t> mask_;
    int count_{0};
    Internal::ResettableValue<QColor> fillColor_;
    Internal::ResettableValue<QColor> unselectedFillColor_{QColor{Qt::transparent}};
    Border* border_{new Border{ColorPalette::dark().selectionBorder, 1.0, this}};
    QList<QMetaObject::Connection> connections_;
};

} // namespace QAccelPlot
