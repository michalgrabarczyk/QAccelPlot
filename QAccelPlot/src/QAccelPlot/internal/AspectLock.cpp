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

qreal spanOf(const Range& range)
{
    return std::abs(range.max - range.min);
}

/// \brief Returns \a range widened to \a span around its center, keeping its direction, or \a range when it is already as long.
Range widened(const Range& range, const qreal span)
{
    if (span <= spanOf(range) * (1.0 + kWidenTolerance)) {
        return range;
    }
    const auto center = (range.min + range.max) / 2.0;
    const auto half = range.max < range.min ? -span / 2.0 : span / 2.0;
    return Range{center - half, center + half};
}

bool isUsable(const LockedSpan& span)
{
    return std::isfinite(span.range.min) && std::isfinite(span.range.max) && std::isfinite(span.length) && span.length > 0.0 && std::isfinite(span.ratio)
        && span.ratio > 0.0;
}

bool isLockedTo(const Axis* axis, const Axis* target)
{
    return axis->aspectAxis() == target;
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
    if (target->aspectAxis() || isTarget) {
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

const AspectLockGroup* findAspectLockGroup(const QList<AspectLockGroup>& groups, const Axis* axis)
{
    const auto found = std::find_if(groups.cbegin(), groups.cend(), [axis](const AspectLockGroup& group) {
        return group.anchor == axis || std::find(group.members.cbegin(), group.members.cend(), axis) != group.members.cend();
    });
    return found != groups.cend() ? &*found : nullptr;
}

Range containLockedSpans(const LockedSpan& anchor, QList<LockedSpan>& members)
{
    if (!isUsable(anchor) || !std::all_of(members.cbegin(), members.cend(), isUsable)) {
        return anchor.range;
    }
    // A member drawn with ratio r needs anchor span = r * anchorLength * memberSpan / memberLength.
    auto anchorSpan = spanOf(anchor.range);
    for (const auto& member : std::as_const(members)) {
        anchorSpan = std::max(anchorSpan, member.ratio * anchor.length * spanOf(member.range) / member.length);
    }
    for (auto& member : members) {
        member.range = widened(member.range, member.length * anchorSpan / (member.ratio * anchor.length));
    }
    return widened(anchor.range, anchorSpan);
}

} // namespace QAccelPlot::Internal
