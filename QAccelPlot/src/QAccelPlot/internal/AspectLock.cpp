//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/AspectLock.hpp"
#include "QAccelPlot/MathUtils.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot::Internal {

namespace {

// Relative slack below which a range is not widened, so that rounding never changes a range that already fits.
constexpr auto kWidenTolerance = 1e-12;
// Rounding that a gesture leaves in a range, relative to its larger bound.
constexpr auto kGestureRounding = 1e-14;

/// \brief Returns \a range resized to cover \a length data units around \a pivot, keeping its direction.
Range resized(const Range& range, const qreal length, const qreal pivot)
{
    const auto pivotValue = range.min + (range.max - range.min) * pivot;
    const auto directedLength = range.max < range.min ? -length : length;
    return Range{pivotValue - directedLength * pivot, pivotValue + directedLength * (1.0 - pivot)};
}

/// \brief Returns \a range widened to cover \a length data units around \a pivot, keeping its direction, or \a range when it already covers as many.
Range widened(const Range& range, const qreal length, const qreal pivot)
{
    if (length <= dataLengthOf(range) * (1.0 + kWidenTolerance)) {
        return range;
    }
    return resized(range, length, pivot);
}

/// \brief Returns whether contain can work with \a locked: a finite range on a nonempty pixel length, and a positive finite ratio.
bool isUsable(const LockedRange& locked)
{
    return std::isfinite(locked.range.min) && std::isfinite(locked.range.max) && std::isfinite(locked.length) && locked.length > 0.0
        && std::isfinite(locked.ratio) && locked.ratio > 0.0;
}

/// \brief Returns whether \a first and \a second differ by no more than the rounding of a gesture.
bool isSameUpToRounding(const Range& first, const Range& second)
{
    const auto tolerance = kGestureRounding * std::max(std::abs(first.min), std::abs(first.max));
    return std::abs(first.min - second.min) <= tolerance && std::abs(first.max - second.max) <= tolerance;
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

ViewportRequest movedRequest(const ViewportRequest& request, const Range& before, const Range& after, const qreal unwidenedPivot)
{
    if (isSameUpToRounding(before, after)) {
        return request;
    }
    const auto span = before.max - before.min;
    if (!std::isfinite(span) || nearlyEqual(before.min, before.max)) {
        return {request.axis, after, unwidenedPivot};
    }
    constexpr auto kNoMinSpan = std::numeric_limits<double>::quiet_NaN();
    constexpr auto kLogScale = false;
    const auto shown = EffectiveLimits{std::min(before.min, before.max), std::max(before.min, before.max), kNoMinSpan, kLogScale}.shiftedInside(request.range);
    if (isSameUpToRounding(before, shown)) {
        return {request.axis, after, unwidenedPivot};
    }
    const auto minPosition = (shown.min - before.min) / span;
    const auto maxPosition = (shown.max - before.min) / span;
    const auto newSpan = after.max - after.min;
    // The widening leaves minPosition below the request and 1 - maxPosition above it.
    const auto widening = minPosition + (1.0 - maxPosition);
    return {request.axis, {after.min + minPosition * newSpan, after.max - (1.0 - maxPosition) * newSpan}, minPosition / widening};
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
    auto anchorDataLength = dataLengthOf(anchor.range);
    auto largestAnchorDataLength = anchor.limits.dataLength();
    for (const auto& member : std::as_const(members)) {
        anchorDataLength = std::max(anchorDataLength, anchorLengthFor(member, dataLengthOf(member.range)));
        largestAnchorDataLength = std::min(largestAnchorDataLength, anchorLengthFor(member, member.limits.dataLength()));
    }
    // The limits win over widening: past the largest length that fits every axis' limits, all ranges shrink to it.
    const auto shrink = anchorDataLength > largestAnchorDataLength;
    anchorDataLength = std::min(anchorDataLength, largestAnchorDataLength);
    const auto fitted = [shrink](const LockedRange& locked, const qreal length) {
        return shrink ? resized(locked.range, length, locked.pivot) : widened(locked.range, length, locked.pivot);
    };
    for (auto& member : members) {
        member.range = member.limits.shiftedInside(fitted(member, member.length * anchorDataLength / (member.ratio * anchor.length)));
    }
    return anchor.limits.shiftedInside(fitted(anchor, anchorDataLength));
}

} // namespace QAccelPlot::Internal
