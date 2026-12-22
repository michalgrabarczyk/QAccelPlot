//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/effects/GradientColorTypes.hpp"
#include "QAccelPlot/linestyles/SolidLine.hpp"
#include "QAccelPlot/renderers/LineCurveLineRenderer.hpp"
#include "QAccelPlot/renderers/LineCurvePointRenderer.hpp"
#include "QAccelPlot/series/LineCurveGaps.hpp"
#include "QAccelPlot/series/LineCurveVertexCache.hpp"
#include "QAccelPlot/series/PlotSeries.hpp"
#include "QAccelPlot/series/SeriesMarker.hpp"
#include "QAccelPlot/series/StepMode.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"
#include "QAccelPlot/transitions/TransitionRunner.hpp"

#include <QPointF>
#include <QPointer>
#include <QQmlListProperty>
#include <QQuickItem>

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

namespace QAccelPlot {

namespace Internal {
class InputQueueReader;
}

template <typename T> class LockFreeQueue;

/// \brief A hardware-accelerated QML item that renders a 2D line curve with optional markers, dashing, and gradient effects.
///
/// The \c setData() overloads retain double-precision coordinates, including large timestamp values.
/// Methods whose names end in \c F store interleaved float XY pairs <tt>[x0, y0, x1, y1, …]</tt>.
/// For maximum throughput prefer \c setDataF(std::vector<float>&&, int) or \c postDataF(std::vector<float>&&, int), which move
/// an already-interleaved float buffer with zero allocation and no type conversion. \c postData(std::vector<double>&&, int)
/// hands off a double-precision buffer from a worker thread instead.
/// The curve is rendered on the Qt Scene Graph render thread using GPU-side data textures, making it suitable
/// for real-time plots with millions of points.
///
/// \par Markers
/// Markers are configured through the \c marker grouped property, for example
/// <tt>marker.shape: QAccelPlot.MarkerShape.Circle</tt>. No markers are drawn by default.
///
/// \par Effects
/// Visual effects (gradient stroke, gradient fill) are attached via the \c effects list property.
///
/// \par Transitions
/// \c enterTransition animates added points, \c updateTransition kept points, and \c exitTransition removed
/// points, matched by index. Several curves can share one transition. Replacing or clearing a transition,
/// cancelling it, or appending data during an animation skips to the new data.
///
/// \par Step lines
/// \c stepMode draws the line as steps, for example <tt>stepMode: QAccelPlot.StepMode.After</tt>. The gradient fill,
/// dash pattern, and hover follow the steps, markers stay on the data points, and interpolated inspection reads the
/// value a step holds. The line follows the data points in order and is not sorted by X.
///
/// \par Invalid data points and gaps
/// A data point is invalid when its X or Y coordinate is NaN or ±Inf, or is not strictly positive on a
/// log-scale axis. Invalid data points are never drawn as markers, never hit-tested, and are excluded from
/// auto-ranging coordinate by coordinate (a finite X with an invalid Y still extends the X range). How the line and
/// gradient fill treat them is controlled by the \c gaps grouped property: <tt>gaps.nanMode</tt> \c Break (default)
/// leaves a gap, \c Connect joins the neighboring valid data points. Insert \c NaN to mark missing telemetry explicitly.
/// With a step mode and \c Break, a value holds up to the X of an invalid neighbor when that X is finite.
///
/// \sa Axis, SeriesMarker, GradientFill, GradientStroke, DrawTransition, GrowTransition, MorphTransition
class LineCurve : public PlotSeries {
    Q_OBJECT
    QML_NAMED_ELEMENT(LineCurve)

    /// \brief Base line color. Default: \c Colors.dark.seriesPrimary.
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    /// \brief Line stroke width in pixels, clamped to at least 0. Default: 1.
    Q_PROPERTY(qreal lineWidth READ lineWidth WRITE setLineWidth NOTIFY lineWidthChanged)
    /// \brief Color of the line and markers while the curve is hovered. Unset by default: no highlight.
    ///
    /// Reads an invalid color while unset; assign \c undefined to remove the highlight.
    Q_PROPERTY(QColor hoverColor READ hoverColor WRITE setHoverColor RESET resetHoverColor NOTIFY hoverColorChanged)
    /// \brief Pick distance in pixels beyond the drawn line and markers, clamped to at least 0; 0 picks only the drawn line and markers. Default: 6.
    Q_PROPERTY(qreal hoverRadius READ hoverRadius WRITE setHoverRadius NOTIFY hoverRadiusChanged)
    /// \brief Transition of the points a data change adds, or \c nullptr to show them at once.
    Q_PROPERTY(EnterExitTransition* enterTransition READ enterTransition WRITE setEnterTransition NOTIFY enterTransitionChanged)
    /// \brief Transition of the points a data change keeps, or \c nullptr to move them at once.
    Q_PROPERTY(DataTransition* updateTransition READ updateTransition WRITE setUpdateTransition NOTIFY updateTransitionChanged)
    /// \brief Transition of the points a data change removes, or \c nullptr to remove them at once.
    Q_PROPERTY(EnterExitTransition* exitTransition READ exitTransition WRITE setExitTransition NOTIFY exitTransitionChanged)
    /// \brief Line style (SolidLine, DashLine, or NoLine). Default: SolidLine.
    Q_PROPERTY(LineStyle* lineStyle READ lineStyle WRITE setLineStyle NOTIFY lineStyleChanged)
    /// \brief Antialiasing feather width in pixels, clamped to [0, 10]. Has effect only when the inherited \c antialiasing is \c true. Default: 1.
    Q_PROPERTY(qreal antialiasingFeather READ antialiasingFeather WRITE setAntialiasingFeather NOTIFY antialiasingFeatherChanged)
    /// \brief Grouped gap-rendering settings, e.g. <tt>gaps.nanMode</tt>.
    Q_PROPERTY(LineCurveGaps* gaps READ gaps CONSTANT)
    /// \brief Grouped marker settings, e.g. <tt>marker.shape</tt> and <tt>marker.size</tt>.
    Q_PROPERTY(SeriesMarker* marker READ marker CONSTANT)
    /// \brief How the line joins consecutive data points. Default: \c StepMode.None.
    Q_PROPERTY(StepMode stepMode READ stepMode WRITE setStepMode NOTIFY stepModeChanged)
    /// \brief Largest number of data points kept, or 0 for no limit. Default: 0. Negative values are clamped to 0.
    ///
    /// A full curve drops its oldest data points as new ones are appended, so index 0 is always the oldest
    /// data point kept. Lowering the capacity drops them at once, and \c setData() with more data points than
    /// fit keeps the newest. The data ranges shrink with the dropped data points.
    Q_PROPERTY(int capacity READ capacity WRITE setCapacity NOTIFY capacityChanged)

public:
    /// \brief Constructs a LineCurve with the given \a parent.
    explicit LineCurve(QQuickItem* parent = nullptr);
    /// \brief Destroys the curve, ending its animation on the assigned transition.
    ~LineCurve() override;

    /// \brief Returns the base line color.
    QColor color() const;
    /// \brief Sets the line color to \a c.
    void setColor(const QColor& c);

    /// \brief Returns the line stroke width.
    qreal lineWidth() const;
    /// \brief Sets the line stroke width to \a width pixels. Negative values are clamped to 0.
    void setLineWidth(qreal width);

    /// \brief Returns the color of the hovered line and markers, or an invalid color while unset.
    QColor hoverColor() const;
    /// \brief Sets the color of the hovered line and markers to \a color. An invalid color removes the highlight.
    void setHoverColor(const QColor& color);
    /// \brief Unsets the color of the hovered line and markers, so no highlight is drawn.
    void resetHoverColor();

    /// \brief Returns the hover pick distance beyond the drawn line and markers, in pixels.
    qreal hoverRadius() const;
    /// \brief Sets the hover pick distance beyond the drawn line and markers to \a radius pixels. Negative values are clamped to 0.
    void setHoverRadius(qreal radius);

    /// \brief Returns the transition of added points, or \c nullptr.
    EnterExitTransition* enterTransition() const;
    /// \brief Sets the transition of added points to \a transition.
    void setEnterTransition(EnterExitTransition* transition);
    /// \brief Returns the transition of kept points, or \c nullptr.
    DataTransition* updateTransition() const;
    /// \brief Sets the transition of kept points to \a transition.
    void setUpdateTransition(DataTransition* transition);
    /// \brief Returns the transition of removed points, or \c nullptr.
    EnterExitTransition* exitTransition() const;
    /// \brief Sets the transition of removed points to \a transition.
    void setExitTransition(EnterExitTransition* transition);

    /// \brief Returns the active line style.
    LineStyle* lineStyle() const;
    /// \brief Sets the line style to \a style.
    void setLineStyle(LineStyle* style);

    /// \brief Returns the antialiasing feather width in pixels.
    qreal antialiasingFeather() const;
    /// \brief Sets the antialiasing feather width to \a feather pixels, clamped to [0, 10].
    void setAntialiasingFeather(qreal feather);

    /// \brief Returns the grouped gap-rendering settings. The object is owned by the curve.
    LineCurveGaps* gaps() const;

    /// \brief Returns the grouped marker settings. The object is owned by the curve.
    SeriesMarker* marker() const;

    /// \brief Returns how the line joins consecutive data points.
    StepMode stepMode() const;
    /// \brief Sets how the line joins consecutive data points to \a mode.
    void setStepMode(StepMode mode);

    /// \brief Returns the largest number of data points kept, or 0 for no limit.
    int capacity() const;
    /// \brief Limits the curve to its newest \a capacity data points, dropping the others at once; 0 or less removes the limit.
    void setCapacity(int capacity);

    /// \brief Appends a single data point (\a x, \a y) to the curve. Triggers a redraw.
    Q_INVOKABLE void appendData(qreal x, qreal y);
    /// \brief Appends \a count data points of interleaved XY doubles, <tt>[x0, y0, x1, y1, ...]</tt>.
    ///
    /// The batch updates the data ranges, notifies, and repaints once. It appears at once, ending a running
    /// transition. A curve that stores floats converts them to doubles; an empty one takes the precision of
    /// the batch. Data of another size than twice \a count logs a warning and changes nothing.
    void appendData(const std::vector<double>& data, int count);
    /// \brief Appends \a count data points of interleaved XY floats, like \c appendData(). A curve that stores doubles keeps doubles.
    void appendDataF(const std::vector<float>& data, int count);
    /// \brief Queues a moved double buffer for \c appendData() on the curve's thread. Thread-safe.
    void postAppendData(std::vector<double>&& data, int count);
    /// \brief Queues a moved float buffer for \c appendDataF() on the curve's thread. Thread-safe.
    void postAppendDataF(std::vector<float>&& data, int count);
    /// \brief Appends the data points that a producer thread pushes into \a queue, like \c appendData().
    ///
    /// Each item is one data point, so the queue must have two values per item, X and Y; another number logs a
    /// warning and changes nothing. The curve shares ownership of the queue and is its only consumer. It takes all
    /// waiting data points once per frame while data arrives. While none arrives, or the curve isn't drawn, it checks
    /// the queue on a timer. Replaces the previous queue, whose unread data points stay in it.
    void setInputQueue(std::shared_ptr<LockFreeQueue<double>> queue);
    /// \brief Appends the data points that a producer thread pushes into \a queue, like \c appendDataF().
    void setInputQueue(std::shared_ptr<LockFreeQueue<float>> queue);
    /// \brief Stops reading the input queue and releases it.
    void setInputQueue(std::nullptr_t);
    /// \brief Replaces data point \a index with (\a x, \a y). Triggers a redraw.
    ///
    /// An \a index out of range logs a warning and changes nothing.
    Q_INVOKABLE void replaceData(int index, qreal x, qreal y);
    /// \brief Replaces the curve data with \a data (a list of QPointF values).
    Q_INVOKABLE void setData(const QList<QPointF>& data);
    /// \brief Sets data from separate X and Y vectors. If sizes don't match, the shorter length is used.
    void setData(const std::vector<double>& xs, const std::vector<double>& ys);
    using PlotSeries::postData;
    using PlotSeries::postDataF;
    using PlotSeries::setData;
    using PlotSeries::setDataF;
    /// \brief Removes all data points from the curve.
    Q_INVOKABLE void clearData() override;
    /// \brief Returns the legend entry: the symbol, color, line, and marker of the curve.
    std::optional<LegendEntry> legendEntry() const override;

protected:
    /// \cond INTERNAL
    Internal::InspectionSource inspectionSource() const override;
    bool inspectionAvailable() const override;
    void updatePolish() override;
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updatePaintNodeData) override;
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    /// \endcond
    /// \brief Returns \c true if \a point lies within the curve's hit-test region.
    bool contains(const QPointF& point) const override;
    /// \brief Returns \c true for \c GradientFill, \c GradientStroke, \c Glow, and \c FadeTrail.
    bool supportsEffect(const SeriesEffect& effect) const override;
    /// \brief Applies new points, animating to them when a transition is enabled.
    void applyDataPoints(DataPointInput&& input) override;
    /// \brief Refreshes cached geometry when a bound axis changes between linear and log scale.
    void onAxisScaleChanged() override;
    /// \brief Refreshes the vertex cache and the hit-test chunks after the points changed.
    void onDataPointsChanged(const DataUpdate& dataUpdate) override;

signals:
    /// \brief Emitted when the color property changes.
    void colorChanged();
    /// \brief Emitted when the lineWidth property changes.
    void lineWidthChanged();
    /// \brief Emitted when the hoverColor property changes.
    void hoverColorChanged();
    /// \brief Emitted when the hoverRadius property changes.
    void hoverRadiusChanged();
    /// \brief Emitted when the enterTransition property changes.
    void enterTransitionChanged();
    /// \brief Emitted when the updateTransition property changes.
    void updateTransitionChanged();
    /// \brief Emitted when the exitTransition property changes.
    void exitTransitionChanged();
    /// \brief Emitted when the lineStyle property changes.
    void lineStyleChanged();
    /// \brief Emitted when the antialiasingFeather property changes.
    void antialiasingFeatherChanged();
    /// \brief Emitted when the stepMode property changes.
    void stepModeChanged();
    /// \brief Emitted when the capacity property changes.
    void capacityChanged();

private:
    void onLineStyleChanged();
    void onLineStyleDestroyed();
    void onNanGapModeChanged();
    void onMarkerShapeChanged();

    bool hasGradientEffect() const;
    GradientColorPayload resolveGradientColorPayload() const;
    GradientFillPayload resolveGradientFillPayload() const;
    Range gradientDataRange(Qt::Orientation direction) const;
    // The points the running transition fades, as indices into the render data, which leaves out
    // invalid points in NanGapMode::Connect.
    Internal::ItemFade renderedFade() const;

    template <typename T> void readInputQueue(std::shared_ptr<LockFreeQueue<T>> queue);

    void applyNewData(std::vector<float>&& newData, int newPointCount);
    void applyNewData(std::vector<double>&& newData, int newPointCount);
    // Replaces the points with float data copied from \a xyInterleaved, without a transition.
    void applyFloatArray(const float* xyInterleaved, int pointCount);
    const float* renderData() const;
    CurveDataView sourceDataView() const;
    // Number of data points in renderData() / sourceDataView(); smaller than the point count
    // when NanGapMode::Connect has removed invalid data points.
    int renderPointCount() const;
    void refreshVertexCacheForDataChange();
    // Returns how the data texture takes the points for a frame that draws \a drawnPointCount of them, with room for up to \a capacity.
    Internal::DataTextureStream dataTextureStream(int drawnPointCount, int capacity) const;
    // Returns the first of drawnPointCount render points that the data texture does not hold yet, or 0 when all must be uploaded.
    int firstChangedPoint(int drawnPointCount) const;
    // Sizes vertexCache_ for the render points, writing only the points it does not hold yet.
    void updateVertexCache();
    // Brings chunks_ up to date; chunks before the last one it holds are kept.
    void rebuildChunks() const;
    // Moves chunks_ past the data points dropped since they were brought up to date.
    void slideChunks() const;
    // Drops the chunks after a change of more than appended data points.
    void clearChunks();
    void invalidateVertices();
    void invalidateData();
    void cancelRunningTransition();
    // Shows the target data of a transition that stopped before its end.
    void finishTransition();
    // Starts a transition from the points drawn now to the stored points, the new data.
    void startTransition(std::vector<double>&& from, int fromCount);
    // Shows the next frame of the running transition, or the stored points when it ends.
    void showTransitionFrame();
    void advanceTransition();

    QColor color_{ColorPalette::dark().seriesPrimary};
    qreal lineWidth_{1.0};
    QColor hoverColor_;
    qreal hoverRadius_;
    Internal::InputQueueReader* inputQueueReader_;
    // While its run is pending, the frames are the store's drawn points; the stored points are its target.
    std::unique_ptr<TransitionRunner> transition_;
    // The previous transition frame, reused for the next one.
    std::vector<double> frameBuffer_;
    QPointer<LineStyle> lineStyle_{new SolidLine{this}};
    qreal antialiasingFeather_{1.0};
    bool styleChanged_{false};
    LineCurveGaps* gaps_{new LineCurveGaps{this}};
    SeriesMarker* marker_{new SeriesMarker{MarkerShape::None, 4.0, SeriesMarker::NoneShape::Accepted, this}};
    StepMode stepMode_{StepMode::None};
    LineCurveLineRenderer lineRenderer_;
    LineCurvePointRenderer pointRenderer_;

    // True when vertex buffer needs to be rebuilt (style or point-count changed). A change of the
    // render data is told by its revision. Does NOT include axis-range, color, lineWidth, or
    // markerSize changes — those only require a material-uniform update, which happens every frame in paint().
    bool dataChanged_{true};
    // Render revision of the points last uploaded to the GPU.
    std::uint64_t uploadedRevision_{0};
    // Number of points last uploaded to the GPU, and how many the render data had dropped before them.
    int uploadedPointCount_{0};
    qint64 uploadedDroppedCount_{0};
    // Whether the points were last appended to, so more are expected and the GPU buffers get room for them.
    bool growing_{false};
    // Render revision of the points the vertex cache was built from.
    std::uint64_t vertexCacheRevision_{0};

    // Pre-built vertex cache. The render thread consumes it via a single memcpy, which is
    // significantly faster than writing to GPU-mapped memory struct-by-struct.
    LineCurveVertexCache vertexCache_;

    // Data-space bounding boxes per chunk of kChunkSize points, extended to
    // adjacent boundary points to cover bridging segments between chunks.
    // Brought up to date lazily when chunksValid_ is false. Marked mutable for lazy init
    // from the const contains() path.
    mutable std::vector<CurveChunk> chunks_;
    mutable bool chunksValid_{false};
    // Data points dropped since the chunks were last brought up to date.
    mutable qint64 chunksDroppedCount_{0};
};

} // namespace QAccelPlot
