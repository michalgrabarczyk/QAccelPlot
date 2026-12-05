//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QtGlobal>

namespace QAccelPlot {
struct TickSet;
}

namespace QAccelPlot::Internal {

/// \brief Returns the step that the label of the tick at \a index in \a tickSet resolves to.
///
/// On a linear axis all labels share \c TickSet::step, or, when the tick set has bound ticks, the finer of it and a
/// thousandth of the visible span, rounded up to a power of ten. On a logarithmic axis a round-value tick resolves to
/// its own value and a bound tick to a thousandth of its own value, rounded up to a power of ten.
qreal tickLabelStep(const TickSet& tickSet, qsizetype index);

} // namespace QAccelPlot::Internal
