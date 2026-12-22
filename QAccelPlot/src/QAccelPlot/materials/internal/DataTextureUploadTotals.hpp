//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <cstdint>

namespace QAccelPlot::Internal {

/// \brief How many data textures were uploaded since the last reset, and how many bytes they held.
///
/// Tests read the totals to check how much data a frame uploads.
struct DataTextureUploadTotals {
    std::int64_t count{0}; ///< Number of uploads.
    /// Bytes uploaded: whole texture rows for a partial upload, otherwise the series data without the padding of its last row.
    std::int64_t bytes{0};
};

/// \brief Adds one upload of \a bytes to the totals. Thread-safe.
void recordDataTextureUpload(std::int64_t bytes);

/// \brief Returns the totals since the last reset. Thread-safe.
DataTextureUploadTotals dataTextureUploadTotals();

/// \brief Sets the totals back to zero. Thread-safe.
void resetDataTextureUploadTotals();

} // namespace QAccelPlot::Internal
