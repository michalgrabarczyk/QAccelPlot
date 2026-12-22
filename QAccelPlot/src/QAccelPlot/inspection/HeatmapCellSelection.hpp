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
#include <QPointF>
#include <QPointer>
#include <QVariantList>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace QAccelPlot {

class PlotMouseEvent;
class PlotView;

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
/// Gestures on the series' plot change the selection, each with one \c selectionChanged():
///
/// - A click with \c button on a cell selects just that cell; a click on the only selected cell, or on the plot
///   area outside the grid, clears the selection. A press that moves further is left to panning.
/// - A click with exactly \c toggleModifiers held adds the cell or removes it.
/// - A drag with exactly \c dragModifiers held selects the block of cells between the pressed and the current
///   cell, replacing the selection; with \c toggleModifiers also held it adds the block. The series draws the
///   block while dragging, and the selection changes on release.
///
/// Other tools on the same button and modifiers, such as a \c SelectionTool on Shift, compete for the gestures.
///
/// The selection survives value updates that keep \c columns and \c rows, and changes of the grid
/// edges and spacing. While the series appends rows or columns, a selected cell stays selected under its
/// new row and column until it is dropped, and a drag keeps the cell it started on; dropping that cell
/// cancels the drag. Appended cells are not selected. Values or \c columns that change the shape,
/// \c HeatmapSeries::clearData(), a change of \c series, and the destruction of the series clear the
/// selection. While any cell is selected, the series mixes
/// \c fillColor over the selected cells and \c unselectedFillColor over the others, and draws
/// \c border on the boundary of the selected region, inside the selected cells.
///
/// \par Limits
/// Where cells are narrower on screen than the border width, the outline can miss an unselected cell
/// between selected ones.
///
/// \sa HeatmapSeries
class HeatmapCellSelection : public QObject {
    Q_OBJECT
    QML_NAMED_ELEMENT(HeatmapCellSelection)
    /// \brief Heatmap whose cells are selected. Changing it clears the selection.
    Q_PROPERTY(HeatmapSeries* series READ series WRITE setSeries NOTIFY seriesChanged)
    /// \brief Enables gestures; disabling cancels a drag in progress and keeps the selection. Default: true.
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    /// \brief Mouse button that clicks and drags. Default: Qt.LeftButton.
    Q_PROPERTY(Qt::MouseButton button READ button WRITE setButton NOTIFY buttonChanged)
    /// \brief Exact Qt::KeyboardModifiers that make a click toggle a cell. Default: Qt.ControlModifier.
    Q_PROPERTY(Qt::KeyboardModifiers toggleModifiers READ toggleModifiers WRITE setToggleModifiers NOTIFY toggleModifiersChanged)
    /// \brief Exact Qt::KeyboardModifiers that make a drag select a block of cells. Default: Qt.ShiftModifier.
    Q_PROPERTY(Qt::KeyboardModifiers dragModifiers READ dragModifiers WRITE setDragModifiers NOTIFY dragModifiersChanged)
    /// \brief Read-only: true while a drag is selecting a block.
    Q_PROPERTY(bool selecting READ selecting NOTIFY selectingChanged)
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

    /// \brief Returns the attached heatmap.
    HeatmapSeries* series() const;
    /// \brief Attaches to \a series and clears the selection; null detaches.
    ///
    /// Logs a warning and changes nothing when \a series already has another selection.
    void setSeries(HeatmapSeries* series);
    /// \brief Returns whether gestures are enabled.
    bool enabled() const;
    /// \brief Enables or disables gestures; disabling cancels a drag in progress.
    void setEnabled(bool enabled);
    /// \brief Returns the mouse button that clicks and drags.
    Qt::MouseButton button() const;
    /// \brief Sets the mouse button that clicks and drags and cancels a gesture in progress.
    void setButton(Qt::MouseButton button);
    /// \brief Returns the modifiers that make a click toggle a cell.
    Qt::KeyboardModifiers toggleModifiers() const;
    /// \brief Sets the exact modifiers that make a click toggle a cell.
    void setToggleModifiers(Qt::KeyboardModifiers modifiers);
    /// \brief Returns the modifiers that make a drag select a block of cells.
    Qt::KeyboardModifiers dragModifiers() const;
    /// \brief Sets the exact modifiers that make a drag select a block of cells.
    void setDragModifiers(Qt::KeyboardModifiers modifiers);
    /// \brief Returns true while a drag is selecting a block.
    bool selecting() const;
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
    /// \brief Emitted once per call or change of the series that changes the selected cells or their rows and columns.
    void selectionChanged();
    /// \brief Emitted when the enabled property changes.
    void enabledChanged();
    /// \brief Emitted when the button property changes.
    void buttonChanged();
    /// \brief Emitted when the toggleModifiers property changes.
    void toggleModifiersChanged();
    /// \brief Emitted when the dragModifiers property changes.
    void dragModifiersChanged();
    /// \brief Emitted when a drag starts or ends.
    void selectingChanged();
    /// \brief Emitted when the fillColor property changes.
    void fillColorChanged();
    /// \brief Emitted when the unselectedFillColor property changes.
    void unselectedFillColorChanged();

private:
    friend class HeatmapSeries;

    // A gesture between press and release.
    enum class Gesture { None, Click, Toggle, Drag };
    using Cell = std::pair<int, int>;

    int columns() const;
    int rows() const;
    // Returns rows * columns of the series.
    std::size_t cellCount() const;
    int cellIndex(int row, int column) const;
    // Sets the selected state of one cell; returns whether it changed.
    bool setCell(int index, bool selected);
    // Passes the selection to the series and emits selectionChanged().
    void finishChange();
    void detachSeries();
    // The series calls followCells() or discardCells() right after its cells changed, before it emits any signal,
    // and emitPendingChanges() after its last one.
    //
    // Moves the selection and a drag along with the cells of a grid that had previousRows by previousColumns cells,
    // of which firstKept is now cell (0, 0). Other new cells are unselected.
    void followCells(const Cell& firstKept, int previousRows, int previousColumns);
    // Clears the selection and ends a gesture, as cell indexes are meaningless in another shape.
    void discardCells();
    void emitPendingChanges();
    // Passes the style to the series.
    void updateSeriesStyle();
    // Passes the mask the series draws: the drag preview while selecting, otherwise the selection.
    void updateSeriesMask();
    // Follows the plot hosting the series, whose mouse events drive the gestures.
    void reconnectPlot();
    void press(PlotMouseEvent* event);
    void move(PlotMouseEvent* event);
    void release(PlotMouseEvent* event);
    void click(PlotMouseEvent* event);
    // Updates the drag preview to the block between the pressed cell and the cell at the event.
    void dragTo(PlotMouseEvent* event);
    // Rebuilds the drag preview from the pressed and the current cell and passes it to the series.
    void updatePreview();
    // Ends a gesture without passing it to the series. Returns whether it was a drag.
    bool endGesture();
    // Ends a gesture without changing the selection.
    void cancelGesture();
    // Returns the cell at the plot-local position of \a event; with \a clampToGrid the nearest one outside the grid.
    std::optional<Cell> cellAt(const PlotMouseEvent& event, bool clampToGrid) const;

    QPointer<HeatmapSeries> series_;
    // Empty while no cell is selected, otherwise rows * columns bytes of the series' shape.
    std::vector<std::uint8_t> mask_;
    int count_{0};
    Internal::ResettableValue<QColor> fillColor_;
    Internal::ResettableValue<QColor> unselectedFillColor_{QColor{Qt::transparent}};
    Border* border_{new Border{ColorPalette::dark().selectionBorder, 1.0, this}};
    QPointer<PlotView> plot_;
    bool enabled_{true};
    Qt::MouseButton button_{Qt::LeftButton};
    Qt::KeyboardModifiers toggleModifiers_{Qt::ControlModifier};
    Qt::KeyboardModifiers dragModifiers_{Qt::ShiftModifier};
    Gesture gesture_{Gesture::None};
    QPointF pressPosition_;
    // Drag state: preview_ is the block between the two cells, added to the selection when dragAdds_.
    Cell dragAnchor_;
    Cell dragCell_;
    bool dragAdds_{false};
    std::vector<std::uint8_t> preview_;
    // Signals due once the series has emitted its own.
    bool selectionChangePending_{false};
    bool selectingChangePending_{false};
};

} // namespace QAccelPlot
