

# File HeatmapCellSelection.hpp

[**File List**](files.md) **>** [**inspection**](dir_7c3af00b227ed418fdf47d7cd69e8a77.md) **>** [**HeatmapCellSelection.hpp**](HeatmapCellSelection_8hpp.md)

[Go to the documentation of this file](HeatmapCellSelection_8hpp.md)


```C++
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

class HeatmapCellSelection : public QObject {
    Q_OBJECT
    QML_NAMED_ELEMENT(HeatmapCellSelection)
    Q_PROPERTY(HeatmapSeries* series READ series WRITE setSeries NOTIFY seriesChanged)
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_PROPERTY(Qt::MouseButton button READ button WRITE setButton NOTIFY buttonChanged)
    Q_PROPERTY(Qt::KeyboardModifiers toggleModifiers READ toggleModifiers WRITE setToggleModifiers NOTIFY toggleModifiersChanged)
    Q_PROPERTY(Qt::KeyboardModifiers dragModifiers READ dragModifiers WRITE setDragModifiers NOTIFY dragModifiersChanged)
    Q_PROPERTY(bool selecting READ selecting NOTIFY selectingChanged)
    Q_PROPERTY(int count READ count NOTIFY selectionChanged)
    Q_PROPERTY(QVariantList selectedCells READ selectedCells NOTIFY selectionChanged)
    Q_PROPERTY(QColor fillColor READ fillColor WRITE setFillColor RESET resetFillColor NOTIFY fillColorChanged)
    Q_PROPERTY(Border* border READ border CONSTANT)
    Q_PROPERTY(
        QColor unselectedFillColor READ unselectedFillColor WRITE setUnselectedFillColor RESET resetUnselectedFillColor NOTIFY unselectedFillColorChanged)

public:
    explicit HeatmapCellSelection(QObject* parent = nullptr);
    ~HeatmapCellSelection() override;

    HeatmapSeries* series() const;
    void setSeries(HeatmapSeries* series);
    bool enabled() const;
    void setEnabled(bool enabled);
    Qt::MouseButton button() const;
    void setButton(Qt::MouseButton button);
    Qt::KeyboardModifiers toggleModifiers() const;
    void setToggleModifiers(Qt::KeyboardModifiers modifiers);
    Qt::KeyboardModifiers dragModifiers() const;
    void setDragModifiers(Qt::KeyboardModifiers modifiers);
    bool selecting() const;
    int count() const;
    QVariantList selectedCells() const;
    QColor fillColor() const;
    void setFillColor(const QColor& color);
    void resetFillColor();
    Border* border() const;
    QColor unselectedFillColor() const;
    void setUnselectedFillColor(const QColor& color);
    void resetUnselectedFillColor();

    const std::vector<std::uint8_t>& mask() const;
    void setMask(std::vector<std::uint8_t> mask);

    Q_INVOKABLE bool isSelected(int row, int column) const;
    Q_INVOKABLE void select(int row, int column);
    Q_INVOKABLE void deselect(int row, int column);
    Q_INVOKABLE void selectBlock(int row0, int column0, int row1, int column1);
    Q_INVOKABLE void clearSelection();

signals:
    void seriesChanged();
    void selectionChanged();
    void enabledChanged();
    void buttonChanged();
    void toggleModifiersChanged();
    void dragModifiersChanged();
    void selectingChanged();
    void fillColorChanged();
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
```


