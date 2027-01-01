//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/inspection/InspectionRowModel.hpp"

#include <QQmlListProperty>

#include <memory>
#include <optional>

namespace QAccelPlot {

namespace Internal {
class OverlayChildren;
} // namespace Internal

/// \brief Inspects the visible XY series and heatmaps of a plot at a cursor and publishes one model row per series.
///
/// Series that draw data points as areas, such as \c HeatmapSeries, report the record under the
/// cursor in every mode, and only while the cursor has both coordinates; \c radius,
/// \c interpolate, and \c summaries do not apply to them, and \c snapToDataPoint moves both crosshair
/// coordinates to the record's center.
///
/// The cursor follows the plot's pointer by default; set \c followPointer to \c false and write
/// \c cursorX to drive it from code, for example to link the crosshairs of several plots, or
/// \c cursorPixelX to keep it at a pixel while the axes pan or zoom.
/// Results are refreshed at most once per event-loop pass.
///
/// In QML, declare \c Crosshair, \c InspectionMarkers, and \c InspectionTooltip inside the inspector:
/// they receive it as their \c inspector and are stacked in declaration order, the last one on top.
///
/// \sa SeriesInspection, InspectionRowModel
class PlotInspector : public QObject {
    Q_OBJECT
    QML_NAMED_ELEMENT(PlotInspector)
    Q_CLASSINFO("DefaultProperty", "data")
    /// \brief Default property: objects declared inside the inspector.
    ///
    /// Every object with an \c inspector property receives this inspector. Items among them are stacked
    /// in declaration order above the other children of the plot's overlay.
    Q_PROPERTY(QQmlListProperty<QObject> data READ data)
    /// \brief Plot whose series are inspected.
    Q_PROPERTY(PlotView* plot READ plot WRITE setPlot NOTIFY plotChanged)
    /// \brief Enables queries. A disabled inspector is inactive and does no work. Default: true.
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    /// \brief \c NearestX and \c NearestY report each series at the cursor's X or Y; \c NearestXY picks by on-screen distance. Default: NearestX.
    Q_PROPERTY(Mode mode READ mode WRITE setMode NOTIFY modeChanged)
    /// \brief Pick distance in logical pixels. In \c NearestX and \c NearestY mode it only limits matches beyond a series' extreme data points. Default: 16.
    Q_PROPERTY(qreal radius READ radius WRITE setRadius NOTIFY radiusChanged)
    /// \brief Moves the crosshair to the closest matching data point. Default: false.
    Q_PROPERTY(bool snapToDataPoint READ snapToDataPoint WRITE setSnapToDataPoint NOTIFY snapToDataPointChanged)
    /// \brief In \c NearestX and \c NearestY mode, reports the point on the line between two consecutive data points instead of the nearer one. Default: false.
    Q_PROPERTY(bool interpolate READ interpolate WRITE setInterpolate NOTIFY interpolateChanged)
    /// \brief Adds Y statistics of the data points around the cursor to every row. Default: false.
    Q_PROPERTY(bool summaries READ summaries WRITE setSummaries NOTIFY summariesChanged)
    /// \brief Half-width of the summary neighborhood in logical pixels. Default: 0.5.
    Q_PROPERTY(qreal summaryRadius READ summaryRadius WRITE setSummaryRadius NOTIFY summaryRadiusChanged)
    /// \brief Series to inspect; an empty list inspects every series of the plot.
    Q_PROPERTY(QList<PlotSeries*> includedSeries READ includedSeries WRITE setIncludedSeries NOTIFY includedSeriesChanged)
    /// \brief Series never inspected, even when listed in \c includedSeries.
    Q_PROPERTY(QList<PlotSeries*> excludedSeries READ excludedSeries WRITE setExcludedSeries NOTIFY excludedSeriesChanged)
    /// \brief Whether the cursor follows the plot's pointer. When false it stays at \c cursorX and \c cursorY. Default: true.
    Q_PROPERTY(bool followPointer READ followPointer WRITE setFollowPointer NOTIFY followPointerChanged)
    /// \brief Cursor X on the plot's primary X axis. While \c followPointer is true: the crosshair's, or NaN when the pointer is outside.
    ///
    /// A written value is used while \c followPointer is false.
    Q_PROPERTY(qreal cursorX READ cursorX WRITE setCursorX NOTIFY cursorChanged)
    /// \brief Cursor Y on the plot's primary Y axis; see \c cursorX. NaN leaves the cursor without a Y.
    Q_PROPERTY(qreal cursorY READ cursorY WRITE setCursorY NOTIFY cursorChanged)
    /// \brief Cursor X in plot-local logical pixels, the pixel of \c cursorX; NaN when the cursor has no X.
    ///
    /// A written value is used while \c followPointer is false. It stays at the same pixel when the axes
    /// pan or zoom, and \c cursorX reports the data under it. Writing \c cursorX places the cursor in data
    /// units again.
    Q_PROPERTY(qreal cursorPixelX READ cursorPixelX WRITE setCursorPixelX NOTIFY cursorChanged)
    /// \brief Cursor Y in plot-local logical pixels, the pixel of \c cursorY; see \c cursorPixelX.
    Q_PROPERTY(qreal cursorPixelY READ cursorPixelY WRITE setCursorPixelY NOTIFY cursorChanged)
    /// \brief Crosshair X formatted by the plot's primary X axis.
    Q_PROPERTY(QString cursorXText READ cursorXText NOTIFY cursorChanged)
    /// \brief Crosshair Y formatted by the plot's primary Y axis; empty without a cursor Y.
    Q_PROPERTY(QString cursorYText READ cursorYText NOTIFY cursorChanged)
    /// \brief True while enabled and the cursor is inside the plot area; for a cursor set from code, only its X counts, or its Y
    /// when it has no X.
    Q_PROPERTY(bool active READ active NOTIFY activeChanged)
    /// \brief Crosshair position in plot-local logical pixels: the cursor's, or the matched data point's with \c snapToDataPoint. A coordinate the cursor lacks
    /// is NaN.
    Q_PROPERTY(QPointF crosshairPosition READ crosshairPosition NOTIFY crosshairPositionChanged)
    /// \brief Read-only constant: one row per inspected series.
    Q_PROPERTY(InspectionRowModel* model READ model CONSTANT)
    /// \brief Number of rows with a matching data point.
    Q_PROPERTY(int validCount READ validCount NOTIFY validCountChanged)

public:
    /// \brief How each series is matched to the cursor.
    enum Mode {
        NearestX, ///< \brief The data point at the cursor's X, for comparing series at one position.
        NearestY, ///< \brief The data point at the cursor's Y, for series whose independent variable is Y.
        NearestXY ///< \brief The data point closest to the cursor on screen.
    };
    Q_ENUM(Mode)

    /// \brief Constructs an inspector without a plot.
    explicit PlotInspector(QObject* parent = nullptr);
    /// \brief Destroys the inspector and the objects declared inside it.
    ~PlotInspector() override;

    /// \brief Returns the objects declared inside the inspector.
    QQmlListProperty<QObject> data();

    /// \brief Returns the inspected plot.
    PlotView* plot() const;
    /// \brief Sets the inspected plot.
    void setPlot(PlotView* plot);
    /// \brief Returns whether queries are enabled.
    bool enabled() const;
    /// \brief Enables or disables queries.
    void setEnabled(bool enabled);
    /// \brief Returns the matching mode.
    Mode mode() const;
    /// \brief Sets the matching mode.
    void setMode(Mode mode);
    /// \brief Returns the pick distance in logical pixels.
    qreal radius() const;
    /// \brief Sets the pick distance; negative and NaN values are ignored.
    void setRadius(qreal radius);
    /// \brief Returns whether the crosshair snaps to the closest matching data point.
    bool snapToDataPoint() const;
    /// \brief Enables or disables crosshair snapping.
    void setSnapToDataPoint(bool enabled);
    /// \brief Returns whether \c NearestX and \c NearestY rows are interpolated between data points.
    bool interpolate() const;
    /// \brief Enables or disables interpolation between consecutive data points.
    void setInterpolate(bool enabled);
    /// \brief Returns whether rows include neighborhood statistics.
    bool summaries() const;
    /// \brief Enables or disables neighborhood statistics.
    void setSummaries(bool enabled);
    /// \brief Returns the summary half-width in logical pixels.
    qreal summaryRadius() const;
    /// \brief Sets the summary half-width; negative and nonfinite values are ignored.
    void setSummaryRadius(qreal radius);
    /// \brief Returns the series to inspect, without destroyed entries.
    QList<PlotSeries*> includedSeries() const;
    /// \brief Sets the series to inspect.
    void setIncludedSeries(const QList<PlotSeries*>& series);
    /// \brief Returns the series never inspected, without destroyed entries.
    QList<PlotSeries*> excludedSeries() const;
    /// \brief Sets the series never inspected.
    void setExcludedSeries(const QList<PlotSeries*>& series);
    /// \brief Returns whether the cursor follows the plot's pointer.
    bool followPointer() const;
    /// \brief Switches between following the pointer and a cursor set from code.
    void setFollowPointer(bool follow);
    /// \brief Returns the cursor X on the plot's primary X axis.
    qreal cursorX() const;
    /// \brief Sets the cursor X used while \c followPointer is false.
    void setCursorX(qreal x);
    /// \brief Returns the cursor Y on the plot's primary Y axis.
    qreal cursorY() const;
    /// \brief Sets the cursor Y used while \c followPointer is false.
    void setCursorY(qreal y);
    /// \brief Returns the cursor X in plot-local logical pixels.
    qreal cursorPixelX() const;
    /// \brief Sets the cursor X in plot-local logical pixels used while \c followPointer is false.
    void setCursorPixelX(qreal x);
    /// \brief Returns the cursor Y in plot-local logical pixels.
    qreal cursorPixelY() const;
    /// \brief Sets the cursor Y in plot-local logical pixels used while \c followPointer is false.
    void setCursorPixelY(qreal y);
    /// \brief Returns the formatted crosshair X.
    QString cursorXText() const;
    /// \brief Returns the formatted crosshair Y.
    QString cursorYText() const;
    /// \brief Returns whether the cursor is inside the plot area.
    bool active() const;
    /// \brief Returns the crosshair position in plot-local logical pixels.
    QPointF crosshairPosition() const;
    /// \brief Returns the row model.
    InspectionRowModel* model() const;
    /// \brief Returns the number of rows with a matching data point.
    int validCount() const;

    /// \brief Runs the queries now instead of on the next event-loop pass.
    Q_INVOKABLE void refresh();
    /// \brief Moves the cursor \a steps valid data points along the first matching XY series, back when negative, and stops following
    /// the pointer.
    Q_INVOKABLE void stepCursor(int steps);

signals:
    /// \brief Emitted when the plot property changes.
    void plotChanged();
    /// \brief Emitted when the enabled property changes.
    void enabledChanged();
    /// \brief Emitted when the mode property changes.
    void modeChanged();
    /// \brief Emitted when the radius property changes.
    void radiusChanged();
    /// \brief Emitted when the snapToDataPoint property changes.
    void snapToDataPointChanged();
    /// \brief Emitted when the interpolate property changes.
    void interpolateChanged();
    /// \brief Emitted when the summaries property changes.
    void summariesChanged();
    /// \brief Emitted when the summaryRadius property changes.
    void summaryRadiusChanged();
    /// \brief Emitted when the includedSeries property changes.
    void includedSeriesChanged();
    /// \brief Emitted when the excludedSeries property changes.
    void excludedSeriesChanged();
    /// \brief Emitted when the followPointer property changes.
    void followPointerChanged();
    /// \brief Emitted when the cursor coordinates or their texts change.
    void cursorChanged();
    /// \brief Emitted when the active property changes.
    void activeChanged();
    /// \brief Emitted when the crosshairPosition property changes.
    void crosshairPositionChanged();
    /// \brief Emitted when the validCount property changes.
    void validCountChanged();
    /// \brief Emitted after every refresh that published results.
    void refreshed();

private:
    // One series' query result together with what is needed to format it and to detect that it went stale.
    struct Query;
    struct State;

    // Data point the pinned cursor sits on after stepCursor(). Its series reports it instead of matching the cursor position,
    // which other data points can share.
    struct PinnedDataPoint {
        QPointer<PlotSeries> series;
        int index{-1};
        quint64 dataRevision{0};
    };

    void schedule();
    void flush();
    void reconnect();
    void connectSeries(PlotSeries* series);
    bool inspects(PlotSeries* series) const;
    QList<PlotSeries*> inspectedSeries() const;
    // Returns the cursor set from code in data units and in plot-local pixels; a coordinate it lacks, or that cannot be mapped, is NaN.
    QPointF pinnedData() const;
    QPointF pinnedPixel() const;
    // Returns the cursor in plot-local pixels, or nothing while the inspector is inactive. A coordinate that a cursor set from code lacks is NaN.
    std::optional<QPointF> activeCursor() const;
    // Returns the mode the cursor allows: without one of its coordinates, series are matched along the other axis.
    Mode effectiveMode(const QPointF& cursor) const;
    // Returns the source index of the first data point a step in direction from dataPoint visits.
    // An interpolated dataPoint on a step line can carry the index of the data point after it, so its neighbors decide.
    int firstStepIndex(SeriesInspection& inspection, const InspectionDataPoint& dataPoint, int direction) const;
    // Fills state with the results at cursor. Returns false when user code run by a label formatter invalidated them.
    bool inspect(const QPointF& cursor, State& state) const;
    QList<Query> queryRows(const QPointF& cursor) const;
    // Series matched by position report the record under a cursor with both coordinates, in every mode.
    InspectionDataPoint matchDataPoint(PlotSeries& series, Mode mode, const QPointF& cursor, const QPointF& local) const;
    // Between two data points a series always matches; the radius only limits how far past its ends it still does.
    InspectionDataPoint dataPointAlong(SeriesInspection& inspection, Mode mode, const QPointF& local) const;
    InspectionSummary summarize(PlotSeries& series, const QPointF& local, Mode mode) const;
    void formatRows(QList<Query>& queries) const;
    bool current(const QList<Query>& queries) const;
    QPointF snappedPosition(const QList<Query>& queries, const QPointF& cursor) const;
    void publish(const State& state);

    QPointer<PlotView> plot_;
    bool enabled_{true};
    Mode mode_{NearestX};
    qreal radius_{16};
    bool snapToDataPoint_{false};
    bool interpolate_{false};
    bool summaries_{false};
    qreal summaryRadius_{0.5};
    QList<QPointer<PlotSeries>> included_;
    QList<QPointer<PlotSeries>> excluded_;
    bool followPointer_{true};
    QList<QMetaObject::Connection> connections_;
    bool pending_{false};
    bool refreshing_{false};
    bool active_{false};
    QPointF crosshairPosition_;
    qreal cursorX_;
    qreal cursorY_;
    QPointF cursorPixel_;
    // Cursor set from code; used while followPointer_ is false. Each coordinate is in data units, or in plot-local pixels when its flag is set.
    qreal pinnedX_;
    qreal pinnedY_;
    bool pinnedXInPixels_{false};
    bool pinnedYInPixels_{false};
    PinnedDataPoint pinnedDataPoint_;
    QString cursorXText_;
    QString cursorYText_;
    int validCount_{0};
    InspectionRowModel* model_;
    std::unique_ptr<Internal::OverlayChildren> children_;
};

} // namespace QAccelPlot
