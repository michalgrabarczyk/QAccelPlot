//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/Category.hpp"
#include "QAccelPlot/series/ColormappedSeries.hpp"
#include "QAccelPlot/series/SpatialGrid.hpp"
#include "QAccelPlot/transitions/TransitionRunner.hpp"

#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

#include <QList>
#include <QQmlListProperty>

#include <array>
#include <memory>
#include <optional>
#include <vector>

namespace QAccelPlot {

namespace Internal {
class CategoryList;
class DataPointHover;
class RectVertexCache;
}
class BarMaterial;
class BarBorder;

/// \brief A hardware-accelerated QML item that renders a bar chart.
///
/// Each bar is a (position, value) pair. A vertical bar is centered on \c position along the X axis
/// and spans from \c baselineValue to \c value along the Y axis; \c orientation \c Qt.Horizontal swaps
/// the axes. Bars are uploaded to the GPU as a float data texture of two floats per bar, and
/// \c barWidth, \c barOffset, and \c baselineValue are applied in the shader, so changing them does not
/// re-upload the data. The \c setData() overloads keep doubles and upload them relative to an
/// origin near the viewport, so large positions such as epoch timestamps stay precise.
///
/// Bars with a NaN or infinite position, or a NaN value, are not drawn or hovered. An infinite
/// value extends the bar to the plot edge. Values below \c baselineValue extend the bar the other way.
///
/// A ranged bar is a (from, to, value) triple that spans from \c from to \c to along the position
/// axis, e.g. a histogram bin. \c barWidth and \c barOffset do not apply to ranged bars. A ranged bar
/// with a NaN edge is not drawn, and an infinite edge extends it to the plot edge. A series holds
/// either ranged bars or (position, value) bars.
///
/// Each bar can carry a \c category. List the categories in \c categories as \c Category objects,
/// as in <tt>QAccelPlot.Category { value: 0; name: "Loss"; color: "red" }</tt>. A bar is filled with
/// the color of the category whose \c value equals its \c category. Bars without a category, or whose
/// category has no color or is not listed, use \c color. The legend shows one row per category unless
/// a \c colormap is assigned.
///
/// For grouped bars, use one series per group with a narrower \c barWidth and a different \c barOffset.
///
/// Set \c antialiasing to smooth edges that fall between pixels. It is off by default because
/// bars that touch, such as histogram bins, then show faint seams.
///
/// \par Colormap
/// Assign a \c colormap to color each bar by \c colorSource: its \c value, or its \c position. The
/// position of a ranged bar is the middle of its edges as the colormap places them, and
/// \c barOffset does not apply. A colormap with at least two stops overrides \c color and the
/// category colors, and \c hoverColor still marks the hovered bar. Sources past the value range
/// or a threshold take the colormap's \c Colormap::extremes colors, as \c ColormapExtremes
/// describes. A bar whose source the colormap cannot map, such as an infinite one or a
/// non-positive one under \c Colormap::logScale, takes \c ColormapExtremes::invalidColor, and keeps
/// \c color or its category color while that is unset. Such a bar does not count toward an unset
/// bound of the value range. Sources reach the colormap as the origin-relative floats the bars
/// upload, so a source closer to a bound or threshold than their float spacing, such as 1e-4 past
/// one near 1e6 in data that starts at 0, may take the ramp color.
/// Bars can be histogram bins colored by their bin, with a \c ColorBar or the position axis as the
/// key:
///
/// \code
/// QAccelPlot.BarSeries {
///     orientation: Qt.Horizontal
///     colorSource: QAccelPlot.BarSeries.Position
///     colormap: QAccelPlot.Colormap { preset: QAccelPlot.Colormap.Viridis }
/// }
/// \endcode
///
/// The value range is scanned only while a colormap is assigned, so streaming bars without one does
/// not scan them. Without a colormap, \c dataValueMin and \c dataValueMax are 0 and 1.
///
/// \par Transitions
/// \c enterTransition animates added bars, \c updateTransition kept bars, and \c exitTransition
/// removed bars, matched by index. A \c GrowTransition grows bars from \c baselineValue, or from
/// the viewport edge the bars are drawn from when the value axis cannot place the baseline:
/// infinite, or at or below 0 on a log axis. Bars that change between ranged and
/// (position, value) all enter. \c count, \c barAt(), the data ranges, hover, and inspection use
/// the new data from the start of the animation. When a transition animates the change, the
/// \c setDataF() overloads store doubles. \c replaceData() and replacing, clearing, or canceling a
/// transition skip to the new data; \c clearData() runs the exit transition.
///
/// \par Limits
/// At most 16,777,216 (2^24) bars are drawn, because the shader indexes them in single precision. GPUs
/// with a maximum texture size below 8192 may draw fewer. Bars beyond the limit are not drawn, and a
/// warning is logged.
///
/// \sa RectangleSeries, Axis, Colormap, ColorBar, MorphTransition, DrawTransition, GrowTransition
class BarSeries : public ColormappedSeries {
    Q_OBJECT
    QML_NAMED_ELEMENT(BarSeries)
    Q_MOC_INCLUDE("QAccelPlot/series/BarBorder.hpp")

    /// \brief Direction the bars grow in. Default: \c Qt.Vertical, positions on the X axis and values on the Y axis.
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    /// \brief Bar width in position-axis data units. Default: 0.8. Clamped to at least 0.
    Q_PROPERTY(qreal barWidth READ barWidth WRITE setBarWidth NOTIFY barWidthChanged)
    /// \brief Shift of every bar along the position axis in data units, e.g. for grouped bars. Default: 0.
    Q_PROPERTY(qreal barOffset READ barOffset WRITE setBarOffset NOTIFY barOffsetChanged)
    /// \brief Value the bars start from. Default: 0.
    ///
    /// \c -Infinity, or a non-positive baseline on a logarithmic value axis, starts the bars at the plot edge.
    /// \c Axis::rescaleToData() then leaves room below the smallest bar.
    Q_PROPERTY(qreal baselineValue READ baselineValue WRITE setBaselineValue NOTIFY baselineValueChanged)
    /// \brief Minimum drawn bar width in pixels, so bars stay visible when zoomed out. Default: 1. Clamped to at least 0.
    Q_PROPERTY(qreal minimumWidth READ minimumWidth WRITE setMinimumWidth NOTIFY minimumWidthChanged)
    /// \brief Fill color of bars without a category color. Default: \c Colors.dark.seriesPrimary.
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    /// \brief The bars' categories. Default: empty.
    ///
    /// The first of categories that share a value or a name wins, and the others log a warning.
    /// Edits to a listed \c Category apply at once.
    Q_PROPERTY(QQmlListProperty<Category> categories READ categories NOTIFY categoriesChanged)
    /// \brief What the \c colormap maps to a bar's color. Default: \c Value.
    Q_PROPERTY(ColorSource colorSource READ colorSource WRITE setColorSource NOTIFY colorSourceChanged)
    /// \brief Outline inside each bar's edges, e.g. <tt>border.width: 1</tt>. Default: black, width 0, all edges.
    ///
    /// \c border.edges picks the edges it strokes, such as only the value end with
    /// <tt>border.edges: BarSeries.ValueEdge</tt>. \c BarBorder describes the edges and how the
    /// outline fits small bars.
    Q_PROPERTY(BarBorder* border READ border CONSTANT)
    /// \brief Fill color of the bar under the cursor. Unset by default: no highlight.
    ///
    /// Reads an invalid color while unset; assign \c undefined to remove the highlight.
    Q_PROPERTY(QColor hoverColor READ hoverColor WRITE setHoverColor RESET resetHoverColor NOTIFY hoverColorChanged)
    /// \brief Transition of the bars a data change adds, or \c nullptr to show them at once.
    Q_PROPERTY(EnterExitTransition* enterTransition READ enterTransition WRITE setEnterTransition NOTIFY enterTransitionChanged)
    /// \brief Transition of the bars a data change keeps, or \c nullptr to move them at once.
    Q_PROPERTY(DataTransition* updateTransition READ updateTransition WRITE setUpdateTransition NOTIFY updateTransitionChanged)
    /// \brief Transition of the bars a data change removes, or \c nullptr to remove them at once.
    Q_PROPERTY(EnterExitTransition* exitTransition READ exitTransition WRITE setExitTransition NOTIFY exitTransitionChanged)
    /// \brief Read-only: index of the bar under the cursor, or -1 when none.
    Q_PROPERTY(int hoveredIndex READ hoveredIndex NOTIFY hoveredIndexChanged)

public:
    /// \brief The part of a bar that the \c colormap maps to its color.
    enum class ColorSource {
        Value,   ///< \brief The bar's value.
        Position ///< \brief The bar's position, or the middle of a ranged bar's edges.
    };
    Q_ENUM(ColorSource)

    /// \brief An edge of a bar that \c border.edges can stroke, named relative to the bar.
    enum class Edge {
        ValueEdge = 0x1,                         ///< \brief The end of the bar at its value.
        BaseEdge = 0x2,                          ///< \brief The end of the bar at \c baselineValue.
        Sides = 0x4,                             ///< \brief Both edges along the bar.
        AllEdges = ValueEdge | BaseEdge | Sides, ///< \brief Every edge: \c ValueEdge, \c BaseEdge, and \c Sides.
    };
    /// \brief A combination of \c Edge values.
    Q_DECLARE_FLAGS(Edges, Edge)
    Q_FLAG(Edges)

    /// \brief Constructs a BarSeries with the given \a parent.
    explicit BarSeries(QQuickItem* parent = nullptr);
    /// \brief Destroys the series, ending its animation on the assigned transition.
    ~BarSeries() override;

    /// \brief Returns the direction the bars grow in.
    Qt::Orientation orientation() const;
    /// \brief Sets the direction the bars grow in to \a orientation.
    void setOrientation(Qt::Orientation orientation);

    /// \brief Returns the bar width in position-axis data units.
    qreal barWidth() const;
    /// \brief Sets the bar width to \a width data units. Negative values are clamped to 0.
    void setBarWidth(qreal width);

    /// \brief Returns the shift of every bar along the position axis in data units.
    qreal barOffset() const;
    /// \brief Sets the shift of every bar along the position axis to \a offset data units; ignores NaN and infinity.
    void setBarOffset(qreal offset);

    /// \brief Returns the value the bars start from.
    qreal baselineValue() const;
    /// \brief Sets the value the bars start from to \a baselineValue. NaN is ignored.
    void setBaselineValue(qreal baselineValue);

    /// \brief Returns the minimum drawn bar width in pixels.
    qreal minimumWidth() const;
    /// \brief Sets the minimum drawn bar width to \a width pixels. Negative values are clamped to 0.
    void setMinimumWidth(qreal width);

    /// \brief Returns the bar fill color.
    QColor color() const;
    /// \brief Sets the fill color to \a color.
    void setColor(const QColor& color);

    /// \brief Returns the categories as a QML list.
    QQmlListProperty<Category> categories();
    /// \brief Replaces the categories with \a categories. The series does not take ownership.
    void setCategories(const QList<Category*>& categories);

    /// \brief Returns what the colormap maps to a bar's color.
    ColorSource colorSource() const;
    /// \brief Sets what the colormap maps to a bar's color to \a source.
    void setColorSource(ColorSource source);

    /// \brief Returns the grouped outline settings. The object is owned by the series.
    ///
    /// Include \c QAccelPlot/series/BarBorder.hpp to use it from C++.
    BarBorder* border() const;

    /// \brief Returns the fill color of the hovered bar, or an invalid color while unset.
    QColor hoverColor() const;
    /// \brief Sets the fill color of the hovered bar to \a color. An invalid color removes the highlight.
    void setHoverColor(const QColor& color);
    /// \brief Unsets the fill color of the hovered bar, so no highlight is drawn.
    void resetHoverColor();

    /// \brief Returns the transition of added bars, or \c nullptr.
    EnterExitTransition* enterTransition() const;
    /// \brief Sets the transition of added bars to \a transition.
    void setEnterTransition(EnterExitTransition* transition);
    /// \brief Returns the transition of kept bars, or \c nullptr.
    DataTransition* updateTransition() const;
    /// \brief Sets the transition of kept bars to \a transition.
    void setUpdateTransition(DataTransition* transition);
    /// \brief Returns the transition of removed bars, or \c nullptr.
    EnterExitTransition* exitTransition() const;
    /// \brief Sets the transition of removed bars to \a transition.
    void setExitTransition(EnterExitTransition* transition);

    /// \brief Returns the index of the hovered bar, or -1 if none.
    int hoveredIndex() const;

    /// \brief Loads bars from \a bars, a QML list of numbers or objects.
    ///
    /// A number is the value of a bar at position = its list index. An object has \c position,
    /// \c value, and an optional \c category: a category \c value or \c name, with names resolved
    /// against \c categories now. A missing \c position is the list index; a missing \c value is
    /// NaN. Any other \c category is ignored with a warning.
    ///
    /// When any object has \c from or \c to, all bars are ranged: each object has \c from, \c to,
    /// \c value, and an optional \c category, and a missing \c from or \c to is NaN.
    ///
    /// A \c Date is read as milliseconds since the Unix epoch, and a \c QDate in a list from C++ as
    /// its midnight in UTC. Any other coordinate that is not a number is NaN, and the first one logs
    /// a warning.
    Q_INVOKABLE void setData(const QVariantList& bars);

    /// \brief Replaces bar \a index with (\a position, \a value), keeping its category. Triggers a redraw.
    ///
    /// An \a index out of range, or ranged bars, log a warning and change nothing.
    Q_INVOKABLE void replaceData(int index, qreal position, qreal value);
    /// \brief Like \c replaceData(\a index, \a position, \a value) and also sets the bar's category to \a category.
    ///
    /// \a category is a category \c value or \c name; \c null leaves the bar without a category. Any
    /// other value does too and logs a warning.
    Q_INVOKABLE void replaceData(int index, qreal position, qreal value, const QVariant& category);

    /// \brief Moves \a data and per-bar category values \a categories (empty, or exactly \a barCount) into the series.
    void setData(std::vector<double>&& data, std::vector<int>&& categories, int barCount);

    /// \brief Like \c setDataF(\a data, \a barCount) and also moves per-bar category values \a categories (empty, or exactly \a barCount) into the series.
    void setDataF(std::vector<float>&& data, std::vector<int>&& categories, int barCount);

    using PlotSeries::postData;
    using PlotSeries::postDataF;
    using PlotSeries::setData;
    using PlotSeries::setDataF;

    /// \brief Thread-safe: queues \c setData(\a data, \a categories, \a barCount) to the item's thread.
    void postData(std::vector<double>&& data, std::vector<int>&& categories, int barCount);

    /// \brief Thread-safe: queues \c setDataF(\a data, \a categories, \a barCount) to the item's thread.
    void postDataF(std::vector<float>&& data, std::vector<int>&& categories, int barCount);

    /// \brief Moves ranged bars into the series: \a data holds \a barCount × 3 doubles (from, to, value). Clears categories.
    void setRangedData(std::vector<double>&& data, int barCount);
    /// \brief Like \c setRangedData(\a data, \a barCount) and also moves per-bar category values \a categories (empty, or exactly \a barCount) into the series.
    void setRangedData(std::vector<double>&& data, std::vector<int>&& categories, int barCount);
    /// \brief Thread-safe: queues \c setRangedData(\a data, \a barCount) to the item's thread.
    void postRangedData(std::vector<double>&& data, int barCount);

    /// \brief Removes all bars.
    Q_INVOKABLE void clearData() override;
    /// \brief Returns the legend entry: the symbol and color of the bars.
    std::optional<LegendEntry> legendEntry() const override;
    /// \brief Returns one legend entry per category, or the \c legendEntry() when there are no categories or a \c colormap is assigned.
    QList<LegendEntry> legendEntries() const override;

    /// \brief Sets one category per bar, each a category \c value or \c name.
    ///
    /// An empty list clears them; any other size must equal \c count. \c null leaves its bar without a
    /// category. Any other value does too and logs a warning.
    Q_INVOKABLE void setDataPointCategories(const QVariantList& categories);

    /// \brief Returns bar \a index as an object with \c position and \c value, or \c from, \c to, and \c value for a ranged bar.
    ///
    /// Includes \c category when the bars have categories, and \c categoryName when that category
    /// has a name. Returns an empty object when \a index is out of range.
    Q_INVOKABLE QVariantMap barAt(int index) const;

    /// \brief Returns the index of the topmost bar under item position \a position, or -1.
    Q_INVOKABLE int barIndexAt(const QPointF& position) const;
    /// \brief Returns \c true when a bar lies under item position \a point.
    ///
    /// Hover delivery uses this test, so stacked series underneath still receive hover events outside the bars.
    bool contains(const QPointF& point) const override;

signals:
    /// \brief Emitted when the orientation property changes.
    void orientationChanged();
    /// \brief Emitted when the barWidth property changes.
    void barWidthChanged();
    /// \brief Emitted when the barOffset property changes.
    void barOffsetChanged();
    /// \brief Emitted when the baselineValue property changes.
    void baselineValueChanged();
    /// \brief Emitted when the minimumWidth property changes.
    void minimumWidthChanged();
    /// \brief Emitted when the color property changes.
    void colorChanged();
    /// \brief Emitted when a category is added, removed, or edited.
    void categoriesChanged();
    /// \brief Emitted when the colorSource property changes.
    void colorSourceChanged();
    /// \brief Emitted when the hoverColor property changes.
    void hoverColorChanged();
    /// \brief Emitted when the enterTransition property changes.
    void enterTransitionChanged();
    /// \brief Emitted when the updateTransition property changes.
    void updateTransitionChanged();
    /// \brief Emitted when the exitTransition property changes.
    void exitTransitionChanged();
    /// \brief Emitted when the hovered bar index changes.
    void hoveredIndexChanged();

protected:
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) override;
    /// \brief Returns true: bars are inspected as records.
    bool recordInspectionSupported() const override;
    /// \brief Returns the bar at \a index with its position, value, and category.
    InspectionRecord inspectionRecord(int index) const override;
    /// \brief Returns the bar drawn at the series-local \a position.
    InspectionRecord inspectionRecordAt(const QPointF& position) const override;
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverMoveEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    /// \brief Applies new (position, value) bars, animating to them when a transition is enabled.
    void applyDataPoints(DataPointInput&& input) override;
    /// \brief Returns 2: \c setData() and \c setDataF() take (position, value) bars, whatever the current layout.
    int dataPointValueCount() const override;
    /// \brief Repaints with the coordinates mapped for the new scale.
    void onAxisScaleChanged() override;
    DataRanges computeDataRanges() const override;
    /// \brief Returns the ranges bars [\a first, \a last) add to the data ranges, as \c computeDataRanges() includes them.
    DataPointStore::Ranges dataPointRanges(int first, int last) const override;
    /// \brief Asks for room at the smallest bar when the value axis cannot place \c baselineValue, or at the largest one for \c +Infinity.
    Internal::FitRoom fitRoom(Qt::Orientation dimension) const override;
    /// \brief Returns \c true for \c Glow.
    bool supportsEffect(const SeriesEffect& effect) const override;
    /// \brief Refreshes the vertices, the hover index, and the value range after the bars changed.
    void onDataPointsChanged(const DataUpdate& dataUpdate) override;
    /// \brief Passes the \c colorSource value of every bar to \a range while a colormap is assigned.
    ///
    /// Ranged bars pass both edges for \c Position. Bars with a missing position or value pass nothing.
    void collectColorValues(ColorValueRange& range) const override;

private:
    // A set of bars: count bars of stride values each, with one category per bar or none.
    struct Bars {
        std::vector<double> values;
        std::vector<int> categories;
        // Flags the bars without a category; empty when every bar in categories has one.
        std::vector<bool> uncategorized;
        int count{0};
        int stride{2};
    };

    // The ranges one bar adds to the data ranges along the position and value axes.
    struct BarRanges {
        std::optional<Range> position;
        std::optional<Range> value;
    };

    // Returns whether bar \a index can be replaced by replaceData(); warns otherwise.
    bool validateReplacedBar(int index) const;
    // Replaces the coordinates of bar \a index, keeping its category.
    void replaceBar(int index, qreal position, qreal value);
    // Gives bar \a index the category \a category, or none.
    void setBarCategory(int index, std::optional<int> category);
    void onCategoriesChanged();
    bool validateDataArguments(std::size_t valueCount, std::size_t categoryCount, int barCount, int barValueCount = 2) const;
    // Switches between (position, value) and (from, to, value) bars; dropping the bars when it changes.
    void setRanged(bool ranged);
    void applyData(std::vector<double>&& data, std::vector<int>&& categories, int barCount, std::vector<bool>&& uncategorized = {});
    void applyRangedData(std::vector<double>&& data, std::vector<int>&& categories, int barCount, std::vector<bool>&& uncategorized = {});
    // True when replacing the bars with barCount bars, ranged or not, may start a transition.
    bool animatesBars(bool ranged, int barCount) const;
    // Replaces the bars, animating from the drawn ones when \a animate is set.
    void applyBars(std::vector<double>&& data, bool ranged, std::vector<int>&& categories, int barCount, bool animate, std::vector<bool>&& uncategorized = {});
    void applyFloatData(std::vector<float>&& data, std::vector<int>&& categories, int barCount);
    // Replaces the bars with float data, without a transition.
    void applyFloatBars(std::vector<float>&& data, std::vector<int>&& categories, int barCount);
    void setDataFFromArray(const float* data, int barCount);
    // True while transition bars are drawn instead of the data.
    bool showsTransitionFrame() const;
    // Returns the stored bars as doubles.
    std::vector<double> storedBars() const;
    // Returns the bars drawn now: the transition bars, or the data.
    Bars drawnBars() const;
    int drawnBarCount() const;
    const std::vector<int>& drawnCategories() const;
    // Returns the category of drawn bar \a index, or std::nullopt when it has none.
    std::optional<int> drawnCategory(int index) const;
    // Returns one category per transition bar: those of the data, then those of \a previous for the bars
    // that exit. Empty when no bar has a category.
    std::vector<int> transitionCategories(const std::vector<int>& previous, int transitionBarCount) const;
    // Returns the flags of the \a barCount transition bars without a category, read like transitionCategories().
    std::vector<bool> transitionUncategorized(std::size_t barCount, const std::vector<int>& previous, const std::vector<bool>& previousUncategorized) const;
    // Sets the categories of the transition bars from the data and from \a previous for the bars that exit.
    void updateTransitionCategories(const std::vector<int>& previous, const std::vector<bool>& previousUncategorized, int transitionBarCount);
    // Animates from \a drawn to the data.
    void startTransition(Bars&& drawn);
    void advanceTransition();
    // Draws the next frame of the running transition, or the data when it ends.
    void showTransitionFrame();
    // Drops the transition bars, so the data is drawn.
    void endTransition();
    // Invalidates what depends on the bar geometry after a barWidth, barOffset, baselineValue, or orientation change.
    void onGeometryChanged();
    bool isHorizontal() const;
    // Number of values per bar: (position, value), or (from, to, value) for ranged bars.
    int valuesPerBar() const;
    // Returns value \a offset of bar \a index, counted within the bar.
    double component(int index, int offset) const;
    double value(int index) const;
    // Returns the range of bar \a index along the position axis, both NaN when the bar has none.
    std::array<double, 2> positionSpan(int index) const;
    // Returns bar \a index as data-space edges (x1, y1, x2, y2), all NaN when the bar is not drawn.
    std::array<double, 4> barRect(int index) const;
    bool hasCategories() const;
    // Tests bar \a index against item position \a position in pixels, widened like the shader draws it.
    bool containsInPixels(int index, const QPointF& position) const;
    QSGNode* releaseNode(QSGNode* oldNode) const;
    // Sets the uniforms for drawing the first \a renderCount of the drawn bars.
    void updateMaterial(BarMaterial& material, int renderCount) const;
    // Uploads the colormap ramp and sets the uniforms that place each bar on it.
    void updateColormapUniforms(BarMaterial& material, QQuickWindow* window) const;
    // True when the colormap colors the bars instead of color and the category colors.
    bool colormapped() const;
    void ensureSpatialGrid() const;
    // Builds the vertices of the first \a barCount of the drawn bars.
    void buildVertexCache(int barCount);
    // Returns the ranges bar \a index adds to the data ranges; none for a bar that is not drawn.
    BarRanges barRanges(int index, bool logPosition, bool logValue) const;

    Qt::Orientation orientation_{Qt::Vertical};
    qreal barWidth_{0.8};
    qreal barOffset_{0.0};
    qreal baselineValue_{0.0};
    qreal minimumWidth_{1.0};
    QColor color_;
    std::unique_ptr<Internal::CategoryList> categories_;
    ColorSource colorSource_{ColorSource::Value};
    BarBorder* border_;
    std::unique_ptr<Internal::DataPointHover> hover_;
    std::unique_ptr<TransitionRunner> transition_;
    // Categories of the bars drawn while a transition runs: the new bars, then the removed ones
    // that shrink away. Empty when no bar has one.
    std::vector<int> transitionCategories_;
    // One flag per entry of transitionCategories_, set for the bars without a category.
    std::vector<bool> transitionUncategorized_;
    // The previous transition frame, reused for the next one.
    std::vector<double> frameBuffer_;
    // Render revision of the bars last uploaded to the GPU.
    std::uint64_t uploadedRevision_{0};
    // Vertex colors are category colors when categories are set; otherwise \c color is a uniform.
    std::unique_ptr<Internal::RectVertexCache> vertexCache_;
    // Whether the vertex cache holds category colors.
    bool vertexCacheHasCategories_{false};
    // Built on the first hit test after a data or geometry change, so streaming without hover skips it.
    mutable std::vector<double> hitRects_;
    mutable SpatialGrid spatialGrid_;
    mutable bool spatialGridValid_{false};
};

Q_DECLARE_OPERATORS_FOR_FLAGS(BarSeries::Edges)

} // namespace QAccelPlot
