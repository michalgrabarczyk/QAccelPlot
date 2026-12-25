//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"

#include <QDateTime>

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

/// \brief Returns the smallest unit that the QDateTime \a format shows, in milliseconds; \c 0 for none.
///
/// A month counts 30 days and a year 365, as in the calendar steps of the ticks.
qreal smallestShownUnit(const QString& format)
{
    constexpr auto kSecond = qreal{1000.0};
    constexpr auto kMinute = 60.0 * kSecond;
    constexpr auto kHour = 60.0 * kMinute;
    constexpr auto kDay = 24.0 * kHour;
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
            smallest = std::min(smallest, kSecond);
            break;
        case 'm':
            smallest = std::min(smallest, kMinute);
            break;
        case 'h':
        case 'H':
            smallest = std::min(smallest, kHour);
            break;
        case 'd':
            smallest = std::min(smallest, kDay);
            break;
        case 'M':
            smallest = std::min(smallest, 30.0 * kDay);
            break;
        case 'y':
            smallest = std::min(smallest, 365.0 * kDay);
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

bool DateTimeTickLabelFormatter::usesCalendarSteps() const
{
    return true;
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
