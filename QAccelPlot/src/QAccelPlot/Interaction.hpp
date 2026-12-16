//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QFlags>
#include <QObject>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

namespace QAccelPlot {

/// \brief Namespace exposing the mouse interaction flags to QML as \c Interaction.
namespace InteractionNS {
Q_NAMESPACE
QML_NAMED_ELEMENT(Interaction)

/// \brief Mouse gesture that changes a range: an axis's viewport range or a color bar's value range.
///
/// Combine values with \c | and \c & ~, for example <tt>Interaction.All & ~Interaction.Rescale</tt>.
enum class Interaction {
    None = 0x0,                 ///< \brief No gesture.
    Pan = 0x1,                  ///< \brief Dragging moves the range.
    Zoom = 0x2,                 ///< \brief The mouse wheel zooms the range.
    Rescale = 0x4,              ///< \brief A double-click fits the range to the data.
    All = Pan | Zoom | Rescale, ///< \brief Every gesture: \c Pan, \c Zoom, and \c Rescale.
};
Q_DECLARE_FLAGS(Interactions, Interaction)
Q_FLAG_NS(Interactions)
Q_DECLARE_OPERATORS_FOR_FLAGS(Interactions)
} // namespace InteractionNS

using Interaction = InteractionNS::Interaction;
using Interactions = InteractionNS::Interactions;

} // namespace QAccelPlot
