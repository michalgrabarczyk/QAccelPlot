//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/AspectLock.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"

#include <algorithm>
#include <cmath>

namespace QAccelPlot::Internal {

namespace {

// Relative slack below which a range is not widened, so that rounding never changes a range that already fits.
constexpr auto kWidenTolerance = 1e-12;

/// \brief Returns how many data units \a range covers: the magnitude of its span, whatever its direction.
qreal dataLength(const Range& range)
{
    return std::abs(range.max - range.min);
}

/// \brief Returns \a range resized to cover \a length data units around the value at \a fixedRatio along it, keeping its direction.
Range resized(const Range& range, const qreal length, const qreal fixedRatio)
{
    const auto fixed = range.min + (range.max - range.min) * fixedRatio;
    const auto directedLength = range.max < range.min ? -length : length;
    return Range{fixed - directedLength * fixedRatio, fixed + directedLength * (1.0 - fixedRatio)};
}

/// \brief Returns \a range widened to cover \a length data units around the value at \a fixedRatio along it, keeping its direction, or \a range when it already
/// covers as many.
Range widened(const Range& range, const qreal length, const qreal fixedRatio)
{
    if (length <= dataLength(range) * (1.0 + kWidenTolerance)) {
        return range;
    }
    return resized(range, length, fixedRatio);
}

/// \brief Returns whether contain can work with \a locked: a finite range on a nonempty pixel length, and a positive finite ratio.
bool isUsable(const LockedRange& locked)
{
    return std::isfinite(locked.range.min) && std::isfinite(locked.range.max) && std::isfinite(locked.length) && locked.length > 0.0
        && std::isfinite(locked.ratio) && locked.ratio > 0.0;
}

/// \brief Returns whether \a axis is locked to the perpendicular \a target, a link not rejected for its orientation.
bool isLockedTo(const Axis* axis, const Axis* target)
{
    return axis->aspectAxis() == target && axis->orientation() != target->orientation();
}

}

AspectLinkStatus aspectLinkStatus(const Axis* axis, const QList<Axis*>& attached)
{
    const auto* target = axis->aspectAxis();
    if (!target) {
        return AspectLinkStatus::Unlocked;
    }
    if (target->orientation() == axis->orientation()) {
        return AspectLinkStatus::SameOrientation;
    }
    if (!attached.contains(target)) {
        return qobject_cast<const PlotView*>(target->parentItem()) ? AspectLinkStatus::OtherPlot : AspectLinkStatus::Pending;
    }
    const auto isTarget = std::any_of(attached.cbegin(), attached.cend(), [axis](const Axis* other) { return isLockedTo(other, axis); });
    const auto* targetAnchor = target->aspectAxis();
    if ((targetAnchor && isLockedTo(target, targetAnchor)) || isTarget) {
        return AspectLinkStatus::Chain;
    }
    if (axis->logScale() || target->logScale()) {
        return AspectLinkStatus::LogScale;
    }
    return AspectLinkStatus::Active;
}

const char* aspectLinkWarning(const AspectLinkStatus status)
{
    switch (status) {
    case AspectLinkStatus::Chain:
        return "Axis.aspectAxis ignored: chains and cycles of aspect locks are not supported";
    case AspectLinkStatus::SameOrientation:
        return "Axis.aspectAxis ignored: the locked axes must be perpendicular";
    case AspectLinkStatus::OtherPlot:
        return "Axis.aspectAxis ignored: the locked axes must belong to the same PlotView";
    case AspectLinkStatus::LogScale:
        return "Axis.aspectAxis suspended: aspect locks do not apply while either axis uses a log scale";
    case AspectLinkStatus::Unlocked:
    case AspectLinkStatus::Active:
    case AspectLinkStatus::Pending:
        break;
    }
    return nullptr;
}

QList<Axis*> AspectLockGroup::axes() const
{
    return members + QList<Axis*>{anchor};
}

QList<AspectLockGroup> aspectLockGroups(const QList<Axis*>& attached)
{
    auto groups = QList<AspectLockGroup>{};
    for (auto* axis : attached) {
        if (aspectLinkStatus(axis, attached) != AspectLinkStatus::Active) {
            continue;
        }
        auto* anchor = axis->aspectAxis();
        auto group = std::find_if(groups.begin(), groups.end(), [anchor](const AspectLockGroup& g) { return g.anchor == anchor; });
        if (group == groups.end()) {
            groups.append(AspectLockGroup{anchor, {axis}});
        } else {
            group->members.append(axis);
        }
    }
    return groups;
}

AspectLockGroup aspectLockGroupOf(const QList<Axis*>& attached, Axis* axis)
{
    const auto groups = aspectLockGroups(attached);
    const auto found = std::find_if(groups.cbegin(), groups.cend(), [axis](const AspectLockGroup& group) { return group.axes().contains(axis); });
    return found != groups.cend() ? *found : AspectLockGroup{axis, {}};
}

Range containLockedRanges(const LockedRange& anchor, QList<LockedRange>& members)
{
    if (!isUsable(anchor) || !std::all_of(members.cbegin(), members.cend(), isUsable)) {
        for (auto& member : members) {
            member.range = member.limits.shiftedInside(member.range);
        }
        return anchor.limits.shiftedInside(anchor.range);
    }
    // A member drawn with ratio r needs the anchor to cover r * anchorLength * memberDataLength / memberLength data units.
    const auto anchorLengthFor
        = [&anchor](const LockedRange& member, const qreal memberDataLength) { return member.ratio * anchor.length * memberDataLength / member.length; };
    auto anchorDataLength = dataLength(anchor.range);
    auto largestAnchorDataLength = anchor.limits.dataLength();
    for (const auto& member : std::as_const(members)) {
        anchorDataLength = std::max(anchorDataLength, anchorLengthFor(member, dataLength(member.range)));
        largestAnchorDataLength = std::min(largestAnchorDataLength, anchorLengthFor(member, member.limits.dataLength()));
    }
    // The limits win over widening: past the largest length that fits every axis' limits, all ranges shrink to it.
    const auto shrink = anchorDataLength > largestAnchorDataLength;
    anchorDataLength = std::min(anchorDataLength, largestAnchorDataLength);
    const auto fitted = [shrink](const LockedRange& locked, const qreal length) {
        return shrink ? resized(locked.range, length, locked.fixedRatio) : widened(locked.range, length, locked.fixedRatio);
    };
    for (auto& member : members) {
        member.range = member.limits.shiftedInside(fitted(member, member.length * anchorDataLength / (member.ratio * anchor.length)));
    }
    return anchor.limits.shiftedInside(fitted(anchor, anchorDataLength));
}

} // namespace QAccelPlot::Internal
