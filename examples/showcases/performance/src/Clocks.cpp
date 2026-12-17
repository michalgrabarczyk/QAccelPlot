//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "Clocks.hpp"

#include <chrono>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__unix__) || defined(__APPLE__)
#include <ctime>
#endif

namespace QAccelPlotExample {

std::int64_t steadyNanoseconds() noexcept
{
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(now).count();
}

std::optional<std::int64_t> processCpuNanoseconds() noexcept
{
#if defined(_WIN32)
    auto creation = FILETIME{};
    auto exit = FILETIME{};
    auto kernel = FILETIME{};
    auto user = FILETIME{};
    if (GetProcessTimes(GetCurrentProcess(), &creation, &exit, &kernel, &user) == 0) {
        return std::nullopt;
    }
    // FILETIME counts 100 ns units.
    const auto ticks
        = [](const FILETIME& time) { return static_cast<std::int64_t>((static_cast<std::uint64_t>(time.dwHighDateTime) << 32U) | time.dwLowDateTime); };
    return (ticks(kernel) + ticks(user)) * 100;
#elif defined(__unix__) || defined(__APPLE__)
    auto time = timespec{};
    if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &time) != 0) {
        return std::nullopt;
    }
    return static_cast<std::int64_t>(time.tv_sec) * 1'000'000'000 + static_cast<std::int64_t>(time.tv_nsec);
#else
    return std::nullopt;
#endif
}

} // namespace QAccelPlotExample
