//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/internal/TickLabelStep.hpp"

#include "QAccelPlot/formatters/TickLabelFormatter.hpp"

#include <algorithm>
#include <cmath>

namespace QAccelPlot::Internal {

namespace {

/// \brief Returns a step that shows three significant digits of \a magnitude.
///
/// A thousandth of \a magnitude, rounded up to a power of ten.
qreal threeDigitStep(const qreal magnitude)
{
    // Keeps an exact power of ten, whose log10 may land just below an integer, at three digits.
    constexpr static auto kLogTolerance = qreal{1e-9};
    constexpr static auto kSignificantDigits = 3;
    const auto exponent = std::floor(std::log10(magnitude) + kLogTolerance) - (kSignificantDigits - 1);
    return std::pow(10.0, exponent);
}

}

qreal tickLabelStep(const TickSet& tickSet, const qsizetype index)
{
    const auto value = tickSet.values.at(index);
    if (tickSet.logScale) {
        // A span-based step would round a low bound to zero when the span covers several decades.
        return tickSet.isBound(index) ? threeDigitStep(std::abs(value)) : value;
    }
    if (!tickSet.bounds.contains(true)) {
        return tickSet.step;
    }
    const auto spanStep = threeDigitStep(std::abs(tickSet.viewportMax - tickSet.viewportMin));
    return tickSet.step > 0.0 ? std::min(tickSet.step, spanStep) : spanStep;
}

} // namespace QAccelPlot::Internal
