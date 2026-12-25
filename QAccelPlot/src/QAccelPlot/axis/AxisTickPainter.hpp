//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/axis/AxisTicks.hpp"

#include <QColor>
#include <QRectF>
#include <QSizeF>

#include <functional>

QT_FORWARD_DECLARE_CLASS(QFontMetricsF)
QT_FORWARD_DECLARE_CLASS(QPainter)

namespace QAccelPlot {

/// \brief Internal helper that computes and paints tick marks and labels for a single Axis.
///
/// Tick computation and painting are split: \c computeTicks() formats labels and must run on
/// the formatter's (GUI) thread, while \c paintTicks() only draws precomputed ticks and is safe to
/// call from \c Axis::paint() on the render thread. \c computeTickValues() is the single source of tick
/// positions, shared with \c GridNode so grid lines stay aligned with the tick marks.
class AxisTickPainter {
public:
    /// \brief All style inputs required for a single paint call, bundled to reduce parameter count.
    struct Params {
        Qt::Orientation orientation{Qt::Horizontal}; ///< \brief Axis orientation.
        Axis::Side side{Axis::Left};                 ///< \brief Axis side.
        bool hovered{false};                         ///< \brief Whether the axis is currently hovered.
        const AxisTicker* ticker{nullptr};           ///< \brief Tick style configuration object.
        QColor hoverColor;                           ///< \brief Label/tick color when hovered.
        QColor defaultSubtickColor;                  ///< \brief Sub-tick color when not hovered.
        bool clampEdgeLabels{false};                 ///< \brief Whether labels at the extremes are clamped inward.
        qreal labelOverflow{0.0};                    ///< \brief Extra space reserved for edge label overflow.
    };

    /// \brief Largest \c AxisTicker::tickCount used for linear ticks; larger values are capped.
    static constexpr int kMaximumTickCount{500};
    /// \brief Largest \c AxisTicker::subtickCount used for linear ticks; larger values are capped.
    static constexpr int kMaximumSubtickCount{100};
    /// \brief Most explicit subticks drawn, the most the calculation can place; the lowest visible values are kept.
    static constexpr int kMaximumExplicitSubtickCount{kMaximumTickCount * kMaximumSubtickCount};

    /// \brief Function type that maps a data value to a pixel position along the axis.
    using MapToPosition = std::function<qreal(qreal value, qreal length)>;

    /// \brief Groups the QPainter context arguments passed into sub-painting helpers.
    struct PaintContext {
        QPainter* painter; ///< \brief Active painter.
        QRectF rect;       ///< \brief Bounding rectangle of the axis widget.
        qreal axisX;       ///< \brief Pixel X coordinate of the axis line.
        qreal axisY;       ///< \brief Pixel Y coordinate of the axis line.
    };

    /// \brief Returns the visible ticks, subticks and formatted labels for the \a viewportMin to \a viewportMax range.
    ///
    /// Places ticks as \c computeTickValues() does, but with \c TickPlacement::Bounds has no calculated subticks.
    ///
    /// \a ticker's formatter produces the labels from the whole set of visible major ticks, together with the axis-wide
    /// unit text. With explicit ticks it is called even when none is visible, so the unit text stays. The formatter may
    /// invoke a QML/JS callback, so this must be called on the formatter's thread.
    static AxisTicks computeTicks(qreal viewportMin, qreal viewportMax, bool logScale, const AxisTicker* ticker);

    /// \brief Returns the visible tick and subtick values for the \a viewportMin to \a viewportMax range, without labels.
    ///
    /// Does not format labels, so it is safe on the render thread.
    ///
    /// Uses log-scale placement, a major tick at each power of ten, when \a logScale is set and both bounds are
    /// positive. A log range that holds no power of ten gets linear placement instead, so it still has labeled ticks. A
    /// linear step never goes below the formatter's \c TickLabelFormatter::minimumTickStep(), and the tick and subtick
    /// counts are capped at \c kMaximumTickCount and \c kMaximumSubtickCount. Linear placement uses calendar steps when
    /// the formatter's \c TickLabelFormatter::usesCalendarSteps() asks for them.
    ///
    /// Applies the ticker's \c TickPlacement: bound ticks are major ticks, and with \c TickPlacement::Bounds the round
    /// values join the subticks unless \c AxisTicker::subtickCount is zero.
    ///
    /// \c AxisTicker::tickValues and \c AxisTicker::subtickValues, when set, replace the calculated values whatever the
    /// counts are: the finite ones inside the viewport, and above zero with \a logScale, without duplicates and capped at
    /// \c kMaximumTickCount and \c kMaximumExplicitSubtickCount. Round values that explicit ticks replace join the
    /// calculated subticks as with \c TickPlacement::Bounds, except where a major tick is.
    ///
    /// Empty when \a ticker is null, and for a collapsed or nonfinite viewport.
    static AxisTickValues computeTickValues(qreal viewportMin, qreal viewportMax, bool logScale, const AxisTicker* ticker);

    /// \brief Paints \a ticks and their labels onto \a painter, placing them according to \a params and \a mapToPosition.
    static void paintTicks(
        QPainter* painter, const QRectF& rect, qreal axisX, qreal axisY, const Params& params, const AxisTicks& ticks, const MapToPosition& mapToPosition);

    /// \brief Returns a "nice" major tick step for the given \a viewportMin, \a viewportMax range and target \a tickCount.
    static qreal computeNiceStep(qreal viewportMin, qreal viewportMax, int tickCount);

    /// \brief Returns the size of the rectangle \c paintTicks() lays out for \a label, measured with \a metrics.
    static QSizeF tickLabelSize(const QFontMetricsF& metrics, const QString& label);

    /// \brief Returns the size of the box \c paintTicks() lays out for \a label rotated by \a rotation degrees.
    ///
    /// Measured with \a metrics. Equals \c tickLabelSize() when \a rotation is zero. Rotated labels skip the
    /// minimum label height that keeps unrotated labels on a common baseline.
    static QSizeF rotatedTickLabelSize(const QFontMetricsF& metrics, const QString& label, qreal rotation);

private:
    /// \brief Returns the round values and subticks for a viewport.
    ///
    /// Explicit values and the tick placement are not applied yet. Empty when \c AxisTicker::tickCount of \a ticker is
    /// zero.
    static AxisTickValues computeRoundTickValues(qreal viewportLow, qreal viewportHigh, bool logScale, const AxisTicker& ticker);
    static AxisTickValues computeLogScaleTickValues(qreal viewportLow, qreal viewportHigh, const AxisTicker& ticker);
    static AxisTickValues computeLinearTickValues(qreal viewportLow, qreal viewportHigh, const AxisTicker& ticker);
    static void paintTick(const PaintContext& ctx, const AxisTick& tick, const Params& params, const MapToPosition& mapToPosition, bool showLabel);
    static void paintSubtick(const PaintContext& ctx, qreal value, const Params& params, const MapToPosition& mapToPosition);
    static void drawTickLabel(QPainter* painter, const QRectF& labelRect, int alignment, const QString& label);
    static void drawRotatedTickLabel(QPainter* painter, const QRectF& bounds, const QSizeF& textSize, const QString& label, qreal rotation);
};

} // namespace QAccelPlot
