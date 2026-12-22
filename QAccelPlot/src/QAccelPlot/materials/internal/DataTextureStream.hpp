//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

namespace QAccelPlot::Internal {

/// \brief How a data texture takes data that grows at its end and loses its oldest items.
///
/// Counted in items, such as data points, or in floats. The defaults upload all data.
struct DataTextureStream {
    int firstChanged{0}; ///< \brief First item changed since the last upload; the items before it are skipped when possible.
    int reserved{0};     ///< \brief Number of items to make room for when more than there are.
    int ringStart{0};    ///< \brief Place in the texture of the first item; the items form a ring.

    /// \brief Returns the stream counted in floats, for items of \a floatsPerItem floats.
    [[nodiscard]] constexpr DataTextureStream inFloats(const int floatsPerItem) const
    {
        return {firstChanged * floatsPerItem, reserved * floatsPerItem, ringStart * floatsPerItem};
    }
};

} // namespace QAccelPlot::Internal
