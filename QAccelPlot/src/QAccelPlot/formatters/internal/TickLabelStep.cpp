//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/internal/TickLabelStep.hpp"

#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/formatters/TickLabelFormatter.hpp"

#include <algorithm>
#include <cmath>

namespace QAccelPlot::Internal {

namespace {

// Keeps an exact power of ten, whose log10 may land just below an integer, at its own exponent.
constexpr auto kLogTolerance = qreal{1e-9};

/// \brief Returns the exponent of the largest power of ten that is not above \a magnitude.
qreal decadeExponent(const qreal magnitude)
{
    return std::floor(std::log10(magnitude) + kLogTolerance);
}

/// \brief Returns the exponent of the step that shows three significant digits of \a magnitude.
qreal threeDigitExponent(const qreal magnitude)
{
    constexpr static auto kSignificantDigits = 3;
    return decadeExponent(magnitude) - (kSignificantDigits - 1);
}

/// \brief Returns a step that shows three significant digits of \a magnitude.
///
/// A thousandth of \a magnitude, rounded up to a power of ten.
qreal threeDigitStep(const qreal magnitude)
{
    return std::pow(10.0, threeDigitExponent(magnitude));
}

/// \brief Returns the visible span of \a tickSet.
qreal visibleSpan(const TickSet& tickSet)
{
    return std::abs(tickSet.viewportMax - tickSet.viewportMin);
}

/// \brief Returns whether the viewport of \a tickSet, on a logarithmic axis, holds a power of ten.
bool holdsPowerOfTen(const TickSet& tickSet)
{
    const auto [low, high] = std::minmax(tickSet.viewportMin, tickSet.viewportMax);
    return std::pow(10.0, decadeExponent(high)) >= low;
}

/// \brief Returns the largest power of ten of which each of \a values is a whole multiple.
///
/// Stops at 10^\a finestExponent. Values calculated from numbers up to \a magnitude may be off by the rounding error of
/// such a calculation.
qreal commonStep(const QList<qreal>& values, const qreal finestExponent, const qreal magnitude)
{
    // A part of the finest step that no label shows.
    constexpr static auto kRelativeTolerance = qreal{1e-6};
    const auto tolerance = std::pow(10.0, finestExponent) * kRelativeTolerance + 2.0 * kNearlyEqualEpsilon * magnitude;
    auto largest = qreal{0.0};
    for (const auto value : values) {
        largest = std::max(largest, std::abs(value));
    }
    // Zero is a multiple of every step; 1 labels it without decimals.
    auto exponent = std::max(largest > tolerance ? decadeExponent(largest) : qreal{0.0}, finestExponent);
    for (const auto value : values) {
        while (exponent > finestExponent) {
            const auto step = std::pow(10.0, exponent);
            if (std::abs(value - std::round(value / step) * step) <= tolerance) {
                break;
            }
            --exponent;
        }
    }
    return std::pow(10.0, exponent);
}

}

qreal explicitTickStep(const TickSet& tickSet)
{
    auto values = QList<qreal>{};
    for (auto i = qsizetype{0}; i < tickSet.values.size(); ++i) {
        if (tickSet.isExplicit(i)) {
            values.append(tickSet.values.at(i));
        }
    }
    if (values.isEmpty()) {
        return 0.0;
    }
    return commonStep(values, threeDigitExponent(visibleSpan(tickSet)) - 1.0, std::max(std::abs(tickSet.viewportMin), std::abs(tickSet.viewportMax)));
}

qreal tickLabelStep(const TickSet& tickSet, const qsizetype index)
{
    const auto value = tickSet.values.at(index);
    if (tickSet.logScale) {
        if (tickSet.isBound(index)) {
            // A span-based step would round a low bound to zero when the span covers several decades. Inside one decade
            // it tells close bounds apart, and keeps bound labels the same with and without explicit ticks.
            return threeDigitStep(holdsPowerOfTen(tickSet) ? std::abs(value) : visibleSpan(tickSet));
        }
        return tickSet.isPowerOfTen(index) ? value : commonStep({value}, threeDigitExponent(value), value);
    }
    if (!tickSet.bounds.contains(true)) {
        return tickSet.step;
    }
    const auto spanStep = threeDigitStep(visibleSpan(tickSet));
    return tickSet.step > 0.0 ? std::min(tickSet.step, spanStep) : spanStep;
}

} // namespace QAccelPlot::Internal
