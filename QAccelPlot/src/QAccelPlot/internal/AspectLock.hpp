//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/internal/EffectiveLimits.hpp"

#include <QList>
#include <QPointer>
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

    /// \brief Returns the members followed by the anchor.
    [[nodiscard]] QList<Axis*> axes() const;
};

/// \brief Returns the locked groups formed by the active links among the axes \a attached to one plot.
[[nodiscard]] QList<AspectLockGroup> aspectLockGroups(const QList<Axis*>& attached);

/// \brief Returns the locked group among the axes \a attached to one plot that \a axis anchors or belongs to.
///
/// An axis outside every locked group gets a group of its own, with \a axis as the anchor and no members.
[[nodiscard]] AspectLockGroup aspectLockGroupOf(const QList<Axis*>& attached, Axis* axis);

/// \brief A viewport range to set on an axis.
struct ViewportRequest {
    QPointer<Axis> axis; ///< \brief The axis to update; null once it is destroyed.
    Range range;         ///< \brief The requested viewport range; may be reversed.
    /// \brief The pivot: position along \c range, 0 at \c min and 1 at \c max, of the value that stays put when the range is widened; the center by
    /// default.
    qreal pivot{kCenterPivot};
};

/// \brief What a call that sets viewport ranges does to the requests the locked axes remember.
///
/// Except during a gesture, the view of a locked group is computed from the requests, so it does not depend on the
/// plot area's earlier shapes.
enum class ViewportChange {
    Request, ///< Replaces the requests of the axes given; the other axes keep theirs.
    Gesture, ///< Moves or zooms the visible ranges, and every request with them.
    Refresh, ///< Computes the view again from the requests, which every axis keeps.
};

/// \brief Returns \a request moved and scaled as its axis' viewport range changes from \a before to \a after.
///
/// Its pivot is chosen so that widening the result to the span of \a after gives \a after, or is \a unwidenedPivot
/// when \a before was not widened. A part of \a request that \a before does not show, because the limits didn't allow
/// it, is dropped. Returns \a request when \a after differs from \a before by no more than rounding.
[[nodiscard]] ViewportRequest movedRequest(const ViewportRequest& request, const Range& before, const Range& after, qreal unwidenedPivot);

/// \brief A viewport range of a locked axis with the pixel length it is drawn on.
struct LockedRange {
    Range range;            ///< \brief Viewport range; may be reversed.
    qreal length;           ///< \brief Pixel length of the axis in the plot area.
    qreal ratio{1.0};       ///< \brief Pixels per data unit on this axis divided by those on the anchor; unused for the anchor.
    EffectiveLimits limits; ///< \brief Limits the range must stay inside; unlimited by default.
    /// \brief The pivot: position along \c range, 0 at \c min and 1 at \c max, of the value that stays put when it is resized; the center by default.
    qreal pivot{kCenterPivot};
};

/// \brief Applies the contain policy to a locked group.
///
/// Widens the shorter of each member's and the \a anchor's ranges around its \c pivot until every member in
/// \a members has its \c ratio to the anchor. The limits win: when the widened ranges don't fit inside every
/// range's \c limits, all of them shrink around their \c pivot to the largest ranges with the ratios that fit, so
/// the first range to span its limits stops the group. Each range is then shifted inside its limits, keeping its
/// span. Without limits, no range shrinks. Updates \a members in place and returns the anchor's range. Keeps the
/// direction of reversed ranges. When a range or pixel length is not usable, only shifts each range inside its limits.
[[nodiscard]] Range containLockedRanges(const LockedRange& anchor, QList<LockedRange>& members);

} // namespace Internal
} // namespace QAccelPlot
