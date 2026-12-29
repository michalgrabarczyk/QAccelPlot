//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/ColormappedSeries.hpp"
#include "QAccelPlot/series/PointSpatialIndex.hpp"
#include "QAccelPlot/series/SeriesMarker.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"
#include "QAccelPlot/transitions/TransitionRunner.hpp"

#include <QColor>
#include <QJSValue>
#include <QList>
#include <QPointF>

#include <initializer_list>
#include <memory>
#include <optional>
#include <vector>

namespace QAccelPlot {

namespace Internal {
class HoverIndexBudget;
}

/// \brief A hardware-accelerated QML item that renders large sets of unconnected 2D points as markers.
///
/// Every point is drawn as a GPU billboard with one of the marker shapes shared with \c LineCurve.
/// Points are colored uniformly with \c color, or by a per-point scalar value mapped through
/// \c colormap. Points are colored uniformly while \c colormap is null or no values are stored.
///
/// Positions and values are uploaded as a single data texture; the vertex buffer depends only on the
/// point count, so updating a cloud of constant size is one texture upload per frame. Methods whose
/// names end in \c F take interleaved float XY pairs <tt>[x0, y0, x1, y1, …]</tt> and an optional
/// value vector with one float per point; the others take doubles for both, and keep them as
/// doubles. \c valueAt(), the value range, and inspection return the values as stored.
/// \c postData() and \c postDataF() may be called from any thread.
///
/// \par Invalid points
/// Non-finite coordinates, and non-positive coordinates on a logarithmic axis, are kept in storage
/// so indices stay stable, but they are not drawn, not hit-tested, and do not contribute to data ranges.
/// A point with a non-finite value, or a value at or below zero under \c Colormap::logScale, is drawn
/// in the colormap's \c ColormapExtremes::invalidColor, or in the uniform \c color while that is
/// unset, and does not count toward an unset bound of the value range. A point whose value lies past
/// the value range or a threshold takes the colormap's \c Colormap::extremes colors, as
/// \c ColormapExtremes describes. \c hoverColor still marks either when hovered.
///
/// \par Transitions
/// \c enterTransition animates added points, \c updateTransition kept points, and \c exitTransition
/// removed points, matched by index; a staggered transition follows the point order, so sort the
/// points to sweep across the plot. With a \c MorphTransition, kept points move to their new
/// position, and their values, when the old and the new points both have them, change with them.
/// \c count, \c pointAt(), \c valueAt(), the data and value ranges, and inspection use the new data
/// from the start of the animation, while hover picks the points as drawn. While a transition is
/// enabled, \c setValues() animates as well. Values are interpolated in double precision.
/// Replacing, clearing, or cancelling a transition skips to the new data; \c clearData() runs the
/// exit transition.
///
/// \par Precision
/// Double values map onto the colormap as split-precision values, a float high part plus a float
/// low part, so points that differ far below float resolution, such as <tt>1e6 + k * 1e-3</tt>,
/// take different colors. A log-scale colormap maps the high parts only, at float precision. Float
/// values map at float precision.
///
/// \par Limits
/// The number of renderable points is bounded by the GPU's maximum texture size: for an 8192-pixel
/// limit, about 33 million points without values, 22 million with float values, or 16 million with
/// double values, and twice that for 16384. Points beyond it are not drawn or hovered, and a warning
/// is logged once. A cloud with double values beyond it draws nothing.
///
/// \sa LineCurve, Axis, ColormappedSeries, ColorBar, MorphTransition, DrawTransition
class PointCloud : public ColormappedSeries {
    Q_OBJECT
    QML_NAMED_ELEMENT(PointCloud)

    /// \brief Uniform marker color, also used by the legend. Default: \c Colors.dark.seriesPrimary.
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    /// \brief Grouped marker settings, e.g. <tt>marker.shape</tt> and <tt>marker.size</tt>. <tt>marker.shape</tt>
    /// defaults to \c Circle and does not accept \c None, because a cloud always draws markers; <tt>marker.size</tt>
    /// defaults to 3.
    Q_PROPERTY(SeriesMarker* marker READ marker CONSTANT)
    /// \brief Antialiasing feather width in pixels, clamped to [0, 10]. Has effect only when the inherited \c antialiasing is \c true. Default: 1.
    Q_PROPERTY(qreal antialiasingFeather READ antialiasingFeather WRITE setAntialiasingFeather NOTIFY antialiasingFeatherChanged)
    /// \brief Color of the hovered point, over \c color and the colormap. Unset by default: no highlight.
    ///
    /// Reads an invalid color while unset; assign \c undefined to remove the highlight.
    Q_PROPERTY(QColor hoverColor READ hoverColor WRITE setHoverColor RESET resetHoverColor NOTIFY hoverColorChanged)
    /// \brief Pick distance in pixels beyond a drawn point, <tt>marker.size</tt> from its center, clamped to at least 0;
    /// 0 picks only the drawn point. Default: 6.
    Q_PROPERTY(qreal hoverRadius READ hoverRadius WRITE setHoverRadius NOTIFY hoverRadiusChanged)
    /// \brief Transition of the points a data change adds, or \c nullptr to show them at once.
    Q_PROPERTY(EnterExitTransition* enterTransition READ enterTransition WRITE setEnterTransition NOTIFY enterTransitionChanged)
    /// \brief Transition of the points a data change keeps, or \c nullptr to move them at once.
    Q_PROPERTY(DataTransition* updateTransition READ updateTransition WRITE setUpdateTransition NOTIFY updateTransitionChanged)
    /// \brief Transition of the points a data change removes, or \c nullptr to remove them at once.
    Q_PROPERTY(EnterExitTransition* exitTransition READ exitTransition WRITE setExitTransition NOTIFY exitTransitionChanged)
    /// \brief Read-only: index of the valid point nearest the pointer within \c hoverRadius, or -1 when none.
    Q_PROPERTY(int hoveredIndex READ hoveredIndex NOTIFY hoveredIndexChanged)

public:
    /// \brief Constructs a PointCloud with the given \a parent.
    explicit PointCloud(QQuickItem* parent = nullptr);
    /// \brief Destroys the point cloud, ending its animation on the assigned transition.
    ~PointCloud() override;

    /// \brief Returns the uniform marker color.
    QColor color() const;
    /// \brief Sets the uniform marker color to \a color.
    void setColor(const QColor& color);

    /// \brief Returns the grouped marker settings. The object is owned by the cloud.
    SeriesMarker* marker() const;

    /// \brief Returns the antialiasing feather width in pixels.
    qreal antialiasingFeather() const;
    /// \brief Sets the antialiasing feather width to \a feather pixels, clamped to [0, 10].
    void setAntialiasingFeather(qreal feather);

    /// \brief Returns the color of the hovered point, or an invalid color while unset.
    QColor hoverColor() const;
    /// \brief Sets the color of the hovered point to \a color. An invalid color removes the highlight.
    void setHoverColor(const QColor& color);
    /// \brief Unsets the color of the hovered point, so no highlight is drawn.
    void resetHoverColor();

    /// \brief Returns the hover pick distance beyond a drawn point, in pixels.
    qreal hoverRadius() const;
    /// \brief Sets the hover pick distance beyond a drawn point to \a radius pixels. Negative values are clamped to 0.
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

    /// \brief Returns the index of the hovered point, or -1.
    int hoveredIndex() const;

    /// \brief Replaces the points with a list from QML.
    ///
    /// Each data point is <tt>[x, y]</tt>, <tt>{ x, y }</tt>, or <tt>Qt.point(x, y)</tt>. A coordinate is a number
    /// or a \c Date, read as milliseconds since the Unix epoch. \c null marks a missing data point or coordinate
    /// and is stored as NaN. An unreadable one is stored as NaN too, and the first one logs a warning. An
    /// argument that is not a list logs a warning and changes nothing. Clears per-point values.
    Q_INVOKABLE void setData(const QJSValue& points);
    /// \brief Replaces the points with separate lists of X and Y coordinates from QML, read like \c setData(points).
    ///
    /// If their lengths differ, the shorter one is used.
    Q_INVOKABLE void setData(const QJSValue& xs, const QJSValue& ys);
    /// \brief Replaces all points with \a points and clears per-point values.
    void setData(const QList<QPointF>& points);
    /// \brief Replaces all points with \a points, such as <tt>{{x0, y0}, {x1, y1}}</tt>, and clears per-point values.
    void setData(std::initializer_list<QPointF> points);
    /// \brief Sets one value per point, kept as a double.
    ///
    /// An empty list clears values; any other size must equal \c count. Points set as floats are converted to double first.
    Q_INVOKABLE void setValues(const QList<qreal>& values);
    /// \brief Returns point \a index, or a NaN point when \a index is out of range.
    Q_INVOKABLE QPointF pointAt(int index) const;
    /// \brief Returns the value of point \a index, or NaN when out of range or no values are stored.
    Q_INVOKABLE qreal valueAt(int index) const;

    /// \brief Sets double-precision positions and per-point \a values (empty, or exactly \a pointCount doubles).
    void setData(std::vector<double>&& xyInterleaved, std::vector<double>&& values, int pointCount);
    /// \brief Sets positions and per-point \a values (empty, or exactly \a pointCount floats).
    ///
    /// Values take half the GPU texture of \c setData() and map onto the colormap at float precision.
    void setDataF(std::vector<float>&& xyInterleaved, std::vector<float>&& values, int pointCount);
    using PlotSeries::postData;
    using PlotSeries::postDataF;
    using PlotSeries::setData;
    using PlotSeries::setDataF;
    /// \brief Thread-safe: queues \c setData(\a xyInterleaved, \a values, \a pointCount) to the item's thread.
    void postData(std::vector<double>&& xyInterleaved, std::vector<double>&& values, int pointCount);
    /// \brief Thread-safe: queues \c setDataF(\a xyInterleaved, \a values, \a pointCount) to the item's thread.
    void postDataF(std::vector<float>&& xyInterleaved, std::vector<float>&& values, int pointCount);
    /// \brief Removes all points and values.
    Q_INVOKABLE void clearData() override;
    /// \brief Returns the legend entry: the symbol, color, and marker of the points.
    std::optional<LegendEntry> legendEntry() const override;

    /// \brief Returns the index of the valid point within \c hoverRadius of item position \a position, or -1.
    ///
    /// The nearest point wins; on a tie, the one with the highest index.
    Q_INVOKABLE int pointIndexAt(const QPointF& position) const;
    /// \brief Returns \c true when a valid point lies within \c hoverRadius of item position \a point.
    ///
    /// Hover delivery uses this test, so stacked series underneath still receive hover events
    /// away from this cloud's points.
    bool contains(const QPointF& point) const override;

signals:
    /// \brief Emitted when the color property changes.
    void colorChanged();
    /// \brief Emitted when the antialiasingFeather property changes.
    void antialiasingFeatherChanged();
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
    /// \brief Emitted when the hovered point changes.
    void hoveredIndexChanged();

protected:
    /// \cond INTERNAL
    Internal::InspectionSource inspectionSource() const override;
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updatePaintNodeData) override;
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverMoveEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    /// \endcond

protected:
    /// \brief Applies new points without values, animating to them when a transition is enabled.
    void applyDataPoints(DataPointInput&& input) override;
    /// \brief Returns \c true for \c Glow and \c FadeTrail.
    bool supportsEffect(const SeriesEffect& effect) const override;
    /// \brief Rebuilds the hover index, because log dimensions map points differently.
    void onAxisScaleChanged() override;
    /// \brief Refreshes the hover index, the value range, and the count after the points changed.
    void onDataPointsChanged(const DataUpdate& dataUpdate) override;
    /// \brief Passes every point value to \a range.
    void collectColorValues(ColorValueRange& range) const override;

private:
    /// \brief Points of \c stride doubles each: (x, y), or (x, y, value).
    struct Points {
        std::vector<double> values;
        int count{0};
        int stride{2};
    };

    bool hasValues() const;
    bool validateValues(std::size_t valueCount, int pointCount) const;
    /// \brief Replaces the points by calling \a replace, animating the change when a transition applies.
    template <typename Replace> void replaceDataPoints(int pointCount, Replace&& replace);
    void applyData(std::vector<float>&& xyInterleaved, std::vector<float>&& values, int pointCount);
    void applyDoubleData(std::vector<double>&& xyInterleaved, std::vector<double>&& values, int pointCount);
    /// \brief Finishes a change of the values alone, which leaves the data ranges as they are.
    void finishValueChange(int previousCount);
    void setHoveredIndex(int index);
    /// \brief Returns the number of points that take part in hover: those drawn, without the ones an exit transition removes.
    int hoverPointCount() const;
    void invalidateSpatialIndex();
    /// \brief Returns \c true when the spatial index answers the next query, building it once scanning has cost as much.
    bool spatialIndexReady(PointSpatialIndex::Mapping mapping) const;

    /// \brief A hover query in the spatial index's coordinates. With the data, it decides the answer.
    struct HoverQuery {
        double x;
        double y;
        double radiusX;
        double radiusY;
        PointSpatialIndex::Mapping mapping;

        bool operator==(const HoverQuery& other) const;
    };

    int nearestPoint(const HoverQuery& query) const;
    /// \brief Replaces the values, animating from the drawn points.
    void animateValues(std::vector<double>&& values);
    /// \brief Returns the data as one point of doubles per stride: (x, y), or (x, y, value).
    std::vector<double> interleavedData() const;
    /// \brief Returns the points drawn now: the transition points, or the data.
    Points drawnPoints() const;
    /// \brief Animates from \a drawn to the data.
    void startTransition(Points&& drawn);
    void advanceTransition();
    /// \brief Draws the next frame of the running transition, or the data when it ends.
    void showTransitionFrame();
    /// \brief Shows the data instead of the transition points.
    void endTransition();
    /// \brief Ends the run and drops the transition points, without redrawing.
    void discardTransition();

    QColor color_{ColorPalette::dark().seriesPrimary};
    SeriesMarker* marker_{new SeriesMarker{MarkerShape::Circle, 3.0, SeriesMarker::NoneShape::Rejected, this}};
    qreal antialiasingFeather_{1.0};
    QColor hoverColor_;
    qreal hoverRadius_;
    int hoveredIndex_{-1};
    std::unique_ptr<TransitionRunner> transition_;
    // The previous transition frame, reused for the next one.
    std::vector<double> frameBuffer_;

    // Render revision of the data points last uploaded to the GPU.
    std::uint64_t uploadedRevision_{0};

    mutable PointSpatialIndex spatialIndex_;
    mutable bool spatialIndexValid_{false};
    // Render revision of the data points the spatial index holds.
    mutable std::uint64_t indexedRevision_{0};
    std::unique_ptr<Internal::HoverIndexBudget> spatialIndexBudget_;
    // The last hover query and its answer. Qt tests contains() several times per hover event
    // before the handler asks again, each time at the same position.
    mutable std::optional<HoverQuery> lastHoverQuery_;
    mutable int lastHoverIndex_{-1};
};

} // namespace QAccelPlot
