//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "DisplayOptions.hpp"

#include <cmath>

namespace QAccelPlotExample {

DisplayOptions parseDisplayOptions(const QStringList& arguments)
{
    const auto prefix = QStringLiteral("--vsync=");
    auto options = DisplayOptions{};
    for (const auto& argument : arguments) {
        if (!argument.startsWith(prefix)) {
            continue;
        }
        const auto value = argument.mid(prefix.size());
        if (value == QLatin1String("on") || value == QLatin1String("off")) {
            options.vsync = value == QLatin1String("on");
        } else {
            options.error = QStringLiteral("Invalid argument %1: expected --vsync=on or --vsync=off.").arg(argument);
        }
    }
    // A screenshot measures nothing, so it keeps vsync. Without vsync, Qt 6.8 on macOS drives
    // frames with a one-shot timer, and Metal can defer that update request and leave the
    // window waiting for it forever.
    if (arguments.contains(QStringLiteral("--screenshot"))) {
        options.vsync = true;
    }
    return options;
}

std::int64_t refreshPeriodNanoseconds(const double refreshRateHz)
{
    // Some platforms report 0 when they cannot tell the rate; Qt itself assumes 60 Hz then.
    const auto rateHz = refreshRateHz > 0.0 ? refreshRateHz : 60.0;
    return std::llround(1e9 / rateHz);
}

} // namespace QAccelPlotExample
