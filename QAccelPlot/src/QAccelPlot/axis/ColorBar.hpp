//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Border.hpp"
#include "QAccelPlot/Interaction.hpp"
#include "QAccelPlot/axis/AxisLabel.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/axis/AxisTicks.hpp"
#include "QAccelPlot/axis/internal/LabelDelegateItem.hpp"
#include "QAccelPlot/effects/GradientColorTypes.hpp"
#include "QAccelPlot/series/ColormappedSeries.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QFont>
#include <QList>
#include <QMetaObject>
#include <QPointF>
#include <QPointer>
#include <QQuickPaintedItem>

#include <vector>

namespace QAccelPlot {

/// \brief A continuous key that shows how a series' \c Colormap maps values to colors.
///
/// Draws the color ramp of a \c PointCloud, \c HeatmapSeries, or \c BarSeries as a strip, with ticks and labels for
/// the value range the series resolved (\c ColormappedSeries::dataValueMin and
/// \c ColormappedSeries::dataValueMax). Ticks follow the colormap's \c logScale, so a log-scale
/// colormap gets decade ticks. The bar redraws when the colormap, the resolved range, or the assigned colormap
/// changes. Nothing is drawn while the series has no colormap.
///
/// A vertical bar has its minimum at the bottom, with ticks on the right and \c label beside them,
/// reading top to bottom by default.
/// A horizontal bar has its minimum on the left, with ticks and \c label below. Position the bar
/// like any item, for example inside the plot area:
///
/// \code
/// QAccelPlot.ColorBar {
///     series: cloud
///     label.text: "Intensity"
///     x: plot.plotRect.right - width - 8
///     y: plot.plotRect.y + 8
/// }
/// \endcode
///
/// The implicit size is a fixed \c layoutSize across the ramp, 64 pixels by default, and 160 pixels
/// along it. Label text, fonts, and tick settings don't change it, so raise \c layoutSize when a larger
/// label doesn't fit. A vertical bar gives its tick labels the fixed \c tickLabelWidth and clips wider
/// ones. Tick labels at the ends are kept inside the item.
///
/// With <tt>interactions: QAccelPlot.Interaction.All</tt>, a left drag along the ramp pans the colormap's value
/// range, the mouse wheel zooms it around the value under the cursor, and a double-click calls \c rescaleToData().
/// The gestures write \c Colormap::min and \c Colormap::max, so every series sharing the colormap
/// follows. A QML binding on either bound overrides them when it is next evaluated.
///
/// \sa ColormappedSeries, PointCloud, HeatmapSeries, BarSeries, Colormap, AxisTicker
class ColorBar : public QQuickPaintedItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(ColorBar)

    /// \brief Series whose colormap and resolved value range are shown. Default: null.
    Q_PROPERTY(ColormappedSeries* series READ series WRITE setSeries NOTIFY seriesChanged)
    /// \brief Direction of the ramp: \c Qt.Vertical or \c Qt.Horizontal. Default: \c Qt.Vertical.
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    /// \brief Axis label drawn beside the tick labels, e.g. <tt>label.text: "Intensity"</tt>.
    ///
    /// Placed as on \c Axis.label: \c alignment moves it along the strip, flush with the strip's ends (\c Axis.Start
    /// is the bottom of a vertical bar and the left of a horizontal one), \c rotation defaults to 90 on a vertical bar
    /// and 0 on a horizontal one, and \c offset shifts it after placement. \c padding is measured from the strip's
    /// outer edge and may be negative. The label is clipped to the bar, which never grows to fit it.
    ///
    /// \c label.delegate replaces the painted label with a QML item whose \c parent is the bar. The instance may
    /// extend beyond the bar and doesn't change its size.
    ///
    /// With a \c UnitTickLabelFormatter, the axis label includes the prefixed unit from \c label.unitText, such as
    /// "Intensity (mW)".
    Q_PROPERTY(AxisLabel* label READ label CONSTANT)
    /// \brief Thickness in pixels of the color strip across the ramp direction. Default: 12.
    Q_PROPERTY(qreal barThickness READ barThickness WRITE setBarThickness NOTIFY barThicknessChanged)
    /// \brief Outline inside the strip's edges, e.g. <tt>border.width: 2</tt>. Default: \c Colors.dark.axisLine, width 1.
    Q_PROPERTY(Border* border READ border CONSTANT)
    /// \brief Width in pixels reserved for the tick labels of a vertical bar. Default: 16.
    ///
    /// The width is fixed, so the axis label stays in place while the labels change. Labels wider than
    /// it are clipped. Ignored by horizontal bars.
    Q_PROPERTY(qreal tickLabelWidth READ tickLabelWidth WRITE setTickLabelWidth NOTIFY tickLabelWidthChanged)
    /// \brief Layout thickness in pixels: width for a vertical bar and height for a horizontal bar. Default: 64.
    ///
    /// Sets the implicit size across the ramp. The label, fonts, and tick settings don't change it.
    Q_PROPERTY(qreal layoutSize READ layoutSize WRITE setLayoutSize NOTIFY layoutSizeChanged)
    /// \brief Mouse gestures on the bar that change the colormap's value range. Default: \c Interaction.None.
    ///
    /// A drag along the ramp follows \c Interaction.Pan, the wheel follows \c Interaction.Zoom, and a double-click
    /// follows \c Interaction.Rescale. With any value but \c Interaction.None, the bar consumes every press, drag,
    /// and double-click on it, so one it doesn't allow does nothing and doesn't reach the items below it. It consumes
    /// a wheel step only when the step changes the value range, and leaves any other to the items below and around it.
    /// With \c Interaction.None, or while the series has no colormap, the bar leaves every gesture to those items.
    /// Clearing \c Interaction.Pan during a drag ends the drag.
    Q_PROPERTY(InteractionNS::Interactions interactions READ interactions WRITE setInteractions NOTIFY interactionsChanged)
    /// \brief Fraction by which the value range is multiplied on each inward mouse-wheel step. Must be in (0, 1). Default: 0.9.
    ///
    /// On a zoom-out step the range is multiplied by the reciprocal. Used only while \c interactions includes
    /// \c Interaction.Zoom.
    Q_PROPERTY(qreal zoomScaleFactor READ zoomScaleFactor WRITE setZoomScaleFactor NOTIFY zoomScaleFactorChanged)
    /// \brief Whether the bar reacts to the mouse cursor. Default: \c true.
    ///
    /// When \c false, the bar accepts no hover events, \c hovered stays \c false, and hover reaches the items beneath
    /// it. In Qt Quick, an item that accepts hover hides it from the sibling items beneath it, so set it to \c false
    /// on a bar laid over a plot to keep the plot's hover and hover inspection working. Independent of
    /// \c interactions. \c QACCELPLOT_HOVER_ENABLED=0 turns hover off for every bar regardless of this property.
    Q_PROPERTY(bool hoverEnabled READ hoverEnabled WRITE setHoverEnabled NOTIFY hoverEnabledChanged)
    /// \brief Read-only: \c true while the mouse cursor is over the bar, whatever \c interactions allows.
    ///
    /// Always \c false while \c hoverEnabled is \c false.
    /// The bar draws no highlight of its own. Bind to it, for example
    /// <tt>border.color: hovered ? "white" : "gray"</tt>.
    Q_PROPERTY(bool hovered READ hovered NOTIFY hoveredChanged)
    /// \brief Read-only constant: tick appearance, count, and label formatter.
    ///
    /// Defaults differ from \c Axis: \c tickLengthIn 0, \c tickLengthOut 4, \c subtickLengthIn 0,
    /// \c subtickLengthOut 2, \c subtickCount 0, and \c tickWidth 1.
    Q_PROPERTY(AxisTicker* ticker READ ticker CONSTANT)

public:
    /// \brief Constructs a ColorBar with the given \a parent.
    explicit ColorBar(QQuickItem* parent = nullptr);

    /// \brief Returns the series whose colormap is shown, or \c nullptr.
    ColormappedSeries* series() const;
    /// \brief Sets the series whose colormap is shown to \a series.
    void setSeries(ColormappedSeries* series);

    /// \brief Returns the ramp direction.
    Qt::Orientation orientation() const;
    /// \brief Sets the ramp direction to \a orientation.
    void setOrientation(Qt::Orientation orientation);

    /// \brief Returns the axis label settings. The object is owned by the bar.
    AxisLabel* label() const;

    /// \brief Returns the strip thickness in pixels.
    qreal barThickness() const;
    /// \brief Sets the strip thickness to \a thickness pixels. Negative values are clamped to 0.
    void setBarThickness(qreal thickness);

    /// \brief Returns the strip outline settings. The object is owned by the bar.
    Border* border() const;

    /// \brief Returns the width reserved for tick labels in pixels.
    qreal tickLabelWidth() const;
    /// \brief Sets the width reserved for tick labels to \a width pixels. Negative values are clamped to 0.
    void setTickLabelWidth(qreal width);

    /// \brief Returns the layout thickness in pixels.
    qreal layoutSize() const;
    /// \brief Sets the layout thickness to \a size pixels. Negative values are clamped to 0.
    void setLayoutSize(qreal size);

    /// \brief Returns the mouse gestures that change the colormap's value range.
    InteractionNS::Interactions interactions() const;
    /// \brief Sets the mouse gestures that change the colormap's value range to \a interactions.
    void setInteractions(InteractionNS::Interactions interactions);

    /// \brief Returns the zoom scale factor.
    qreal zoomScaleFactor() const;
    /// \brief Sets the zoom scale factor to \a factor (clamped to the range (0, 1)); NaN is ignored.
    void setZoomScaleFactor(qreal factor);

    /// \brief Returns whether the bar reacts to the mouse cursor.
    bool hoverEnabled() const;
    /// \brief Sets whether the bar reacts to the mouse cursor to \a enabled.
    ///
    /// Turning hover off while the bar is hovered clears \c hovered at once.
    void setHoverEnabled(bool enabled);

    /// \brief Returns \c true while the mouse cursor is over the bar.
    bool hovered() const;

    /// \brief Returns the tick configuration object. The object is owned by the color bar.
    AxisTicker* ticker() const;

    /// \brief Returns the unit text the tick label formatter chose for the latest tick computation.
    ///
    /// Updated on the GUI thread when the bar is polished. Empty when the bar has no ticks or the formatter shows
    /// no unit in the axis label.
    QString unitText() const;

    /// \brief Unsets the colormap's \c min and \c max, so the range is resolved from the data again.
    Q_INVOKABLE void rescaleToData();

    /// \brief Maps \a value to a pixel position along a strip of \a length pixels.
    ///
    /// Horizontal bars measure from the left edge, vertical bars from the top edge. Uses the range and
    /// normalization captured at the last polish, so it matches what \c paint() draws.
    qreal valueToPixel(qreal value, qreal length) const;
    /// \brief Maps a \a pixel position along a strip of \a length pixels back to a value.
    ///
    /// The inverse of \c valueToPixel(). Returns the range minimum when \a length is 0.
    qreal pixelToValue(qreal pixel, qreal length) const;

    /// \brief Paints the strip, ticks, tick labels, and axis label computed in \c updatePolish().
    void paint(QPainter* painter) override;

signals:
    /// \brief Emitted when the series property changes.
    void seriesChanged();
    /// \brief Emitted when the orientation property changes.
    void orientationChanged();
    /// \brief Emitted when the barThickness property changes.
    void barThicknessChanged();
    /// \brief Emitted when the tickLabelWidth property changes.
    void tickLabelWidthChanged();
    /// \brief Emitted when the layoutSize property changes.
    void layoutSizeChanged();
    /// \brief Emitted when the interactions property changes.
    void interactionsChanged();
    /// \brief Emitted when the zoomScaleFactor property changes.
    void zoomScaleFactorChanged();
    /// \brief Emitted when the hoverEnabled property changes.
    void hoverEnabledChanged();
    /// \brief Emitted when the hovered property changes.
    void hoveredChanged();

protected:
    /// \brief Marks the bar as hovered.
    void hoverEnterEvent(QHoverEvent* event) override;
    /// \brief Clears the hovered state.
    void hoverLeaveEvent(QHoverEvent* event) override;
    /// \brief Consumes a left-button press while \c interactions is not \c Interaction.None, and starts panning the
    /// value range when it includes \c Interaction.Pan.
    void mousePressEvent(QMouseEvent* event) override;
    /// \brief Pans the value range by the distance dragged along the ramp.
    void mouseMoveEvent(QMouseEvent* event) override;
    /// \brief Ends a consumed press on a left-button release.
    void mouseReleaseEvent(QMouseEvent* event) override;
    /// \brief Consumes a left-button double-click while \c interactions is not \c Interaction.None, and calls
    /// \c rescaleToData() when it includes \c Interaction.Rescale.
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    /// \brief Ends a consumed press when the mouse grab is lost.
    void mouseUngrabEvent() override;
    /// \brief Zooms the value range around the value under the cursor when \c interactions includes
    /// \c Interaction.Zoom, and ignores the event when the value range doesn't change.
    void wheelEvent(QWheelEvent* event) override;
    /// \brief Creates the \c label.delegate instance once QML has set the properties.
    void componentComplete() override;
    /// \brief Captures the colormap, formats tick labels, and lays out the bar on the GUI thread, ahead of \c paint().
    void updatePolish() override;
    /// \brief Schedules a new layout when the item is resized.
    void geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry) override;

private:
    struct Layout {
        QRectF strip;
        QRectF tickArea;
        // Column that the tick marks and labels of a vertical bar may paint in.
        QRectF tickClip;
        qreal endInset{0.0};
    };

    void setHovered(bool hovered);
    Colormap* seriesColormap() const;
    bool consumesGestures() const;
    qreal stripLength() const;
    void panRange(qreal fraction);
    // Returns whether the value range changed.
    bool zoomRange(qreal factor, qreal pivot);
    void reconnectSeries();
    void reconnectColormap();
    void invalidate();
    void captureColormap();
    void updateImplicitSize();
    Layout computeLayout() const;
    qreal endInset() const;
    qreal tickLabelHeight() const;
    qreal tickLabelThickness() const;
    // Thickness across the ramp of the strip, the outward ticks, and the tick labels.
    qreal tickLabelColumnEnd() const;
    void paintStrip(QPainter* painter) const;
    void paintTicks(QPainter* painter) const;
    void paintTitle(QPainter* painter) const;

    QPointer<ColormappedSeries> series_;
    QList<QMetaObject::Connection> seriesConnections_;
    QMetaObject::Connection colormapConnection_;
    Qt::Orientation orientation_{Qt::Vertical};
    // Same as an Axis label. Measured from the strip's outer edge, it clears the default tick labels
    // (tickLengthOut 4, tickLabelPadding 5, tickLabelWidth 16) by 5 pixels.
    static constexpr auto kDefaultLabelPadding = qreal{30.0};
    AxisLabel* label_{new AxisLabel{ColorPalette::dark().axisLine, kDefaultLabelPadding, this}};
    // Instance of the label delegate, if one is set.
    Internal::LabelDelegateItem labelItem_;
    qreal barThickness_{12.0};
    Border* border_{new Border{ColorPalette::dark().axisLine, 1.0, this}};
    qreal tickLabelWidth_{16.0};
    qreal layoutSize_{64.0};
    InteractionNS::Interactions interactions_{Interaction::None};
    qreal zoomScaleFactor_{0.9};
    bool hoverEnabled_{true};
    bool hovered_{false};
    AxisTicker* ticker_;
    // A left press consumed by the bar is in progress.
    bool isPressed_{false};
    // The press pans the value range.
    bool isDragging_{false};
    QPointF lastMousePos_;

    // Captured on the GUI thread in updatePolish() and read by paint(), which may run on the render thread.
    std::vector<GradientStopData> stops_;
    qreal valueMin_{0.0};
    qreal valueMax_{1.0};
    bool logScale_{false};
    AxisTicks ticks_;
    Layout layout_;
};

} // namespace QAccelPlot
