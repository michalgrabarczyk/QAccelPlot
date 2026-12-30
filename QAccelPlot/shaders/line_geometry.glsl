//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Shared ribbon geometry for line vertex shaders.
// Requires: a `ubuf` uniform block with matrix, domainMin, domainMax,
// viewportSize, lineWidth, logScaleX, logScaleY, pointCount,
// antialiasingEnabled, antialiasingFeather, stepMode, ringStart and glowParams members,
// followed by includes of data_texture.glsl and math_utils.glsl.
//
// Samples are read as LINE_SAMPLE_STRIDE floats each, X first. LINE_Y_BITS(base)
// returns the bits of the drawn Y for the sample starting at float `base`. Define
// both before including this file to read other layouts.

#ifndef LINE_SAMPLE_STRIDE
#define LINE_SAMPLE_STRIDE 2
#endif
#ifndef LINE_Y_BITS
#define LINE_Y_BITS(base) fetchFloatBits((base) + 1)
#endif

#include "data_mapping.glsl"
#include "glow.glsl"

struct LineVertexResult {
    vec4 position;       // clip-space position
    vec2 dataPosition;   // untransformed data-space position of the ribbon center
    float validWeight;   // 1.0 for valid samples, kInvalidVertexWeight otherwise
    float extentScale;   // share of lineRibbonHalfExtent() the vertex reaches; below 1 inside a tight bend
    float arcShift;      // pixels the vertex moved forward along the path, see clipLineEnd()
    int neighborIndex;   // sample at the other end of the segment the vertex moved along
    float neighborShare; // share of that segment the vertex moved
};

// Returns true when fragment antialiasing applies to the ribbon.
bool lineAntialiased() {
    return ubuf.antialiasingEnabled > 0.5 && ubuf.antialiasingFeather > 0.0;
}

// Half-width of the rasterized ribbon in pixels. With antialiasing, the ribbon
// is at least 1 px wide and grows by half the feather on each side, so the
// coverage ramp centred on the line edge is never clipped by the geometry. A glow
// widens it by its radius.
float lineRibbonHalfExtent() {
    float glow = glowActive(ubuf.glowParams.xy) ? ubuf.glowParams.x : 0.0;
    if (!lineAntialiased()) {
        return ubuf.lineWidth * 0.5 + glow;
    }
    return max(ubuf.lineWidth, 1.0) * 0.5 + ubuf.antialiasingFeather * 0.5 + glow;
}

// Returns the first float of sample `index`, clamped to the data range.
int sampleBase(int index) {
    int count = int(ubuf.pointCount);
    return ringRecord(clamp(index, 0, count - 1), int(ubuf.ringStart), count) * LINE_SAMPLE_STRIDE;
}

// Fetches sample `index` (clamped to the data range) and returns whether it is
// valid: both coordinates finite and strictly positive on log-scale dimensions.
// Log-scale dimensions are never origin-shifted, so the sign test is exact.
bool fetchSample(int index, out vec2 position) {
    int base = sampleBase(index);
    uint xBits = fetchFloatBits(base);
    uint yBits = LINE_Y_BITS(base);
    position = vec2(uintBitsToFloat(xBits), uintBitsToFloat(yBits));
    if (!isFiniteBits(xBits) || !isFiniteBits(yBits)) {
        return false;
    }
    return (ubuf.logScaleX < 0.5 || position.x > 0.0) && (ubuf.logScaleY < 0.5 || position.y > 0.0);
}

// Step modes, matching QAccelPlot::StepMode.
const int kStepNone = 0;
const int kStepBefore = 1;
const int kStepAfter = 2;
const int kStepCenter = 3;

int lineStepMode() {
    return int(ubuf.stepMode + 0.5);
}

// Path points per sample: the sample and the step corners after it.
int lineStepCornerCount() {
    int mode = lineStepMode();
    if (mode == kStepCenter) {
        return 3;
    }
    return mode == kStepNone ? 1 : 2;
}

// Fetches the X of sample `index` and returns whether it can place a step
// corner: finite, and positive on a log-scale X axis.
bool fetchStepX(int index, out float x) {
    uint bits = fetchFloatBits(sampleBase(index));
    x = uintBitsToFloat(bits);
    return isFiniteBits(bits) && (ubuf.logScaleX < 0.5 || x > 0.0);
}

// Fetches path point `corner` of sample `index`. Corner 0 is the sample; the
// others are the corners of the step to the next sample. A corner holds the Y
// of the sample whose flat step it ends or starts, and is valid when that
// sample is valid and the X values placing the corner are usable. The last
// sample has no step after it, so its corners repeat it. Matches
// QAccelPlot::Internal::linePathPoint().
bool fetchPathPoint(int index, int corner, out vec2 position) {
    if (corner == 0 || index < 0 || index >= int(ubuf.pointCount) - 1) {
        return fetchSample(index, position);
    }
    int mode = lineStepMode();
    bool ownerIsNext = mode == kStepBefore || corner == 2;
    vec2 owner;
    bool valid = fetchSample(ownerIsNext ? index + 1 : index, owner);
    float fromX;
    float toX;
    bool fromUsable = fetchStepX(index, fromX);
    bool toUsable = fetchStepX(index + 1, toX);
    float x;
    if (mode == kStepAfter) {
        x = toX;
        valid = valid && toUsable;
    } else if (mode == kStepBefore) {
        x = fromX;
        valid = valid && fromUsable;
    } else {
        // Halfway on screen: the geometric mean on a log axis, which is never origin-shifted.
        x = ubuf.logScaleX > 0.5 ? sqrt(fromX) * sqrt(toX) : 0.5 * (fromX + toX);
        valid = valid && fromUsable && toUsable;
    }
    position = vec2(x, owner.y);
    return valid;
}

// Pixels past each edge of the viewport where segments end. Much farther out, floats and the rasterizer no
// longer resolve the line width. Segments inside this margin are drawn unchanged.
const float kLineMargin = 65536.0;

// Returns the position nearest to `p` inside the viewport and its line margin, in item pixels.
vec2 clampToLineArea(vec2 p) {
    return clamp(p, vec2(-kLineMargin), ubuf.viewportSize + kLineMargin);
}

// Places both ribbon vertices of an invalid sample on the centre of an adjacent
// valid sample, or outside the view volume inside an invalid run. This keeps
// triangles within a gap degenerate and avoids NaN clip positions.
LineVertexResult invalidLineVertex(vec2 position, bool previousValid, vec2 previous, bool nextValid, vec2 next) {
    LineVertexResult result;
    result.dataPosition = position;
    result.validWeight = kInvalidVertexWeight;
    result.extentScale = 1.0;
    result.arcShift = 0.0;
    result.neighborIndex = 0;
    result.neighborShare = 0.0;
    if (previousValid) {
        result.position = ubuf.matrix * vec4(clampToLineArea(dataToLocal(previous)), 0.0, 1.0);
    } else if (nextValid) {
        result.position = ubuf.matrix * vec4(clampToLineArea(dataToLocal(next)), 0.0, 1.0);
    } else {
        result.position = kCulledClipPosition;
    }
    return result;
}

// Returns the path point before point `corner` of sample `index`, as a sample and a corner.
void previousPathPoint(int index, int corner, out int previousIndex, out int previousCorner) {
    previousIndex = corner > 0 ? index : index - 1;
    previousCorner = corner > 0 ? corner - 1 : lineStepCornerCount() - 1;
}

// Returns the path point after point `corner` of sample `index`, as a sample and a corner.
void nextPathPoint(int index, int corner, out int nextIndex, out int nextCorner) {
    int cornerCount = lineStepCornerCount();
    nextIndex = corner < cornerCount - 1 ? index : index + 1;
    nextCorner = corner < cornerCount - 1 ? corner + 1 : 0;
}

// Fetches path point `corner` of sample `index` in item pixels, or returns `fallback` when it is invalid.
vec2 fetchLocalPathPoint(int index, int corner, vec2 fallback) {
    vec2 point;
    return fetchPathPoint(index, corner, point) ? dataToLocal(point) : fallback;
}

// Returns the unit direction from `from` to `to`, or zero when they coincide.
vec2 lineDirection(vec2 from, vec2 to) {
    vec2 direction = to - from;
    float len = length(direction);
    return len > 0.0001 ? direction / len : vec2(0.0);
}

// Returns the unit miter normal at the join of the segment arriving along `dir1` and the one
// leaving along `dir2`; a zero direction marks a line end.
vec2 lineJoinNormal(vec2 dir1, vec2 dir2) {
    if (dot(dir1, dir1) == 0.0) dir1 = dir2;
    if (dot(dir2, dir2) == 0.0) dir2 = dir1;
    vec2 tangent = dir1 + dir2;
    // Safe fallback to prevent NaN
    tangent = length(tangent) > 0.0001 ? normalize(tangent) : vec2(1.0, 0.0);
    return vec2(-tangent.y, tangent.x);
}

// Returns how far the ribbon can reach from `p` along `direction` before it crosses the miter line
// of the neighbor join at `q` with normal `qNormal`. Inside a bend, the miter lines of consecutive
// joins meet near the centre of the bend; ribbon quads that reach past it fold over each other.
float lineBisectorReach(vec2 p, vec2 direction, vec2 q, vec2 qNormal) {
    float denominator = direction.x * qNormal.y - direction.y * qNormal.x;
    if (abs(denominator) < 0.0001) {
        return 1.0e30;
    }
    vec2 toQ = q - p;
    float reach = (toQ.x * qNormal.y - toQ.y * qNormal.x) / denominator;
    return reach > 0.0 ? reach : 1.0e30;
}

// Returns the miter normal of the join at `q`, path point `qCorner` of sample `qIndex`, next to
// `p`; `pFollows` is true when `p` comes after `q` on the path.
vec2 neighborJoinNormal(int qIndex, int qCorner, vec2 q, vec2 p, bool pFollows) {
    int otherIndex;
    int otherCorner;
    if (pFollows) {
        previousPathPoint(qIndex, qCorner, otherIndex, otherCorner);
    } else {
        nextPathPoint(qIndex, qCorner, otherIndex, otherCorner);
    }
    vec2 other = fetchLocalPathPoint(otherIndex, otherCorner, q);
    return pFollows ? lineJoinNormal(lineDirection(other, q), lineDirection(q, p))
                    : lineJoinNormal(lineDirection(p, q), lineDirection(q, other));
}

// Smallest cosine of half the turn at a mitered join, which limits the miter length to its inverse.
const float kMiterLimitCos = 0.15;

// Returns whether each path point has a vertex pair that ends the segment before it and another that
// starts the segment after it (see LineStroke::verticesPerPathPoint()). Step paths only turn by right
// angles, so their segments share one mitered pair.
bool lineSplitsJoins() {
    return lineStepMode() == kStepNone;
}

// Returns the unit offset of the positive-side ribbon vertex at the join of the segment arriving along
// `dir1` and the one leaving along `dir2`, and its miter length. A join sharper than the miter limit can
// collapse a mitered ribbon, so with split joins it ends the arriving segment and starts the leaving one
// square, `outgoing` selecting which, and the join triangles between them fill a bevel.
vec2 lineJoinOffset(vec2 dir1, vec2 dir2, bool outgoing, out float miterLength) {
    // A zero direction marks a line end.
    if (dot(dir1, dir1) == 0.0) dir1 = dir2;
    if (dot(dir2, dir2) == 0.0) dir2 = dir1;
    // Cosine of half the turn: 1 on a straight line or at a line end, 0 where the line reverses.
    float miterCos = 0.5 * length(dir1 + dir2);
    if (miterCos > kMiterLimitCos) {
        miterLength = 1.0 / miterCos;
        return lineJoinNormal(dir1, dir2);
    }
    miterLength = 1.0;
    if (!lineSplitsJoins() || dot(dir1, dir1) == 0.0) {
        return lineJoinNormal(dir1, dir2);
    }
    vec2 segment = outgoing ? dir2 : dir1;
    return vec2(-segment.y, segment.x);
}

// Returns `p`, an end of the segment to `q`, moved along the segment to the side of the line area it is
// farthest beyond, or `p` when the segment does not reach that side. `nearest` is clampToLineArea(p).
// Both segments that meet at `p` stop at the same side, so the join between them stays outside the viewport.
vec2 clipToLineArea(vec2 p, vec2 nearest, vec2 q) {
    vec2 beyond = abs(p - nearest);
    bool alongX = beyond.x >= beyond.y;
    float toSide = alongX ? nearest.x - p.x : nearest.y - p.y;
    float toEnd = alongX ? q.x - p.x : q.y - p.y;
    if (toSide * toEnd <= 0.0 || abs(toSide) >= abs(toEnd)) {
        return p;
    }
    vec2 clipped = p + (q - p) * (toSide / toEnd);
    return alongX ? vec2(nearest.x, clipped.y) : vec2(clipped.x, nearest.y);
}

// A line end moved toward the viewport along one of the two segments that meet there.
struct ClippedLineEnd {
    vec2 position;  // item pixels
    bool alongNext; // moved along the segment after the path point instead of the one before it
    float arcShift; // pixels moved forward along the path; 0 when the end stays in place
    float share;    // share of the segment moved along
};

// Moves the path point `p` between `previous` and `next` to where its segment stops, when it lies outside the
// line area. `arriving` and `leaving` are the directions of its two segments, and `outgoing` selects one of
// them when they have their own vertices.
ClippedLineEnd clipLineEnd(vec2 p, vec2 previous, vec2 next, vec2 arriving, vec2 leaving, bool outgoing) {
    ClippedLineEnd end = ClippedLineEnd(p, outgoing, 0.0, 0.0);
    vec2 nearest = clampToLineArea(p);
    if (nearest == p) {
        return end;
    }
    if (lineSplitsJoins()) {
        end.position = clipToLineArea(p, nearest, outgoing ? next : previous);
    } else {
        // Step segments run along the axes, so clamping keeps the part of a segment inside the area in place.
        // The end counts as moved along the segment that enters it; only a path that doubles back has two.
        end.position = nearest;
        end.alongNext = dot(nearest - p, leaving) > 0.0;
    }
    end.arcShift = dot(end.position - p, end.alongNext ? leaving : arriving);
    if (end.arcShift != 0.0) {
        end.share = min(abs(end.arcShift) / distance(p, end.alongNext ? next : previous), 1.0);
    }
    return end;
}

// Computes the ribbon vertex on `side` (+1 or -1) of path point `corner` of sample `index`; `outgoing`
// selects the vertex pair that starts the segment after the point, see lineJoinOffset(). A valid point
// next to an invalid neighbor is treated as a line endpoint.
LineVertexResult computeLineVertex(int index, int corner, bool outgoing, float side) {
    // The corners of the last sample collapse onto it, so they add no triangles.
    if (index >= int(ubuf.pointCount) - 1) {
        corner = 0;
    }
    int previousIndex;
    int previousCorner;
    int nextIndex;
    int nextCorner;
    previousPathPoint(index, corner, previousIndex, previousCorner);
    nextPathPoint(index, corner, nextIndex, nextCorner);

    vec2 p = vec2(0.0);
    vec2 pr;
    vec2 nx;
    // Vertices past the last sample, reserved for appended data, collapse onto the last sample.
    bool pValid = index < int(ubuf.pointCount) && fetchPathPoint(index, corner, p);
    bool prValid = fetchPathPoint(previousIndex, previousCorner, pr);
    bool nxValid = fetchPathPoint(nextIndex, nextCorner, nx);

    if (!pValid) {
        return invalidLineVertex(p, prValid, pr, nxValid, nx);
    }
    if (!prValid) pr = p;
    if (!nxValid) nx = p;

    vec2 p_local = dataToLocal(p);
    vec2 prev_local = dataToLocal(pr);
    vec2 next_local = dataToLocal(nx);

    vec2 arriving = lineDirection(prev_local, p_local);
    vec2 leaving = lineDirection(p_local, next_local);
    ClippedLineEnd end = clipLineEnd(p_local, prev_local, next_local, arriving, leaving, outgoing);
    bool moved = end.position != p_local;
    if (moved && lineSplitsJoins()) {
        // Away from the join, the segment ends square.
        arriving = end.alongNext ? leaving : arriving;
        leaving = arriving;
    }
    float miterLength;
    vec2 offset = lineJoinOffset(arriving, leaving, outgoing, miterLength);
    // Offset in item-local pixel space, then use Qt's matrix to project. A glow widens the ribbon by
    // its radius; long miters at sharp turns would stretch that part into spikes, so it is not mitered.
    float glow = glowActive(ubuf.glowParams.xy) ? ubuf.glowParams.x : 0.0;
    float coreReach = (lineRibbonHalfExtent() - glow) * miterLength;
    float reach = coreReach + glow;
    vec2 direction = offset * side;
    if (glow > 0.0 && !moved) {
        // Inside a bend tighter than the glow, the halo stops where the neighbor quads begin, so
        // halos don't stack; the line itself keeps its width.
        if (prValid) {
            vec2 previousNormal = neighborJoinNormal(previousIndex, previousCorner, prev_local, p_local, true);
            reach = min(reach, max(coreReach, lineBisectorReach(p_local, direction, prev_local, previousNormal)));
        }
        if (nxValid) {
            vec2 nextNormal = neighborJoinNormal(nextIndex, nextCorner, next_local, p_local, false);
            reach = min(reach, max(coreReach, lineBisectorReach(p_local, direction, next_local, nextNormal)));
        }
    }

    LineVertexResult result;
    result.position = ubuf.matrix * vec4(end.position + direction * reach, 0.0, 1.0);
    result.dataPosition = moved ? localToData(end.position) : p;
    result.validWeight = 1.0;
    result.extentScale = reach / (coreReach + glow);
    result.arcShift = end.arcShift;
    result.neighborIndex = end.alongNext ? nextIndex : previousIndex;
    result.neighborShare = end.share;
    return result;
}
