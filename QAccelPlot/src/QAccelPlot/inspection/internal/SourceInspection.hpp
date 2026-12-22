//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/inspection/internal/InspectionTypes.hpp"

#include <QList>

#include <vector>

namespace QAccelPlot::Internal {

/// \brief Inspection queries that read a series' own buffer whose records are ordered along one axis.
///
/// The \c order argument names the axis whose coordinates are finite and non-decreasing. Positions
/// along it are found by binary search, so no index is built and appended records are visible
/// immediately. Per-block ranges and Y statistics are cached lazily to answer large region
/// summaries and to prune nearest-point searches.
class SourceInspection {
public:
    /// \brief Returns true when every coordinate of \a source along \a axis is finite and not smaller than its predecessor.
    [[nodiscard]] static bool isSorted(const InspectionSource& source, InspectionAxis axis);

    /// \brief Discards cached statistics after the records were replaced or their validity changed.
    void reset();
    /// \brief Updates cached statistics after the first \a count records were dropped, before others are appended.
    void dropped(int count);
    /// \brief Updates cached statistics after the records from \a first on were appended, giving \a count records.
    void appended(int first, int count);
    /// \brief Updates cached statistics after record \a index was replaced in place.
    void modified(int index);
    /// \brief Returns the bytes held by cached statistics.
    [[nodiscard]] std::size_t storageBytes() const;

    /// \brief Returns the valid data point nearest to \a pixel along the ordered axis.
    [[nodiscard]] InspectionHit nearestAlong(
        const InspectionSource& source, const InspectionMetric& metric, InspectionAxis order, double pixel, double radius) const;
    [[nodiscard]] InspectionHit nearest(
        const InspectionSource& source, const InspectionMetric& metric, InspectionAxis order, const QPointF& position, double radius);
    /// \brief Returns the valid data points on either side of \a value on the ordered axis.
    [[nodiscard]] InspectionNeighbors neighbors(const InspectionSource& source, InspectionAxis order, double value) const;
    [[nodiscard]] SummaryAccumulator summarize(const InspectionSource& source, InspectionAxis order, const InspectionBounds& bounds);
    void collect(const InspectionSource& source, InspectionAxis order, const InspectionBounds& bounds, int offset, int limit, QList<int>& indices);

private:
    struct Block {
        SummaryAccumulator stats; // Its indices count from the start of the block.
        double xMin{0.0};
        double xMax{0.0};
        bool computed{false};
    };

    enum class Coverage { None, Partial, Full };

    // Returns the block of record index.
    int blockOf(int index) const;
    // Returns the record a block starts at, negative when records of the first block were dropped.
    int blockStart(int block) const;
    void syncBlocks(int count);
    const Block& block(const InspectionSource& source, int index);
    // Tells how the data points of a whole block inside the ordered-axis range relate to the bounds of the other axis.
    Coverage coverage(const InspectionSource& source, InspectionAxis order, const InspectionBounds& bounds, int first, int end);
    bool visitBlock(
        const InspectionSource& source, const InspectionMetric& metric, InspectionAxis order, const QPointF& position, int index, InspectionHit& best);

    std::vector<Block> blocks_;
    // Records dropped from the first block, less than a block.
    int droppedFromFirst_{0};
};

/// \brief Inspection queries that scan every record; used for small series that are not ordered along the queried axis.
namespace InspectionScan {

/// \brief Returns the valid data point nearest to \a pixel along \a axis.
[[nodiscard]] InspectionHit nearestAlong(const InspectionSource& source, const InspectionMetric& metric, InspectionAxis axis, double pixel, double radius);
[[nodiscard]] InspectionHit nearest(const InspectionSource& source, const InspectionMetric& metric, const QPointF& position, double radius);
/// \brief Returns the valid data points on either side of \a value on \a axis.
[[nodiscard]] InspectionNeighbors neighbors(const InspectionSource& source, InspectionAxis axis, double value);
[[nodiscard]] SummaryAccumulator summarize(const InspectionSource& source, const InspectionBounds& bounds);
void collect(const InspectionSource& source, const InspectionBounds& bounds, int offset, int limit, QList<int>& indices);

} // namespace InspectionScan

} // namespace QAccelPlot::Internal
