

# File PlotView.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**PlotView.hpp**](PlotView_8hpp.md)

[Go to the documentation of this file](PlotView_8hpp.md)


```C++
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

class PlotView : public QQuickItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(PlotView)

    
    Q_PROPERTY(Axis* xAxis READ xAxis WRITE setXAxis NOTIFY xAxisChanged)
    Q_PROPERTY(Axis* yAxis READ yAxis WRITE setYAxis NOTIFY yAxisChanged)
    Q_PROPERTY(Axis* x2Axis READ x2Axis WRITE setX2Axis NOTIFY x2AxisChanged)
    Q_PROPERTY(Axis* y2Axis READ y2Axis WRITE setY2Axis NOTIFY y2AxisChanged)
    Q_PROPERTY(QQmlListProperty<Axis> extraAxes READ extraAxes)
    Q_PROPERTY(qreal padding READ padding WRITE setPadding NOTIFY paddingChanged)
    Q_PROPERTY(qreal leftPadding READ leftPadding WRITE setLeftPadding RESET resetLeftPadding NOTIFY leftPaddingChanged)
    Q_PROPERTY(qreal topPadding READ topPadding WRITE setTopPadding RESET resetTopPadding NOTIFY topPaddingChanged)
    Q_PROPERTY(qreal rightPadding READ rightPadding WRITE setRightPadding RESET resetRightPadding NOTIFY rightPaddingChanged)
    Q_PROPERTY(qreal bottomPadding READ bottomPadding WRITE setBottomPadding RESET resetBottomPadding NOTIFY bottomPaddingChanged)
    Q_PROPERTY(QRectF plotRect READ plotRect NOTIFY plotRectChanged)
    Q_PROPERTY(QColor plotAreaColor READ plotAreaColor WRITE setPlotAreaColor NOTIFY plotAreaColorChanged)
    Q_PROPERTY(QColor axesAreaColor READ axesAreaColor WRITE setAxesAreaColor NOTIFY axesAreaColorChanged)
    Q_PROPERTY(Border* border READ border CONSTANT)
    Q_PROPERTY(PlotRectangleZoom* rectangleZoom READ rectangleZoom CONSTANT)
    Q_PROPERTY(Grid* grid READ grid CONSTANT)
    Q_PROPERTY(QList<PlotSeries*> series READ series NOTIFY seriesChanged)
    Q_PROPERTY(QQuickItem* overlay READ overlay CONSTANT)

public:
    explicit PlotView(QQuickItem* parent = nullptr);
    ~PlotView() override;

    Q_INVOKABLE qreal dataToPixelX(qreal dataValue) const;
    Q_INVOKABLE qreal dataToPixelY(qreal dataValue) const;
    Q_INVOKABLE qreal pixelToDataX(qreal pixelX) const;
    Q_INVOKABLE qreal pixelToDataY(qreal pixelY) const;
    Q_INVOKABLE bool isInsidePlotArea(qreal x, qreal y) const;
    Q_INVOKABLE bool zoomToRect(const QRectF& rect);
    Q_INVOKABLE void rescaleAllAxes();

    Axis* xAxis() const;
    void setXAxis(Axis* axis);

    Axis* yAxis() const;
    void setYAxis(Axis* axis);

    Axis* x2Axis() const;
    void setX2Axis(Axis* axis);

    Axis* y2Axis() const;
    void setY2Axis(Axis* axis);

    QQmlListProperty<Axis> extraAxes();

    qreal padding() const;
    void setPadding(qreal p);

    qreal leftPadding() const;
    void setLeftPadding(qreal p);
    void resetLeftPadding();

    qreal topPadding() const;
    void setTopPadding(qreal p);
    void resetTopPadding();

    qreal rightPadding() const;
    void setRightPadding(qreal p);
    void resetRightPadding();

    qreal bottomPadding() const;
    void setBottomPadding(qreal p);
    void resetBottomPadding();

    QRectF plotRect() const;

    QColor plotAreaColor() const;
    void setPlotAreaColor(const QColor& c);

    QColor axesAreaColor() const;
    void setAxesAreaColor(const QColor& c);

    Border* border() const;

    PlotRectangleZoom* rectangleZoom() const;

    Grid* grid() const;

    QList<PlotSeries*> series() const;

    QQuickItem* overlay() const;

signals:
    void escapePressed();
    void pointerGrabLost();
    void xAxisChanged();
    void yAxisChanged();
    void x2AxisChanged();
    void y2AxisChanged();
    void paddingChanged();
    void leftPaddingChanged();
    void topPaddingChanged();
    void rightPaddingChanged();
    void bottomPaddingChanged();
    void plotRectChanged();
    void plotAreaColorChanged();
    void axesAreaColorChanged();
    void seriesChanged();
    void mousePressed(PlotMouseEvent* event);
    void mouseReleased(PlotMouseEvent* event);
    void mouseDoubleClicked(PlotMouseEvent* event);
    void mouseMoved(PlotMouseEvent* event);

protected:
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
    void geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry) override; 
    void itemChange(ItemChange change, const ItemChangeData& value) override;
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) override;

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
    bool tryForwardKeyEventToAxis(Axis* axis, const QPointF& mousePos, QKeyEvent* event);
    // Returns the visible axis whose item contains pos, primary axes before extra axes, or null.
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
```


