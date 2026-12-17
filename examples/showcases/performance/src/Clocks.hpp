//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <cstdint>
#include <optional>

namespace QAccelPlotExample {

/// \brief Returns the current steady-clock time in nanoseconds.
std::int64_t steadyNanoseconds() noexcept;

/// \brief Returns the CPU time the process has used so far, in nanoseconds, summed over its threads.
///
/// Reads the operating system's process times on Windows and POSIX systems; unset elsewhere or
/// when the call fails.
std::optional<std::int64_t> processCpuNanoseconds() noexcept;

} // namespace QAccelPlotExample
