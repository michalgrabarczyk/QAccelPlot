//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/SeriesEffect.hpp"
#include "QAccelPlot/inspection/SeriesInspection.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/series/DataPointStore.hpp"

#include <QList>
#include <QPointer>
#include <QQmlListProperty>
#include <QQuickItem>
#include <QRectF>
#include <QString>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

#include <limits>
#include <optional>
#include <string>
#include <vector>

namespace QAccelPlot {

namespace Internal {
class DataPointHover;
class SeriesEffectList;
}

struct LegendEntry;

/// \brief Common QML item contract for data series hosted by \c PlotView.
///
/// PlotSeries owns the integration shared by every plot type: axis bindings,
/// plot-area layout, data-range reporting, legend metadata, and a common C++ data-setting API
/// backed by the series' data points. Concrete series define their data point layout, rendering,
/// and hit testing.
///
/// \c setData(), \c setDataF(), \c postData(), and \c postDataF() take interleaved values, one data
/// point after another, in the layout of the series:
///
/// | Series               | Data point                    | Values |
/// | -------------------- | ----------------------------- | ------ |
/// | \c LineCurve         | (x, y)                        | 2      |
/// | \c PointCloud        | (x, y)                        | 2      |
/// | \c RectangleSeries   | (x1, y1, x2, y2)              | 4      |
/// | \c BarSeries         | (position, value)             | 2      |
/// | \c BandSeries        | (x, low, high)                | 3      |
/// | \c ErrorBarSeries    | (x, y, low, high)             | 4      |
/// | \c CandlestickSeries | (x, open, high, low, close)   | 5      |
/// | \c HeatmapSeries     | cell value                    | 1      |
///
/// The buffer holds \a count times that many values. A \c HeatmapSeries takes its cells row by row,
/// \c columns per row. Series-specific setters take other layouts, such as point values,
/// categories, or ranged bars.
///
/// Series smooth their edges with the inherited \c antialiasing property. \c HeatmapSeries ignores it.
///
/// | Series               | Default \c antialiasing | Smoothed edges                |
/// | -------------------- | ----------------------- | ----------------------------- |
/// | \c LineCurve         | \c true                 | lines and markers             |
/// | \c PointCloud        | \c true                 | markers                       |
/// | \c BandSeries        | \c true                 | edge lines                    |
/// | \c ErrorBarSeries    | \c true                 | lines and caps                |
/// | \c CandlestickSeries | \c true                 | bodies, wicks, and OHLC lines |
/// | \c RectangleSeries   | \c false                | rectangles and their border   |
/// | \c BarSeries         | \c false                | bars and their border         |
///
/// \sa LineCurve, PointCloud, RectangleSeries, BarSeries, BandSeries, ErrorBarSeries, CandlestickSeries, HeatmapSeries, QAccelPlot
class PlotSeries : public QQuickItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(PlotSeries)
    QML_UNCREATABLE("PlotSeries is a base class for concrete plot series.")

    /// \brief Identifying name used by the default legend.
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    /// \brief Horizontal axis used for data-to-pixel coordinate mapping. Default: the \c xAxis of the plot.
    ///
    /// Assign \c undefined to restore the default. \c null means no axis: the series is not drawn. A
    /// visible series that has data but no axis logs a warning.
    Q_PROPERTY(Axis* xAxis READ xAxis WRITE setXAxis RESET resetXAxis NOTIFY xAxisChanged)
    /// \brief Vertical axis used for data-to-pixel coordinate mapping. Default: the \c yAxis of the plot.
    ///
    /// Assign \c undefined to restore the default. \c null means no axis, as for \c xAxis.
    Q_PROPERTY(Axis* yAxis READ yAxis WRITE setYAxis RESET resetYAxis NOTIFY yAxisChanged)
    /// \brief Plot area in parent-item coordinates, assigned by \c PlotView.
    Q_PROPERTY(QRectF plotRect READ plotRect WRITE setPlotRect NOTIFY plotRectChanged)
    /// \brief Symbol style requested from the default legend.
    Q_PROPERTY(LegendSymbol legendSymbol READ legendSymbol WRITE setLegendSymbol NOTIFY legendSymbolChanged)
    /// \brief Whether the series reacts to the mouse cursor. Default: \c true.
    ///
    /// When \c false, the series is never hovered and hover reaches the series beneath it.
    /// \c QACCELPLOT_HOVER_ENABLED=0 turns hover off for every series regardless of this property.
    /// \c HeatmapSeries has no hover and ignores it.
    Q_PROPERTY(bool hoverEnabled READ hoverEnabled WRITE setHoverEnabled NOTIFY hoverEnabledChanged)
    /// \brief Read-only: \c true while the mouse cursor is over the series.
    ///
    /// Only the topmost series under the cursor is hovered. A series with a \c hoveredIndex is hovered
    /// while that index is not -1. A \c HeatmapSeries is never hovered.
    Q_PROPERTY(bool hovered READ hovered NOTIFY hoveredChanged)
    /// \brief Read-only: \c true while a transition animates the series' data.
    ///
    /// Series without transitions always report \c false.
    Q_PROPERTY(bool animating READ animating NOTIFY animatingChanged)

    /// \brief Revision incremented by every accepted change of the series' records.
    Q_PROPERTY(quint64 dataRevision READ dataRevision NOTIFY dataRevisionChanged)
    /// \brief Read-only constant: data queries for this series.
    Q_PROPERTY(SeriesInspection* inspection READ inspection CONSTANT)
    /// \brief Read-only: number of records stored, including invalid ones.
    ///
    /// A record is one data point of the layout in the class description: a point of a \c LineCurve
    /// or \c PointCloud, a rectangle, a bar, a band sample, an error bar, a candle, or a heatmap cell. A
    /// \c HeatmapSeries counts \c columns × \c rows cells, without an incomplete last row.
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    /// \brief Visual effects drawn with the series, such as \c GradientFill or \c Glow.
    ///
    /// An effect the series does not support logs a warning and is ignored. Of several effects of
    /// one type, the first enabled one applies. See \c SeriesEffect for the effects each series supports.
    Q_PROPERTY(QQmlListProperty<SeriesEffect> effects READ effects)

public:
    /// \brief Supported default legend symbols.
    ///
    /// \c Line draws the series line style and marker, \c Fill a filled swatch, \c Marker only
    /// the series marker shape (used by unconnected series such as \c PointCloud), and \c Candle an
    /// up candle next to a down candle (used by \c CandlestickSeries).
    enum class LegendSymbol { Line, Fill, Marker, Candle };
    Q_ENUM(LegendSymbol)

    /// \brief Ranges of a data update that the caller already knows.
    ///
    /// Passed with the data, they are reported to the axes in place of a scan over the records.
    /// A dimension whose min and max are not finite or not ordered reports no range. A series with a
    /// \c capacity discards them once it drops a part of the data.
    struct DataBounds {
        qreal xMin; ///< \brief Smallest value on the horizontal axis.
        qreal xMax; ///< \brief Largest value on the horizontal axis.
        qreal yMin; ///< \brief Smallest value on the vertical axis.
        qreal yMax; ///< \brief Largest value on the vertical axis.
    };

    explicit PlotSeries(QQuickItem* parent = nullptr);
    ~PlotSeries() override;

    /// \brief Returns the current data revision.
    quint64 dataRevision() const;
    /// \brief Returns the data queries for this series; created on first use and owned by the series.
    SeriesInspection* inspection() const;
    /// \brief Returns the number of records stored. The default is the number of stored data points.
    virtual int count() const;

    QString name() const;
    void setName(const QString& name);

    /// \brief Returns the horizontal axis in effect, or null for none.
    ///
    /// A series constructed with the plot as its parent gets its default axes and \c plotRect once control
    /// returns to the event loop.
    Axis* xAxis() const;
    /// \brief Sets the horizontal axis; null leaves the series without one instead of restoring the default.
    void setXAxis(Axis* axis);
    /// \brief Restores the default horizontal axis, the \c xAxis of the plot.
    void resetXAxis();

    /// \brief Returns the vertical axis in effect, or null for none.
    Axis* yAxis() const;
    /// \brief Sets the vertical axis; null leaves the series without one instead of restoring the default.
    void setYAxis(Axis* axis);
    /// \brief Restores the default vertical axis, the \c yAxis of the plot.
    void resetYAxis();

    QRectF plotRect() const;
    /// \brief Updates the series geometry to exactly cover \a rect.
    void setPlotRect(const QRectF& rect);

    LegendSymbol legendSymbol() const;
    void setLegendSymbol(LegendSymbol symbol);

    /// \brief Returns whether the series reacts to the mouse cursor.
    bool hoverEnabled() const;
    /// \brief Sets whether the series reacts to the mouse cursor to \a enabled.
    ///
    /// Turning hover off while the series is hovered clears its hover state at once.
    void setHoverEnabled(bool enabled);
    /// \brief Returns whether the mouse cursor is over the series.
    bool hovered() const;
    /// \brief Returns whether a transition animates the series' data.
    bool animating() const;

    /// \brief Returns how a legend draws the series, or \c std::nullopt for no legend entry. Default: no entry.
    ///
    /// Series that override it emit \c legendEntryChanged() whenever the result changes.
    virtual std::optional<LegendEntry> legendEntry() const;
    /// \brief Returns the legend rows of the series. Default: the \c legendEntry(), if any.
    ///
    /// A series colored by category returns one entry per category, labeled by its \c name.
    /// Series that override it emit \c legendEntryChanged() whenever the result changes.
    virtual QList<LegendEntry> legendEntries() const;

    /// \brief Returns the QML list property of the effects.
    QQmlListProperty<SeriesEffect> effects();

    /// \brief Replaces the series data with \a count data points copied from an interleaved double array.
    ///
    /// See the class description for the data point layout of each series.
    void setData(const double* data, int count);
    /// \brief Replaces the series data by moving an interleaved double buffer.
    void setData(std::vector<double>&& data, int count);
    /// \brief Replaces the series data with \a count data points copied from an interleaved float array.
    void setDataF(const float* data, int count);
    /// \brief Replaces the series data by moving an interleaved float buffer.
    void setDataF(std::vector<float>&& data, int count);
    /// \brief Like \c setData(\a data, \a count), with the data ranges given as \a bounds instead of scanned for.
    void setData(const double* data, int count, const DataBounds& bounds);
    /// \brief Like \c setData(\a data, \a count), with the data ranges given as \a bounds instead of scanned for.
    void setData(std::vector<double>&& data, int count, const DataBounds& bounds);
    /// \brief Like \c setDataF(\a data, \a count), with the data ranges given as \a bounds instead of scanned for.
    void setDataF(const float* data, int count, const DataBounds& bounds);
    /// \brief Like \c setDataF(\a data, \a count), with the data ranges given as \a bounds instead of scanned for.
    void setDataF(std::vector<float>&& data, int count, const DataBounds& bounds);
    /// \brief Queues a moved double buffer for assignment on the series' thread.
    void postData(std::vector<double>&& data, int count);
    /// \brief Queues a moved float buffer for assignment on the series' thread.
    void postDataF(std::vector<float>&& data, int count);
    /// \brief Removes all data points from the series.
    virtual void clearData();

    /// \brief Returns the range this series reports to its horizontal axis, or \c std::nullopt when it has none.
    ///
    /// The first read after a data update scans the records, unless the update came with \c DataBounds.
    std::optional<Range> xDataRange() const;
    /// \brief Returns the range this series reports to its vertical axis, or \c std::nullopt when it has none.
    std::optional<Range> yDataRange() const;

signals:
    /// \brief Emitted when the dataRevision property changes.
    void dataRevisionChanged();
    /// \brief Emitted when the number of records changes.
    void countChanged();
    void nameChanged();
    void xAxisChanged();
    void yAxisChanged();
    void plotRectChanged();
    void legendSymbolChanged();
    /// \brief Emitted when the hoverEnabled property changes.
    void hoverEnabledChanged();
    /// \brief Emitted when the hovered property changes.
    void hoveredChanged();
    /// \brief Emitted when the animating property changes.
    void animatingChanged();
    /// \brief Emitted when the result of \c legendEntry() or \c legendEntries() changes.
    void legendEntryChanged();

protected:
    /// \brief Words used in the warnings about rejected data arguments.
    struct DataPointWording {
        std::string countName;  ///< \brief Name of the count argument, such as "data point" in "data point count".
        std::string plural;     ///< \brief Plural of a data point, such as "points".
        std::string doubleUnit; ///< \brief Plural of one value of double data, such as "doubles".
        std::string floatUnit;  ///< \brief Plural of one value of float data, such as "floats".
    };

    /// \brief Creates a series whose data points have \a layout; \a wording names them in warnings.
    PlotSeries(DataPointStore::Layout layout, DataPointWording wording, QQuickItem* parent);

    /// \brief Data points passed to \c setData() or \c setDataF(), already checked.
    ///
    /// Holds either a moved buffer or an array to copy, of double or float values.
    struct DataPointInput {
        std::vector<double> doubles;        ///< \brief Moved double values, when \c isDouble is set and \c doubleArray is null.
        std::vector<float> floats;          ///< \brief Moved float values, when \c isDouble is not set and \c floatArray is null.
        const double* doubleArray{nullptr}; ///< \brief Double values to copy.
        const float* floatArray{nullptr};   ///< \brief Float values to copy.
        int count{0};                       ///< \brief Number of data points.
        int stride{0};                      ///< \brief Values per data point.
        bool isDouble{true};                ///< \brief Whether the values are doubles.

        /// \brief Returns the values as doubles, moved, copied, or converted.
        std::vector<double> toDoubles() &&;
    };

    /// \brief Applies data points passed to \c setData() or \c setDataF().
    ///
    /// The default stores them; series that animate data changes override it.
    virtual void applyDataPoints(DataPointInput&& input);
    /// \brief Stores \a input as the data points and finishes the change.
    void storeDataPoints(DataPointInput&& input);
    /// \brief Returns the number of values per data point that \c setData() and \c setDataF() take.
    ///
    /// The default is one per coordinate column.
    virtual int dataPointValueCount() const;

    /// \brief How the records changed in a data update.
    enum class DataChange {
        Replaced, ///< \brief Any record may have changed.
        Appended, ///< \brief Records were added at the end, dropping the oldest ones of a full series; all others are unchanged.
        Modified, ///< \brief One record changed in place; the count and all other records are unchanged.
    };

    /// \brief A change of the data points, as passed to \c updateDataRangeInputs() and \c onDataPointsChanged().
    struct DataUpdate {
        DataChange change{DataChange::Replaced}; ///< \brief How the data points changed.
        int previousCount{0};                    ///< \brief The data point count before the change.
        int index{-1};                           ///< \brief The modified or the first appended data point; -1 for \c DataChange::Replaced.
        /// \brief The \c columnCount() coordinates the modified data point had; \c nullptr unless \c DataChange::Modified.
        ///
        /// Only valid until \c onDataPointsChanged() returns.
        const double* previousCoordinates{nullptr};
        int droppedCount{0}; ///< \brief The oldest data points dropped to append others; those left moved to lower indices.
    };

    /// \brief Returns the data points of the series.
    DataPointStore& dataPoints();
    /// \brief Returns the data points of the series.
    const DataPointStore& dataPoints() const;
    /// \brief Returns whether the horizontal axis is logarithmic; false without an axis.
    bool logScaleX() const;
    /// \brief Returns whether the vertical axis is logarithmic; false without an axis.
    bool logScaleY() const;
    /// \brief Returns whether \a data and \a count are valid arguments for copying data points; warns otherwise.
    bool validateRawDataArguments(const void* data, int count) const;
    /// \brief Returns whether \a valueCount values hold \a count data points; warns otherwise.
    ///
    /// A data point has \a valuesPerDataPoint values, or one per coordinate column when it is 0.
    bool validateDataSize(std::size_t valueCount, int count, bool floatData, int valuesPerDataPoint = 0) const;
    /// \brief Appends one double data point and widens the data ranges by its \c dataPointRanges().
    ///
    /// Assumes the data ranges are the union of \c dataPointRanges() over every data point. A series
    /// whose other data points' ranges also change, such as with the data point count, returns \c true
    /// from \c updateDataRangeInputs().
    ///
    /// In a store with a capacity, the oldest data points are dropped. The data ranges are marked for a
    /// rescan only when a dropped data point reached an edge of them that the new ones do not reach.
    void appendDataPoint(const double* coordinates);
    /// \brief Appends \a count interleaved double data points in one change, like \c appendDataPoint().
    void appendDataPoints(const double* coordinates, int count);
    /// \brief Appends \a count interleaved float data points in one change. Stored doubles stay doubles.
    void appendDataPointsF(const float* coordinates, int count);
    /// \brief Returns whether \a index is the index of a stored data point; warns otherwise.
    bool validateDataPointIndex(int index) const;
    /// \brief Replaces stored data point \a index with the double \a coordinates.
    ///
    /// The data ranges widen in O(1) by the new data point's \c dataPointRanges(). They are marked
    /// for a rescan only when the replaced data point reached an edge of them that the new one no
    /// longer reaches. Assumes the data ranges are the union of \c dataPointRanges() over every data
    /// point, as \c appendDataPoint() does.
    void replaceDataPoint(int index, const double* coordinates);
    /// \brief Returns the ranges stored data points [\a first, \a last) add to the data ranges.
    ///
    /// The default is their valid coordinates under the layout's range rule. A series that overrides
    /// \c computeDataRanges() and appends or replaces data points overrides it to match.
    virtual DataPointStore::Ranges dataPointRanges(int first, int last) const;
    /// \brief Finishes replacing all data points, after a series stored the new ones.
    ///
    /// Runs \c updateDataRangeInputs(), invalidates the data ranges, then runs \c onDataPointsChanged(),
    /// emits \c countChanged(), refreshes the data queries, and repaints, as \c appendDataPoint() and
    /// \c replaceDataPoint() do after their change.
    void notifyDataPointsReplaced(int previousCount);
    /// \brief Updates what \c computeDataRanges() and \c dataPointRanges() read after the data points changed.
    ///
    /// Runs before the data ranges are widened or rescanned; a bound axis with \c autoRescale reads them
    /// right after. Returns \c true when the change moved the ranges of data points other than
    /// the modified or appended ones, so the data ranges are rescanned. The default does nothing and returns \c false.
    virtual bool updateDataRangeInputs(const DataUpdate& dataUpdate);
    /// \brief Called after the data ranges reflect a change of the data points, before the data queries are refreshed. The default does nothing.
    virtual void onDataPointsChanged(const DataUpdate& dataUpdate);

    /// \brief Advances the data revision and refreshes the data queries. Call after every accepted record change.
    ///
    /// \a index is the modified or the first appended record, from which the queries update in place.
    /// \a droppedCount is the number of oldest records dropped to append others.
    void inspectionDataChanged(DataChange change = DataChange::Replaced, int index = -1, int droppedCount = 0);
    /// \brief Refreshes the data queries after record validity changed without a data change, such as an axis scale switch.
    void invalidateInspection();
    /// \brief Returns a view of the XY records that data point queries search. The default has none.
    virtual Internal::InspectionSource inspectionSource() const;
    /// \brief Returns false while the records are ambiguous, such as during a data transition. Default: true.
    virtual bool inspectionAvailable() const;
    /// \brief Returns whether \c inspectionRecord() and \c inspectionRecordAt() answer for this series. Default: false.
    virtual bool recordInspectionSupported() const;
    /// \brief Returns the native record at \a index for series that are not plain XY series. Default: unsupported.
    virtual InspectionRecord inspectionRecord(int index) const;
    /// \brief Returns the native record drawn at the series-local \a position. Default: unsupported.
    virtual InspectionRecord inspectionRecordAt(const QPointF& position) const;
    /// \brief Returns whether \c inspectionDataPointAt() matches records drawn as areas, such as heatmap cells. Default: false.
    virtual bool positionInspectionSupported() const;
    /// \brief Returns the record drawn at the series-local \a position as a data point. Default: unsupported.
    virtual InspectionDataPoint inspectionDataPointAt(const QPointF& position) const;

    /// \brief Ranges of a series in both dimensions.
    ///
    /// A dimension without a valid coordinate is unset; a range that is not finite or is reversed counts as unset.
    struct DataRanges {
        std::optional<Range> x;    ///< \brief Range reported to the horizontal axis.
        std::optional<Range> y;    ///< \brief Range reported to the vertical axis.
        Internal::FitRoom xRoom{}; ///< \brief Ends of \c x that \c fitRoom() returns.
        Internal::FitRoom yRoom{}; ///< \brief Ends of \c y that \c fitRoom() returns.
    };

    /// \brief Scans the records for their ranges. The default implementation scans the data points.
    ///
    /// Called when a data range is read after \c invalidateDataRanges(), so a series that nothing asks
    /// for its range never scans.
    virtual DataRanges computeDataRanges() const;
    /// \brief Returns the ends of the data range along \a dimension that a fit leaves room beyond.
    ///
    /// An end needs room when a shape ends there and starts at the plot edge beyond it, because the axis
    /// cannot place its other end: without room, the shape would have no size. The default returns what
    /// \c computeDataRanges() found, and none while the data ranges were given with the data.
    virtual Internal::FitRoom fitRoom(Qt::Orientation dimension) const;
    /// \brief Discards the cached ranges and notifies the bound axes.
    ///
    /// Call after every change of the records, or of anything else \c computeDataRanges() depends on.
    void invalidateDataRanges();
    /// \brief Discards the \c DataBounds of the data update in progress, so that its records are scanned.
    ///
    /// Call before \c invalidateDataRanges() when the series keeps only a part of the new records.
    void discardDataBounds();
    /// \brief Widens the X range to include \a x and notifies the horizontal axis.
    ///
    /// Lets an append-style ingestion path keep computed ranges current in O(1) instead of
    /// rescanning the whole buffer. A non-finite \a x leaves the range unchanged.
    void extendXDataRange(qreal x);
    /// \brief Widens the Y range to include \a y. A non-finite \a y leaves the range unchanged.
    void extendYDataRange(qreal y);
    /// \brief Called when a bound axis switches between linear and logarithmic scale, or a different axis is bound.
    ///
    /// Log scale changes which data points are valid. The data ranges of a changed scale are already invalidated; series
    /// override this to refresh cached geometry. The default implementation does nothing.
    virtual void onAxisScaleChanged();
    /// \brief Called when the viewport of a bound axis changes. The default implementation schedules a repaint.
    virtual void onAxisRangeChanged();
    /// \brief Returns the plot area to render into: \c plotRect when set, otherwise the item's current size.
    ///
    /// Safe to call from \c updatePaintNode(); it never modifies the item.
    QRectF resolvePlotRect() const;
    /// \brief What a series draws when its records outgrow its GPU capacity.
    enum class CapacityOverflow {
        DropsExcess, ///< \brief Draws the records within the capacity.
        DropsAll,    ///< \brief Draws nothing.
    };
    /// \brief Stores \a capacity, the number of records the GPU buffers hold, and warns when \a recordCount newly exceeds it.
    ///
    /// Call from \c updatePaintNode() on every frame. A series that stays over capacity, for example
    /// while streaming, warns once; one whose data fits again and then outgrows the capacity warns
    /// again. \a overflow says in the warning what the series draws.
    void updateRenderCapacity(int capacity, int recordCount, CapacityOverflow overflow = CapacityOverflow::DropsExcess);
    /// \brief Makes the series accept hover events while \c hoverEnabled is \c true.
    ///
    /// Call from the constructor of a series that reacts to the cursor. Its \c hoverLeaveEvent()
    /// must clear the hover state, \c hovered included, as turning \c hoverEnabled off calls it.
    void supportHover();
    /// \brief Sets the hovered property to \a hovered. Called by the hover handling of a series.
    ///
    /// A series that highlights single data points leaves this to its \c Internal::DataPointHover.
    void setHovered(bool hovered);
    /// \brief Sets the animating property to \a animating. Called when the series' \c TransitionRunner becomes active or idle.
    void setAnimating(bool animating);
    /// \brief Withholds hover events from a series beneath another series under the cursor.
    ///
    /// Series ignore hover events so that the plot receives them too. Qt Quick 6.3 and newer stop
    /// at the topmost hovered item anyway; older versions also deliver the event to the series
    /// beneath, which then see a hover leave instead.
    bool event(QEvent* event) override;
    /// \brief Holds back the warnings about ignored effects while the component loads.
    void classBegin() override;
    /// \brief Applies the default axes and reports ignored effects once the component is complete.
    void componentComplete() override;
    /// \brief Follows the window, whose frames refresh the effects.
    void itemChange(ItemChange change, const ItemChangeData& value) override;
    /// \brief Warns when the series has data but no axis to draw it against.
    ///
    /// Call \c polish() only when the series may have started to lack an axis, such as when its first data
    /// arrives, so that a series that streams data without an axis does not repeat the warning.
    void updatePolish() override;

    /// \brief Returns whether the series draws \a effect. The default draws none.
    virtual bool supportsEffect(const SeriesEffect& effect) const;
    /// \brief Returns the effects of the series.
    const Internal::SeriesEffectList& effectList() const;

    /// \brief Records the GPU buffers hold, as of the last \c updateRenderCapacity(); the largest \c int before the first.
    int renderCapacity_{std::numeric_limits<int>::max()};
    /// \brief Whether the record count of the last \c updateRenderCapacity() exceeded \c renderCapacity_.
    bool overRenderCapacity_{false};

private:
    friend class Axis;
    friend class Internal::DataPointHover;
    friend class SeriesInspection;

    // Makes the axes of the parent plot the defaults, now and whenever the plot replaces them.
    void followPlotAxes();
    // Reads the default axes from the parent plot; none without one.
    void updateDefaultAxes();
    // Binds the axes in effect. The defaults apply once the component is complete.
    void updateAxes();
    // Binds \a axis, or none when null, in place of the axis bound for \a dimension.
    void bindAxis(Qt::Orientation dimension, Axis* axis);
    void handleAxisScaleChanged();
    void handleAxisRangeChanged();
    // Returns whether the scale of a dimension changed.
    bool syncDataPointDimensions();
    void ensureDataRanges() const;
    // Returns whether replacing data points of ranges \a previous with ones of ranges \a replaced could shrink the data ranges.
    bool replacementMayShrinkDataRanges(const DataPointStore::Ranges& previous, const DataPointStore::Ranges& replaced) const;
    // Brings everything that depends on the data points up to date after dataUpdate, in one fixed order.
    // previousRanges are the dataPointRanges() that a modified data point or the dropped ones had.
    void finishDataChange(const DataUpdate& dataUpdate, const DataPointStore::Ranges& previousRanges = {});
    // Appends count data points by calling append and finishes the change.
    template <typename Append> void appendInOneChange(int count, const Append& append);
    void widenDataRanges(const DataPointStore::Ranges& ranges);
    void reportDataRangesChanged() const;
    void deliverTopmostHover(QHoverEvent* event);
    bool coveredBySeriesAbove(const QPointF& position) const;
    void updateAcceptHoverEvents();

    bool hoverSupported_{false};
    bool hoverEnabled_{true};
    bool hovered_{false};
    bool animating_{false};
    bool hoverDelivered_{false};
    quint64 dataRevision_{0};
    mutable SeriesInspection* inspection_{nullptr};
    Internal::SeriesEffectList* effects_;
    QString name_;
    // The assigned axes, with the axes of the plot as their defaults. An assigned null means no axis.
    Internal::ResettableValue<QPointer<Axis>> xAxisSetting_;
    Internal::ResettableValue<QPointer<Axis>> yAxisSetting_;
    // The bound axes, which are the ones in effect.
    QPointer<Axis> xAxis_;
    QPointer<Axis> yAxis_;
    QMetaObject::Connection xAxisDestroyed_;
    QMetaObject::Connection yAxisDestroyed_;
    QRectF plotRect_;
    LegendSymbol legendSymbol_{LegendSymbol::Line};
    // The ranges are a cache of a scan over the records, refreshed by const readers.
    mutable std::optional<Range> xDataRange_;
    mutable std::optional<Range> yDataRange_;
    mutable Internal::FitRoom xFitRoom_;
    mutable Internal::FitRoom yFitRoom_;
    mutable bool dataRangesStale_{false};
    // Whether the ranges started from given bounds instead of a scan.
    bool dataRangesGiven_{false};
    // Bounds given with the data update in progress; they replace its scan.
    std::optional<DataBounds> updateBounds_;
    DataPointStore dataPoints_;
    DataPointWording wording_;
};

} // namespace QAccelPlot
