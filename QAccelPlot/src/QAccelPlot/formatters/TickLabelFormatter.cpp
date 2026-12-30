//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/TickLabelFormatter.hpp"

#include "QAccelPlot/formatters/internal/NumericLabel.hpp"
#include "QAccelPlot/formatters/internal/TickLabelStep.hpp"

#include <algorithm>

namespace QAccelPlot {

bool TickSet::isBound(const qsizetype index) const
{
    return index < bounds.size() && bounds.at(index);
}

bool TickSet::isExplicit(const qsizetype index) const
{
    return explicitValues && !isBound(index);
}

bool TickSet::isPowerOfTen(const qsizetype index) const
{
    return logScale && !isBound(index) && (!explicitValues || Internal::powerOfTenExponent(values.at(index)));
}

TickLabelFormatter::TickLabelFormatter(QObject* parent)
    : QObject(parent)
{
}

QString TickLabelFormatter::format(const qreal value, const qreal tickStep) const
{
    auto label = QString{};
    if (callTickLabel(value, tickStep, label)) {
        return label;
    }
    return doFormat(value, tickStep);
}

QString TickLabelFormatter::formatLogTick(const qreal value) const
{
    auto label = QString{};
    if (callTickLabel(value, value, label)) {
        return label;
    }
    return doFormatLogTick(value);
}

TickSetLabels TickLabelFormatter::formatTicks(const TickSet& tickSet) const
{
    auto result = doFormatTicks(tickSet);
    result.labels.resize(tickSet.values.size());
    return result;
}

QString TickLabelFormatter::formatValue(const qreal value, const qreal resolution, const TickSetFormat& tickSetFormat) const
{
    return doFormatValue(value, resolution, tickSetFormat);
}

qreal TickLabelFormatter::minimumTickStep() const
{
    return 0.0;
}

std::optional<AxisTickValues> TickLabelFormatter::tickValues([[maybe_unused]] const TickRequest& request) const
{
    return std::nullopt;
}

QJSValue TickLabelFormatter::tickLabel() const
{
    return tickLabel_;
}

void TickLabelFormatter::setTickLabel(const QJSValue& tickLabel)
{
    tickLabel_ = tickLabel;
    emit tickLabelChanged();
    emit formatChanged();
}

int TickLabelFormatter::decimals() const
{
    return decimals_;
}

void TickLabelFormatter::setDecimals(const int decimals)
{
    const auto newDecimals = std::max(decimals, -1);
    if (decimals_ == newDecimals) {
        return;
    }
    decimals_ = newDecimals;
    emit decimalsChanged();
    emit formatChanged();
}

void TickLabelFormatter::resetDecimals()
{
    setDecimals(-1);
}

QString TickLabelFormatter::doFormatLogTick(const qreal value) const
{
    return doFormat(value, value);
}

TickSetLabels TickLabelFormatter::doFormatTicks(const TickSet& tickSet) const
{
    auto result = TickSetLabels{};
    result.labels.reserve(tickSet.values.size());
    for (auto i = qsizetype{0}; i < tickSet.values.size(); ++i) {
        const auto value = tickSet.values.at(i);
        result.labels.append(tickSet.isPowerOfTen(i) ? formatLogTick(value) : formatTick(value, Internal::tickLabelStep(tickSet, i)));
    }
    return result;
}

QString TickLabelFormatter::doFormatValue(const qreal value, const qreal resolution, [[maybe_unused]] const TickSetFormat& tickSetFormat) const
{
    return format(value, resolution);
}

QString TickLabelFormatter::formatTick(const qreal value, const qreal tickStep) const
{
    auto label = QString{};
    if (callTickLabel(value, tickStep, label)) {
        return label;
    }
    return doFormatTick(value, tickStep);
}

QString TickLabelFormatter::doFormatTick(const qreal value, const qreal tickStep) const
{
    return doFormat(value, tickStep);
}

bool TickLabelFormatter::callTickLabel(const qreal value, const qreal tickStep, QString& label) const
{
    if (!tickLabel_.isCallable()) {
        return false;
    }
    const auto args = QList<QJSValue>{QJSValue(value), QJSValue(tickStep)};
    const auto result = tickLabel_.call(args);
    if (result.isError()) {
        return false;
    }
    label = result.toString();
    return true;
}

} // namespace QAccelPlot
