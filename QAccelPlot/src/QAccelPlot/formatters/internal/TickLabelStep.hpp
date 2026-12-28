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

/// \brief Returns the step shared by the explicit ticks of \a tickSet on a linear axis.
///
/// The largest power of ten of which each of them is a whole multiple, within rounding error, but no finer than a tenth
/// of the step of a bound label. Ticks at zero alone give 1. Returns 0 without explicit ticks.
qreal explicitTickStep(const TickSet& tickSet);

/// \brief Returns the step that the label of the tick at \a index in \a tickSet resolves to.
///
/// On a linear axis all labels share \c TickSet::step, or, when the tick set has bound ticks, the finer of it and a
/// thousandth of the visible span, rounded up to a power of ten. On a logarithmic axis a power of ten resolves to its
/// own value, any other explicit tick to the last digit it needs, at most the third, and a bound tick to its third
/// digit, or as on a linear axis when the viewport holds no power of ten.
qreal tickLabelStep(const TickSet& tickSet, qsizetype index);

/// \brief Returns the step for the label of the tick at \a index in \a tickSet when it has a unit prefix of its own.
///
/// \c tickLabelStep(), or, for an explicit tick on a linear axis, the step of the last digit its value needs, at most the
/// third, when that is finer. An explicit tick far smaller than the visible span is thus not rounded to zero.
qreal ownPrefixTickLabelStep(const TickSet& tickSet, qsizetype index);

} // namespace QAccelPlot::Internal
