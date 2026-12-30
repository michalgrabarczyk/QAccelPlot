//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/internal/CalendarTicks.hpp"

#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/internal/CalendarUnits.hpp"

#include <QDateTime>

#include <algorithm>
#include <array>
#include <cmath>

namespace QAccelPlot::Internal {

namespace {

constexpr auto kMonthsPerYear = 12;

/// \brief Largest distance from the epoch, in milliseconds, at which ticks follow the calendar: 100 million days.
constexpr auto kMaximumTime = qreal{8.64e15};

enum class CalendarUnit {
    Millisecond, ///< \brief Fixed duration, for steps shorter than a day.
    Day,
    Month,
};

/// \brief A major tick step of \c count units.
struct CalendarStep {
    CalendarUnit unit{CalendarUnit::Millisecond};
    qint64 count{1};
    qint64 nominal{1}; ///< \brief Length in milliseconds, with 30 days per month and 365 per year.
};

constexpr CalendarStep clockStep(const qint64 milliseconds)
{
    return {CalendarUnit::Millisecond, milliseconds, milliseconds};
}

constexpr CalendarStep dayStep(const qint64 days)
{
    return {CalendarUnit::Day, days, days * kDayMs};
}

constexpr CalendarStep monthStep(const qint64 months)
{
    return {CalendarUnit::Month, months, months * kMonthMs};
}

constexpr CalendarStep yearStep(const qint64 years)
{
    return {CalendarUnit::Month, years * kMonthsPerYear, years * kYearMs};
}

/// \brief Every step below a year, in ascending order.
constexpr auto kSteps = std::array{
    clockStep(1),
    clockStep(2),
    clockStep(5),
    clockStep(10),
    clockStep(20),
    clockStep(50),
    clockStep(100),
    clockStep(200),
    clockStep(500),
    clockStep(kSecondMs),
    clockStep(2 * kSecondMs),
    clockStep(5 * kSecondMs),
    clockStep(10 * kSecondMs),
    clockStep(15 * kSecondMs),
    clockStep(30 * kSecondMs),
    clockStep(kMinuteMs),
    clockStep(2 * kMinuteMs),
    clockStep(5 * kMinuteMs),
    clockStep(10 * kMinuteMs),
    clockStep(15 * kMinuteMs),
    clockStep(30 * kMinuteMs),
    clockStep(kHourMs),
    clockStep(2 * kHourMs),
    clockStep(3 * kHourMs),
    clockStep(6 * kHourMs),
    clockStep(12 * kHourMs),
    dayStep(1),
    dayStep(2),
    dayStep(3),
    dayStep(7),
    dayStep(14),
    monthStep(1),
    monthStep(2),
    monthStep(3),
    monthStep(6),
};

/// \brief Returns the smallest step of at least \a minimum milliseconds.
CalendarStep stepOfAtLeast(const qreal minimum)
{
    const auto* const step = std::find_if(
        kSteps.data(), kSteps.data() + kSteps.size(), [minimum](const CalendarStep& candidate) { return static_cast<qreal>(candidate.nominal) >= minimum; });
    if (step != kSteps.data() + kSteps.size()) {
        return *step;
    }
    const auto years = AxisTickPainter::computeNiceStep(0.0, minimum / static_cast<qreal>(kYearMs), 1);
    return yearStep(std::max(qint64{1}, qRound64(years)));
}

/// \brief Returns the largest multiple of \a step that is at most \a value.
qint64 roundDown(const qint64 value, const qint64 step)
{
    const auto remainder = value % step;
    return value - (remainder < 0 ? remainder + step : remainder);
}

/// \brief Returns ticks \a step milliseconds apart, at most an hour, from at or before \a low to at or after \a high.
///
/// The ticks stay evenly spaced over a clock change, which moves the clock by a multiple of most steps. When it does
/// not, as for hourly ticks and a change of half an hour, the ticks move on to the next round clock time.
QList<qint64> evenClockTicks(const qint64 step, const qint64 low, const qint64 high, const QTimeZone& timeZone)
{
    const auto pastRoundTime = [step, &timeZone](const qint64 time) {
        const auto clock = time + QDateTime::fromMSecsSinceEpoch(time, timeZone).offsetFromUtc() * kSecondMs;
        return clock - roundDown(clock, step);
    };
    auto ticks = QList<qint64>{low - pastRoundTime(low)};
    while (ticks.last() < high) {
        const auto next = ticks.last() + step;
        const auto excess = pastRoundTime(next);
        ticks.append(excess == 0 ? next : next + step - excess);
    }
    return ticks;
}

/// \brief Returns a tick at every multiple of \a step milliseconds on the clock, from before \a low to at or after \a high.
///
/// Skips a clock time that a clock change leaves out.
QList<qint64> clockTicks(const qint64 step, const qint64 low, const qint64 high, const QTimeZone& timeZone)
{
    auto ticks = QList<qint64>{};
    auto date = QDateTime::fromMSecsSinceEpoch(low, timeZone).date().addDays(-1);
    for (; ticks.isEmpty() || ticks.last() < high; date = date.addDays(1)) {
        for (auto clock = qint64{0}; clock < kDayMs; clock += step) {
            const auto time = QTime::fromMSecsSinceStartOfDay(static_cast<int>(clock));
            const auto tick = QDateTime{date, time, timeZone};
            if (!tick.isValid()) {
                continue;
            }
            // Qt moves a missing time to an existing one, so only a time that reads back unchanged exists.
            const auto actual = QDateTime::fromMSecsSinceEpoch(tick.toMSecsSinceEpoch(), timeZone);
            if (actual.date() == date && actual.time() == time) {
                ticks.append(tick.toMSecsSinceEpoch());
            }
        }
    }
    return ticks;
}

/// \brief Appends the first moment of \a date to \a ticks, unless the date does not exist in \a timeZone.
void appendStartOfDay(QList<qint64>& ticks, const QDate& date, const QTimeZone& timeZone)
{
    auto start = date.startOfDay(timeZone);
    if (!start.isValid()) {
        return;
    }
    // Windows records some clock changes at midnight one second early. Older Qt versions, such as 6.2, then start the day
    // at 00:59:59 instead of 01:00:00.
    constexpr static auto kLastSecond = 59;
    if (start.time().second() == kLastSecond) {
        start = start.addSecs(1);
    }
    ticks.append(start.toMSecsSinceEpoch());
}

/// \brief Returns a tick at the start of every \a step-th day, from at or before \a low to at or after \a high.
QList<qint64> dayTicks(const qint64 step, const qint64 low, const qint64 high, const QTimeZone& timeZone)
{
    auto ticks = QList<qint64>{};
    // Julian day 0 is a Monday, so whole weeks start on Mondays.
    auto day = roundDown(QDateTime::fromMSecsSinceEpoch(low, timeZone).date().toJulianDay(), step);
    for (; ticks.isEmpty() || ticks.last() < high; day += step) {
        appendStartOfDay(ticks, QDate::fromJulianDay(day), timeZone);
    }
    return ticks;
}

/// \brief Returns a tick at the start of every \a step-th month, from at or before \a low to at or after \a high.
///
/// Counts months from January of year 0, which does not exist and gets no tick.
QList<qint64> monthTicks(const qint64 step, const qint64 low, const qint64 high, const QTimeZone& timeZone)
{
    auto ticks = QList<qint64>{};
    const auto lowDate = QDateTime::fromMSecsSinceEpoch(low, timeZone).date();
    auto month = roundDown(qint64{lowDate.year()} * kMonthsPerYear + lowDate.month() - 1, step);
    for (; ticks.isEmpty() || ticks.last() < high; month += step) {
        const auto january = roundDown(month, kMonthsPerYear);
        const auto date = QDate{static_cast<int>(january / kMonthsPerYear), static_cast<int>(month - january) + 1, 1};
        if (date.isValid()) {
            appendStartOfDay(ticks, date, timeZone);
        }
    }
    return ticks;
}

/// \brief Returns the ticks of \a step in \a timeZone that cover \a low to \a high, in ascending order.
QList<qint64> ticksCovering(const CalendarStep& step, const qint64 low, const qint64 high, const QTimeZone& timeZone)
{
    switch (step.unit) {
    case CalendarUnit::Millisecond:
        return step.count <= kHourMs ? evenClockTicks(step.count, low, high, timeZone) : clockTicks(step.count, low, high, timeZone);
    case CalendarUnit::Day:
        return dayTicks(step.count, low, high, timeZone);
    case CalendarUnit::Month:
        return monthTicks(step.count, low, high, timeZone);
    }
    return {};
}

}

QTimeZone localTimeZone()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    return QTimeZone{QTimeZone::LocalTime};
#else
    return QTimeZone::systemTimeZone();
#endif
}

std::optional<AxisTickValues> calendarTickValues(const CalendarTickParams& params)
{
    // Keeps the step when rounding left the span of a panned viewport slightly too long.
    constexpr static auto kSpanTolerance = qreal{1e-6};
    const auto roughStep = (params.viewportHigh - params.viewportLow) / params.tickCount * (1.0 - kSpanTolerance);
    const auto smallestStep = std::max(roughStep, params.minimumStep);
    if (!params.timeZone.isValid() || params.viewportLow < -kMaximumTime || params.viewportHigh > kMaximumTime || !(smallestStep <= 2.0 * kMaximumTime)) {
        return std::nullopt;
    }
    const auto step = stepOfAtLeast(smallestStep);
    const auto ticks
        = ticksCovering(step, static_cast<qint64>(std::floor(params.viewportLow)), static_cast<qint64>(std::ceil(params.viewportHigh)), params.timeZone);

    auto values = AxisTickValues{};
    values.step = static_cast<qreal>(step.nominal);
    // Keeps a tick at a viewport bound that rounding left just outside.
    constexpr static auto kBoundTolerance = qreal{1e-9};
    const auto tolerance = values.step * kBoundTolerance;
    const auto isVisible
        = [&params, tolerance](const qreal value) { return value >= params.viewportLow - tolerance && value <= params.viewportHigh + tolerance; };
    for (auto i = qsizetype{0}; i < ticks.size(); ++i) {
        const auto tick = static_cast<qreal>(ticks.at(i));
        if (isVisible(tick)) {
            values.majorValues.append(tick);
        }
        if (i + 1 == ticks.size()) {
            break;
        }
        const auto subStep = (static_cast<qreal>(ticks.at(i + 1)) - tick) / (params.subtickCount + 1);
        for (auto subIndex = 1; subIndex <= params.subtickCount; ++subIndex) {
            const auto subtick = tick + subIndex * subStep;
            if (isVisible(subtick)) {
                values.subtickValues.append(subtick);
            }
        }
    }
    return values;
}

} // namespace QAccelPlot::Internal
