

# File DataPointStore.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**series**](dir_70064bc2bead69da871bd372e93dce80.md) **>** [**DataPointStore.hpp**](DataPointStore_8hpp.md)

[Go to the documentation of this file](DataPointStore_8hpp.md)


```C++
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

class DataPointStore {
public:
    enum class Dimension { X, Y };

    enum class RangeRule {
        EachCoordinate, 
        WholeDataPoint, 
        SkipOnNaN,      
    };

    struct Layout {
        std::vector<Dimension> columns{Dimension::X, Dimension::Y}; 
        RangeRule rangeRule{RangeRule::EachCoordinate};             
        int attributeCount{0};                                      
    };

    struct DimensionState {
        bool logScale{false};          
        std::optional<Range> viewport; 
    };

    using Ranges = Internal::BlockRanges::Ranges;

    struct View {
        const double* doubles{nullptr}; 
        const float* floats{nullptr};   
        int stride{0};                  
        int count{0};                   

        [[nodiscard]] double value(int index, int column) const noexcept;
    };

    explicit DataPointStore(Layout layout);

    [[nodiscard]] const Layout& layout() const noexcept;
    void setLayout(Layout layout);
    void remapColumns(std::vector<Dimension> columns);
    [[nodiscard]] int columnCount() const noexcept;
    [[nodiscard]] int dataPointStride() const noexcept;

    void setCapacity(int capacity);
    [[nodiscard]] int capacity() const noexcept;
    [[nodiscard]] int keptCount(int count) const noexcept;
    [[nodiscard]] int droppedByAppending(int count) const noexcept;

    void setDouble(std::vector<double>&& coordinates, int count, std::vector<double>&& attributes = {});
    void assignDouble(const double* coordinates, int count);
    void setFloat(std::vector<float>&& coordinates, int count, std::vector<float>&& attributes = {});
    void assignFloat(const float* coordinates, int count);
    void setAttributes(std::vector<double>&& attributes);
    void setCategories(std::vector<int>&& categories, std::vector<bool>&& uncategorized = {});
    void setCategory(int index, int category);
    void clearCategory(int index);
    void append(const double* coordinates, int count = 1);
    void appendFloats(const float* coordinates, int count);
    void replace(int index, const double* coordinates);
    void promoteToDouble();
    void clear();

    [[nodiscard]] int count() const noexcept;
    [[nodiscard]] bool isDouble() const noexcept;
    [[nodiscard]] bool hasAttributes() const noexcept;
    [[nodiscard]] bool hasCategories() const noexcept;
    [[nodiscard]] View view() const noexcept;
    [[nodiscard]] double value(int index, int column) const noexcept;
    [[nodiscard]] Internal::NumberView attributes() const noexcept;
    [[nodiscard]] double attribute(int index, int which = 0) const noexcept;
    [[nodiscard]] const std::vector<int>& categories() const noexcept;
    [[nodiscard]] const std::vector<bool>& uncategorized() const noexcept;
    [[nodiscard]] std::optional<int> category(int index) const noexcept;

    [[nodiscard]] Ranges ranges(bool logScaleX, bool logScaleY, int first = 0, int last = -1) const;
    [[nodiscard]] Ranges renderedRanges(bool logScaleX, bool logScaleY, int first = 0, int last = -1) const;

    std::vector<double> setDrawn(std::vector<double>&& dataPoints, int count);
    void clearDrawn();
    [[nodiscard]] bool hasDrawn() const noexcept;
    [[nodiscard]] View drawnView() const;
    [[nodiscard]] View renderedView() const;
    [[nodiscard]] int renderedCount(int count) const;
    [[nodiscard]] bool rendered(int index) const;

    void setSkipInvalid(bool skip);
    [[nodiscard]] bool skipInvalid() const noexcept;

    void setDimensionState(Dimension dimension, const DimensionState& state);
    [[nodiscard]] const DimensionState& dimensionState(Dimension dimension) const noexcept;

    [[nodiscard]] const Internal::SlidingBuffer<float>& renderData() const;
    [[nodiscard]] int renderStride() const noexcept;
    [[nodiscard]] bool splitsAttributes() const noexcept;
    [[nodiscard]] int renderCount() const;
    [[nodiscard]] double renderOrigin(Dimension dimension) const;
    [[nodiscard]] std::uint64_t renderRevision() const noexcept;
    [[nodiscard]] bool onlyAppendedSince(std::uint64_t revision) const noexcept;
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
```


