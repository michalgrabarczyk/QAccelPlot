//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"

#include <QList>
#include <QtGlobal>

namespace QAccelPlot {

class Axis;

namespace Internal {

/// \brief Whether the link from an axis to its \c aspectAxis is in effect, and why not.
enum class AspectLinkStatus {
    Unlocked,        ///< The axis has no \c aspectAxis.
    Active,          ///< The link is in effect.
    Pending,         ///< The \c aspectAxis is not attached to a plot yet.
    LogScale,        ///< Either axis uses a log scale; the link is suspended until both are linear.
    Chain,           ///< The \c aspectAxis is locked itself, or another axis is locked to this one.
    SameOrientation, ///< Both axes have the same orientation.
    OtherPlot,       ///< The \c aspectAxis belongs to another \c PlotView.
};

/// \brief Returns the status of the link from \a axis to its \c aspectAxis among the axes \a attached to one plot.
[[nodiscard]] AspectLinkStatus aspectLinkStatus(const Axis* axis, const QList<Axis*>& attached);

/// \brief Returns the warning that explains a rejected \a status, or \c nullptr when \a status warns about nothing.
[[nodiscard]] const char* aspectLinkWarning(AspectLinkStatus status);

/// \brief An anchor axis and the perpendicular axes locked to it.
struct AspectLockGroup {
    Axis* anchor{nullptr}; ///< \brief The axis the members are locked to.
    QList<Axis*> members;  ///< \brief The axes whose \c aspectAxis is \c anchor.
};

/// \brief Returns the locked groups formed by the active links among the axes \a attached to one plot.
[[nodiscard]] QList<AspectLockGroup> aspectLockGroups(const QList<Axis*>& attached);

/// \brief Returns the group in \a groups that \a axis anchors or belongs to, or \c nullptr.
[[nodiscard]] const AspectLockGroup* findAspectLockGroup(const QList<AspectLockGroup>& groups, const Axis* axis);

/// \brief A viewport range to set on an axis.
struct ViewportRequest {
    Axis* axis{nullptr}; ///< \brief The axis to update.
    Range range;         ///< \brief The requested viewport range; may be reversed.
};

/// \brief A viewport range of a locked axis with the pixel length it is drawn on.
struct LockedSpan {
    Range range;      ///< \brief Viewport range; may be reversed.
    qreal length;     ///< \brief Pixel length of the axis in the plot area.
    qreal ratio{1.0}; ///< \brief Pixels per data unit on this axis divided by those on the anchor; unused for the anchor.
};

/// \brief Applies the contain policy to a locked group.
///
/// Widens the shorter of each member's and the \a anchor's ranges around its center until every member in
/// \a members has its \c ratio to the anchor, and never shrinks a range. Updates \a members in place and returns
/// the anchor's range. Keeps the direction of reversed ranges. Leaves every range alone when one is not finite.
[[nodiscard]] Range containLockedSpans(const LockedSpan& anchor, QList<LockedSpan>& members);

} // namespace Internal
} // namespace QAccelPlot
