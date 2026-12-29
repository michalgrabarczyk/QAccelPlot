//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/PointListReader.hpp"

#include "QAccelPlot/QAccelPlotLogging.hpp"
#include "QAccelPlot/series/internal/CoordinateReader.hpp"

#include <QMetaType>
#include <QPointF>
#include <QVariant>

#include <algorithm>
#include <limits>
#include <utility>

namespace QAccelPlot::Internal {

namespace {

constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();

// Qt also converts a text to its characters, bytes to numbers, and a function to an empty list.
bool isList(const QVariant& value)
{
    switch (value.metaType().id()) {
    case QMetaType::QVariantList:
        return true;
    case QMetaType::QString:
    case QMetaType::QByteArray:
        return false;
    default:
        return value.metaType() != QMetaType::fromType<QJSValue>() && value.canConvert<QVariantList>();
    }
}

// Reads the data points of one setData() call.
class PointReader {
public:
    PointReader(const char* seriesName, const qsizetype count)
        : coordinates_(seriesName)
    {
        data_.reserve(static_cast<std::size_t>(count) * 2);
    }

    void append(const QPointF& point)
    {
        data_.push_back(point.x());
        data_.push_back(point.y());
    }

    void append(const QVariant& x, const QVariant& y, const qsizetype index)
    {
        data_.push_back(coordinates_.readRequired(x, xKey_, index));
        data_.push_back(coordinates_.readRequired(y, yKey_, index));
    }

    // Appends \a dataPoint, which is item \a index of \a points.
    void appendDataPoint(const QVariant& dataPoint, const QJSValue& points, const qsizetype index)
    {
        switch (dataPoint.metaType().id()) {
        case QMetaType::QPointF:
        case QMetaType::QPoint:
            append(dataPoint.toPointF());
            return;
        case QMetaType::Nullptr:
            append(QPointF{kNaN, kNaN});
            return;
        case QMetaType::QVariantMap: {
            const auto map = dataPoint.toMap();
            if (map.contains(xKey_) || map.contains(yKey_)) {
                append(map.value(xKey_), map.value(yKey_), index);
                return;
            }
            break;
        }
        default: {
            if (isList(dataPoint)) {
                if (const auto pair = dataPoint.toList(); pair.size() == 2) {
                    append(pair[0], pair[1], index);
                    return;
                }
                break;
            }
            // A C++ value or an object, whose properties QML can read. Slow, so only for uncommon types.
            const auto object = points.property(static_cast<quint32>(index));
            if (object.hasProperty(xKey_) || object.hasProperty(yKey_)) {
                append(object.property(xKey_).toVariant(), object.property(yKey_).toVariant(), index);
                return;
            }
            break;
        }
        }
        coordinates_.warnUnreadableDataPoint(dataPoint, index);
        append(QPointF{kNaN, kNaN});
    }

    std::vector<double> takeData()
    {
        return std::move(data_);
    }

private:
    CoordinateReader coordinates_;
    std::vector<double> data_;
    QString xKey_ = QStringLiteral("x");
    QString yKey_ = QStringLiteral("y");
};

// Returns the items of the list \a value, or nothing, with a warning, when it is not one.
std::optional<QVariantList> toList(const char* seriesName, const QVariant& value)
{
    if (isList(value)) {
        return value.toList();
    }
    qCWarning(lcQAccelPlot).nospace() << seriesName << " cannot read " << value << " as a list; the data is unchanged";
    return std::nullopt;
}

} // namespace

std::optional<std::vector<double>> readPointList(const char* seriesName, const QJSValue& points)
{
    // Keeps a Date a QDateTime. Up to Qt 6.4, a conversion to a list of numbers turns each Date into 0.
    const auto value = points.toVariant();
    if (value.metaType() == QMetaType::fromType<QList<QPointF>>()) {
        const auto list = value.value<QList<QPointF>>();
        auto reader = PointReader{seriesName, list.size()};
        for (const auto& point : list) {
            reader.append(point);
        }
        return reader.takeData();
    }
    const auto list = toList(seriesName, value);
    if (!list) {
        return std::nullopt;
    }
    auto reader = PointReader{seriesName, list->size()};
    for (auto index = qsizetype{0}; index < list->size(); ++index) {
        reader.appendDataPoint(list->at(index), points, index);
    }
    return reader.takeData();
}

std::optional<std::vector<double>> readCoordinateLists(const char* seriesName, const QJSValue& xs, const QJSValue& ys)
{
    const auto xList = toList(seriesName, xs.toVariant());
    if (!xList) {
        return std::nullopt;
    }
    const auto yList = toList(seriesName, ys.toVariant());
    if (!yList) {
        return std::nullopt;
    }
    const auto count = std::min(xList->size(), yList->size());
    auto reader = PointReader{seriesName, count};
    for (auto index = qsizetype{0}; index < count; ++index) {
        reader.append(xList->at(index), yList->at(index), index);
    }
    return reader.takeData();
}

} // namespace QAccelPlot::Internal
