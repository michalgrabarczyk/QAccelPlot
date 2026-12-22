//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/internal/CellValues.hpp"

#include <Qt>
#include <QtGlobal>

#include <cstdint>
#include <vector>

namespace QAccelPlot::Internal {

/// \brief The cells of a heatmap grid, to which rows or columns can be appended.
///
/// The values are stored contiguously, one strip after another. A strip is a row, or a column once columns
/// were appended, so an appended strip always comes last. A scroll direction is given as
/// \c Qt::Vertical for appended rows and \c Qt::Horizontal for appended columns.
///
/// Strips are numbered from the first one ever stored, so a strip keeps its number while the oldest ones are dropped.
class HeatmapCells {
public:
    /// \brief Replaces the values with \a values, row by row, \a columns per row.
    ///
    /// Values of an incomplete last row are kept, but are in no cell.
    void assign(std::vector<float>&& values, int columns);
    /// \brief Replaces the values with \a values, row by row, \a columns per row.
    void assign(std::vector<double>&& values, int columns);
    /// \brief Keeps the values in their order row by row and splits them into rows of \a columns.
    void setColumns(int columns);
    /// \brief Appends \a count rows or columns of \a values along \a direction and keeps the newest \a capacity, or all when it is 0.
    ///
    /// The number of values must be a multiple of \a count, and match the other dimension of the grid unless
    /// the grid is empty. An empty grid takes the precision of \a values; stored doubles stay doubles.
    /// Returns how many of the previous rows or columns were dropped.
    template <typename T> int append(const std::vector<T>& values, int count, Qt::Orientation direction, int capacity);
    /// \brief Removes the \a count oldest rows or columns along \a direction.
    void dropOldest(int count, Qt::Orientation direction);

    /// \brief Returns the number of cells per row.
    [[nodiscard]] int columns() const noexcept;
    /// \brief Returns the number of complete rows.
    [[nodiscard]] int rows() const noexcept;
    /// \brief Returns the number of cells.
    [[nodiscard]] int count() const noexcept;
    /// \brief Returns the number of rows or columns along \a direction, 0 for a grid without cells.
    [[nodiscard]] int countAlong(Qt::Orientation direction) const noexcept;
    /// \brief Returns the value of the cell at \a row and \a column, which must lie in the grid.
    [[nodiscard]] double at(int row, int column) const noexcept;

    /// \brief Returns the values, strip by strip.
    [[nodiscard]] const CellValues& values() const noexcept;
    /// \brief Returns \c Qt::Vertical while the strips are rows and \c Qt::Horizontal while they are columns.
    [[nodiscard]] Qt::Orientation order() const noexcept;
    /// \brief Returns the number of strips.
    [[nodiscard]] int stripCount() const noexcept;
    /// \brief Returns the number of cells per strip.
    [[nodiscard]] int stripSize() const noexcept;
    /// \brief Returns the number of the oldest strip kept.
    [[nodiscard]] qint64 firstStrip() const noexcept;
    /// \brief Returns a revision that changes unless strips were only appended and dropped to make room for them.
    [[nodiscard]] std::uint64_t revision() const noexcept;

private:
    // Rearranges the values so that the strips are the rows or columns along direction.
    void setOrder(Qt::Orientation direction);
    void splitIntoRows(int columns);

    CellValues values_;
    Qt::Orientation order_{Qt::Vertical};
    int stripSize_{0};
    int stripCount_{0};
    qint64 firstStrip_{0};
    std::uint64_t revision_{1};
};

} // namespace QAccelPlot::Internal
