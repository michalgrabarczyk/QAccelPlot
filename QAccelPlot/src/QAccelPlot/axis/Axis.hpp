//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Interaction.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/axis/AxisAutoScroll.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/axis/AxisMapping.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/axis/AxisTicks.hpp"
#include "QAccelPlot/axis/internal/LabelDelegateItem.hpp"
#include "QAccelPlot/internal/DataFitRange.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <optional>

#include <QColor>
#include <QFont>
#include <QList>
#include <QPointer>
#include <QQuickPaintedItem>

// AxisLabel uses Axis::LabelAlignment, so this header only declares it.
Q_MOC_INCLUDE("QAccelPlot/axis/AxisLabel.hpp")

namespace QAccelPlot {

class AxisLabel;
class PlotSeries;
class PlotView;

namespace Internal {
struct ViewportRequest;
enum class ViewportChange;
}

/// \brief A visual axis item that maps a data-space range to pixel coordinates and renders tick marks and labels.
///
/// Assign an Axis to the corresponding property of \c PlotView (\c xAxis, \c yAxis, etc.)
/// to connect it to the plot. Tick appearance is configured via the \c ticker property.
/// Supports linear and logarithmic scaling, mouse-driven pan/zoom, and custom label formatters.
/// Set the inherited \c visible property to \c false to hide the axis and reclaim its layout
/// space while preserving its range, coordinate mapping, and plot-wide navigation behavior.
///
/// \sa PlotView, AxisTicker, TickLabelFormatter
class Axis : public QQuickPaintedItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(Axis)
    /// \brief Lower bound of the visible range. Default: 0.
    ///
    /// Kept inside \c limits, and above 0 on a log scale (see \c logScale), once control returns to the event loop.
    Q_PROPERTY(qreal viewportMin READ viewportMin WRITE setViewportMin NOTIFY viewportMinChanged)
    /// \brief Upper bound of the visible range. Default: 1.
    ///
    /// Kept inside \c limits and above 0 on a log scale as \c viewportMin is.
    Q_PROPERTY(qreal viewportMax READ viewportMax WRITE setViewportMax NOTIFY viewportMaxChanged)
    /// \brief Minimum data value of the series bound to this axis. Default: 0.
    ///
    /// Computed from the series when read. The first read after their data was replaced scans their records unless
    /// their data ranges were passed with the data. A value set here is used until a bound series with data changes its
    /// records. \c dataMinChanged() also announces a data update whose new minimum has not been computed yet.
    Q_PROPERTY(qreal dataMin READ dataMin WRITE setDataMin NOTIFY dataMinChanged)
    /// \brief Maximum data value of the series bound to this axis. Default: 1. Computed like \c dataMin.
    Q_PROPERTY(qreal dataMax READ dataMax WRITE setDataMax NOTIFY dataMaxChanged)
    /// \brief Axis orientation: \c Qt.Horizontal or \c Qt.Vertical.
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    /// \brief Read-only constant: axis label and its placement, e.g. <tt>label.text: "Time (s)"</tt>.
    Q_PROPERTY(AxisLabel* label READ label CONSTANT)
    /// \brief Read-only: \c true while the mouse cursor is over the axis widget.
    Q_PROPERTY(bool hovered READ hovered NOTIFY hoveredChanged)
    /// \brief Whether the axis reacts to the mouse cursor and draws in \c hoverColor under it. Default: \c true.
    ///
    /// When \c false, the axis is never hovered; dragging and the wheel still work.
    /// \c QACCELPLOT_HOVER_ENABLED=0 turns hover off for every axis regardless of this property.
    Q_PROPERTY(bool hoverEnabled READ hoverEnabled WRITE setHoverEnabled NOTIFY hoverEnabledChanged)
    /// \brief Color of the axis baseline. Default: \c Colors.dark.axisLine.
    ///
    /// \image html Axis_baselineColor.webp
    Q_PROPERTY(QColor baselineColor READ baselineColor WRITE setBaselineColor NOTIFY baselineColorChanged)
    /// \brief Width in pixels of the axis baseline. Default: 2.
    ///
    /// \image html Axis_baselineWidth.webp
    Q_PROPERTY(qreal baselineWidth READ baselineWidth WRITE setBaselineWidth NOTIFY baselineWidthChanged)
    /// \brief Color of the baseline, ticks, tick labels, and axis label while the axis is hovered. Default: \c Colors.dark.hover.
    ///
    /// \image html Axis_hoverColor.webp
    Q_PROPERTY(QColor hoverColor READ hoverColor WRITE setHoverColor NOTIFY hoverColorChanged)
    /// \brief Side of the plot on which the axis is drawn. Default: \c Axis.Bottom.
    ///
    /// Changing it also sets \c orientation. The plot assigns it for \c xAxis, \c yAxis, \c x2Axis, and \c y2Axis; set
    /// it yourself for an axis in \c extraAxes.
    ///
    /// \image html Axis_side.webp
    Q_PROPERTY(Side side READ side WRITE setSide NOTIFY sideChanged)
    /// \brief Pixels of padding between the plot area edge and the baseline. Default: 0.
    ///
    /// \image html Axis_baselinePadding.webp
    Q_PROPERTY(qreal baselinePadding READ baselinePadding WRITE setBaselinePadding NOTIFY baselinePaddingChanged)
    /// \brief Layout thickness in pixels: width for vertical axes and height for horizontal axes. Default: 50.
    ///
    /// \image html Axis_layoutSize.webp
    Q_PROPERTY(qreal layoutSize READ layoutSize WRITE setLayoutSize NOTIFY layoutSizeChanged)
    /// \brief Read-only constant: tick appearance configuration object.
    Q_PROPERTY(AxisTicker* ticker READ ticker CONSTANT)
    /// \brief Whether the axis uses a base-10 logarithmic scale. Default: \c false.
    ///
    /// A viewport range that is not positive is replaced, keeping its direction:
    /// - One bound at or below 0 becomes the smallest positive data value, with the space that \c rescaleToData()
    ///   leaves, or a thousandth of the other bound when there is no such value below it.
    /// - Both bounds at or below 0 are fitted to the data, or set to 0.001 to 1 without positive data.
    ///
    /// This happens once control returns to the event loop, or at once when \c logScale is turned on for an axis with
    /// data. Returning to a linear scale does not restore the replaced bounds.
    ///
    /// \image html Axis_logScale.webp
    Q_PROPERTY(bool logScale READ logScale WRITE setLogScale NOTIFY logScaleChanged)
    /// \brief Factor that multiplies the visible range on each mouse-wheel step that zooms in. Default: 0.9.
    ///
    /// A zoom-out step multiplies the range by the reciprocal. A smaller factor zooms faster. Values are clamped to
    /// [0, 1], where 0 zooms like 0.01 and 1 like 0.99.
    Q_PROPERTY(qreal zoomScaleFactor READ zoomScaleFactor WRITE setZoomScaleFactor NOTIFY zoomScaleFactorChanged)
    /// \brief Whether the viewport follows the data range. Default: \c false.
    ///
    /// While \c true, every data update of a bound series sets the viewport as \c rescaleToData() does, replacing
    /// a viewport set by panning, zooming, or \c viewportMin / \c viewportMax. Replacing the data scans it unless
    /// its data ranges are passed with it; appending does not. The viewport is kept when the last series on the axis
    /// clears its data. A viewport range declared reversed stays reversed. Has no effect while \c autoScroll.span is
    /// set on a linear axis.
    ///
    /// \image html Axis_autoRescale.webp
    Q_PROPERTY(bool autoRescale READ autoRescale WRITE setAutoRescale NOTIFY autoRescaleChanged)
    /// \brief Space a viewport range that follows the data leaves beyond it, as a fraction of the span. Default: 0.
    ///
    /// A fit leaves it beyond both ends of the data range: with 0.1, data from 20 to 30 shows 19 to 31; 0.05 keeps peaks
    /// and markers off the plot edge. On a log scale, the fraction is of the span in \c log10 space. Applies to
    /// \c rescaleToData(), \c autoRescale, \c PlotView::rescaleAllAxes(), a double-click, and the bound \c logScale
    /// replaces. Flat data, which a fit shows with space around its value, is not padded.
    ///
    /// \c autoScroll leaves it after the newest value only, as a fraction of the visible span of data and added to it:
    /// with 0.1, an <tt>autoScroll.span</tt> of 20, and the newest value at 60, the axis shows 40 to 62.
    ///
    /// Padding past a bound of \c limits is dropped, so <tt>limits.lowerBound: 0</tt> keeps bars on the plot edge. A
    /// changed value applies at once while \c autoRescale or an unpaused \c autoScroll is in effect, otherwise at the
    /// next fit or when scrolling resumes. While they are in effect with padding, a changed bound also fits or scrolls
    /// to the data again. Negative and non-finite values are rejected.
    ///
    /// \image html Axis_rangePadding.webp
    Q_PROPERTY(qreal rangePadding READ rangePadding WRITE setRangePadding NOTIFY rangePaddingChanged)
    /// \brief Perpendicular axis of the same plot that this axis is locked to with \c aspectRatio. Default: \c null, no lock.
    ///
    /// The plot keeps the ratio by widening whichever viewport range is too short around its center: after a resize, a
    /// viewport range set from code, a rectangle zoom, a rescale to the data (also through \c autoRescale), and a
    /// change of \c aspectAxis, \c aspectRatio, or \c limits. Several axes may lock to the same axis.
    ///
    /// - Widening starts from the viewport range last requested for each axis, by any of these or by setting a bound.
    ///   A plot resized back shows the same view again, and an axis widened for another one returns to its own request
    ///   once that one needs less. Setting a bound to the value it already has requests nothing. Panning and wheel
    ///   zooming move and scale the requested ranges with the view.
    /// - A viewport range set from code is widened once control returns to the event loop, so setting both bounds
    ///   separately, in either order, gives the same result as \c setViewportRange().
    /// - The \c limits of every axis in the group win: where widening would cross them, the plot shows the largest
    ///   viewport ranges with the ratio that fit inside them, centered on the requested ranges and then shifted inside
    ///   the limits. Zooming out stops when the first axis spans its limits, and zooming in at the first
    ///   \c limits.minSpan in the group (see \c AxisLimits).
    /// - Chains, cycles, and links to an axis of the same orientation or of another \c PlotView are ignored with a
    ///   warning.
    /// - While either axis uses a log scale, the lock is suspended with a warning.
    /// - While the plot is hidden, no viewport range is widened; the lock is applied when the plot is shown.
    /// - Clearing the property leaves the viewport ranges as they are.
    ///
    /// \image html Axis_aspectAxis.webp
    Q_PROPERTY(Axis* aspectAxis READ aspectAxis WRITE setAspectAxis NOTIFY aspectAxisChanged)
    /// \brief Pixels per data unit on this axis divided by pixels per data unit on \c aspectAxis. Default: 1.
    ///
    /// A ratio of 1 draws one data unit equally long on both axes. Zero, negative, and non-finite values are rejected.
    ///
    /// \image html Axis_aspectRatio.webp
    Q_PROPERTY(qreal aspectRatio READ aspectRatio WRITE setAspectRatio NOTIFY aspectRatioChanged)
    /// \brief Mouse gestures that change the viewport range. Default: \c Interaction.All.
    ///
    /// - \c Interaction.Pan: a drag on the axis or in the plot area.
    /// - \c Interaction.Zoom: the wheel over the axis or the plot area, and a rectangle selection.
    /// - \c Interaction.Rescale: a double-click on the axis or in the plot area.
    ///
    /// A gesture in the plot area changes only the attached axes that allow it. A gesture on an axis that doesn't allow
    /// it changes no range on any axis: a drag or double-click is still consumed, and \c doubleClicked() is still
    /// emitted. The plot ignores a wheel event that changes no viewport range, because of the flags or \c limits, so a
    /// \c Flickable around it scrolls; only during a rectangle selection does it consume every wheel event.
    ///
    /// Axes locked through \c aspectAxis zoom as a group, and only when every axis in it has \c Interaction.Zoom;
    /// panning stays per axis. After a double-click, the lock may widen any axis in the group, whatever its flags.
    ///
    /// The flags are read on every event, so a change during a drag applies at the next move. Setting the viewport
    /// from code is not affected.
    Q_PROPERTY(InteractionNS::Interactions interactions READ interactions WRITE setInteractions NOTIFY interactionsChanged)
    /// \brief Read-only constant: range the viewport range must stay inside and the smallest span it may zoom in to,
    /// e.g. <tt>limits.lowerBound: 0</tt>.
    ///
    /// Unset by default, so the viewport range is free. See \c AxisLimits.
    Q_PROPERTY(AxisLimits* limits READ limits CONSTANT)
    /// \brief Read-only constant: keeps a fixed span of the newest data in view, e.g. <tt>autoScroll.span: 20</tt>.
    ///
    /// Off by default. See \c AxisAutoScroll.
    ///
    /// \image html Axis_autoScroll.webp
    Q_PROPERTY(AxisAutoScroll* autoScroll READ autoScroll CONSTANT)

public:
    /// \brief Side of the plot on which the axis is positioned.
    enum Side { Left, Top, Right, Bottom };
    Q_ENUM(Side)

    /// \brief Position of the axis label along the axis.
    ///
    /// \image html Axis_LabelAlignment.webp
    enum LabelAlignment {
        Start,  ///< At the \c viewportMin end: left on horizontal axes, bottom on vertical axes.
        Center, ///< Centered on the axis.
        End     ///< At the \c viewportMax end: right on horizontal axes, top on vertical axes.
    };
    Q_ENUM(LabelAlignment)

    /// \brief Constructs an Axis with the given \a parent and initial \a side.
    explicit Axis(QQuickItem* parent = nullptr, Side side = Bottom);

    /// \brief Returns the lower bound of the visible range.
    qreal viewportMin() const;
    /// \brief Sets the lower bound of the visible range to \a m.
    void setViewportMin(qreal m);

    /// \brief Returns the upper bound of the visible range.
    qreal viewportMax() const;
    /// \brief Sets the upper bound of the visible range to \a m.
    void setViewportMax(qreal m);

    /// \brief Sets the visible range to [\a min, \a max] and emits \c rangeChanged() once.
    ///
    /// Unlike \c setViewportMin() followed by \c setViewportMax(), handlers never see one bound updated without the other.
    /// The range is kept inside \c limits, and positive on a log scale, once control returns to the event loop.
    Q_INVOKABLE void setViewportRange(qreal min, qreal max);

    /// \brief Returns the minimum data value of the bound series, computing it if their data changed.
    qreal dataMin() const;
    /// \brief Sets the data minimum to \a m until a bound series with data changes its records.
    void setDataMin(qreal m);

    /// \brief Returns the maximum data value of the bound series, computing it if their data changed.
    qreal dataMax() const;
    /// \brief Sets the data maximum to \a m until a bound series with data changes its records.
    void setDataMax(qreal m);

    /// \brief Sets the data range to [\a min, \a max] until a bound series with data changes its records.
    ///
    /// Unlike \c setDataMin() and \c setDataMax(), this never computes the range from the series.
    Q_INVOKABLE void setDataRange(qreal min, qreal max);
    /// \brief Returns \c true if \c dataMin and \c dataMax come from a bound series with data or were set by the
    /// application, rather than being the default range.
    bool hasDataRange() const;

    /// \brief Returns the axis orientation.
    Qt::Orientation orientation() const;
    /// \brief Sets the axis orientation to \a o.
    void setOrientation(Qt::Orientation o);

    /// \brief Returns the axis label configuration object. Include \c AxisLabel.hpp to use it.
    AxisLabel* label() const;

    /// \brief Returns the axis side.
    Side side() const;
    /// \brief Sets the axis side to \a s.
    void setSide(Side s);

    /// \brief Returns \c true if the mouse is currently over the axis widget.
    bool hovered() const;

    /// \brief Returns whether the axis reacts to the mouse cursor.
    bool hoverEnabled() const;
    /// \brief Sets whether the axis reacts to the mouse cursor to \a enabled. Turning it off clears \c hovered at once.
    void setHoverEnabled(bool enabled);

    /// \brief Returns the axis baseline color.
    QColor baselineColor() const;
    /// \brief Sets the axis baseline color to \a c.
    void setBaselineColor(const QColor& c);

    /// \brief Returns the axis baseline width in pixels.
    qreal baselineWidth() const;
    /// \brief Sets the axis baseline width to \a width pixels. Negative values are clamped to zero.
    void setBaselineWidth(qreal width);

    /// \brief Returns the color of the axis while it is hovered.
    QColor hoverColor() const;
    /// \brief Sets the color of the axis while it is hovered to \a c.
    void setHoverColor(const QColor& c);

    /// \brief Returns the padding between the plot area edge and the baseline in pixels.
    qreal baselinePadding() const;
    /// \brief Sets the padding between the plot area edge and the baseline to \a padding pixels.
    void setBaselinePadding(qreal padding);

    /// \brief Returns the layout thickness in pixels.
    qreal layoutSize() const;
    /// \brief Sets the layout thickness to \a size pixels. Negative values are clamped to zero.
    void setLayoutSize(qreal size);

    /// \brief Returns the tick configuration object.
    AxisTicker* ticker() const;

    /// \brief Returns the unit text the tick label formatter chose for the latest tick computation.
    ///
    /// Updated on the GUI thread when the axis is polished. Empty when the formatter shows no unit in the axis label.
    QString unitText() const;

    /// \brief Returns \c true when log scale is active.
    bool logScale() const;
    /// \brief Sets log-scale mode to \a on.
    void setLogScale(bool on);
    /// \brief Returns the zoom scale factor.
    qreal zoomScaleFactor() const;
    /// \brief Sets the zoom scale factor to \a factor, clamped to [0, 1]; NaN is ignored.
    void setZoomScaleFactor(qreal factor);

    /// \brief Returns \c true when the viewport follows the data range.
    bool autoRescale() const;
    /// \brief Sets whether the viewport follows the data range to \a on. Enabling it rescales to the current data range,
    /// unless \c autoScroll is in effect.
    void setAutoRescale(bool on);

    /// \brief Returns the space a viewport range that follows the data leaves beyond it, as a fraction of the span.
    qreal rangePadding() const;
    /// \brief Sets the space a viewport range that follows the data leaves beyond it to \a padding, a fraction of the
    /// span; negative and non-finite values are rejected with a warning.
    void setRangePadding(qreal padding);

    /// \brief Returns the axis this axis is locked to, or \c nullptr when it is not locked.
    Axis* aspectAxis() const;
    /// \brief Locks this axis to the perpendicular \a axis; \c nullptr releases the lock.
    void setAspectAxis(Axis* axis);

    /// \brief Returns pixels per data unit on this axis divided by pixels per data unit on \c aspectAxis.
    qreal aspectRatio() const;
    /// \brief Sets the aspect ratio to \a ratio; zero, negative, and non-finite values are rejected with a warning.
    void setAspectRatio(qreal ratio);

    /// \brief Returns the mouse gestures that change the viewport range.
    InteractionNS::Interactions interactions() const;
    /// \brief Sets the mouse gestures that change the viewport range to \a interactions.
    void setInteractions(InteractionNS::Interactions interactions);
    /// \brief Returns whether \c interactions includes \a interaction.
    bool allows(Interaction interaction) const;

    /// \brief Returns the range the viewport range must stay inside.
    AxisLimits* limits() const;

    /// \brief Returns the settings for scrolling with the newest data.
    AxisAutoScroll* autoScroll() const;

    /// \brief Toggles the log-scale mode on or off.
    Q_INVOKABLE void toggleLogScale();

    /// \brief Fits the viewport range to the current \c dataMin / \c dataMax range, with \c rangePadding.
    ///
    /// Leaves room beyond a bar or rectangle that ends at \c dataMin or \c dataMax and starts at the plot edge there,
    /// because the axis cannot place its other end (infinite, or at or below 0 on a log scale): a decade on a log
    /// scale, otherwise a tenth of the data range's span. The larger of the room and the padding counts at each end, and
    /// both stop at \c limits.
    ///
    /// A reversed axis (\c viewportMin above \c viewportMax) stays reversed. Keeps the viewport while the axis has no
    /// data range (see \c hasDataRange()), and keeps it inside \c limits. With an aspect lock, the range of this axis
    /// or of the other locked axes may be widened to keep the ratio (see \c aspectAxis). Emits \c rangeChanged() at
    /// most once on each axis.
    Q_INVOKABLE void rescaleToData();

    /// \brief Paints the baseline, ticks, tick labels, and axis label.
    ///
    /// Draws the ticks and labels computed in \c updatePolish(); with the threaded render loop this runs on the render thread.
    void paint(QPainter* painter) override;

    /// \brief Returns the inward tick overlap beyond \c baselinePadding, used by PlotView to size the plot area.
    qreal inwardTickOverlap() const;

    /// \brief Returns extra width/height needed to accommodate edge tick labels that extend beyond the axis bounds.
    qreal labelOverflow() const;

    /// \brief Returns a snapshot of the current viewport mapping.
    AxisMapping mapping() const;
    /// \brief Maps a data-space \a value to a pixel position along an axis of \a length pixels.
    Q_INVOKABLE qreal coordToPixel(qreal value, qreal length) const;
    /// \brief Maps a pixel \a pos along an axis of \a length pixels back to a data-space value.
    Q_INVOKABLE qreal pixelToCoord(qreal pos, qreal length) const;
    /// \brief Formats \a value for a readout on an axis of \a length pixels.
    ///
    /// Uses the tick label formatter with a precision one decimal digit finer than a pixel, so the
    /// text follows the zoom level instead of the tick spacing. Follows what the formatter decided for
    /// the current ticks, such as the unit prefix of a \c UnitTickLabelFormatter ("12.3 mm"). Returns an
    /// empty string for a nonfinite \a value.
    Q_INVOKABLE QString formatValue(qreal value, qreal length) const;

signals:
    /// \brief Emitted when the viewportMin property changes.
    void viewportMinChanged();
    /// \brief Emitted when the viewportMax property changes.
    void viewportMaxChanged();
    /// \brief Emitted when the dataMin property changes.
    void dataMinChanged();
    /// \brief Emitted when the dataMax property changes.
    void dataMaxChanged();
    /// \brief Emitted when the orientation property changes.
    void orientationChanged();
    /// \brief Emitted when the hovered property changes.
    void hoveredChanged();
    /// \brief Emitted when the hoverEnabled property changes.
    void hoverEnabledChanged();
    /// \brief Emitted when either viewportMin or viewportMax changes.
    void rangeChanged();

    /// \brief Emitted when the baselineColor property changes.
    void baselineColorChanged();
    /// \brief Emitted when the baselineWidth property changes.
    void baselineWidthChanged();
    /// \brief Emitted when the hoverColor property changes.
    void hoverColorChanged();
    /// \brief Emitted when the side property changes.
    void sideChanged();
    /// \brief Emitted when the baselinePadding property changes.
    void baselinePaddingChanged();
    /// \brief Emitted when the layoutSize property changes.
    void layoutSizeChanged();
    /// \brief Emitted when the logScale property changes.
    void logScaleChanged();
    /// \brief Emitted when the zoomScaleFactor property changes.
    void zoomScaleFactorChanged();
    /// \brief Emitted when the autoRescale property changes.
    void autoRescaleChanged();
    /// \brief Emitted when the rangePadding property changes.
    void rangePaddingChanged();
    /// \brief Emitted when the aspectAxis property changes.
    void aspectAxisChanged();
    /// \brief Emitted when the aspectRatio property changes.
    void aspectRatioChanged();
    /// \brief Emitted when the interactions property changes.
    void interactionsChanged();
    /// \brief Emitted when the axis is double-clicked with the left button.
    ///
    /// Call \c event->accept() to suppress built-in handling (rescale this axis to its data, or resume its \c autoScroll,
    /// when it belongs to a \c PlotView).
    void doubleClicked(PlotMouseEvent* event);

protected:
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    /// \brief Recomputes the visible tick values and formats their labels on the GUI thread, ahead of \c paint().
    void updatePolish() override;
    void componentComplete() override;

private:
    friend class PlotSeries;
    friend class PlotView;

    struct DataRangeSource {
        const PlotSeries* series;
        Qt::Orientation dimension;
    };
    // Where the data range came from; None while it is the default range.
    enum class DataRangeOrigin { None, Series, Application };

    void addDataRangeSource(const PlotSeries* series, Qt::Orientation dimension);
    void removeDataRangeSource(const PlotSeries* series, Qt::Orientation dimension);
    void invalidateDataRange();
    void ensureDataRange() const;
    void setDataRangeValues(qreal min, qreal max);
    // Marks a data range set by the application, unless the series' range is still in effect.
    void markApplicationDataRange();
    // Moves the viewport after the data range or a setting for following it changed: autoScroll wins over autoRescale.
    void followData();
    // Returns whether autoScroll decides over the viewport, also while it is paused.
    bool autoScrollInEffect() const;
    // Warns once when autoScroll starts to conflict with autoRescale or a log scale.
    void checkAutoScrollConflicts();
    // Returns whether the viewport range follows the newest value of a data range.
    bool isScrolling() const;
    // Returns the request that shows span up to the newest value and the gap of rangePadding after it, keeping the
    // direction. A gap past the limits is left out.
    Internal::ViewportRequest scrollRequest(qreal span);
    // Moves the viewport range to the newest value while scrolling.
    void scrollToNewest();
    // Returns the space between the newest value and the upper limit: infinite without one, 0 past it.
    qreal distanceToUpperLimit() const;
    // Returns the span of data that range, a viewport range while scrolling, shows without the gap after the newest value.
    qreal scrolledDataSpan(const Range& range) const;
    // Returns the position of the newest value along range, a viewport range while scrolling.
    qreal newestPivot(const Range& range) const;
    // Returns whether a viewport bound at or below 0 leaves the log scale without a mapping.
    bool needsPositiveViewport() const;
    // Returns the viewport range with bounds at or below 0 replaced, as described for logScale.
    Range positiveViewportRange();
    // Returns the request that keeps the viewport range, made positive on a log scale; while scrolling, its pivot is
    // the newest value.
    Internal::ViewportRequest currentViewportRequest();
    // Returns the request last made for the viewport range, which an aspect lock or the limits may show differently.
    Internal::ViewportRequest lastViewportRequest();
    // Sets the viewport range to range, which shows request, and remembers request.
    void showViewportRange(const Range& range, const Internal::ViewportRequest& request);
    // Makes the visible range the request.
    void requestVisibleRange();
    // Makes a bound set from code part of the request. A request that would then run against the viewport range
    // becomes the viewport range.
    void requestBound(double Range::* bound, qreal value);
    // Sets the viewport range and notifies once.
    void changeViewportRange(const Range& range);
    // Returns the request that zooms the viewport range by factor around pivot, or around the newest value while scrolling.
    Internal::ViewportRequest zoomRequest(qreal factor, qreal pivot);
    // Returns the request a double-click makes: the newest data with the configured span, or the range that fits the data.
    Internal::ViewportRequest doubleClickRequest();
    // Returns the range that fits the data with room for shapes that start at a plot edge and with padding, a fraction
    // of the data range's span. Never reversed; space past the limits is left out.
    Range dataFit(qreal padding) const;
    // Returns the request that fits the viewport range to the data with rangePadding, keeping its direction.
    Internal::ViewportRequest dataFitRequest();
    // Goes on scrolling with the span of data that a zoom left in view.
    void keepZoomedSpan(bool zoomingIn);
    // Pauses autoScroll while it is in effect.
    void pauseAutoScroll();
    // Resumes autoScroll with its configured span while it is in effect.
    void resumeAutoScroll();
    qreal valueResolution(qreal value, qreal length) const;
    TickSetFormat valueFormat() const;
    qreal defaultLabelRotation() const;
    void paintLabel(QPainter* painter, const QRectF& r, qreal axisX, qreal axisY) const;
    void createLabelItem();
    void connectLabel();
    void invalidateTicks();
    /// \brief Sets \c hovered to \a hovered, repainting and notifying when it changes.
    void setHovered(bool hovered);
    // Returns the plot this axis is attached to, or nullptr.
    PlotView* attachedPlot() const;
    // Sets the viewport range to request, for this axis, kept inside the limits, through the parent plot when there is one.
    void setLimitedViewportRange(const Internal::ViewportRequest& request, Internal::ViewportChange change);
    // Applies a changed bound of the limits: with rangePadding, an axis that follows its data does so again.
    void applyChangedBound();
    // Keeps the viewport range inside the limits once control returns to the event loop.
    void scheduleLimitsCheck();

    qreal viewportMin_{0.0};
    qreal viewportMax_{1.0};
    // The range last requested, which differs from the viewport range only while an aspect lock is active.
    Range requestedRange_{0.0, 1.0};
    // Pivot of the request; empty from a change made outside an aspect lock until the lock shows the request.
    std::optional<qreal> requestedPivot_;
    // The data range is a cache of the series' data ranges, refreshed by const readers.
    mutable qreal dataMin_{0.0};
    mutable qreal dataMax_{1.0};
    // True while a series changed its records since the data range was last computed.
    mutable bool dataRangeStale_{false};
    mutable DataRangeOrigin dataRangeOrigin_{DataRangeOrigin::None};
    // The ends of the data range that a series needs room beyond; none at a bound set by the application.
    mutable Internal::FitRoom fitRoom_;
    QList<DataRangeSource> dataRangeSources_;
    bool hovered_{false};
    bool hoverEnabled_{true};
    bool isDragging_{false};
    QPointF lastMousePos_;
    PlotMouseEvent doubleClickEvent_{this};
    QColor baselineColor_{ColorPalette::dark().axisLine};
    qreal baselineWidth_{2.0};
    QColor hoverColor_{ColorPalette::dark().hover};
    AxisLabel* label_;
    // Instance of the label delegate, if one is set.
    Internal::LabelDelegateItem labelItem_;
    qreal baselinePadding_{0.0};
    qreal layoutSize_{50.0};
    bool logScale_{false};
    qreal zoomScaleFactor_{0.9};
    bool autoRescale_{false};
    qreal rangePadding_{0.0};
    QPointer<Axis> aspectAxis_;
    qreal aspectRatio_{1.0};
    InteractionNS::Interactions interactions_{Interaction::All};
    AxisLimits* limits_;
    AxisAutoScroll* autoScroll_;
    // Visible span of data while scrolling, without the gap after the newest value: autoScroll.span until the user zooms.
    qreal scrollSpan_{0.0};
    // True while autoScroll conflicts with autoRescale or a log scale, so that each conflict warns once.
    bool autoRescaleConflict_{false};
    bool logScaleConflict_{false};
    // True while a check queued by scheduleLimitsCheck() waits for the event loop.
    bool limitsCheckScheduled_{false};
    bool extendWidgetForLabels_{true};
    bool clampEdgeLabels_{true};
    Qt::Orientation orientation_{Qt::Horizontal};
    Side side_{Bottom};
    AxisTicker* ticker_;
    AxisTicks ticks_;
    // What formatValue() follows; empty until the ticks are recomputed after a change. GUI thread only.
    mutable std::optional<TickSetFormat> valueFormat_;
};

} // namespace QAccelPlot
