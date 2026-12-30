//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/AxisTickValues.hpp"

#include <QTimeZone>

#include <optional>

namespace QAccelPlot::Internal {

/// \brief Inputs that place calendar ticks.
struct CalendarTickParams {
    qreal viewportLow{0.0};  ///< \brief Lower bound of the visible range, in milliseconds since the Unix epoch.
    qreal viewportHigh{0.0}; ///< \brief Upper bound of the visible range, above \c viewportLow.
    int tickCount{1};        ///< \brief Target number of major ticks, at least 1.
    int subtickCount{0};     ///< \brief Number of subticks between neighboring major ticks.
    qreal minimumStep{0.0};  ///< \brief Smallest major tick step, in milliseconds.
    QTimeZone timeZone;      ///< \brief Time zone whose clock and calendar the ticks follow.
};

/// \brief Returns the time zone of the system, in which date-time tick labels are written.
[[nodiscard]] QTimeZone localTimeZone();

/// \brief Returns the visible ticks at round clock times and calendar dates.
///
/// The step is the smallest of these that is at least the span divided by the tick count, and \c minimumStep: 1, 2, 5 x
/// 10^n ms; 1, 2, 5, 10, 15, 30 s or min; 1, 2, 3, 6, 12 h; 1, 2, 3, 7, 14 days, whole weeks starting on Mondays; 1, 2,
/// 3, 6 months; 1, 2, 5 x 10^n years. \c AxisTickValues::step counts 30 days per month and 365 per year.
///
/// Ticks up to an hour apart stay evenly spaced when the clock changes, so a repeated hour is ticked twice; after a change
/// that is no multiple of the step, they continue at the next round time. Longer steps skip clock times that do not exist, and a day without a midnight starts
/// at its first moment.
///
/// Returns \c std::nullopt for a range beyond 100 million days from the epoch and for an invalid time zone.
[[nodiscard]] std::optional<AxisTickValues> calendarTickValues(const CalendarTickParams& params);

} // namespace QAccelPlot::Internal
