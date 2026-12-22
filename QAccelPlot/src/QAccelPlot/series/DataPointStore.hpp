//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/internal/NumberView.hpp"
#include "QAccelPlot/series/internal/BlockRanges.hpp"
#include "QAccelPlot/series/internal/SlidingBuffer.hpp"

#include <QtGlobal>

#include <cstdint>
#include <optional>
#include <vector>

namespace QAccelPlot {

/// \brief Holds the data points of one series and derives everything that depends only on them.
///
/// A data point is a fixed number of coordinate columns, each tied to the X or Y dimension, plus
/// optional attributes and an optional integer category. The store keeps the coordinates and the
/// attributes at the precision they were given in and derives:
///
/// - the ranges of the valid coordinates under one of three range rules;
/// - the float render data uploaded to the GPU. Float input is its own render data. Double input is
///   uploaded relative to a render origin per dimension, which moves to the viewport center when the
///   viewport gets too far from it. Logarithmic dimensions are never shifted. Double attributes are
///   uploaded as split-precision values, a float high part and the float remainder.
///
/// Render data is rebuilt lazily, the first time it is read after something it depends on changed,
/// so even its const readers may rebuild it. With a capacity, the store keeps only the newest data
/// points; index 0 is always the oldest one kept. The store is not thread-safe: use it from the series'
/// thread, or from \c updatePaintNode() while that thread is blocked.
class DataPointStore {
public:
    /// \brief Plot dimension a coordinate column belongs to.
    enum class Dimension { X, Y };

    /// \brief Which coordinates count toward the ranges.
    ///
    /// A coordinate is valid when it is finite and, on a logarithmic dimension, positive.
    enum class RangeRule {
        EachCoordinate, ///< \brief Every valid coordinate counts on its own.
        WholeDataPoint, ///< \brief A data point counts only when all its coordinates are valid.
        SkipOnNaN,      ///< \brief A data point with a NaN coordinate is skipped; otherwise each valid coordinate counts.
    };

    /// \brief Shape of a data point.
    struct Layout {
        std::vector<Dimension> columns{Dimension::X, Dimension::Y}; ///< \brief Coordinate columns in data point order.
        RangeRule rangeRule{RangeRule::EachCoordinate};             ///< \brief Rule for the ranges.
        int attributeCount{0};                                      ///< \brief Attributes per data point; interleaved after the coordinates in render data.
    };

    /// \brief Scale and viewport of one dimension, as its axis currently shows it.
    struct DimensionState {
        bool logScale{false};          ///< \brief Whether the dimension is logarithmic.
        std::optional<Range> viewport; ///< \brief The axis viewport, or \c std::nullopt without an axis.
    };

    /// \brief Ranges in both dimensions; a dimension without a valid coordinate has none.
    using Ranges = Internal::BlockRanges::Ranges;

    /// \brief Read-only view over interleaved data points stored as doubles or as floats.
    ///
    /// Only valid until the next change of the store.
    struct View {
        const double* doubles{nullptr}; ///< \brief Double data points, or \c nullptr when \c floats is set.
        const float* floats{nullptr};   ///< \brief Float data points, or \c nullptr when \c doubles is set.
        int stride{0};                  ///< \brief Values per data point in the set buffer.
        int count{0};                   ///< \brief Number of data points.

        /// \brief Returns value \a column of data point \a index without narrowing double data.
        [[nodiscard]] double value(int index, int column) const noexcept;
    };

    /// \brief Creates an empty store whose data points have \a layout.
    explicit DataPointStore(Layout layout);

    /// \brief Returns the data point layout.
    [[nodiscard]] const Layout& layout() const noexcept;
    /// \brief Clears the store and switches to \a layout.
    void setLayout(Layout layout);
    /// \brief Ties the coordinate columns to \a columns, one dimension per column, keeping the data points.
    void remapColumns(std::vector<Dimension> columns);
    /// \brief Returns the number of coordinate columns per data point.
    [[nodiscard]] int columnCount() const noexcept;
    /// \brief Returns the values per stored or drawn data point: its coordinates, then its attributes.
    [[nodiscard]] int dataPointStride() const noexcept;

    /// \brief Limits the store to its newest \a capacity data points, or removes the limit when it is 0.
    ///
    /// Older data points are dropped now, and whenever data points are set or appended. Only for data
    /// points without attributes and categories.
    void setCapacity(int capacity);
    /// \brief Returns the largest number of data points kept, or 0 without a limit.
    [[nodiscard]] int capacity() const noexcept;
    /// \brief Returns how many of \a count data points set or appended at once are kept.
    [[nodiscard]] int keptCount(int count) const noexcept;
    /// \brief Returns how many of the stored data points, the oldest ones, are dropped when \a count are appended.
    [[nodiscard]] int droppedByAppending(int count) const noexcept;

    /// \brief Replaces the data points with \a count double data points moved from \a coordinates.
    ///
    /// \a attributes is empty, or holds \c attributeCount doubles per data point. The sizes must match.
    void setDouble(std::vector<double>&& coordinates, int count, std::vector<double>&& attributes = {});
    /// \brief Replaces the data points with \a count double data points copied from \a coordinates.
    void assignDouble(const double* coordinates, int count);
    /// \brief Replaces the data points with \a count float data points moved from \a coordinates.
    ///
    /// Without attributes the moved buffer becomes the render data as is. With attributes, it is
    /// interleaved with them once.
    void setFloat(std::vector<float>&& coordinates, int count, std::vector<float>&& attributes = {});
    /// \brief Replaces the data points with \a count float data points copied from \a coordinates, reusing the allocation.
    void assignFloat(const float* coordinates, int count);
    /// \brief Replaces the attributes: empty, or \c attributeCount doubles per data point.
    ///
    /// Non-empty \a attributes promote float data points to double first, so they keep their precision.
    void setAttributes(std::vector<double>&& attributes);
    /// \brief Replaces the categories: empty, or one per data point.
    ///
    /// \a uncategorized is empty when every data point has its category, or holds one flag per data
    /// point, set for those without one. Replacing the data points drops the categories; an appended
    /// data point has no category.
    void setCategories(std::vector<int>&& categories, std::vector<bool>&& uncategorized = {});
    /// \brief Sets the category of data point \a index to \a category; the others have none when there were no categories.
    void setCategory(int index, int category);
    /// \brief Leaves data point \a index without a category.
    void clearCategory(int index);
    /// \brief Appends \a count double data points of \c columnCount() coordinates each; promotes float data first.
    ///
    /// The render data grows in place when nothing else it depends on has changed.
    void append(const double* coordinates, int count = 1);
    /// \brief Appends \a count float data points of \c columnCount() coordinates each.
    ///
    /// An empty store then holds floats. Stored doubles stay doubles.
    void appendFloats(const float* coordinates, int count);
    /// \brief Replaces the coordinates of data point \a index with \c columnCount() doubles; promotes float data first.
    ///
    /// Attributes and categories are kept. The render data is updated in place when nothing else it
    /// depends on has changed.
    void replace(int index, const double* coordinates);
    /// \brief Converts float data points to double, so later updates keep their precision. Does nothing for double data.
    void promoteToDouble();
    /// \brief Removes all data points, attributes, and categories.
    void clear();

    /// \brief Returns the number of data points.
    [[nodiscard]] int count() const noexcept;
    /// \brief Returns whether the data points are stored as doubles.
    [[nodiscard]] bool isDouble() const noexcept;
    /// \brief Returns whether the data points carry attributes.
    [[nodiscard]] bool hasAttributes() const noexcept;
    /// \brief Returns whether the data points carry categories.
    [[nodiscard]] bool hasCategories() const noexcept;
    /// \brief Returns the stored data points.
    [[nodiscard]] View view() const noexcept;
    /// \brief Returns coordinate \a column of stored data point \a index.
    [[nodiscard]] double value(int index, int column) const noexcept;
    /// \brief Returns the stored attributes: doubles for double data points, floats for float ones; empty without attributes.
    ///
    /// Only valid until the next change of the store.
    [[nodiscard]] Internal::NumberView attributes() const noexcept;
    /// \brief Returns attribute \a which of data point \a index without narrowing it; NaN without attributes.
    [[nodiscard]] double attribute(int index, int which = 0) const noexcept;
    /// \brief Returns the stored categories: empty, or one per data point, -1 for those without a category.
    ///
    /// -1 can also be a real category; \c category() tells them apart.
    [[nodiscard]] const std::vector<int>& categories() const noexcept;
    /// \brief Returns the flags of the data points without a category: empty, or one per data point.
    [[nodiscard]] const std::vector<bool>& uncategorized() const noexcept;
    /// \brief Returns the category of data point \a index, or \c std::nullopt when it has none.
    [[nodiscard]] std::optional<int> category(int index) const noexcept;

    /// \brief Returns the ranges of data points [\a first, \a last) under the layout's range rule.
    ///
    /// \a last of -1 means the end. \a logScaleX and \a logScaleY decide which coordinates are valid.
    [[nodiscard]] Ranges ranges(bool logScaleX, bool logScaleY, int first = 0, int last = -1) const;
    /// \brief Returns the ranges of data points [\a first, \a last) of \c renderedView() under the layout's range rule.
    ///
    /// Like \c ranges(), but over the data points that are drawn, such as a running transition's
    /// frame, with \a first and \a last indexing \c renderedView().
    [[nodiscard]] Ranges renderedRanges(bool logScaleX, bool logScaleY, int first = 0, int last = -1) const;

    /// \brief Draws \a count data points moved from \a dataPoints instead of the stored ones.
    ///
    /// Used by a running transition for the frame it shows. \a dataPoints holds \c dataPointStride()
    /// values per data point: \c columnCount() coordinates, followed by \c attributeCount attributes
    /// when the stored data points have attributes. The stored data points, their ranges, and \c view() are unchanged.
    /// Returns the previous drawn buffer, so a caller drawing frame after frame reuses its allocation.
    /// Replacing the stored data points with ones of another stride draws them again.
    std::vector<double> setDrawn(std::vector<double>&& dataPoints, int count);
    /// \brief Draws the stored data points again.
    void clearDrawn();
    /// \brief Returns whether drawn data points replace the stored ones.
    [[nodiscard]] bool hasDrawn() const noexcept;
    /// \brief Returns the data points that are drawn: the drawn ones, or the stored ones.
    [[nodiscard]] View drawnView() const;
    /// \brief Returns the data points the render data is built from: \c drawnView(), without the
    /// invalid data points when \c skipInvalid() is set.
    [[nodiscard]] View renderedView() const;
    /// \brief Returns how many of the first \a count drawn data points \c renderedView() holds.
    [[nodiscard]] int renderedCount(int count) const;
    /// \brief Returns whether \c renderedView() holds drawn data point \a index.
    [[nodiscard]] bool rendered(int index) const;

    /// \brief Leaves invalid data points out of the render data and \c renderedView().
    ///
    /// A data point is invalid when any coordinate is invalid on the current scale.
    void setSkipInvalid(bool skip);
    /// \brief Returns whether invalid data points are left out of the render data.
    [[nodiscard]] bool skipInvalid() const noexcept;

    /// \brief Updates the scale and viewport of \a dimension.
    ///
    /// Marks the render data stale when the scale changes, or when the viewport moves too far from
    /// the render origin to keep float precision.
    void setDimensionState(Dimension dimension, const DimensionState& state);
    /// \brief Returns the scale and viewport last given for \a dimension.
    [[nodiscard]] const DimensionState& dimensionState(Dimension dimension) const noexcept;

    /// \brief Returns the float render data, rebuilding it first when stale.
    ///
    /// Each data point is its coordinates relative to \c renderOrigin(), then its attributes: narrowed to
    /// float, or as a high and a low float each when \c splitsAttributes().
    [[nodiscard]] const Internal::SlidingBuffer<float>& renderData() const;
    /// \brief Returns the floats per data point in the render data.
    [[nodiscard]] int renderStride() const noexcept;
    /// \brief Returns whether the render data holds each attribute as a split-precision high and low float.
    ///
    /// True for double data points with attributes.
    [[nodiscard]] bool splitsAttributes() const noexcept;
    /// \brief Returns the number of data points in the render data.
    [[nodiscard]] int renderCount() const;
    /// \brief Returns the render origin of \a dimension, rebuilding the render data first when stale.
    ///
    /// It is 0 for float data and logarithmic dimensions.
    [[nodiscard]] double renderOrigin(Dimension dimension) const;
    /// \brief Returns a number that changes whenever the render data changes.
    [[nodiscard]] std::uint64_t renderRevision() const noexcept;
    /// \brief Returns whether the render data only grew at its end, and lost data points at its front, since \c renderRevision() was \a revision.
    [[nodiscard]] bool onlyAppendedSince(std::uint64_t revision) const noexcept;
    /// \brief Returns how many data points the render data lost at its front since it was last rebuilt.
    ///
    /// Not 0 only while the store is filled to its capacity.
    [[nodiscard]] qint64 renderDroppedCount() const noexcept;

private:
    struct Origin {
        double value{0.0};
        bool settled{false};
    };

    // Valid data points of the drawn or stored ones, kept only while some are invalid.
    struct Compacted {
        std::vector<double> doubles;
        Internal::SlidingBuffer<float> floats;
        std::vector<double> attributes;
        int count{0};
        bool active{false};
        bool valid{false};
    };

    [[nodiscard]] View sourceView() const noexcept;
    [[nodiscard]] bool usesOrigin() const noexcept;
    [[nodiscard]] bool dataPointValid(const View& view, int index) const noexcept;
    [[nodiscard]] Origin& origin(Dimension dimension) const noexcept;
    [[nodiscard]] double originValue(Dimension dimension) const noexcept;
    // Whether the render data holds every stored data point unchanged, so coordinates can be written into it directly.
    [[nodiscard]] bool renderDataWritableInPlace() const noexcept;
    [[nodiscard]] float renderCoordinate(int column, double value) const noexcept;
    void storeFloatCoordinates(std::vector<float>&& coordinates, std::vector<float>&& attributes);
    // Drops the oldest count data points, leaving the derived data as it is.
    void dropOldest(int count);
    // Drops the data points beyond the capacity.
    void dropExcess();
    // Appends the newest of the coordinates to stored and drops the oldest data points to make room for them.
    template <typename T, typename Stored> void appendCoordinates(const T* coordinates, int count, Internal::SlidingBuffer<Stored>& stored);
    // Appends the coordinates to the stored doubles, and to the render data when it can grow in place.
    template <typename T> void appendToDoubles(const T* coordinates, int count);
    // Gives count appended data points NaN attributes and no category, when the stored ones have them.
    void appendUnsetAttributes(int count);
    void dataPointsChanged();
    void invalidateRender();
    void ensureCompacted() const;
    void ensureRenderData() const;
    void chooseOrigins(const View& source) const;
    void writeRenderData(const View& source, const double* attributes, int attributeStride) const;

    Layout layout_;
    int count_{0};
    bool isDouble_{false};
    bool hasAttributes_{false};
    int capacity_{0};
    // Data points dropped since all were last replaced. Together with an index, it numbers a data point for good.
    qint64 droppedCount_{0};
    Internal::SlidingBuffer<double> doubles_; // columnCount() doubles per data point
    Internal::SlidingBuffer<float> floats_;   // dataPointStride() floats per data point; the render data of float input
    std::vector<double> attributes_;          // attributeCount doubles per data point of double input
    std::vector<int> categories_;
    // Every int is a valid category, so data points without one are flagged here. Empty when none is.
    std::vector<bool> uncategorized_;

    std::vector<double> drawn_; // dataPointStride() doubles per data point
    int drawnCount_{0};
    bool hasDrawn_{false};

    bool skipInvalid_{false};
    // Lazily derived from the members above, also by const readers.
    mutable Compacted compacted_;

    // Ranges on the scales below, used once data points were dropped.
    mutable Internal::BlockRanges blockRanges_;
    mutable bool blockLogScaleX_{false};
    mutable bool blockLogScaleY_{false};

    DimensionState x_;
    DimensionState y_;
    mutable Origin originX_;
    mutable Origin originY_;
    mutable bool renderLogScaleX_{false};
    mutable bool renderLogScaleY_{false};
    mutable Internal::SlidingBuffer<float> renderData_;
    mutable bool renderValid_{false};
    // The dropped count when the render data was last rebuilt.
    qint64 renderFirstNumber_{0};
    std::uint64_t renderRevision_{0};
    // Revision of the last change of the render data other than an append in place.
    std::uint64_t rebuiltRevision_{0};
};

} // namespace QAccelPlot
