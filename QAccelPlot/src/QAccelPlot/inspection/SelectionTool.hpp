//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Border.hpp"
#include "QAccelPlot/PlotDragRect.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/inspection/InspectionRowModel.hpp"

#include <limits>

namespace QAccelPlot {

namespace Internal {
class SelectionRectangle;
} // namespace Internal

/// \brief Selects a data-space region by dragging, without changing the plot viewport.
///
/// The tool draws the gesture and the selected region in the plot's overlay, below the overlay's
/// other children. To draw them yourself, set \c visible to false and bind an overlay item to
/// \c selectionRect.
/// The region is kept in data coordinates, so it follows panning and zooming and survives data
/// updates: the model rows are recomputed whenever a series changes, at most once per event-loop
/// pass. Setting the region recomputes them at once. An infinite limit leaves
/// that side of the region unbounded, as a range selection does for its other dimension.
///
/// \sa SeriesInspection, InspectionRowModel
class SelectionTool : public QObject {
    Q_OBJECT
    QML_NAMED_ELEMENT(SelectionTool)
    /// \brief Plot receiving the selection gestures.
    Q_PROPERTY(PlotView* plot READ plot WRITE setPlot NOTIFY plotChanged)
    /// \brief Axis the X limits refer to. Default: the plot's primary X axis. Assign \c undefined to return to it.
    Q_PROPERTY(Axis* xAxis READ xAxis WRITE setXAxis RESET resetXAxis NOTIFY xAxisChanged)
    /// \brief Axis the Y limits refer to. Default: the plot's primary Y axis. Assign \c undefined to return to it.
    Q_PROPERTY(Axis* yAxis READ yAxis WRITE setYAxis RESET resetYAxis NOTIFY yAxisChanged)
    /// \brief Enables gestures; disabling cancels a gesture in progress and keeps the selection. Default: true.
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    /// \brief Region a gesture selects: a box, an X range, or a Y range. Default: Box.
    Q_PROPERTY(Mode mode READ mode WRITE setMode NOTIFY modeChanged)
    /// \brief Mouse button that starts a gesture. Default: Qt.LeftButton.
    Q_PROPERTY(Qt::MouseButton button READ button WRITE setButton NOTIFY buttonChanged)
    /// \brief Exact Qt::KeyboardModifiers required at press time. Default: Qt.ShiftModifier.
    Q_PROPERTY(Qt::KeyboardModifiers modifiers READ modifiers WRITE setModifiers NOTIFY modifiersChanged)
    /// \brief Smallest gesture in logical pixels that selects; a smaller one only clears the selection. Default: 6.
    Q_PROPERTY(qreal minimumSize READ minimumSize WRITE setMinimumSize NOTIFY minimumSizeChanged)
    /// \brief Fill color of the rectangle. Default: \c Colors.dark.selectionFill.
    Q_PROPERTY(QColor fillColor READ fillColor WRITE setFillColor NOTIFY fillColorChanged)
    /// \brief Outline inside the rectangle's edges. Default: \c Colors.dark.selectionBorder, width 1.
    Q_PROPERTY(Border* border READ border CONSTANT)
    /// \brief Draws the gesture and the selected region with \c fillColor and \c border. Default: true.
    ///
    /// Gestures and the selection work either way. Set it to false to draw \c selectionRect with your own item.
    Q_PROPERTY(bool visible READ isVisible WRITE setVisible NOTIFY visibleChanged)
    /// \brief True while a gesture is in progress.
    Q_PROPERTY(bool selecting READ selecting NOTIFY selectingChanged)
    /// \brief True while a region is selected.
    Q_PROPERTY(bool hasSelection READ hasSelection NOTIFY selectionChanged)
    /// \brief Gesture or selected region in the plot's coordinates, in logical pixels; empty without either.
    ///
    /// This is the rectangle the tool draws. It follows panning and zooming. An unbounded side, and a side at or below
    /// zero on a log axis, lies on the plot-area edge of the values beyond it. It extends past \c plotRect when the region is partly out of view; the tool
    /// clips its drawing to the plot area. The plot's \c overlay shares these coordinates, so an item there can bind to it directly.
    Q_PROPERTY(QRectF selectionRect READ selectionRect NOTIFY selectionRectChanged)
    /// \brief Lower X limit of the selection; -Infinity when unbounded, NaN without a selection.
    Q_PROPERTY(qreal xMin READ xMin NOTIFY selectionChanged)
    /// \brief Upper X limit of the selection; Infinity when unbounded, NaN without a selection.
    Q_PROPERTY(qreal xMax READ xMax NOTIFY selectionChanged)
    /// \brief Lower Y limit of the selection; -Infinity when unbounded, NaN without a selection.
    Q_PROPERTY(qreal yMin READ yMin NOTIFY selectionChanged)
    /// \brief Upper Y limit of the selection; Infinity when unbounded, NaN without a selection.
    Q_PROPERTY(qreal yMax READ yMax NOTIFY selectionChanged)
    /// \brief Read-only constant: one row of region statistics per selected series.
    Q_PROPERTY(InspectionRowModel* model READ model CONSTANT)

public:
    /// \brief Region selected by a gesture.
    enum Mode {
        Box,    ///< \brief The dragged rectangle.
        XRange, ///< \brief The dragged X interval, unbounded in Y.
        YRange  ///< \brief The dragged Y interval, unbounded in X.
    };
    Q_ENUM(Mode)

    /// \brief Constructs a tool without a plot.
    explicit SelectionTool(QObject* parent = nullptr);

    /// \brief Returns the attached plot.
    PlotView* plot() const;
    /// \brief Attaches to \a plot and clears the selection.
    void setPlot(PlotView* plot);
    /// \brief Returns the axis the X limits refer to.
    Axis* xAxis() const;
    /// \brief Sets the X axis and clears the selection; null uses the plot's primary X axis.
    void setXAxis(Axis* axis);
    /// \brief Makes the X limits refer to the plot's primary X axis again.
    void resetXAxis();
    /// \brief Returns the axis the Y limits refer to.
    Axis* yAxis() const;
    /// \brief Sets the Y axis and clears the selection; null uses the plot's primary Y axis.
    void setYAxis(Axis* axis);
    /// \brief Makes the Y limits refer to the plot's primary Y axis again.
    void resetYAxis();
    /// \brief Returns whether gestures are enabled.
    bool enabled() const;
    /// \brief Enables or disables gestures.
    void setEnabled(bool enabled);
    /// \brief Returns the region a gesture selects.
    Mode mode() const;
    /// \brief Sets the region a gesture selects and cancels a gesture in progress.
    void setMode(Mode mode);
    /// \brief Returns the mouse button that starts a gesture.
    Qt::MouseButton button() const;
    /// \brief Sets the mouse button that starts a gesture.
    void setButton(Qt::MouseButton button);
    /// \brief Returns the required keyboard modifiers.
    Qt::KeyboardModifiers modifiers() const;
    /// \brief Sets the exact keyboard modifiers required at press time.
    void setModifiers(Qt::KeyboardModifiers modifiers);
    /// \brief Returns the smallest selecting gesture in logical pixels.
    qreal minimumSize() const;
    /// \brief Sets the smallest selecting gesture, clamping negative values to zero and ignoring nonfinite values.
    void setMinimumSize(qreal size);
    /// \brief Returns the rectangle's fill color.
    QColor fillColor() const;
    /// \brief Sets the rectangle's fill color.
    void setFillColor(const QColor& color);
    /// \brief Returns the rectangle's outline settings. The object is owned by the tool.
    Border* border() const;
    /// \brief Returns whether the tool draws the gesture and the selected region.
    bool isVisible() const;
    /// \brief Shows or hides the tool's drawing without affecting gestures or the selection.
    void setVisible(bool visible);
    /// \brief Returns true while a gesture is in progress.
    bool selecting() const;
    /// \brief Returns true while a region is selected.
    bool hasSelection() const;
    /// \brief Returns the gesture or selected region in the plot's coordinates, in logical pixels.
    QRectF selectionRect() const;
    /// \brief Returns the lower X limit of the selection.
    qreal xMin() const;
    /// \brief Returns the upper X limit of the selection.
    qreal xMax() const;
    /// \brief Returns the lower Y limit of the selection.
    qreal yMin() const;
    /// \brief Returns the upper Y limit of the selection.
    qreal yMax() const;
    /// \brief Returns the model of per-series region statistics.
    InspectionRowModel* model() const;

    /// \brief Selects the region with the given limits; returns false when a limit is NaN.
    Q_INVOKABLE bool select(qreal xMin, qreal xMax, qreal yMin, qreal yMax);
    /// \brief Returns one page of \a series' source indices inside the selection, against its current data.
    ///
    /// Pages like \c SeriesInspection::indices(): \a limit must be positive and is capped at 4096.
    Q_INVOKABLE InspectionPage indices(PlotSeries* series, int offset = 0, int limit = 4096);
    /// \brief Cancels a gesture in progress and clears the selection.
    Q_INVOKABLE void clear();

signals:
    /// \brief Emitted when the plot property changes.
    void plotChanged();
    /// \brief Emitted when the axis the X limits refer to changes.
    void xAxisChanged();
    /// \brief Emitted when the axis the Y limits refer to changes.
    void yAxisChanged();
    /// \brief Emitted when the enabled property changes.
    void enabledChanged();
    /// \brief Emitted when the mode property changes.
    void modeChanged();
    /// \brief Emitted when the button property changes.
    void buttonChanged();
    /// \brief Emitted when the modifiers property changes.
    void modifiersChanged();
    /// \brief Emitted when the minimumSize property changes.
    void minimumSizeChanged();
    /// \brief Emitted when the fillColor property changes.
    void fillColorChanged();
    /// \brief Emitted when the visible property changes.
    void visibleChanged();
    /// \brief Emitted when a gesture starts or ends.
    void selectingChanged();
    /// \brief Emitted when the selected region is set, changed, or cleared.
    void selectionChanged();
    /// \brief Emitted when the selectionRect property changes.
    void selectionRectChanged();
    /// \brief Emitted when a gesture selected a region. Rows of series that are still preparing follow later.
    void completed();

private:
    struct Region {
        qreal xMin{std::numeric_limits<qreal>::quiet_NaN()};
        qreal xMax{std::numeric_limits<qreal>::quiet_NaN()};
        qreal yMin{std::numeric_limits<qreal>::quiet_NaN()};
        qreal yMax{std::numeric_limits<qreal>::quiet_NaN()};
    };

    void reconnect();
    void connectSeries(PlotSeries* series);
    // The limits are meaningless on a different axis, so a change of the effective axes drops the selection.
    void resetAxes();
    void press(PlotMouseEvent* event);
    void move(PlotMouseEvent* event);
    void release(PlotMouseEvent* event);
    void cancelGesture();
    void setRegion(const Region& region);
    // Coalesces the changes of one event-loop pass into a single refresh on the next pass.
    void scheduleRows();
    void flushRows();
    void refreshRows();
    bool selects(const PlotSeries* series) const;
    QRectF gestureRect() const;
    QRectF regionRect() const;
    Region regionFromGesture(const QRectF& pixels) const;

    QPointer<PlotView> plot_;
    QPointer<Axis> xAxis_;
    QPointer<Axis> yAxis_;
    bool enabled_{true};
    Mode mode_{Box};
    Qt::MouseButton button_{Qt::LeftButton};
    Qt::KeyboardModifiers modifiers_{Qt::ShiftModifier};
    qreal minimumSize_{6.0};
    QColor fillColor_{ColorPalette::dark().selectionFill};
    Border* border_{new Border{ColorPalette::dark().selectionBorder, 1.0, this}};
    bool visible_{true};
    PlotDragRect drag_;
    bool hasSelection_{false};
    Region region_;
    quint64 rowsGeneration_{0};
    bool rowsPending_{false};
    InspectionRowModel* model_;
    QList<QMetaObject::Connection> connections_;
    // Owned as a QObject child.
    Internal::SelectionRectangle* rectangle_;
};

} // namespace QAccelPlot
