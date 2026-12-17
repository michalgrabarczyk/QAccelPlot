//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QString>
#include <QStringList>

#include <cstdint>

namespace QAccelPlotExample {

/// \brief Display settings read from the command line before the window exists.
struct DisplayOptions {
    /// \brief Whether the window presents in step with the display's refresh.
    bool vsync{true};
    /// \brief Why the arguments were rejected; empty when they were accepted.
    QString error;
};

/// \brief Reads the display settings from the application's \a arguments.
DisplayOptions parseDisplayOptions(const QStringList& arguments);

/// \brief Returns the time between two refreshes of a display that refreshes \a refreshRateHz
/// times per second, in nanoseconds. A rate of 0 or less counts as 60 Hz.
std::int64_t refreshPeriodNanoseconds(double refreshRateHz);

} // namespace QAccelPlotExample
