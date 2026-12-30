

# File ColorBar.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**ColorBar.hpp**](ColorBar_8hpp.md)

[Go to the documentation of this file](ColorBar_8hpp.md)


```C++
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

class ColorBar : public QQuickPaintedItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(ColorBar)

    
    Q_PROPERTY(ColormappedSeries* series READ series WRITE setSeries NOTIFY seriesChanged)
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation NOTIFY orientationChanged)
    Q_PROPERTY(AxisLabel* label READ label CONSTANT)
    Q_PROPERTY(qreal barThickness READ barThickness WRITE setBarThickness NOTIFY barThicknessChanged)
    Q_PROPERTY(Border* border READ border CONSTANT)
    Q_PROPERTY(qreal tickLabelWidth READ tickLabelWidth WRITE setTickLabelWidth NOTIFY tickLabelWidthChanged)
    Q_PROPERTY(qreal layoutSize READ layoutSize WRITE setLayoutSize NOTIFY layoutSizeChanged)
    Q_PROPERTY(InteractionNS::Interactions interactions READ interactions WRITE setInteractions NOTIFY interactionsChanged)
    Q_PROPERTY(qreal zoomScaleFactor READ zoomScaleFactor WRITE setZoomScaleFactor NOTIFY zoomScaleFactorChanged)
    Q_PROPERTY(bool hoverEnabled READ hoverEnabled WRITE setHoverEnabled NOTIFY hoverEnabledChanged)
    Q_PROPERTY(bool hovered READ hovered NOTIFY hoveredChanged)
    Q_PROPERTY(AxisTicker* ticker READ ticker CONSTANT)

public:
    explicit ColorBar(QQuickItem* parent = nullptr);

    ColormappedSeries* series() const;
    void setSeries(ColormappedSeries* series);

    Qt::Orientation orientation() const;
    void setOrientation(Qt::Orientation orientation);

    AxisLabel* label() const;

    qreal barThickness() const;
    void setBarThickness(qreal thickness);

    Border* border() const;

    qreal tickLabelWidth() const;
    void setTickLabelWidth(qreal width);

    qreal layoutSize() const;
    void setLayoutSize(qreal size);

    InteractionNS::Interactions interactions() const;
    void setInteractions(InteractionNS::Interactions interactions);

    qreal zoomScaleFactor() const;
    void setZoomScaleFactor(qreal factor);

    bool hoverEnabled() const;
    void setHoverEnabled(bool enabled);

    bool hovered() const;

    AxisTicker* ticker() const;

    QString unitText() const;

    Q_INVOKABLE void rescaleToData();

    qreal valueToPixel(qreal value, qreal length) const;
    qreal pixelToValue(qreal pixel, qreal length) const;

    void paint(QPainter* painter) override;

signals:
    void seriesChanged();
    void orientationChanged();
    void barThicknessChanged();
    void tickLabelWidthChanged();
    void layoutSizeChanged();
    void interactionsChanged();
    void zoomScaleFactorChanged();
    void hoverEnabledChanged();
    void hoveredChanged();

protected:
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void mouseUngrabEvent() override;
    void wheelEvent(QWheelEvent* event) override;
    void componentComplete() override;
    void updatePolish() override;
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
```


