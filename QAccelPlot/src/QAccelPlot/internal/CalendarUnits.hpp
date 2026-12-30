//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot::Internal {

/// \brief Lengths of clock and calendar units in milliseconds, as tick steps count them: 30 days per month, 365 per year.
/// @{
inline constexpr auto kSecondMs = qint64{1000};
inline constexpr auto kMinuteMs = 60 * kSecondMs;
inline constexpr auto kHourMs = 60 * kMinuteMs;
inline constexpr auto kDayMs = 24 * kHourMs;
inline constexpr auto kMonthMs = 30 * kDayMs;
inline constexpr auto kYearMs = 365 * kDayMs;
/// @}

} // namespace QAccelPlot::Internal
