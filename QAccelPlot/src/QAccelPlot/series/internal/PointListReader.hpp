//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QJSValue>

#include <optional>
#include <vector>

namespace QAccelPlot::Internal {

/// \brief Returns the QML list \a points as interleaved XY doubles, or \c std::nullopt when it is not a list.
///
/// A data point is <tt>[x, y]</tt>, a \c QPointF, or anything else with an \c x and a \c y. A null data
/// point or coordinate is NaN; so is an unreadable one, and the first of those logs a warning that starts
/// with \a seriesName. An argument that is not a list logs a warning too.
std::optional<std::vector<double>> readPointList(const char* seriesName, const QJSValue& points);

/// \brief Returns the QML lists \a xs and \a ys as interleaved XY doubles, like \c readPointList().
///
/// If their lengths differ, the shorter one is used.
std::optional<std::vector<double>> readCoordinateLists(const char* seriesName, const QJSValue& xs, const QJSValue& ys);

} // namespace QAccelPlot::Internal
