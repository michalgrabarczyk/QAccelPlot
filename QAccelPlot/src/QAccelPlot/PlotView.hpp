//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Border.hpp"
#include "QAccelPlot/PlotDragRect.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/PlotRectangleZoom.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/grid/Grid.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/series/PlotSeries.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QHash>
#include <QKeyEvent>
#include <QPointF>
#include <QPointer>
#include <QQmlListProperty>
#include <QQuickItem>
#include <QRectF>

namespace QAccelPlot {

class GridNode;
class PlotExporter;
class PlotInspector;

namespace Internal {
class PointerTracker;
class RectangleZoomOverlay;
struct AspectLockGroup;
struct ViewportRequest;
enum class AspectLinkStatus;
enum class ViewportChange;
} // namespace Internal

/// \brief The main plot canvas QML item — hosts axes, series, and a grid.
///
/// PlotView lays out up to four axes (X, Y, X2, Y2) plus any number of additional axes, and registers the series
/// declared as its children. Use \c dataToPixelX(), \c pixelToDataX(), and their Y counterparts to align overlay
/// items with the plot coordinate system.
///
/// \par Usage
/// \code
/// PlotView {
///     Axis { id: xAxis }
///     Axis { id: yAxis }
///     xAxis: xAxis
///     yAxis: yAxis
///     LineCurve { xAxis: xAxis; yAxis: yAxis; color: "steelblue" }
/// }
/// \endcode
///
/// \sa Axis, LineCurve, Grid
class PlotView : public QQuickItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(PlotView)

    /// \brief Primary horizontal axis; assigning it sets its side to \c Axis.Bottom.
    Q_PROPERTY(Axis* xAxis READ xAxis WRITE setXAxis NOTIFY xAxisChanged)
    /// \brief Primary vertical axis; assigning it sets its side to \c Axis.Left.
    Q_PROPERTY(Axis* yAxis READ yAxis WRITE setYAxis NOTIFY yAxisChanged)
    /// \brief Optional secondary horizontal axis; assigning it sets its side to \c Axis.Top.
    Q_PROPERTY(Axis* x2Axis READ x2Axis WRITE setX2Axis NOTIFY x2AxisChanged)
    /// \brief Optional secondary vertical axis; assigning it sets its side to \c Axis.Right.
    Q_PROPERTY(Axis* y2Axis READ y2Axis WRITE setY2Axis NOTIFY y2AxisChanged)
    /// \brief Additional axes beyond the primary four; each extra axis must supply its own side.
    Q_PROPERTY(QQmlListProperty<Axis> extraAxes READ extraAxes)
    /// \brief Padding in pixels, the default of \c leftPadding, \c topPadding, \c rightPadding, and \c bottomPadding. Default: 24.
    Q_PROPERTY(qreal padding READ padding WRITE setPadding NOTIFY paddingChanged)
    /// \brief Gap in pixels between the item's left edge and the outermost visible axis on that side, or the plot area
    /// when there is none. Defaults to \c padding; assign \c undefined to restore the default.
    Q_PROPERTY(qreal leftPadding READ leftPadding WRITE setLeftPadding RESET resetLeftPadding NOTIFY leftPaddingChanged)
    /// \brief Gap in pixels between the item's top edge and the outermost visible axis on that side, or the plot area
    /// when there is none. Defaults to \c padding; assign \c undefined to restore the default.
    Q_PROPERTY(qreal topPadding READ topPadding WRITE setTopPadding RESET resetTopPadding NOTIFY topPaddingChanged)
    /// \brief Gap in pixels between the item's right edge and the outermost visible axis on that side, or the plot area
    /// when there is none. Defaults to \c padding; assign \c undefined to restore the default.
    Q_PROPERTY(qreal rightPadding READ rightPadding WRITE setRightPadding RESET resetRightPadding NOTIFY rightPaddingChanged)
    /// \brief Gap in pixels between the item's bottom edge and the outermost visible axis on that side, or the plot area
    /// when there is none. Defaults to \c padding; assign \c undefined to restore the default.
    Q_PROPERTY(qreal bottomPadding READ bottomPadding WRITE setBottomPadding RESET resetBottomPadding NOTIFY bottomPaddingChanged)
    /// \brief Read-only: plot area rectangle in item-local pixel coordinates.
    Q_PROPERTY(QRectF plotRect READ plotRect NOTIFY plotRectChanged)
    /// \brief Background color of the plot data area. Default: \c Colors.dark.plotArea.
    Q_PROPERTY(QColor plotAreaColor READ plotAreaColor WRITE setPlotAreaColor NOTIFY plotAreaColorChanged)
    /// \brief Background color of the axes surround area. Default: \c Colors.dark.axesArea.
    Q_PROPERTY(QColor axesAreaColor READ axesAreaColor WRITE setAxesAreaColor NOTIFY axesAreaColorChanged)
    /// \brief Frame inside the plot area's edges, e.g. <tt>border.width: 2</tt>. Default: transparent, width 0.
    Q_PROPERTY(Border* border READ border CONSTANT)
    /// \brief Rectangle zoom configuration and selection state.
    Q_PROPERTY(PlotRectangleZoom* rectangleZoom READ rectangleZoom CONSTANT)
    /// \brief Read-only constant: grid configuration object.
    Q_PROPERTY(Grid* grid READ grid CONSTANT)
    /// \brief Read-only: all registered plot series.
    Q_PROPERTY(QList<PlotSeries*> series READ series NOTIFY seriesChanged)
    /// \brief Read-only constant: item that fills the plot and is stacked above the series, the zoom rectangle, and the \c Plot legend.
    ///
    /// \c Crosshair, \c InspectionMarkers, \c InspectionTooltip, and the rectangle of a \c SelectionTool are its children.
    Q_PROPERTY(QQuickItem* overlay READ overlay CONSTANT)

public:
    /// \brief Constructs a PlotView with the given \a parent.
    explicit PlotView(QQuickItem* parent = nullptr);
    /// \brief Destroys the plot after disconnecting attached axis signals.
    ~PlotView() override;

    /// \brief Converts a value on \c xAxis to an item-local pixel X coordinate.
    Q_INVOKABLE qreal dataToPixelX(qreal dataValue) const;
    /// \brief Converts a value on \c yAxis to an item-local pixel Y coordinate.
    Q_INVOKABLE qreal dataToPixelY(qreal dataValue) const;
    /// \brief Converts an item-local pixel X coordinate to a value on \c xAxis.
    Q_INVOKABLE qreal pixelToDataX(qreal pixelX) const;
    /// \brief Converts an item-local pixel Y coordinate to a value on \c yAxis.
    Q_INVOKABLE qreal pixelToDataY(qreal pixelY) const;
    /// \brief Returns \c true if the item-local point (\a x, \a y) lies inside the plot area.
    Q_INVOKABLE bool isInsidePlotArea(qreal x, qreal y) const;
    /// \brief Zooms the attached axes with \c Interaction.Zoom to an item-local pixel rectangle and returns whether
    /// it was applied.
    ///
    /// Normalizes the rectangle and clips it to \c plotRect. Works while \c rectangleZoom.enabled is false. Returns
    /// false and changes nothing when:
    /// - no attached axis zooms;
    /// - the rectangle is smaller than \c rectangleZoom.minimumSize in an orientation that zooms;
    /// - a new range is nonfinite, collapsed, or nonpositive on a logarithmic axis.
    ///
    /// An aspect-locked group zooms only when every axis in it has \c Interaction.Zoom. Its ranges are widened around
    /// the center of the rectangle until the ratio holds, so the whole rectangle stays visible unless the \c limits
    /// stop the widening (see \c Axis::aspectAxis). Every viewport range is kept inside its axis' \c limits and updated
    /// once. Pauses \c Axis::autoScroll on the zoomed axes.
    Q_INVOKABLE bool zoomToRect(const QRectF& rect);
    /// \brief Rescales all attached axes to their data, as \c Axis::rescaleToData() does, regardless of their
    /// \c interactions.
    ///
    /// Each viewport range is updated once: the ranges of an aspect-locked group are widened until the ratio holds and
    /// fitted inside the \c limits of its axes in the same step (see \c Axis::aspectAxis).
    Q_INVOKABLE void rescaleAllAxes();

    /// \brief Returns the primary horizontal axis.
    Axis* xAxis() const;
    /// \brief Sets the primary horizontal axis to \a axis and assigns it to the bottom side.
    void setXAxis(Axis* axis);

    /// \brief Returns the primary vertical axis.
    Axis* yAxis() const;
    /// \brief Sets the primary vertical axis to \a axis and assigns it to the left side.
    void setYAxis(Axis* axis);

    /// \brief Returns the secondary horizontal axis, or \c nullptr if not set.
    Axis* x2Axis() const;
    /// \brief Sets the secondary horizontal axis to \a axis and assigns it to the top side.
    void setX2Axis(Axis* axis);

    /// \brief Returns the secondary vertical axis, or \c nullptr if not set.
    Axis* y2Axis() const;
    /// \brief Sets the secondary vertical axis to \a axis and assigns it to the right side.
    void setY2Axis(Axis* axis);

    /// \brief Returns the QML list property for extra axes.
    QQmlListProperty<Axis> extraAxes();

    /// \brief Returns the default padding of the four sides in pixels.
    qreal padding() const;
    /// \brief Sets the padding of every side without a padding of its own to \a p pixels; ignores NaN and infinity.
    void setPadding(qreal p);

    /// \brief Returns the left padding in effect, in pixels.
    qreal leftPadding() const;
    /// \brief Sets the left padding to \a p pixels; NaN makes it follow \c padding again.
    void setLeftPadding(qreal p);
    /// \brief Makes the left padding follow \c padding again.
    void resetLeftPadding();

    /// \brief Returns the top padding in effect, in pixels.
    qreal topPadding() const;
    /// \brief Sets the top padding to \a p pixels; NaN makes it follow \c padding again.
    void setTopPadding(qreal p);
    /// \brief Makes the top padding follow \c padding again.
    void resetTopPadding();

    /// \brief Returns the right padding in effect, in pixels.
    qreal rightPadding() const;
    /// \brief Sets the right padding to \a p pixels; NaN makes it follow \c padding again.
    void setRightPadding(qreal p);
    /// \brief Makes the right padding follow \c padding again.
    void resetRightPadding();

    /// \brief Returns the bottom padding in effect, in pixels.
    qreal bottomPadding() const;
    /// \brief Sets the bottom padding to \a p pixels; NaN makes it follow \c padding again.
    void setBottomPadding(qreal p);
    /// \brief Makes the bottom padding follow \c padding again.
    void resetBottomPadding();

    /// \brief Returns the current plot area rectangle in item-local coordinates.
    QRectF plotRect() const;

    /// \brief Returns the plot area background color.
    QColor plotAreaColor() const;
    /// \brief Sets the plot area background color to \a c.
    void setPlotAreaColor(const QColor& c);

    /// \brief Returns the axes surround background color.
    QColor axesAreaColor() const;
    /// \brief Sets the axes surround background color to \a c.
    void setAxesAreaColor(const QColor& c);

    /// \brief Returns the plot-area frame settings. The object is owned by the plot.
    Border* border() const;

    /// \brief Returns the rectangle zoom configuration object.
    PlotRectangleZoom* rectangleZoom() const;

    /// \brief Returns the grid configuration object.
    Grid* grid() const;

    /// \brief Returns all plot-series children currently registered with this canvas.
    QList<PlotSeries*> series() const;

    /// \brief Returns the item that holds overlays drawn above the series.
    QQuickItem* overlay() const;

signals:
    /// \brief Emitted when Escape is pressed while the plot has focus, so that tools can cancel their gestures.
    void escapePressed();
    /// \brief Emitted when the plot loses its mouse grab, including when the last mouse button is released.
    void pointerGrabLost();
    /// \brief Emitted when the xAxis property changes.
    void xAxisChanged();
    /// \brief Emitted when the yAxis property changes.
    void yAxisChanged();
    /// \brief Emitted when the x2Axis property changes.
    void x2AxisChanged();
    /// \brief Emitted when the y2Axis property changes.
    void y2AxisChanged();
    /// \brief Emitted when the padding property changes.
    void paddingChanged();
    /// \brief Emitted when the left padding in effect changes.
    void leftPaddingChanged();
    /// \brief Emitted when the top padding in effect changes.
    void topPaddingChanged();
    /// \brief Emitted when the right padding in effect changes.
    void rightPaddingChanged();
    /// \brief Emitted when the bottom padding in effect changes.
    void bottomPaddingChanged();
    /// \brief Emitted when the plotRect changes (axis layout recalculated).
    void plotRectChanged();
    /// \brief Emitted when the plotAreaColor property changes.
    void plotAreaColorChanged();
    /// \brief Emitted when the axesAreaColor property changes.
    void axesAreaColorChanged();
    /// \brief Emitted when the set of registered plot series changes.
    void seriesChanged();
    /// \brief Emitted when a mouse button is pressed over the plot.
    ///
    /// Call \c event->accept() to consume the event and suppress built-in handling (drag start).
    void mousePressed(PlotMouseEvent* event);
    /// \brief Emitted when a mouse button is released over the plot.
    ///
    /// Call \c event->accept() to consume the event and suppress built-in handling (applying a rectangle zoom). A
    /// left-button release always ends an active drag.
    void mouseReleased(PlotMouseEvent* event);
    /// \brief Emitted when a mouse button is double-clicked over the plot.
    ///
    /// Call \c event->accept() to consume the event and suppress built-in handling (rescale the attached axes that
    /// allow \c Interaction.Rescale, or resume their \c autoScroll).
    void mouseDoubleClicked(PlotMouseEvent* event);
    /// \brief Emitted when the mouse is moved over the plot.
    ///
    /// Call \c event->accept() to consume the event and suppress built-in handling (panning or selection updates).
    void mouseMoved(PlotMouseEvent* event);

protected:
    /// \cond INTERNAL
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverMoveEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseUngrabEvent() override;
    void focusOutEvent(QFocusEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry) override; ///< \brief Qt event override — internal.
    void itemChange(ItemChange change, const ItemChangeData& value) override;
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) override;
    /// \endcond

private:
    friend class Axis;
    friend class PlotExporter;
    friend class PlotInspector;

    enum class DragMode { Idle, Pan, RectangleZoom };
    bool isAxisRegistered(const Axis* axis) const;
    static void appendExtraAxis(QQmlListProperty<Axis>* list, Axis* axis);
    static qsizetype extraAxisCount(QQmlListProperty<Axis>* list);
    static Axis* extraAxis(QQmlListProperty<Axis>* list, qsizetype index);
    static void clearExtraAxes(QQmlListProperty<Axis>* list);

    // Emits mouseMoved() when something is connected; returns whether a handler accepted the event.
    bool emitMouseMoved(const QSinglePointEvent& event);
    // Returns the axis that wheel and key events at pos go to, or null: the visible one whose item contains pos. Where
    // two overlap, primary axes come before extra axes, and horizontal primary axes before vertical ones.
    Axis* axisAtPosition(const QPointF& pos) const;
    // Zooms axis and its locked group around the cursor at pos; returns whether a viewport range changed.
    bool zoomAxisAtPosition(Axis* axis, const QPointF& pos, qreal wheelSteps);
    // Sets the ranges a wheel zoom requests and returns whether one changed; an axis that scrolls goes on with the span
    // left in view.
    bool applyWheelZoom(const QList<Internal::ViewportRequest>& requests, qreal wheelSteps);
    // Zooms every axis around the cursor at pos in the plot area; each locked group by its anchor's zoom scale factor.
    // Returns whether a viewport range changed.
    bool zoomPlotAreaAtPosition(const QPointF& pos, qreal wheelSteps);
    void connectAxisSignals(Axis* axis);
    void disconnectAxisSignals(Axis* axis);
    void axisDestroyed(QObject* object);
    void connectAxis(Axis* axis, Axis::Side side);
    void disconnectAxis(Axis* axis);
    QList<Axis*> attachedAxes() const;
    void updateRectangleSelection(const QPointF& pos);
    void showRectangleSelection(Qt::Orientations zoom);
    void cancelRectangleSelection();
    // Returns whether the user drags a zoom rectangle, during which axes don't scroll.
    bool isSelectingRectangle() const;
    // Sets the padding of one side, or resets it when p is NaN, and emits changed when the padding in effect changed.
    void setSidePadding(Internal::ResettableValue<qreal>& side, qreal p, void (PlotView::*changed)());
    // Applies the layout of the plot area and the axes around it.
    void layoutAxes();
    // Checks every aspect lock again, warns once about each newly rejected link, and applies contain.
    void refreshAspectLocks();
    // Returns whether aspect locks apply: contain needs the pixel lengths of the plot area, which a hidden plot lays
    // out without its axes.
    bool canContain() const;
    // Sets each requested viewport range, fitted by the contain policy of its locked group inside the limits of the
    // group's axes or kept inside the limits of an unlocked axis, and every other range contain changes; each axis
    // changes its viewport range at most once. change says what the locked axes remember as their requests; with
    // Refresh, their remembered requests replace those in requests while contain applies.
    // Gestures, rectangle zoom, and rescaling pass all their ranges in one call, so that contain sees them together.
    void setViewportRanges(const QList<Internal::ViewportRequest>& requests, Internal::ViewportChange change);
    // Returns the requests that the axes in entries remember after a change to the ranges in entries, made for asRequested.
    static QList<Internal::ViewportRequest> rememberedRequests(
        const QList<Internal::ViewportRequest>& entries, const QList<Internal::ViewportRequest>& asRequested, Internal::ViewportChange change);
    // Fits the ranges in entries, which hold every axis of groups, by the contain policy.
    void containGroups(QList<Internal::ViewportRequest>& entries, const QList<Internal::AspectLockGroup>& groups) const;
    // Fits axes to their data in one setViewportRanges() call; an axis without data keeps its viewport.
    void rescaleAxes(const QList<Axis*>& axes);
    // Resumes scrolling on the axes with autoScroll and fits the others to their data, in one setViewportRanges() call.
    void resetAxesByDoubleClick(const QList<Axis*>& axes);
    // Applies the limits and contain to every attached axis once control returns to the event loop after a viewport
    // range changed outside setViewportRanges() or the limits changed, so that following changes of the
    // other bound or of other axes are seen with it.
    void scheduleViewportCheck();
    // Returns the pixel length of the plot area along \a axis.
    qreal plotLength(const Axis* axis) const;
    // Returns the pointer over the plot, for PlotInspector.
    const Internal::PointerTracker& pointer() const;
    void registerSeries(QQuickItem* item);
    // Marks the plot as captured by a PlotExporter, drawing both background areas transparent when \a transparentBackground.
    void beginExport(bool transparentBackground);
    // Ends the capture and restores the backgrounds.
    void endExport();

    Axis* xAxis_{nullptr};
    Axis* yAxis_{nullptr};
    Axis* x2Axis_{nullptr};
    Axis* y2Axis_{nullptr};
    QList<Axis*> extraAxes_;

    DragMode dragMode_{DragMode::Idle};
    PlotDragRect zoomDrag_;
    QPointF lastMousePos_;
    // Key events go to the axis under the pointer.
    Internal::PointerTracker* pointer_{nullptr};
    PlotMouseEvent mousePressEvent_{this};
    PlotMouseEvent mouseReleaseEvent_{this};
    PlotMouseEvent mouseDoubleClickEvent_{this};
    PlotMouseEvent mouseMoveEvent_{this};
    qreal padding_{24.0};
    Internal::ResettableValue<qreal> leftPadding_{padding_};
    Internal::ResettableValue<qreal> topPadding_{padding_};
    Internal::ResettableValue<qreal> rightPadding_{padding_};
    Internal::ResettableValue<qreal> bottomPadding_{padding_};
    QRectF plotRect_;
    // Counts the layoutAxes() calls, so that one interrupted by a later one leaves the axes where that one placed them.
    quint64 layoutRevision_{0};
    QColor plotAreaColor_{ColorPalette::dark().plotArea};
    QColor axesAreaColor_{ColorPalette::dark().axesArea};
    // One exporter captures the plot at a time: the capture changes how the plot renders.
    bool exporting_{false};
    bool transparentBackground_{false};
    Border* border_{nullptr};
    PlotRectangleZoom* rectangleZoom_{nullptr};
    Internal::RectangleZoomOverlay* rectangleZoomOverlay_{nullptr};
    QQuickItem* overlay_{nullptr};
    Grid* grid_{nullptr};
    GridNode* gridNode_{nullptr};
    QList<PlotSeries*> series_;
    // Status of each attached axis' aspect lock, so that a rejected link warns once.
    QHash<const Axis*, Internal::AspectLinkStatus> aspectLinkStatus_;
    // Visibility at Qt's last notification of the plot, which follows those of its axes. While Qt shows or hides the
    // plot, isVisible() has already changed but the axes still change one by one, so the axes report their own
    // visibility only when both are true.
    bool shown_{isVisible()};
    // True while setViewportRanges() sets the ranges, so that their rangeChanged() does not apply contain again.
    bool settingViewportRanges_{false};
    // True while a check queued by scheduleViewportCheck() waits for the event loop.
    bool viewportCheckScheduled_{false};
    // The aspectAxis of each pending link, watched so that the link is checked again once the axis is attached.
    QList<QPointer<Axis>> pendingAspectAxes_;
};

} // namespace QAccelPlot
