//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/series/ColormappedSeries.hpp"
#include "QAccelPlot/series/internal/BlockRanges.hpp"
#include "QAccelPlot/series/internal/HeatmapCells.hpp"

#include <QColor>
#include <QList>
#include <QPointF>
#include <QPointer>

#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

QT_FORWARD_DECLARE_CLASS(QQuickWindow)

namespace QAccelPlot {

namespace Internal {
struct HeatmapGridDimension;
struct HeatmapScroll;
}
class HeatmapCellSelection;
class HeatmapMaterial;

/// \brief A hardware-accelerated QML item that draws a grid of values as colored cells.
///
/// The grid has \c columns cells per row and \c rows rows of cells. Values are stored row by
/// row: the value of a cell has index <tt>row * columns + column</tt>, with row 0 at \c yMin and
/// column 0 at \c xMin. \c xMin, \c xMax, \c yMin, and \c yMax are the outer edges of the grid; an
/// unset bound places the grid in index space, so column \a c spans [c, c + 1].
///
/// Each cell is colored by mapping its value through \c colormap. The series starts with a Viridis
/// colormap of its own whose range is resolved from the data; assign a shared \c Colormap to
/// replace it. Nothing is drawn while \c colormap is null. The series has no legend entry: a
/// \c ColorBar is its key.
///
/// \code
/// QAccelPlot.HeatmapSeries {
///     xMin: -10; xMax: 10
///     yMin: -5; yMax: 5
///     // Three columns by two rows.
///     Component.onCompleted: setValues([0, 1, 2, 3, 4, 5], 3)
/// }
/// \endcode
///
/// \par Data
/// \c setValues() replaces the values and the shape together. The \c PlotSeries setters take one
/// value per cell and keep \c columns, so their count must be a multiple of it. \c DataBounds
/// passed to them replace the grid edges as the data range until the values, the shape, or an edge
/// next changes, which includes appending. Double input (\c setValues(), \c postValues(), \c setData(), and QML
/// \c setValues()) is stored as doubles and read back exactly by \c valueAt(), \c dataValueMin,
/// \c dataValueMax, and inspection. Float input (\c setValuesF(), \c postValuesF(), and
/// \c setDataF()) is stored as floats. \c postValues(), \c postValuesF(), \c postData(), and
/// \c postDataF() may be called from any thread.
///
/// \par Appending rows or columns
/// \c appendRows() and \c appendColumns() add cells after \c yMax or \c xMax and scroll the grid in that
/// direction: once it holds \c capacity rows or columns, the oldest are dropped. Index 0 is always the oldest
/// row or column kept, and the edges in the scroll direction move by \c cellSpan per cell, so cells stay at
/// their position. Set the start edge, \c xMin or \c yMin, once.
///
/// \code
/// QAccelPlot.HeatmapSeries {
///     xMin: 0; cellSpan: 0.05 // Each column covers 0.05 s.
///     yMin: 0; yMax: 1000
///     capacity: 400
/// }
/// \endcode
///
/// From the first append on, the grid in the scroll direction is laid out from its start edge by \c cellSpan:
/// - Setting either edge moves the whole grid. While it is empty, setting an edge ends the scrolling instead,
///   so that the edges and cells of a new grid apply as usual.
/// - Setting other values or \c columns keeps the start edge and \c cellSpan. Of more rows or columns than
///   \c capacity, the newest are kept, and the dropped ones move the start edge.
/// - \c clearData() drops all cells: the next ones start where the last ones ended.
/// - Appending in the other direction leaves the edges of the previous one where they are.
///
/// Usually, only the appended cells are uploaded to the GPU, rounded up to rows of its data texture, and only
/// they are scanned for unset bounds of the colormap. The first append in a direction uploads all cells, as does
/// one that outgrows the texture, and every append in a build without the private Qt API.
///
/// \par Precision
/// Double values map onto the colormap as split-precision values, a float high part plus a float
/// low part, so cells that differ far below float resolution, such as <tt>1e6 + k * 1e-3</tt>,
/// take different colors. A log-scale colormap maps the high parts only, at float precision.
///
/// \par Invalid cells
/// Cells with a non-finite value, and cells with a value at or below zero under a log-scale colormap,
/// take the colormap's \c ColormapExtremes::invalidColor, and are transparent while it is unset.
/// Areas outside the grid stay transparent either way. Cells past the value range or a threshold
/// take the colormap's \c Colormap::extremes colors, as \c ColormapExtremes describes. Non-finite
/// values do not count toward the value range. Under a log-scale colormap, neither do values at
/// or below zero or subnormal values.
///
/// \par Logarithmic axes and spacing
/// \c xSpacing and \c ySpacing space the cells evenly in data or in log10, independently of the
/// axis scale. On a log axis, \c Log cells have equal widths, \c Linear cells narrow toward larger
/// values, and the parts of cells at or below zero are not drawn; the data range starts at the
/// first cell edge above zero. Under \c Log spacing, both edges of that dimension must be positive,
/// so set them: an unset edge resolves to index space, which starts at 0. Otherwise the series
/// draws nothing, reports no data range in that dimension, and logs a warning.
///
/// \par Inspection
/// \c inspection.recordAt() and \c inspection.recordAtPosition() return a record with the fields
/// \c x and \c y (the cell center, geometric under \c Log spacing), \c value, \c row, and
/// \c column. \c inspection.dataPointAtPosition() returns the cell as a data point at its center,
/// with \c index <tt>row * columns + column</tt>, which \c PlotInspector reports in every mode. A
/// cell with a non-finite value is still a match. While a grid edge is not finite, or not positive
/// under \c Log spacing, \c recordAt() returns \c Unavailable and no position matches a cell.
///
/// \par Limits
/// Each pixel takes the color of the cell under its center, without interpolation, and
/// \c antialiasing has no effect. A grid with an infinite edge draws nothing. A grid of more
/// than 16,777,216 (2^24) columns or rows, or of more cells than the GPU data texture holds, about 67 million float
/// or 33 million double cells for an 8192-pixel texture limit, draws nothing and logs a warning.
///
/// \sa ColormappedSeries, Colormap, ColorBar, HeatmapCellSelection, PlotSeries
class HeatmapSeries : public ColormappedSeries {
    Q_OBJECT
    QML_NAMED_ELEMENT(HeatmapSeries)

    /// \brief Number of cells per row. Changing it keeps the values and recomputes \c rows. Default: 0.
    ///
    /// Values of an incomplete last row are kept but not drawn or inspected. \c setValues() sets it,
    /// so do not bind \c columns while using \c setValues(): the binding reshapes the grid when it
    /// is re-evaluated.
    Q_PROPERTY(int columns READ columns WRITE setColumns NOTIFY columnsChanged)
    /// \brief Read-only: number of complete rows of \c columns values.
    Q_PROPERTY(int rows READ rows NOTIFY rowsChanged)
    /// \brief Left edge of column 0 in data coordinates. Default: 0. Assign \c undefined to return to it.
    Q_PROPERTY(qreal xMin READ xMin WRITE setXMin RESET resetXMin NOTIFY xMinChanged)
    /// \brief Right edge of the last column in data coordinates. Default: \c columns. Assign \c undefined to return to it.
    Q_PROPERTY(qreal xMax READ xMax WRITE setXMax RESET resetXMax NOTIFY xMaxChanged)
    /// \brief Bottom edge of row 0 in data coordinates. Default: 0. Assign \c undefined to return to it.
    Q_PROPERTY(qreal yMin READ yMin WRITE setYMin RESET resetYMin NOTIFY yMinChanged)
    /// \brief Top edge of the last row in data coordinates. Default: \c rows. Assign \c undefined to return to it.
    Q_PROPERTY(qreal yMax READ yMax WRITE setYMax RESET resetYMax NOTIFY yMaxChanged)
    /// \brief How the columns are spaced between \c xMin and \c xMax. Default: \c Linear.
    Q_PROPERTY(Spacing xSpacing READ xSpacing WRITE setXSpacing NOTIFY xSpacingChanged)
    /// \brief How the rows are spaced between \c yMin and \c yMax. Default: \c Linear.
    Q_PROPERTY(Spacing ySpacing READ ySpacing WRITE setYSpacing NOTIFY ySpacingChanged)
    /// \brief Largest number of rows or columns kept in the scroll direction, or 0 for no limit. Default: 0. Negative values are clamped to 0.
    ///
    /// It limits the rows once rows were appended, or the columns once columns were; a grid to which nothing was
    /// appended yet keeps all its cells. Lowering the capacity drops the oldest rows or columns at once.
    Q_PROPERTY(int capacity READ capacity WRITE setCapacity NOTIFY capacityChanged)
    /// \brief Span of one cell in the scroll direction, in data units. Assign \c undefined to return to the default.
    ///
    /// Default: the span that the cells had between their edges when the first row or column was appended to a
    /// filled grid, or 1 if the grid was empty. A grid emptied by \c clearData() keeps its span. \c cellSpan has no
    /// effect before the first append. Set it for a long stream: it is exact, while a span derived from the edges
    /// carries their rounding error. Setting it keeps the start edge. A negative span makes the grid run toward
    /// smaller values. 0 and infinite values are ignored with a warning.
    Q_PROPERTY(qreal cellSpan READ cellSpan WRITE setCellSpan RESET resetCellSpan NOTIFY cellSpanChanged)

public:
    /// \brief How the cells of one dimension are spaced between its grid edges.
    enum class Spacing {
        Linear, ///< \brief Cells of equal size in data coordinates.
        Log     ///< \brief Cells of equal size in log10, each spanning the same ratio. Both edges must be positive.
    };
    Q_ENUM(Spacing)

    /// \brief Constructs a HeatmapSeries with the given \a parent.
    explicit HeatmapSeries(QQuickItem* parent = nullptr);
    /// \brief Destroys the series, detaching its cell selection.
    ~HeatmapSeries() override;

    /// \brief Returns the number of cells per row.
    int columns() const;
    /// \brief Sets the number of cells per row to \a columns. Negative values are clamped to 0.
    void setColumns(int columns);

    /// \brief Returns the number of complete rows.
    int rows() const;
    /// \brief Returns the number of cells, \c columns × \c rows.
    int count() const override;

    /// \brief Returns the left grid edge in effect.
    qreal xMin() const;
    /// \brief Sets the left grid edge to \a value. NaN restores the default.
    void setXMin(qreal value);
    /// \brief Restores the default left grid edge, 0.
    void resetXMin();

    /// \brief Returns the right grid edge in effect.
    qreal xMax() const;
    /// \brief Sets the right grid edge to \a value. NaN restores the default.
    void setXMax(qreal value);
    /// \brief Restores the default right grid edge, \c columns.
    void resetXMax();

    /// \brief Returns the bottom grid edge in effect.
    qreal yMin() const;
    /// \brief Sets the bottom grid edge to \a value. NaN restores the default.
    void setYMin(qreal value);
    /// \brief Restores the default bottom grid edge, 0.
    void resetYMin();

    /// \brief Returns the top grid edge in effect.
    qreal yMax() const;
    /// \brief Sets the top grid edge to \a value. NaN restores the default.
    void setYMax(qreal value);
    /// \brief Restores the default top grid edge, \c rows.
    void resetYMax();

    /// \brief Returns how the columns are spaced.
    Spacing xSpacing() const;
    /// \brief Sets how the columns are spaced to \a spacing.
    void setXSpacing(Spacing spacing);

    /// \brief Returns how the rows are spaced.
    Spacing ySpacing() const;
    /// \brief Sets how the rows are spaced to \a spacing.
    void setYSpacing(Spacing spacing);

    /// \brief Returns the largest number of rows or columns kept in the scroll direction, or 0 without a limit.
    int capacity() const;
    /// \brief Limits the grid to its newest \a capacity rows or columns in the scroll direction; 0 or less removes the limit.
    void setCapacity(int capacity);

    /// \brief Returns the cell span in effect.
    qreal cellSpan() const;
    /// \brief Sets the cell span to \a value. NaN restores the default.
    void setCellSpan(qreal value);
    /// \brief Restores the default cell span.
    void resetCellSpan();

    /// \brief Replaces the grid with \a values, row by row, \a columns per row.
    ///
    /// The number of values must be a multiple of \a columns. An empty list clears the values and
    /// keeps \c columns. Sets \c columns without removing a binding on it, so do not bind
    /// \c columns while using this function. The values are stored as doubles.
    Q_INVOKABLE void setValues(const QList<qreal>& values, int columns);
    /// \brief Replaces the grid with \a columns by \a rows double values moved from \a values, row by row.
    void setValues(std::vector<double>&& values, int columns, int rows);
    /// \brief Replaces the grid with \a columns by \a rows float values moved from \a values, row by row.
    ///
    /// Uses half the memory and GPU texture of \c setValues(); \c valueAt() and inspection return the
    /// float values, and the colormap maps them at float precision.
    void setValuesF(std::vector<float>&& values, int columns, int rows);
    /// \brief Thread-safe: queues \c setValues(\a values, \a columns, \a rows) to the item's thread.
    void postValues(std::vector<double>&& values, int columns, int rows);
    /// \brief Thread-safe: queues \c setValuesF(\a values, \a columns, \a rows) to the item's thread.
    void postValuesF(std::vector<float>&& values, int columns, int rows);
    /// \brief Appends \a rows rows of double \a values, row by row, above the last row, in one change.
    ///
    /// The values must hold \c columns cells per row, or any number of them when the heatmap is empty. A batch
    /// that doesn't match, or that is appended while \c ySpacing is \c Log, is rejected with a warning. A
    /// heatmap that stores floats converts them to doubles once; an empty one takes the precision of its first batch.
    void appendRows(const std::vector<double>& values, int rows);
    /// \brief Appends \a rows rows of float \a values, like \c appendRows(). A heatmap that stores doubles keeps doubles.
    void appendRowsF(const std::vector<float>& values, int rows);
    /// \brief Queues moved double values for \c appendRows() on the heatmap's thread. Thread-safe.
    void postAppendRows(std::vector<double>&& values, int rows);
    /// \brief Queues moved float values for \c appendRowsF() on the heatmap's thread. Thread-safe.
    void postAppendRowsF(std::vector<float>&& values, int rows);
    /// \brief Appends \a columns columns of double \a values after the last column, in one change.
    ///
    /// The values are ordered column by column, each from row 0 up, unlike those of \c setValues(). They must hold
    /// \c rows cells per column, or any number of them when the heatmap is empty. Batches are rejected and
    /// converted as by \c appendRows(), with \c xSpacing in place of \c ySpacing.
    void appendColumns(const std::vector<double>& values, int columns);
    /// \brief Appends \a columns columns of float \a values, like \c appendColumns(). A heatmap that stores doubles keeps doubles.
    void appendColumnsF(const std::vector<float>& values, int columns);
    /// \brief Queues moved double values for \c appendColumns() on the heatmap's thread. Thread-safe.
    void postAppendColumns(std::vector<double>&& values, int columns);
    /// \brief Queues moved float values for \c appendColumnsF() on the heatmap's thread. Thread-safe.
    void postAppendColumnsF(std::vector<float>&& values, int columns);
    /// \brief Returns the value of the cell at \a row and \a column, or NaN when it is outside the grid.
    Q_INVOKABLE qreal valueAt(int row, int column) const;
    /// \brief Removes all values and keeps \c columns.
    Q_INVOKABLE void clearData() override;

signals:
    /// \brief Emitted when the columns property changes.
    void columnsChanged();
    /// \brief Emitted when the rows property changes.
    void rowsChanged();
    /// \brief Emitted when the xMin property changes.
    void xMinChanged();
    /// \brief Emitted when the xMax property changes.
    void xMaxChanged();
    /// \brief Emitted when the yMin property changes.
    void yMinChanged();
    /// \brief Emitted when the yMax property changes.
    void yMaxChanged();
    /// \brief Emitted when the xSpacing property changes.
    void xSpacingChanged();
    /// \brief Emitted when the ySpacing property changes.
    void ySpacingChanged();
    /// \brief Emitted when the capacity property changes.
    void capacityChanged();
    /// \brief Emitted when the cellSpan property changes.
    void cellSpanChanged();

protected:
    /// \cond INTERNAL
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updatePaintNodeData) override;
    /// \endcond

    /// \brief Stores the cell values passed to the \c PlotSeries setters, keeping \c columns.
    void applyDataPoints(DataPointInput&& input) override;
    /// \brief Returns 1: the \c PlotSeries setters take one value per cell.
    int dataPointValueCount() const override;
    /// \brief Returns true: cells are inspected as records.
    bool recordInspectionSupported() const override;
    /// \brief Returns the cell record at \a index.
    InspectionRecord inspectionRecord(int index) const override;
    /// \brief Returns the record of the cell drawn at the series-local \a position.
    InspectionRecord inspectionRecordAt(const QPointF& position) const override;
    /// \brief Returns true: cells are matched by position.
    bool positionInspectionSupported() const override;
    /// \brief Returns the cell drawn at the series-local \a position as a data point at its center.
    InspectionDataPoint inspectionDataPointAt(const QPointF& position) const override;
    /// \brief Returns the grid edges in each dimension; on a log axis from the first cell edge above zero.
    DataRanges computeDataRanges() const override;
    /// \brief Repaints, because the mapping from pixels to cells depends on the axis scale.
    void onAxisScaleChanged() override;
    /// \brief Passes every cell value to \a range.
    void collectColorValues(ColorValueRange& range) const override;

private:
    friend class HeatmapCellSelection;

    /// \brief Grid edges. In \c edges_ an unset edge is NaN; \c resolvedEdges() resolves it.
    struct Edges {
        qreal xMin;
        qreal xMax;
        qreal yMin;
        qreal yMax;

        /// \brief Returns whether all four edges are finite.
        bool isFinite() const;
        /// \brief Returns the edge at which cell 0 along \a orientation starts.
        qreal start(Qt::Orientation orientation) const;
        /// \brief Returns the edge at which the last cell along \a orientation ends.
        qreal end(Qt::Orientation orientation) const;
    };

    /// \brief Colors and outline the series draws over its cells while any cell is selected.
    struct SelectionStyle {
        QColor fillColor;
        QColor unselectedFillColor;
        QColor borderColor;
        qreal borderWidth{0.0};
    };

    /// \brief One of the four grid edges.
    struct EdgeRole {
        qreal Edges::* position;     ///< \brief The edge.
        Qt::Orientation orientation; ///< \brief The dimension it bounds.
        bool isStart;                ///< \brief Whether cell 0 starts at it.
    };

    /// \brief The properties that a change of the cells or edges can affect.
    struct GridState {
        int columns;
        int rows;
        int count;
        Edges edges;
        qreal cellSpan;
    };

    /// \brief Values the GPU texture holds, as a ring of strips.
    struct UploadedStrips {
        std::uint64_t revision{0}; ///< \brief The cells' revision; 0 before the first upload.
        qint64 first{0};           ///< \brief Number of the strip at the start of the texture.
        qint64 end{0};             ///< \brief Number after the last strip uploaded.
        int ringSize{1};           ///< \brief Strips the ring holds.
    };

    /// \brief Returns the edges in effect: moved by the scrolling, set, or in index space.
    Edges resolvedEdges() const;
    /// \brief Returns the edges in effect without scrolling.
    Edges fixedEdges() const;
    /// \brief Returns the columns of the grid.
    Internal::HeatmapGridDimension xDimension() const;
    /// \brief Returns the rows of the grid.
    Internal::HeatmapGridDimension yDimension() const;
    int cellCount() const;
    /// \brief Returns whether the grid scrolls in the dimension of \a orientation.
    bool scrollsAlong(Qt::Orientation orientation) const;
    bool validateShape(std::size_t valueCount, int columns, int rows) const;
    /// \brief Returns whether \a valueCount values can be appended as \a count rows or columns along \a direction; warns otherwise.
    bool validateAppend(std::size_t valueCount, int count, Qt::Orientation direction) const;
    /// \brief Replaces the values with \a values of \a columns per row and finishes the change.
    template <typename T> void storeValues(std::vector<T>&& values, int columns);
    /// \brief Appends \a count rows or columns along \a direction and finishes the change.
    template <typename T> void appendCells(const std::vector<T>& values, int count, Qt::Orientation direction);
    /// \brief Makes the grid scroll along \a direction from its current start edge on.
    void startScrolling(Qt::Orientation direction);
    /// \brief Drops the oldest rows or columns beyond the capacity of a scrolling grid and returns their number.
    int applyCapacity();
    GridState gridState() const;
    /// \brief Brings everything that depends on the cells up to date and emits the changes since \a previous.
    ///
    /// \a dropped is how many of the oldest rows or columns were dropped while the others kept their values, or
    /// \c std::nullopt when the values were replaced or reshaped.
    void finishCellChange(const GridState& previous, std::optional<int> dropped);
    /// \brief Moves the cell selection along with the cells, or clears it when their shape changed; see \c finishCellChange().
    void updateCellSelection(const GridState& previous, std::optional<int> dropped);
    /// \brief Brings everything that depends on the edges up to date and emits the changes since \a previous.
    void finishEdgeChange(const GridState& previous);
    void emitGridChanges(const GridState& previous);
    void setBound(const EdgeRole& edge, qreal value);
    void setSpacing(Spacing& current, Spacing spacing, void (HeatmapSeries::*changed)());
    /// \brief Returns the cell at series-local \a position as (row, column), or \c std::nullopt outside the grid.
    ///
    /// With \a clampToGrid, a position outside the grid returns the nearest cell instead.
    std::optional<std::pair<int, int>> cellAt(const QPointF& position, bool clampToGrid = false) const;
    /// \brief Returns the center of the cell at \a row and \a column in data coordinates; geometric under \c Log spacing.
    QPointF cellCenter(int row, int column) const;
    /// \brief Returns whether the grid can be drawn into a window of \a window; warns once per reason it cannot.
    bool canDraw(QQuickWindow* window);
    /// \brief Writes the cell mapping, value range, and textures for the next frame into \a material.
    void updateMaterial(HeatmapMaterial& material, QQuickWindow* window, bool newNode);
    /// \brief Brings the texture of \a material up to date with the cells.
    void uploadCells(HeatmapMaterial& material, QQuickWindow* window, bool newNode);
    /// \brief Uploads only the strips appended since the last upload. Returns false when all cells must be uploaded.
    bool uploadAppendedStrips(HeatmapMaterial& material, QQuickWindow* window);
    /// \brief Returns the number of strips to make room for in the texture.
    int reservedStripCount() const;
    /// \brief Writes the selection mask and style for the next frame into \a material.
    void updateSelection(HeatmapMaterial& material, QQuickWindow* window, bool newNode);
    /// \brief Replaces the selection mask the series draws, one byte per cell, row by row; empty draws none.
    void setDrawnSelection(const std::vector<std::uint8_t>& mask);
    /// \brief Replaces the style the series draws the selection in.
    void setSelectionStyle(const SelectionStyle& style);

    Internal::HeatmapCells cells_;
    Edges edges_;
    Spacing xSpacing_{Spacing::Linear};
    Spacing ySpacing_{Spacing::Linear};
    int capacity_{0};
    Internal::ResettableValue<qreal> cellSpan_;
    // Null until the first append.
    std::unique_ptr<Internal::HeatmapScroll> scroll_;
    // Ranges of the color values per block, for the cells and the kind of colormap they were scanned for.
    mutable Internal::BlockRanges valueBlocks_;
    mutable std::uint64_t valueBlocksRevision_{0};
    mutable bool valueBlocksLogScale_{false};
    UploadedStrips uploaded_;
    // Set by HeatmapCellSelection while it is attached.
    QPointer<HeatmapCellSelection> cellSelection_;
    // Set by the attached HeatmapCellSelection: the mask it shows and the style it is drawn in.
    std::vector<std::uint8_t> drawnSelection_;
    SelectionStyle selectionStyle_;
    // Incremented by every selection change; the GPU mask holds the selection of uploadedSelectionRevision_.
    std::uint64_t selectionRevision_{1};
    std::uint64_t uploadedSelectionRevision_{0};
    bool invalidLogSpacing_{false};
    bool overPrecision_{false};
};

} // namespace QAccelPlot
