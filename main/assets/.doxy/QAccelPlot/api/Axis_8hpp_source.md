

# File Axis.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**Axis.hpp**](Axis_8hpp.md)

[Go to the documentation of this file](Axis_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Interaction.hpp"
#include "QAccelPlot/PlotMouseEvent.hpp"
#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/axis/AxisLimits.hpp"
#include "QAccelPlot/axis/AxisMapping.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/axis/AxisTicks.hpp"
#include "QAccelPlot/axis/internal/LabelDelegateItem.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <optional>

#include <QColor>
#include <QFont>
#include <QList>
#include <QPointer>
#include <QQuickPaintedItem>

// AxisLabel uses Axis::LabelAlignment, so this header only declares it.
Q_MOC_INCLUDE("QAccelPlot/axis/AxisLabel.hpp")

namespace QAccelPlot {

class AxisLabel;
class PlotSeries;
class PlotView;

class Axis : public QQuickPaintedItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(Axis)
    Q_PROPERTY(qreal viewportMin READ viewportMin WRITE setViewportMin NOTIFY viewportMinChanged)
    Q_PROPERTY(qreal viewportMax READ viewportMax WRITE setViewportMax NOTIFY viewportMaxChanged)
    Q_PROPERTY(qreal dataMin READ dataMin WRITE setDataMin NOTIFY dataMinChanged)
    Q_PROPERTY(qreal dataMax READ dataMax WRITE setDataMax NOTIFY dataMaxChanged)
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    Q_PROPERTY(AxisLabel* label READ label CONSTANT)
    Q_PROPERTY(bool hovered READ hovered NOTIFY hoveredChanged)
    Q_PROPERTY(bool hoverEnabled READ hoverEnabled WRITE setHoverEnabled NOTIFY hoverEnabledChanged)
    Q_PROPERTY(QColor baselineColor READ baselineColor WRITE setBaselineColor NOTIFY baselineColorChanged)
    Q_PROPERTY(qreal baselineWidth READ baselineWidth WRITE setBaselineWidth NOTIFY baselineWidthChanged)
    Q_PROPERTY(QColor hoverColor READ hoverColor WRITE setHoverColor NOTIFY hoverColorChanged)
    Q_PROPERTY(Side side READ side WRITE setSide NOTIFY sideChanged)
    Q_PROPERTY(qreal baselinePadding READ baselinePadding WRITE setBaselinePadding NOTIFY baselinePaddingChanged)
    Q_PROPERTY(qreal layoutSize READ layoutSize WRITE setLayoutSize NOTIFY layoutSizeChanged)
    Q_PROPERTY(AxisTicker* ticker READ ticker CONSTANT)
    Q_PROPERTY(bool logScale READ logScale WRITE setLogScale NOTIFY logScaleChanged)
    Q_PROPERTY(qreal zoomScaleFactor READ zoomScaleFactor WRITE setZoomScaleFactor NOTIFY zoomScaleFactorChanged)
    Q_PROPERTY(bool autoRescale READ autoRescale WRITE setAutoRescale NOTIFY autoRescaleChanged)
    Q_PROPERTY(Axis* aspectAxis READ aspectAxis WRITE setAspectAxis NOTIFY aspectAxisChanged)
    Q_PROPERTY(qreal aspectRatio READ aspectRatio WRITE setAspectRatio NOTIFY aspectRatioChanged)
    Q_PROPERTY(InteractionNS::Interactions interactions READ interactions WRITE setInteractions NOTIFY interactionsChanged)
    Q_PROPERTY(AxisLimits* limits READ limits CONSTANT)

public:
    enum Side { Left, Top, Right, Bottom };
    Q_ENUM(Side)

    
    enum LabelAlignment {
        Start,  
        Center, 
        End     
    };
    Q_ENUM(LabelAlignment)

    
    explicit Axis(QQuickItem* parent = nullptr, Side side = Bottom);

    qreal viewportMin() const;
    void setViewportMin(qreal m);

    qreal viewportMax() const;
    void setViewportMax(qreal m);

    Q_INVOKABLE void setViewportRange(qreal min, qreal max);

    qreal dataMin() const;
    void setDataMin(qreal m);

    qreal dataMax() const;
    void setDataMax(qreal m);

    Q_INVOKABLE void setDataRange(qreal min, qreal max);
    bool hasDataRange() const;

    Qt::Orientation orientation() const;
    void setOrientation(Qt::Orientation o);

    AxisLabel* label() const;

    Side side() const;
    void setSide(Side s);

    bool hovered() const;

    bool hoverEnabled() const;
    void setHoverEnabled(bool enabled);

    QColor baselineColor() const;
    void setBaselineColor(const QColor& c);

    qreal baselineWidth() const;
    void setBaselineWidth(qreal width);

    QColor hoverColor() const;
    void setHoverColor(const QColor& c);

    qreal baselinePadding() const;
    void setBaselinePadding(qreal padding);

    qreal layoutSize() const;
    void setLayoutSize(qreal size);

    AxisTicker* ticker() const;

    QString unitText() const;

    bool logScale() const;
    void setLogScale(bool on);
    qreal zoomScaleFactor() const;
    void setZoomScaleFactor(qreal factor);

    bool autoRescale() const;
    void setAutoRescale(bool on);

    Axis* aspectAxis() const;
    void setAspectAxis(Axis* axis);

    qreal aspectRatio() const;
    void setAspectRatio(qreal ratio);

    InteractionNS::Interactions interactions() const;
    void setInteractions(InteractionNS::Interactions interactions);
    bool allows(Interaction interaction) const;

    AxisLimits* limits() const;

    Q_INVOKABLE void toggleLogScale();

    Q_INVOKABLE void rescaleToData();

    void paint(QPainter* painter) override;

    qreal inwardTickOverlap() const;

    qreal labelOverflow() const;

    AxisMapping mapping() const;
    Q_INVOKABLE qreal coordToPixel(qreal value, qreal length) const;
    Q_INVOKABLE qreal pixelToCoord(qreal pos, qreal length) const;
    Q_INVOKABLE QString formatValue(qreal value, qreal length) const;

signals:
    void viewportMinChanged();
    void viewportMaxChanged();
    void dataMinChanged();
    void dataMaxChanged();
    void orientationChanged();
    void hoveredChanged();
    void hoverEnabledChanged();
    void rangeChanged();

    void baselineColorChanged();
    void baselineWidthChanged();
    void hoverColorChanged();
    void sideChanged();
    void baselinePaddingChanged();
    void layoutSizeChanged();
    void logScaleChanged();
    void zoomScaleFactorChanged();
    void autoRescaleChanged();
    void aspectAxisChanged();
    void aspectRatioChanged();
    void interactionsChanged();
    void doubleClicked(PlotMouseEvent* event);

protected:
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void updatePolish() override;
    void componentComplete() override;

private:
    friend class PlotSeries;

    struct DataRangeSource {
        const PlotSeries* series;
        Qt::Orientation dimension;
    };
    // Where the data range came from; None while it is the default range.
    enum class DataRangeOrigin { None, Series, Application };

    void addDataRangeSource(const PlotSeries* series, Qt::Orientation dimension);
    void removeDataRangeSource(const PlotSeries* series, Qt::Orientation dimension);
    void invalidateDataRange();
    void ensureDataRange() const;
    void setDataRangeValues(qreal min, qreal max);
    // Marks a data range set by the application, unless the series' range is still in effect.
    void markApplicationDataRange();
    void autoRescaleToData();
    qreal valueResolution(qreal value, qreal length) const;
    TickSetFormat valueFormat() const;
    qreal defaultLabelRotation() const;
    void paintLabel(QPainter* painter, const QRectF& r, qreal axisX, qreal axisY) const;
    void createLabelItem();
    void connectLabel();
    void invalidateTicks();
    void setHovered(bool hovered);
    // Returns the plot this axis is attached to, or nullptr.
    PlotView* attachedPlot() const;
    // Sets the viewport range to range kept inside the limits, through the parent plot when there is one.
    void setLimitedViewportRange(const Range& range);
    // Keeps the viewport range inside the limits once control returns to the event loop.
    void scheduleLimitsCheck();

    qreal viewportMin_{0.0};
    qreal viewportMax_{1.0};
    // The data range is a cache of the series' data ranges, refreshed by const readers.
    mutable qreal dataMin_{0.0};
    mutable qreal dataMax_{1.0};
    // True while a series changed its records since the data range was last computed.
    mutable bool dataRangeStale_{false};
    mutable DataRangeOrigin dataRangeOrigin_{DataRangeOrigin::None};
    QList<DataRangeSource> dataRangeSources_;
    bool hovered_{false};
    bool hoverEnabled_{true};
    bool isDragging_{false};
    QPointF lastMousePos_;
    PlotMouseEvent doubleClickEvent_{this};
    QColor baselineColor_{ColorPalette::dark().axisLine};
    qreal baselineWidth_{2.0};
    QColor hoverColor_{ColorPalette::dark().hover};
    AxisLabel* label_;
    // Instance of the label delegate, if one is set.
    Internal::LabelDelegateItem labelItem_;
    qreal baselinePadding_{0.0};
    qreal layoutSize_{50.0};
    bool logScale_{false};
    qreal zoomScaleFactor_{0.9};
    bool autoRescale_{false};
    QPointer<Axis> aspectAxis_;
    qreal aspectRatio_{1.0};
    InteractionNS::Interactions interactions_{Interaction::All};
    AxisLimits* limits_;
    // True while a check queued by scheduleLimitsCheck() waits for the event loop.
    bool limitsCheckScheduled_{false};
    bool extendWidgetForLabels_{true};
    bool clampEdgeLabels_{true};
    Qt::Orientation orientation_{Qt::Horizontal};
    Side side_{Bottom};
    AxisTicker* ticker_;
    AxisTicks ticks_;
    // What formatValue() follows; empty until the ticks are recomputed after a change. GUI thread only.
    mutable std::optional<TickSetFormat> valueFormat_;
};

} // namespace QAccelPlot
```


