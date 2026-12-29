//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/CoordinateReader.hpp"

#include "QAccelPlot/QAccelPlotLogging.hpp"

#include <QDateTime>
#include <QMetaType>
#include <QTimeZone>

#include <limits>
#include <optional>

namespace QAccelPlot::Internal {

namespace {

std::optional<double> epochMilliseconds(const QDateTime& dateTime)
{
    // An invalid QDateTime reports 0 ms, which would be 1970.
    return dateTime.isValid() ? std::optional{static_cast<double>(dateTime.toMSecsSinceEpoch())} : std::nullopt;
}

// Returns \a value as a double, or nothing when it is neither a number nor a valid date.
std::optional<double> coordinate(const QVariant& value)
{
    auto isNumber = false;
    const auto number = value.toDouble(&isNumber);
    if (isNumber) {
        return number;
    }
    switch (value.metaType().id()) {
    case QMetaType::QDateTime:
        return epochMilliseconds(value.toDateTime());
    case QMetaType::QDate:
        // Midnight in UTC, as when Qt converts a QDate to a JavaScript Date.
        return epochMilliseconds(value.toDate().startOfDay(QTimeZone::utc()));
    default:
        return std::nullopt;
    }
}

} // namespace

CoordinateReader::CoordinateReader(const char* seriesName)
    : seriesName_(seriesName)
{
}

double CoordinateReader::read(const QVariant& value, const QString& key, const qsizetype index, const double missing)
{
    if (!value.isValid() || value.isNull()) {
        return missing;
    }
    return readRequired(value, key, index);
}

double CoordinateReader::readRequired(const QVariant& value, const QString& key, const qsizetype index)
{
    if (value.isValid() && value.isNull()) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (const auto number = coordinate(value)) {
        return *number;
    }
    if (!warned_) {
        warned_ = true;
        qCWarning(lcQAccelPlot).nospace().noquote() << seriesName_ << " cannot read the " << key << ' ' << value << " of data point " << index
                                                    << ": a coordinate is a number or a Date";
    }
    return std::numeric_limits<double>::quiet_NaN();
}

void CoordinateReader::warnUnreadableDataPoint(const QVariant& value, const qsizetype index)
{
    if (warned_) {
        return;
    }
    warned_ = true;
    qCWarning(lcQAccelPlot).nospace() << seriesName_ << " cannot read data point " << index << ", " << value
                                      << ": a data point is [x, y], { x, y }, or Qt.point(x, y)";
}

} // namespace QAccelPlot::Internal
