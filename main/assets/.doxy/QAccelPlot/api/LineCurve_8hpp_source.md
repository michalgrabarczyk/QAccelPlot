

# File LineCurve.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**series**](dir_70064bc2bead69da871bd372e93dce80.md) **>** [**LineCurve.hpp**](LineCurve_8hpp.md)

[Go to the documentation of this file](LineCurve_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/Range.hpp"
#include "QAccelPlot/effects/GradientColorTypes.hpp"
#include "QAccelPlot/linestyles/SolidLine.hpp"
#include "QAccelPlot/renderers/LineCurveLineRenderer.hpp"
#include "QAccelPlot/renderers/LineCurvePointRenderer.hpp"
#include "QAccelPlot/series/LineCurveGaps.hpp"
#include "QAccelPlot/series/LineCurveVertexCache.hpp"
#include "QAccelPlot/series/PlotSeries.hpp"
#include "QAccelPlot/series/SeriesMarker.hpp"
#include "QAccelPlot/series/StepMode.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"
#include "QAccelPlot/transitions/TransitionRunner.hpp"

#include <QJSValue>
#include <QPointF>
#include <QPointer>
#include <QQmlListProperty>
#include <QQuickItem>

#include <initializer_list>
#include <memory>
#include <optional>
#include <vector>

namespace QAccelPlot {

class LineCurve : public PlotSeries {
    Q_OBJECT
    QML_NAMED_ELEMENT(LineCurve)

    
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    Q_PROPERTY(qreal lineWidth READ lineWidth WRITE setLineWidth NOTIFY lineWidthChanged)
    Q_PROPERTY(QColor hoverColor READ hoverColor WRITE setHoverColor RESET resetHoverColor NOTIFY hoverColorChanged)
    Q_PROPERTY(qreal hoverRadius READ hoverRadius WRITE setHoverRadius NOTIFY hoverRadiusChanged)
    Q_PROPERTY(EnterExitTransition* enterTransition READ enterTransition WRITE setEnterTransition NOTIFY enterTransitionChanged)
    Q_PROPERTY(DataTransition* updateTransition READ updateTransition WRITE setUpdateTransition NOTIFY updateTransitionChanged)
    Q_PROPERTY(EnterExitTransition* exitTransition READ exitTransition WRITE setExitTransition NOTIFY exitTransitionChanged)
    Q_PROPERTY(LineStyle* lineStyle READ lineStyle WRITE setLineStyle NOTIFY lineStyleChanged)
    Q_PROPERTY(qreal antialiasingFeather READ antialiasingFeather WRITE setAntialiasingFeather NOTIFY antialiasingFeatherChanged)
    Q_PROPERTY(LineCurveGaps* gaps READ gaps CONSTANT)
    Q_PROPERTY(SeriesMarker* marker READ marker CONSTANT)
    Q_PROPERTY(StepMode stepMode READ stepMode WRITE setStepMode NOTIFY stepModeChanged)
    Q_PROPERTY(int capacity READ capacity WRITE setCapacity NOTIFY capacityChanged)

public:
    explicit LineCurve(QQuickItem* parent = nullptr);
    ~LineCurve() override;

    QColor color() const;
    void setColor(const QColor& c);

    qreal lineWidth() const;
    void setLineWidth(qreal width);

    QColor hoverColor() const;
    void setHoverColor(const QColor& color);
    void resetHoverColor();

    qreal hoverRadius() const;
    void setHoverRadius(qreal radius);

    EnterExitTransition* enterTransition() const;
    void setEnterTransition(EnterExitTransition* transition);
    DataTransition* updateTransition() const;
    void setUpdateTransition(DataTransition* transition);
    EnterExitTransition* exitTransition() const;
    void setExitTransition(EnterExitTransition* transition);

    LineStyle* lineStyle() const;
    void setLineStyle(LineStyle* style);

    qreal antialiasingFeather() const;
    void setAntialiasingFeather(qreal feather);

    LineCurveGaps* gaps() const;

    SeriesMarker* marker() const;

    StepMode stepMode() const;
    void setStepMode(StepMode mode);

    int capacity() const;
    void setCapacity(int capacity);

    Q_INVOKABLE void appendData(qreal x, qreal y);
    void appendData(const std::vector<double>& data, int count);
    void appendDataF(const std::vector<float>& data, int count);
    void postAppendData(std::vector<double>&& data, int count);
    void postAppendDataF(std::vector<float>&& data, int count);
    Q_INVOKABLE void replaceData(int index, qreal x, qreal y);
    Q_INVOKABLE void setData(const QJSValue& points);
    Q_INVOKABLE void setData(const QJSValue& xs, const QJSValue& ys);
    void setData(const QList<QPointF>& data);
    void setData(std::initializer_list<QPointF> data);
    void setData(const std::vector<double>& xs, const std::vector<double>& ys);
    using PlotSeries::postData;
    using PlotSeries::postDataF;
    using PlotSeries::setData;
    using PlotSeries::setDataF;
    Q_INVOKABLE void clearData() override;
    std::optional<LegendEntry> legendEntry() const override;

protected:
    Internal::InspectionSource inspectionSource() const override;
    bool inspectionAvailable() const override;
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updatePaintNodeData) override;
    void hoverEnterEvent(QHoverEvent* event) override;
    void hoverLeaveEvent(QHoverEvent* event) override;
    bool contains(const QPointF& point) const override;
    bool supportsEffect(const SeriesEffect& effect) const override;
    void applyDataPoints(DataPointInput&& input) override;
    void onAxisScaleChanged() override;
    void onDataPointsChanged(const DataUpdate& dataUpdate) override;

signals:
    void colorChanged();
    void lineWidthChanged();
    void hoverColorChanged();
    void hoverRadiusChanged();
    void enterTransitionChanged();
    void updateTransitionChanged();
    void exitTransitionChanged();
    void lineStyleChanged();
    void antialiasingFeatherChanged();
    void stepModeChanged();
    void capacityChanged();

private:
    void onLineStyleChanged();
    void onLineStyleDestroyed();
    void onNanGapModeChanged();
    void onMarkerShapeChanged();

    bool hasGradientEffect() const;
    GradientColorPayload resolveGradientColorPayload() const;
    GradientFillPayload resolveGradientFillPayload() const;
    Range gradientDataRange(Qt::Orientation direction) const;
    // The points the running transition fades, as indices into the render data, which leaves out
    // invalid points in NanGapMode::Connect.
    Internal::ItemFade renderedFade() const;

    void applyNewData(std::vector<float>&& newData, int newPointCount);
    void applyNewData(std::vector<double>&& newData, int newPointCount);
    // Replaces the points with float data copied from \a xyInterleaved, without a transition.
    void applyFloatArray(const float* xyInterleaved, int pointCount);
    const float* renderData() const;
    CurveDataView sourceDataView() const;
    // Number of data points in renderData() / sourceDataView(); smaller than the point count
    // when NanGapMode::Connect has removed invalid data points.
    int renderPointCount() const;
    void refreshVertexCacheForDataChange();
    // Returns how the data texture takes the points for a frame that draws \a drawnPointCount of them, with room for up to \a capacity.
    Internal::DataTextureStream dataTextureStream(int drawnPointCount, int capacity) const;
    // Returns the first of drawnPointCount render points that the data texture does not hold yet, or 0 when all must be uploaded.
    int firstChangedPoint(int drawnPointCount) const;
    // Sizes vertexCache_ for the render points, writing only the points it does not hold yet.
    void updateVertexCache();
    // Brings chunks_ up to date; chunks before the last one it holds are kept.
    void rebuildChunks() const;
    // Moves chunks_ past the data points dropped since they were brought up to date.
    void slideChunks() const;
    // Drops the chunks after a change of more than appended data points.
    void clearChunks();
    void invalidateVertices();
    void invalidateData();
    void cancelRunningTransition();
    // Shows the target data of a transition that stopped before its end.
    void finishTransition();
    // Starts a transition from the points drawn now to the stored points, the new data.
    void startTransition(std::vector<double>&& from, int fromCount);
    // Shows the next frame of the running transition, or the stored points when it ends.
    void showTransitionFrame();
    void advanceTransition();

    QColor color_{ColorPalette::dark().seriesPrimary};
    qreal lineWidth_{1.0};
    QColor hoverColor_;
    qreal hoverRadius_;
    // While its run is pending, the frames are the store's drawn points; the stored points are its target.
    std::unique_ptr<TransitionRunner> transition_;
    // The previous transition frame, reused for the next one.
    std::vector<double> frameBuffer_;
    QPointer<LineStyle> lineStyle_{new SolidLine{this}};
    qreal antialiasingFeather_{1.0};
    bool styleChanged_{false};
    LineCurveGaps* gaps_{new LineCurveGaps{this}};
    SeriesMarker* marker_{new SeriesMarker{MarkerShape::None, 4.0, SeriesMarker::NoneShape::Accepted, this}};
    StepMode stepMode_{StepMode::None};
    LineCurveLineRenderer lineRenderer_;
    LineCurvePointRenderer pointRenderer_;

    // True when vertex buffer needs to be rebuilt (style or point-count changed). A change of the
    // render data is told by its revision. Does NOT include axis-range, color, lineWidth, or
    // markerSize changes — those only require a material-uniform update, which happens every frame in paint().
    bool dataChanged_{true};
    // Render revision of the points last uploaded to the GPU.
    std::uint64_t uploadedRevision_{0};
    // Number of points last uploaded to the GPU, and how many the render data had dropped before them.
    int uploadedPointCount_{0};
    qint64 uploadedDroppedCount_{0};
    // Whether the points were last appended to, so more are expected and the GPU buffers get room for them.
    bool growing_{false};
    // Render revision of the points the vertex cache was built from.
    std::uint64_t vertexCacheRevision_{0};

    // Pre-built vertex cache. The render thread consumes it via a single memcpy, which is
    // significantly faster than writing to GPU-mapped memory struct-by-struct.
    LineCurveVertexCache vertexCache_;

    // Data-space bounding boxes per chunk of kChunkSize points, extended to
    // adjacent boundary points to cover bridging segments between chunks.
    // Brought up to date lazily when chunksValid_ is false. Marked mutable for lazy init
    // from the const contains() path.
    mutable std::vector<CurveChunk> chunks_;
    mutable bool chunksValid_{false};
    // Data points dropped since the chunks were last brought up to date.
    mutable qint64 chunksDroppedCount_{0};
};

} // namespace QAccelPlot
```


