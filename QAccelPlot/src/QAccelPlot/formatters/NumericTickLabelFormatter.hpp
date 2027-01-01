//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/formatters/TickLabelFormatter.hpp"

#include <QtQml/qqmlregistration.h>

namespace QAccelPlot {

/// \brief The default tick label formatter — produces numeric labels with automatic decimal precision.
///
/// The number of decimal places follows the tick step, which all labels on a linear axis share: 0.0, 0.5, 1.0, 1.5.
/// Set \c decimals to pin it instead. Decade ticks on a logarithmic axis use superscript powers of ten (10⁻¹, 10⁰,
/// 10¹, 10²).
///
/// \sa DateTimeTickLabelFormatter, TickLabelFormatter
class NumericTickLabelFormatter : public TickLabelFormatter {
    Q_OBJECT
    QML_NAMED_ELEMENT(NumericTickLabelFormatter)

public:
    /// \brief Constructs a NumericTickLabelFormatter with the given \a parent.
    explicit NumericTickLabelFormatter(QObject* parent = nullptr);

protected:
    /// \brief Returns a numeric string for \a value, precision matched to \a tickStep.
    QString doFormat(qreal value, qreal tickStep) const override;
    /// \brief Returns a decade tick as a superscript power of ten, for example "10²" for 100.
    QString doFormatLogTick(qreal value) const override;
    /// \brief Returns a numeric string for \a value with \c decimals() places, or matched to \a tickStep while
    /// automatic.
    QString doFormatTick(qreal value, qreal tickStep) const override;
};

} // namespace QAccelPlot
