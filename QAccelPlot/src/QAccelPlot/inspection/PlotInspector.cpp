//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/inspection/PlotInspector.hpp"

#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/inspection/internal/InspectionTypes.hpp"
#include "QAccelPlot/inspection/internal/OverlayChildren.hpp"
#include "QAccelPlot/internal/AxisPixel.hpp"
#include "QAccelPlot/internal/PointerTracker.hpp"

#include <QLocale>
#include <QScopedValueRollback>

#include <algorithm>
#include <cmath>
#include <limits>

namespace QAccelPlot {
namespace {

constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();

QList<PlotSeries*> liveSeries(const QList<QPointer<PlotSeries>>& pointers)
{
    auto result = QList<PlotSeries*>{};
    for (const auto& pointer : pointers) {
        if (pointer) {
            result.push_back(pointer);
        }
    }
    return result;
}

QList<QPointer<PlotSeries>> guardedSeries(const QList<PlotSeries*>& pointers)
{
    auto result = QList<QPointer<PlotSeries>>{};
    for (auto* pointer : pointers) {
        if (pointer) {
            result.push_back(pointer);
        }
    }
    return result;
}

// Equality that treats two NaN values as equal, so an unset coordinate does not count as a change.
bool sameValue(const qreal a, const qreal b)
{
    return a == b || (std::isnan(a) && std::isnan(b));
}

bool samePoint(const QPointF& a, const QPointF& b)
{
    return sameValue(a.x(), b.x()) && sameValue(a.y(), b.y());
}

QString format(const QPointer<Axis>& axis, const qreal value, const qreal length)
{
    return axis ? axis->formatValue(value, length) : QString{};
}

} // namespace

struct PlotInspector::Query {
    InspectionRow row;
    QPointer<Axis> xAxis;
    QPointer<Axis> yAxis;
    const Axis* boundXAxis{nullptr};
    const Axis* boundYAxis{nullptr};
    QSizeF size;
};

struct PlotInspector::State {
    bool active{false};
    QPointF crosshairPosition{kNaN, kNaN};
    qreal cursorX{kNaN};
    qreal cursorY{kNaN};
    QPointF cursorPixel{kNaN, kNaN};
    QString cursorXText;
    QString cursorYText;
    QList<InspectionRow> rows;
};

PlotInspector::PlotInspector(QObject* parent)
    : QObject(parent)
    , crosshairPosition_(kNaN, kNaN)
    , cursorX_(kNaN)
    , cursorY_(kNaN)
    , cursorPixel_(kNaN, kNaN)
    , pinnedX_(kNaN)
    , pinnedY_(kNaN)
    , model_(new InspectionRowModel(this))
    , children_(std::make_unique<Internal::OverlayChildren>(*this, QVariant::fromValue(this), "inspector"))
{
}

PlotInspector::~PlotInspector() = default;

QQmlListProperty<QObject> PlotInspector::data()
{
    return children_->list();
}

PlotView* PlotInspector::plot() const
{
    return plot_;
}

void PlotInspector::setPlot(PlotView* plot)
{
    if (plot_ == plot) {
        return;
    }
    plot_ = plot;
    children_->setOverlay(plot ? plot->overlay() : nullptr);
    reconnect();
    emit plotChanged();
}

bool PlotInspector::enabled() const
{
    return enabled_;
}

void PlotInspector::setEnabled(const bool enabled)
{
    if (enabled_ == enabled) {
        return;
    }
    enabled_ = enabled;
    reconnect();
    emit enabledChanged();
}

PlotInspector::Mode PlotInspector::mode() const
{
    return mode_;
}

void PlotInspector::setMode(const Mode mode)
{
    if (mode_ == mode) {
        return;
    }
    mode_ = mode;
    schedule();
    emit modeChanged();
}

qreal PlotInspector::radius() const
{
    return radius_;
}

void PlotInspector::setRadius(const qreal radius)
{
    if (!(radius >= 0) || radius_ == radius) {
        return;
    }
    radius_ = radius;
    schedule();
    emit radiusChanged();
}

bool PlotInspector::snapToDataPoint() const
{
    return snapToDataPoint_;
}

void PlotInspector::setSnapToDataPoint(const bool enabled)
{
    if (snapToDataPoint_ == enabled) {
        return;
    }
    snapToDataPoint_ = enabled;
    schedule();
    emit snapToDataPointChanged();
}

bool PlotInspector::interpolate() const
{
    return interpolate_;
}

void PlotInspector::setInterpolate(const bool enabled)
{
    if (interpolate_ == enabled) {
        return;
    }
    interpolate_ = enabled;
    schedule();
    emit interpolateChanged();
}

bool PlotInspector::summaries() const
{
    return summaries_;
}

void PlotInspector::setSummaries(const bool enabled)
{
    if (summaries_ == enabled) {
        return;
    }
    summaries_ = enabled;
    schedule();
    emit summariesChanged();
}

qreal PlotInspector::summaryRadius() const
{
    return summaryRadius_;
}

void PlotInspector::setSummaryRadius(const qreal radius)
{
    if (!std::isfinite(radius) || radius < 0 || summaryRadius_ == radius) {
        return;
    }
    summaryRadius_ = radius;
    schedule();
    emit summaryRadiusChanged();
}

QList<PlotSeries*> PlotInspector::includedSeries() const
{
    return liveSeries(included_);
}

void PlotInspector::setIncludedSeries(const QList<PlotSeries*>& series)
{
    auto guarded = guardedSeries(series);
    if (included_ == guarded) {
        return;
    }
    included_ = std::move(guarded);
    schedule();
    emit includedSeriesChanged();
}

QList<PlotSeries*> PlotInspector::excludedSeries() const
{
    return liveSeries(excluded_);
}

void PlotInspector::setExcludedSeries(const QList<PlotSeries*>& series)
{
    auto guarded = guardedSeries(series);
    if (excluded_ == guarded) {
        return;
    }
    excluded_ = std::move(guarded);
    schedule();
    emit excludedSeriesChanged();
}

bool PlotInspector::followPointer() const
{
    return followPointer_;
}

void PlotInspector::setFollowPointer(const bool follow)
{
    if (followPointer_ == follow) {
        return;
    }
    followPointer_ = follow;
    pinnedDataPoint_ = {};
    schedule();
    emit followPointerChanged();
}

qreal PlotInspector::cursorX() const
{
    return cursorX_;
}

void PlotInspector::setCursorX(const qreal x)
{
    if (!pinnedXInPixels_ && sameValue(pinnedX_, x)) {
        return;
    }
    pinnedX_ = x;
    pinnedXInPixels_ = false;
    pinnedDataPoint_ = {};
    if (!followPointer_) {
        cursorX_ = x;
        cursorPixel_.setX(pinnedPixel().x());
        schedule();
        emit cursorChanged();
    }
}

qreal PlotInspector::cursorY() const
{
    return cursorY_;
}

void PlotInspector::setCursorY(const qreal y)
{
    if (!pinnedYInPixels_ && sameValue(pinnedY_, y)) {
        return;
    }
    pinnedY_ = y;
    pinnedYInPixels_ = false;
    pinnedDataPoint_ = {};
    if (!followPointer_) {
        cursorY_ = y;
        cursorPixel_.setY(pinnedPixel().y());
        schedule();
        emit cursorChanged();
    }
}

qreal PlotInspector::cursorPixelX() const
{
    return cursorPixel_.x();
}

void PlotInspector::setCursorPixelX(const qreal x)
{
    if (pinnedXInPixels_ && sameValue(pinnedX_, x)) {
        return;
    }
    pinnedX_ = x;
    pinnedXInPixels_ = true;
    pinnedDataPoint_ = {};
    if (!followPointer_) {
        cursorX_ = pinnedData().x();
        cursorPixel_.setX(x);
        schedule();
        emit cursorChanged();
    }
}

qreal PlotInspector::cursorPixelY() const
{
    return cursorPixel_.y();
}

void PlotInspector::setCursorPixelY(const qreal y)
{
    if (pinnedYInPixels_ && sameValue(pinnedY_, y)) {
        return;
    }
    pinnedY_ = y;
    pinnedYInPixels_ = true;
    pinnedDataPoint_ = {};
    if (!followPointer_) {
        cursorY_ = pinnedData().y();
        cursorPixel_.setY(y);
        schedule();
        emit cursorChanged();
    }
}

QString PlotInspector::cursorXText() const
{
    return cursorXText_;
}

QString PlotInspector::cursorYText() const
{
    return cursorYText_;
}

bool PlotInspector::active() const
{
    return active_;
}

QPointF PlotInspector::crosshairPosition() const
{
    return crosshairPosition_;
}

InspectionRowModel* PlotInspector::model() const
{
    return model_;
}

int PlotInspector::validCount() const
{
    return validCount_;
}

void PlotInspector::refresh()
{
    pending_ = false;
    if (refreshing_) {
        schedule();
        return;
    }
    const auto guard = QScopedValueRollback<bool>{refreshing_, true};
    auto state = State{};
    if (!followPointer_) {
        const auto data = pinnedData();
        state.cursorX = data.x();
        state.cursorY = data.y();
        state.cursorPixel = pinnedPixel();
    }
    if (const auto cursor = activeCursor()) {
        if (!inspect(*cursor, state)) {
            // A label formatter changed what was queried; the results are stale.
            schedule();
            return;
        }
    } else if (enabled_ && plot_) {
        // Without a cursor the rows stay, so that delegates survive until it returns.
        for (auto* series : inspectedSeries()) {
            auto row = InspectionRow{};
            row.series = series;
            state.rows.push_back(row);
        }
    }
    publish(state);
}

void PlotInspector::stepCursor(const int steps)
{
    if (!plot_ || steps == 0) {
        return;
    }
    const auto direction = steps > 0 ? 1 : -1;
    for (const auto& row : model_->rows()) {
        if (!row.series || !row.dataPoint.valid() || row.series->inspection()->matching() != Internal::InspectionMatching::Nearest) {
            continue;
        }
        auto* inspection = row.series->inspection();
        auto target = row.dataPoint;
        auto remaining = std::abs(steps);
        for (auto index = firstStepIndex(*inspection, row.dataPoint, direction); remaining > 0; index += direction) {
            const auto candidate = inspection->dataPointAt(index);
            if (candidate.valid()) {
                target = candidate;
                --remaining;
            } else if (candidate.status != InspectionStatus::NoMatch) {
                break;
            }
        }
        const auto pixel = row.series->mapToItem(plot_, QPointF{target.pixelX, target.pixelY});
        if (followPointer_) {
            followPointer_ = false;
            emit followPointerChanged();
        }
        pinnedX_ = plot_->pixelToDataX(pixel.x());
        pinnedY_ = plot_->pixelToDataY(pixel.y());
        pinnedXInPixels_ = false;
        pinnedYInPixels_ = false;
        // An interpolated target found no data point to step to, so there is none to report.
        pinnedDataPoint_ = target.interpolated ? PinnedDataPoint{} : PinnedDataPoint{row.series, target.index, target.dataRevision};
        refresh();
        return;
    }
}

void PlotInspector::schedule()
{
    if (pending_) {
        return;
    }
    pending_ = true;
    QMetaObject::invokeMethod(this, &PlotInspector::flush, Qt::QueuedConnection);
}

void PlotInspector::flush()
{
    if (pending_) {
        refresh();
    }
}

void PlotInspector::reconnect()
{
    for (const auto& connection : std::as_const(connections_)) {
        disconnect(connection);
    }
    connections_.clear();
    schedule();
    if (!plot_ || !enabled_) {
        return;
    }
    connections_.push_back(connect(&plot_->pointer(), &Internal::PointerTracker::changed, this, &PlotInspector::schedule));
    connections_.push_back(connect(plot_, &PlotView::plotRectChanged, this, &PlotInspector::schedule));
    connections_.push_back(connect(plot_, &PlotView::xAxisChanged, this, &PlotInspector::reconnect));
    connections_.push_back(connect(plot_, &PlotView::yAxisChanged, this, &PlotInspector::reconnect));
    connections_.push_back(connect(plot_, &QObject::destroyed, this, &PlotInspector::reconnect));
    connections_.push_back(connect(plot_, &PlotView::seriesChanged, this, [this] {
        // Rows of removed series go at once, so delegates never see a destroyed series.
        model_->retainSeries(plot_ ? plot_->series() : QList<PlotSeries*>{});
        reconnect();
    }));
    for (auto* axis : {plot_->xAxis(), plot_->yAxis()}) {
        if (axis) {
            connections_.push_back(connect(axis, &Axis::rangeChanged, this, &PlotInspector::schedule));
        }
    }
    const auto series = plot_->series();
    for (auto* item : series) {
        connectSeries(item);
    }
}

void PlotInspector::connectSeries(PlotSeries* series)
{
    connections_.push_back(connect(series, &PlotSeries::dataRevisionChanged, this, &PlotInspector::schedule));
    connections_.push_back(connect(series->inspection(), &SeriesInspection::statusChanged, this, &PlotInspector::schedule));
    connections_.push_back(connect(series, &PlotSeries::xAxisChanged, this, &PlotInspector::reconnect));
    connections_.push_back(connect(series, &PlotSeries::yAxisChanged, this, &PlotInspector::reconnect));
    connections_.push_back(connect(series, &PlotSeries::nameChanged, this, &PlotInspector::schedule));
    connections_.push_back(connect(series, &QQuickItem::visibleChanged, this, &PlotInspector::schedule));
    connections_.push_back(connect(series, &QQuickItem::opacityChanged, this, &PlotInspector::schedule));
    for (auto* axis : {series->xAxis(), series->yAxis()}) {
        if (!axis) {
            continue;
        }
        connections_.push_back(connect(axis, &Axis::rangeChanged, this, &PlotInspector::schedule, Qt::UniqueConnection));
        connections_.push_back(connect(axis->ticker(), &AxisTicker::tickLabelFormatterChanged, this, &PlotInspector::reconnect, Qt::UniqueConnection));
        connections_.push_back(connect(axis->ticker(), &AxisTicker::tickLabelFormatChanged, this, &PlotInspector::schedule, Qt::UniqueConnection));
    }
}

bool PlotInspector::inspects(PlotSeries* series) const
{
    return series->isVisible() && series->opacity() > 0 && (included_.isEmpty() || included_.contains(series)) && !excluded_.contains(series)
        && series->inspection()->matching() != Internal::InspectionMatching::None;
}

QList<PlotSeries*> PlotInspector::inspectedSeries() const
{
    auto result = QList<PlotSeries*>{};
    const auto series = plot_->series();
    std::copy_if(series.cbegin(), series.cend(), std::back_inserter(result), [this](PlotSeries* item) { return inspects(item); });
    return result;
}

QPointF PlotInspector::pinnedData() const
{
    const auto area = plot_ ? plot_->plotRect() : QRectF{};
    const auto mapsX = plot_ && plot_->xAxis() && !area.isEmpty() && std::isfinite(pinnedX_);
    const auto mapsY = plot_ && plot_->yAxis() && !area.isEmpty() && std::isfinite(pinnedY_);
    const auto x = pinnedXInPixels_ ? (mapsX ? plot_->pixelToDataX(pinnedX_) : kNaN) : pinnedX_;
    const auto y = pinnedYInPixels_ ? (mapsY ? plot_->pixelToDataY(pinnedY_) : kNaN) : pinnedY_;
    return {x, y};
}

QPointF PlotInspector::pinnedPixel() const
{
    const auto area = plot_ ? plot_->plotRect() : QRectF{};
    const auto mapsX = plot_ && plot_->xAxis() && !area.isEmpty() && std::isfinite(pinnedX_);
    const auto mapsY = plot_ && plot_->yAxis() && !area.isEmpty() && std::isfinite(pinnedY_);
    const auto x = pinnedXInPixels_ ? pinnedX_ : (mapsX ? area.x() + Internal::finiteEdgePixel(pinnedX_, *plot_->xAxis(), area.width()) : kNaN);
    const auto y = pinnedYInPixels_ ? pinnedY_ : (mapsY ? area.y() + Internal::finiteEdgePixel(pinnedY_, *plot_->yAxis(), area.height()) : kNaN);
    return {x, y};
}

std::optional<QPointF> PlotInspector::activeCursor() const
{
    if (!enabled_ || !plot_) {
        return std::nullopt;
    }
    if (followPointer_) {
        const auto pointer = plot_->pointer().position();
        return pointer && plot_->plotRect().contains(*pointer) ? pointer : std::nullopt;
    }
    const auto area = plot_->plotRect();
    const auto pixel = pinnedPixel();
    const auto x = pixel.x();
    const auto y = pixel.y();
    const auto hasX = std::isfinite(x);
    const auto hasY = std::isfinite(y);
    if (area.isEmpty() || (!hasX && !hasY)) {
        return std::nullopt;
    }
    // X leads when both are set, so a cursor from code stays active while its X is inside the plot area.
    const auto inside = hasX ? x >= area.left() && x <= area.right() : y >= area.top() && y <= area.bottom();
    return inside ? std::optional{QPointF{x, y}} : std::nullopt;
}

PlotInspector::Mode PlotInspector::effectiveMode(const QPointF& cursor) const
{
    if (!std::isfinite(cursor.y())) {
        return NearestX;
    }
    return std::isfinite(cursor.x()) ? mode_ : NearestY;
}

int PlotInspector::firstStepIndex(SeriesInspection& inspection, const InspectionDataPoint& dataPoint, const int direction) const
{
    if (!dataPoint.interpolated) {
        return dataPoint.index + direction;
    }
    const auto cursor = activeCursor();
    const auto byY = (cursor ? effectiveMode(*cursor) : mode_) == NearestY;
    const auto axisPixel = [byY](const InspectionDataPoint& point) { return byY ? point.pixelY : point.pixelX; };
    const auto bracket = byY ? inspection.bracketByY(dataPoint.pixelY) : inspection.bracketByX(dataPoint.pixelX);
    // A cursor on a neighbor is at that data point; between the neighbors a step back reaches the left one.
    constexpr auto kSamePixel = 1e-6;
    for (const auto& neighbor : {bracket.left, bracket.right}) {
        if (neighbor.valid() && std::abs(axisPixel(neighbor) - axisPixel(dataPoint)) < kSamePixel) {
            return neighbor.index + direction;
        }
    }
    if (!bracket.left.valid()) {
        return dataPoint.index + direction;
    }
    return bracket.left.index + (direction < 0 ? 0 : direction);
}

bool PlotInspector::inspect(const QPointF& cursor, State& state) const
{
    const auto plot = plot_;
    auto queries = queryRows(cursor);
    formatRows(queries);
    if (plot_ != plot || !plot || !current(queries)) {
        return false;
    }
    state.active = true;
    state.crosshairPosition = snappedPosition(queries, cursor);
    const auto area = plot->plotRect();
    const auto dataX = std::isfinite(state.crosshairPosition.x()) && plot->xAxis() ? plot->pixelToDataX(state.crosshairPosition.x()) : kNaN;
    const auto dataY = std::isfinite(state.crosshairPosition.y()) && plot->yAxis() ? plot->pixelToDataY(state.crosshairPosition.y()) : kNaN;
    if (followPointer_) {
        state.cursorX = dataX;
        state.cursorY = dataY;
        state.cursorPixel = state.crosshairPosition;
    }
    state.cursorXText = format(plot->xAxis(), dataX, area.width());
    state.cursorYText = plot ? format(plot->yAxis(), dataY, area.height()) : QString{};
    for (const auto& query : std::as_const(queries)) {
        state.rows.push_back(query.row);
    }
    return plot_ == plot && plot && current(queries);
}

QList<PlotInspector::Query> PlotInspector::queryRows(const QPointF& cursor) const
{
    const auto mode = effectiveMode(cursor);
    const auto center = plot_->plotRect().center();
    const auto point = QPointF{std::isfinite(cursor.x()) ? cursor.x() : center.x(), std::isfinite(cursor.y()) ? cursor.y() : center.y()};
    auto queries = QList<Query>{};
    for (auto* series : inspectedSeries()) {
        auto query = Query{};
        query.row.series = series;
        query.xAxis = series->xAxis();
        query.yAxis = series->yAxis();
        query.boundXAxis = series->xAxis();
        query.boundYAxis = series->yAxis();
        query.size = series->size();
        const auto local = series->mapFromItem(plot_, point);
        query.row.dataPoint = matchDataPoint(*series, mode, cursor, local);
        if (query.row.dataPoint.valid()) {
            const auto pixel = series->mapToItem(plot_, QPointF{query.row.dataPoint.pixelX, query.row.dataPoint.pixelY});
            query.row.pixelX = pixel.x();
            query.row.pixelY = pixel.y();
        }
        if (summaries_) {
            query.row.hasSummary = true;
            query.row.summary = summarize(*series, local, mode);
        }
        queries.push_back(query);
    }
    return queries;
}

InspectionDataPoint PlotInspector::matchDataPoint(PlotSeries& series, const Mode mode, const QPointF& cursor, const QPointF& local) const
{
    auto& inspection = *series.inspection();
    if (!followPointer_ && pinnedDataPoint_.series == &series && pinnedDataPoint_.dataRevision == series.dataRevision()) {
        auto result = inspection.dataPointAt(pinnedDataPoint_.index);
        result.distance = 0.0;
        return result;
    }
    if (inspection.matching() == Internal::InspectionMatching::Nearest) {
        return mode == NearestXY ? inspection.nearest(local, radius_) : dataPointAlong(inspection, mode, local);
    }
    if (std::isfinite(cursor.x()) && std::isfinite(cursor.y())) {
        return inspection.dataPointAtPosition(local);
    }
    auto result = InspectionDataPoint{};
    result.dataRevision = series.dataRevision();
    return result;
}

InspectionDataPoint PlotInspector::dataPointAlong(SeriesInspection& inspection, const Mode mode, const QPointF& local) const
{
    const auto byX = mode == NearestX;
    const auto pixel = byX ? local.x() : local.y();
    const auto bracket = byX ? inspection.bracketByX(pixel) : inspection.bracketByY(pixel);
    if (!bracket.valid()) {
        auto result = InspectionDataPoint{};
        result.status = bracket.status;
        result.dataRevision = bracket.dataRevision;
        return result;
    }
    if (interpolate_ && bracket.interpolated.valid()) {
        return bracket.interpolated;
    }
    const auto limit = bracket.left.valid() && bracket.right.valid() ? std::numeric_limits<qreal>::infinity() : radius_;
    return byX ? inspection.nearestByX(pixel, limit) : inspection.nearestByY(pixel, limit);
}

InspectionSummary PlotInspector::summarize(PlotSeries& series, const QPointF& local, const Mode mode) const
{
    constexpr static auto kInfinity = std::numeric_limits<qreal>::infinity();
    auto result = InspectionSummary{};
    result.dataRevision = series.dataRevision();
    if (!series.xAxis() || !series.yAxis() || !(series.width() > 0) || !(series.height() > 0)) {
        result.status = InspectionStatus::Unavailable;
        return result;
    }
    const auto x0 = series.xAxis()->pixelToCoord(local.x() - summaryRadius_, series.width());
    const auto x1 = series.xAxis()->pixelToCoord(local.x() + summaryRadius_, series.width());
    if (mode == NearestX) {
        return series.inspection()->summarizeRange(x0, x1);
    }
    const auto y0 = series.yAxis()->pixelToCoord(local.y() - summaryRadius_, series.height());
    const auto y1 = series.yAxis()->pixelToCoord(local.y() + summaryRadius_, series.height());
    return mode == NearestY ? series.inspection()->summarize(-kInfinity, kInfinity, y0, y1) : series.inspection()->summarize(x0, x1, y0, y1);
}

void PlotInspector::formatRows(QList<Query>& queries) const
{
    for (auto& query : queries) {
        auto& row = query.row;
        if (row.dataPoint.valid()) {
            row.xText = format(query.xAxis, row.dataPoint.x, query.size.width());
            row.yText = format(query.yAxis, row.dataPoint.y, query.size.height());
            row.valueText = std::isfinite(row.dataPoint.value) ? QLocale{}.toString(row.dataPoint.value, 'g', 6) : QString{};
        }
        if (row.summary.valid()) {
            row.minimumText = format(query.yAxis, row.summary.minimum, query.size.height());
            row.maximumText = format(query.yAxis, row.summary.maximum, query.size.height());
            row.meanText = format(query.yAxis, row.summary.mean, query.size.height());
        }
    }
}

bool PlotInspector::current(const QList<Query>& queries) const
{
    return std::all_of(queries.cbegin(), queries.cend(), [](const Query& query) {
        const auto& series = query.row.series;
        return series && series->dataRevision() == query.row.dataPoint.dataRevision && series->xAxis() == query.boundXAxis
            && series->yAxis() == query.boundYAxis;
    });
}

QPointF PlotInspector::snappedPosition(const QList<Query>& queries, const QPointF& cursor) const
{
    if (!snapToDataPoint_) {
        return cursor;
    }
    const auto* closest = static_cast<const InspectionRow*>(nullptr);
    for (const auto& query : queries) {
        if (query.row.dataPoint.valid() && (!closest || query.row.dataPoint.distance < closest->dataPoint.distance)) {
            closest = &query.row;
        }
    }
    if (!closest) {
        return cursor;
    }
    // Only the coordinates the row was matched by are snapped; a cell is matched by both.
    if (closest->series->inspection()->matching() == Internal::InspectionMatching::Containing) {
        return {closest->pixelX, closest->pixelY};
    }
    const auto mode = effectiveMode(cursor);
    return {mode == NearestY ? cursor.x() : closest->pixelX, mode == NearestX ? cursor.y() : closest->pixelY};
}

void PlotInspector::publish(const State& state)
{
    const auto validCount
        = static_cast<int>(std::count_if(state.rows.cbegin(), state.rows.cend(), [](const InspectionRow& row) { return row.dataPoint.valid(); }));
    const auto activeDiffers = active_ != state.active;
    const auto crosshairPositionDiffers = !samePoint(crosshairPosition_, state.crosshairPosition);
    const auto cursorDiffers = !sameValue(cursorX_, state.cursorX) || !sameValue(cursorY_, state.cursorY) || !samePoint(cursorPixel_, state.cursorPixel)
        || cursorXText_ != state.cursorXText || cursorYText_ != state.cursorYText;
    const auto validCountDiffers = validCount_ != validCount;
    active_ = state.active;
    crosshairPosition_ = state.crosshairPosition;
    cursorX_ = state.cursorX;
    cursorY_ = state.cursorY;
    cursorPixel_ = state.cursorPixel;
    cursorXText_ = state.cursorXText;
    cursorYText_ = state.cursorYText;
    validCount_ = validCount;
    model_->setRows(state.rows);
    if (crosshairPositionDiffers) {
        emit crosshairPositionChanged();
    }
    if (cursorDiffers) {
        emit cursorChanged();
    }
    if (validCountDiffers) {
        emit validCountChanged();
    }
    if (activeDiffers) {
        emit activeChanged();
    }
    emit refreshed();
}

} // namespace QAccelPlot
