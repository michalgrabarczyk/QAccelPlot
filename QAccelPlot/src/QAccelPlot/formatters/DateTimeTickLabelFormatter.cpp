//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"

#include "QAccelPlot/formatters/internal/CalendarTicks.hpp"
#include "QAccelPlot/internal/CalendarUnits.hpp"

#include <QDateTime>

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

/// \brief Returns the smallest unit that the QDateTime \a format shows, in milliseconds; \c 0 for none.
///
/// A month counts 30 days and a year 365, as in tick steps.
qreal smallestShownUnit(const QString& format)
{
    auto smallest = std::numeric_limits<qreal>::infinity();
    auto quoted = false;
    for (const auto character : format) {
        if (character == QLatin1Char('\'')) {
            quoted = !quoted;
        }
        if (quoted) {
            continue;
        }
        switch (character.unicode()) {
        case 'z':
            smallest = std::min(smallest, 1.0);
            break;
        case 's':
            smallest = std::min(smallest, qreal{Internal::kSecondMs});
            break;
        case 'm':
            smallest = std::min(smallest, qreal{Internal::kMinuteMs});
            break;
        case 'h':
        case 'H':
            smallest = std::min(smallest, qreal{Internal::kHourMs});
            break;
        case 'd':
            smallest = std::min(smallest, qreal{Internal::kDayMs});
            break;
        case 'M':
            smallest = std::min(smallest, qreal{Internal::kMonthMs});
            break;
        case 'y':
            smallest = std::min(smallest, qreal{Internal::kYearMs});
            break;
        default:
            break;
        }
    }
    return std::isfinite(smallest) ? smallest : 0.0;
}

}

DateTimeTickLabelFormatter::DateTimeTickLabelFormatter(QObject* parent)
    : TickLabelFormatter(parent)
{
}

QString DateTimeTickLabelFormatter::dateTimeFormat() const
{
    return dateTimeFormat_;
}

void DateTimeTickLabelFormatter::setDateTimeFormat(const QString& format)
{
    if (dateTimeFormat_ == format) {
        return;
    }
    dateTimeFormat_ = format;
    emit dateTimeFormatChanged();
    emit formatChanged();
}

qreal DateTimeTickLabelFormatter::minimumTickStep() const
{
    return tickLabel().isCallable() ? 0.0 : smallestShownUnit(dateTimeFormat_);
}

std::optional<AxisTickValues> DateTimeTickLabelFormatter::tickValues(const TickRequest& request) const
{
    return Internal::calendarTickValues(
        {request.viewportMin, request.viewportMax, request.tickCount, request.subtickCount, minimumTickStep(), Internal::localTimeZone()});
}

QString DateTimeTickLabelFormatter::doFormat(const qreal value, [[maybe_unused]] const qreal tickStep) const
{
    // qint64's maximum rounds up to 2^63 as a double, so the upper bound is exclusive.
    constexpr auto minimum = static_cast<qreal>(std::numeric_limits<qint64>::min());
    if (!std::isfinite(value) || value < minimum || value >= -minimum) {
        return {};
    }
    return QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(value)).toString(dateTimeFormat_);
}

} // namespace QAccelPlot
