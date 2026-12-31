

# File PlotSeries.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**series**](dir_70064bc2bead69da871bd372e93dce80.md) **>** [**PlotSeries.hpp**](PlotSeries_8hpp.md)

[Go to the documentation of this file](PlotSeries_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/SeriesEffect.hpp"
#include "QAccelPlot/inspection/SeriesInspection.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/series/DataPointStore.hpp"

#include <QList>
#include <QPointer>
#include <QQmlListProperty>
#include <QQuickItem>
#include <QRectF>
#include <QString>
#if __has_include(<QtQmlIntegration/qqmlintegration.h>)
#include <QtQmlIntegration/qqmlintegration.h>
#else
#include <QtQml/qqmlregistration.h>
#endif

#include <limits>
#include <optional>
#include <string>
#include <vector>

namespace QAccelPlot {

namespace Internal {
class DataPointHover;
class SeriesEffectList;
}

struct LegendEntry;

class PlotSeries : public QQuickItem {
    Q_OBJECT
    QML_NAMED_ELEMENT(PlotSeries)
    QML_UNCREATABLE("PlotSeries is a base class for concrete plot series.")

    
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(Axis* xAxis READ xAxis WRITE setXAxis RESET resetXAxis NOTIFY xAxisChanged)
    Q_PROPERTY(Axis* yAxis READ yAxis WRITE setYAxis RESET resetYAxis NOTIFY yAxisChanged)
    Q_PROPERTY(QRectF plotRect READ plotRect WRITE setPlotRect NOTIFY plotRectChanged)
    Q_PROPERTY(LegendSymbol legendSymbol READ legendSymbol WRITE setLegendSymbol NOTIFY legendSymbolChanged)
    Q_PROPERTY(bool hoverEnabled READ hoverEnabled WRITE setHoverEnabled NOTIFY hoverEnabledChanged)
    Q_PROPERTY(bool hovered READ hovered NOTIFY hoveredChanged)
    Q_PROPERTY(bool animating READ animating NOTIFY animatingChanged)

    
    Q_PROPERTY(quint64 dataRevision READ dataRevision NOTIFY dataRevisionChanged)
    Q_PROPERTY(SeriesInspection* inspection READ inspection CONSTANT)
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QQmlListProperty<SeriesEffect> effects READ effects)

public:
    enum class LegendSymbol { Line, Fill, Marker, Candle };
    Q_ENUM(LegendSymbol)

    
    struct DataBounds {
        qreal xMin; 
        qreal xMax; 
        qreal yMin; 
        qreal yMax; 
    };

    explicit PlotSeries(QQuickItem* parent = nullptr);
    ~PlotSeries() override;

    quint64 dataRevision() const;
    SeriesInspection* inspection() const;
    virtual int count() const;

    QString name() const;
    void setName(const QString& name);

    Axis* xAxis() const;
    void setXAxis(Axis* axis);
    void resetXAxis();

    Axis* yAxis() const;
    void setYAxis(Axis* axis);
    void resetYAxis();

    QRectF plotRect() const;
    void setPlotRect(const QRectF& rect);

    LegendSymbol legendSymbol() const;
    void setLegendSymbol(LegendSymbol symbol);

    bool hoverEnabled() const;
    void setHoverEnabled(bool enabled);
    bool hovered() const;
    bool animating() const;

    virtual std::optional<LegendEntry> legendEntry() const;
    virtual QList<LegendEntry> legendEntries() const;

    QQmlListProperty<SeriesEffect> effects();

    void setData(const double* data, int count);
    void setData(std::vector<double>&& data, int count);
    void setDataF(const float* data, int count);
    void setDataF(std::vector<float>&& data, int count);
    void setData(const double* data, int count, const DataBounds& bounds);
    void setData(std::vector<double>&& data, int count, const DataBounds& bounds);
    void setDataF(const float* data, int count, const DataBounds& bounds);
    void setDataF(std::vector<float>&& data, int count, const DataBounds& bounds);
    void postData(std::vector<double>&& data, int count);
    void postDataF(std::vector<float>&& data, int count);
    virtual void clearData();

    std::optional<Range> xDataRange() const;
    std::optional<Range> yDataRange() const;

signals:
    void dataRevisionChanged();
    void countChanged();
    void nameChanged();
    void xAxisChanged();
    void yAxisChanged();
    void plotRectChanged();
    void legendSymbolChanged();
    void hoverEnabledChanged();
    void hoveredChanged();
    void animatingChanged();
    void legendEntryChanged();

protected:
    struct DataPointWording {
        std::string countName;  
        std::string plural;     
        std::string doubleUnit; 
        std::string floatUnit;  
    };

    PlotSeries(DataPointStore::Layout layout, DataPointWording wording, QQuickItem* parent);

    struct DataPointInput {
        std::vector<double> doubles;        
        std::vector<float> floats;          
        const double* doubleArray{nullptr}; 
        const float* floatArray{nullptr};   
        int count{0};                       
        int stride{0};                      
        bool isDouble{true};                

        std::vector<double> toDoubles() &&;
    };

    virtual void applyDataPoints(DataPointInput&& input);
    void storeDataPoints(DataPointInput&& input);
    virtual int dataPointValueCount() const;

    enum class DataChange {
        Replaced, 
        Appended, 
        Modified, 
    };

    struct DataUpdate {
        DataChange change{DataChange::Replaced}; 
        int previousCount{0};                    
        int index{-1};                           
        const double* previousCoordinates{nullptr};
        int droppedCount{0}; 
    };

    DataPointStore& dataPoints();
    const DataPointStore& dataPoints() const;
    bool logScaleX() const;
    bool logScaleY() const;
    bool validateRawDataArguments(const void* data, int count) const;
    bool validateDataSize(std::size_t valueCount, int count, bool floatData, int valuesPerDataPoint = 0) const;
    void appendDataPoint(const double* coordinates);
    void appendDataPoints(const double* coordinates, int count);
    void appendDataPointsF(const float* coordinates, int count);
    bool validateDataPointIndex(int index) const;
    void replaceDataPoint(int index, const double* coordinates);
    virtual DataPointStore::Ranges dataPointRanges(int first, int last) const;
    void notifyDataPointsReplaced(int previousCount);
    virtual bool updateDataRangeInputs(const DataUpdate& dataUpdate);
    virtual void onDataPointsChanged(const DataUpdate& dataUpdate);

    void inspectionDataChanged(DataChange change = DataChange::Replaced, int index = -1, int droppedCount = 0);
    void invalidateInspection();
    virtual Internal::InspectionSource inspectionSource() const;
    virtual bool inspectionAvailable() const;
    virtual bool recordInspectionSupported() const;
    virtual InspectionRecord inspectionRecord(int index) const;
    virtual InspectionRecord inspectionRecordAt(const QPointF& position) const;
    virtual bool positionInspectionSupported() const;
    virtual InspectionDataPoint inspectionDataPointAt(const QPointF& position) const;

    struct DataRanges {
        std::optional<Range> x;    
        std::optional<Range> y;    
        Internal::FitRoom xRoom{}; 
        Internal::FitRoom yRoom{}; 
    };

    virtual DataRanges computeDataRanges() const;
    virtual Internal::FitRoom fitRoom(Qt::Orientation dimension) const;
    void invalidateDataRanges();
    void discardDataBounds();
    void extendXDataRange(qreal x);
    void extendYDataRange(qreal y);
    virtual void onAxisScaleChanged();
    virtual void onAxisRangeChanged();
    QRectF resolvePlotRect() const;
    enum class CapacityOverflow {
        DropsExcess, 
        DropsAll,    
    };
    void updateRenderCapacity(int capacity, int recordCount, CapacityOverflow overflow = CapacityOverflow::DropsExcess);
    void supportHover();
    void setHovered(bool hovered);
    void setAnimating(bool animating);
    bool event(QEvent* event) override;
    void classBegin() override;
    void componentComplete() override;
    void itemChange(ItemChange change, const ItemChangeData& value) override;
    void updatePolish() override;

    virtual bool supportsEffect(const SeriesEffect& effect) const;
    const Internal::SeriesEffectList& effectList() const;

    int renderCapacity_{std::numeric_limits<int>::max()};
    bool overRenderCapacity_{false};

private:
    friend class Axis;
    friend class Internal::DataPointHover;
    friend class SeriesInspection;

    // Makes the axes of the parent plot the defaults, now and whenever the plot replaces them.
    void followPlotAxes();
    // Reads the default axes from the parent plot; none without one.
    void updateDefaultAxes();
    // Binds the axes in effect. The defaults apply once the component is complete.
    void updateAxes();
    // Binds \a axis, or none when null, in place of the axis bound for \a dimension.
    void bindAxis(Qt::Orientation dimension, Axis* axis);
    void handleAxisScaleChanged();
    void handleAxisRangeChanged();
    // Returns whether the scale of a dimension changed.
    bool syncDataPointDimensions();
    void ensureDataRanges() const;
    // Returns whether replacing data points of ranges \a previous with ones of ranges \a replaced could shrink the data ranges.
    bool replacementMayShrinkDataRanges(const DataPointStore::Ranges& previous, const DataPointStore::Ranges& replaced) const;
    // Brings everything that depends on the data points up to date after dataUpdate, in one fixed order.
    // previousRanges are the dataPointRanges() that a modified data point or the dropped ones had.
    void finishDataChange(const DataUpdate& dataUpdate, const DataPointStore::Ranges& previousRanges = {});
    // Appends count data points by calling append and finishes the change.
    template <typename Append> void appendInOneChange(int count, const Append& append);
    void widenDataRanges(const DataPointStore::Ranges& ranges);
    void reportDataRangesChanged() const;
    void deliverTopmostHover(QHoverEvent* event);
    bool coveredBySeriesAbove(const QPointF& position) const;
    void updateAcceptHoverEvents();

    bool hoverSupported_{false};
    bool hoverEnabled_{true};
    bool hovered_{false};
    bool animating_{false};
    bool hoverDelivered_{false};
    quint64 dataRevision_{0};
    mutable SeriesInspection* inspection_{nullptr};
    Internal::SeriesEffectList* effects_;
    QString name_;
    // The assigned axes, with the axes of the plot as their defaults. An assigned null means no axis.
    Internal::ResettableValue<QPointer<Axis>> xAxisSetting_;
    Internal::ResettableValue<QPointer<Axis>> yAxisSetting_;
    // The bound axes, which are the ones in effect.
    QPointer<Axis> xAxis_;
    QPointer<Axis> yAxis_;
    QMetaObject::Connection xAxisDestroyed_;
    QMetaObject::Connection yAxisDestroyed_;
    QRectF plotRect_;
    LegendSymbol legendSymbol_{LegendSymbol::Line};
    // The ranges are a cache of a scan over the records, refreshed by const readers.
    mutable std::optional<Range> xDataRange_;
    mutable std::optional<Range> yDataRange_;
    mutable Internal::FitRoom xFitRoom_;
    mutable Internal::FitRoom yFitRoom_;
    mutable bool dataRangesStale_{false};
    // Whether the ranges started from given bounds instead of a scan.
    bool dataRangesGiven_{false};
    // Bounds given with the data update in progress; they replace its scan.
    std::optional<DataBounds> updateBounds_;
    DataPointStore dataPoints_;
    DataPointWording wording_;
};

} // namespace QAccelPlot
```


