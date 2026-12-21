

# File HeatmapSeries.hpp

[**File List**](files.md) **>** [**QAccelPlot**](dir_84505bf06e96cd50072ae15b96eb466a.md) **>** [**src**](dir_3588d0448386bbe164b4703bb7530415.md) **>** [**QAccelPlot**](dir_0cbea278626d30118177d562182e643b.md) **>** [**series**](dir_70064bc2bead69da871bd372e93dce80.md) **>** [**HeatmapSeries.hpp**](HeatmapSeries_8hpp.md)

[Go to the documentation of this file](HeatmapSeries_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/series/ColormappedSeries.hpp"
#include "QAccelPlot/series/internal/CellValues.hpp"

#include <QColor>
#include <QList>
#include <QPointF>
#include <QPointer>

#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

QT_FORWARD_DECLARE_CLASS(QQuickWindow)

namespace QAccelPlot {

namespace Internal {
struct HeatmapGridDimension;
}
class HeatmapCellSelection;
class HeatmapMaterial;

class HeatmapSeries : public ColormappedSeries {
    Q_OBJECT
    QML_NAMED_ELEMENT(HeatmapSeries)

    
    Q_PROPERTY(int columns READ columns WRITE setColumns NOTIFY columnsChanged)
    Q_PROPERTY(int rows READ rows NOTIFY rowsChanged)
    Q_PROPERTY(qreal xMin READ xMin WRITE setXMin RESET resetXMin NOTIFY xMinChanged)
    Q_PROPERTY(qreal xMax READ xMax WRITE setXMax RESET resetXMax NOTIFY xMaxChanged)
    Q_PROPERTY(qreal yMin READ yMin WRITE setYMin RESET resetYMin NOTIFY yMinChanged)
    Q_PROPERTY(qreal yMax READ yMax WRITE setYMax RESET resetYMax NOTIFY yMaxChanged)
    Q_PROPERTY(Spacing xSpacing READ xSpacing WRITE setXSpacing NOTIFY xSpacingChanged)
    Q_PROPERTY(Spacing ySpacing READ ySpacing WRITE setYSpacing NOTIFY ySpacingChanged)

public:
    enum class Spacing {
        Linear, 
        Log     
    };
    Q_ENUM(Spacing)

    
    explicit HeatmapSeries(QQuickItem* parent = nullptr);
    ~HeatmapSeries() override;

    int columns() const;
    void setColumns(int columns);

    int rows() const;
    int count() const override;

    qreal xMin() const;
    void setXMin(qreal value);
    void resetXMin();

    qreal xMax() const;
    void setXMax(qreal value);
    void resetXMax();

    qreal yMin() const;
    void setYMin(qreal value);
    void resetYMin();

    qreal yMax() const;
    void setYMax(qreal value);
    void resetYMax();

    Spacing xSpacing() const;
    void setXSpacing(Spacing spacing);

    Spacing ySpacing() const;
    void setYSpacing(Spacing spacing);

    Q_INVOKABLE void setValues(const QList<qreal>& values, int columns);
    void setValues(std::vector<double>&& values, int columns, int rows);
    void setValuesF(std::vector<float>&& values, int columns, int rows);
    void postValues(std::vector<double>&& values, int columns, int rows);
    void postValuesF(std::vector<float>&& values, int columns, int rows);
    Q_INVOKABLE qreal valueAt(int row, int column) const;
    Q_INVOKABLE void clearData() override;

signals:
    void columnsChanged();
    void rowsChanged();
    void xMinChanged();
    void xMaxChanged();
    void yMinChanged();
    void yMaxChanged();
    void xSpacingChanged();
    void ySpacingChanged();

protected:
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData* updatePaintNodeData) override;

    void applyDataPoints(DataPointInput&& input) override;
    int dataPointValueCount() const override;
    bool recordInspectionSupported() const override;
    InspectionRecord inspectionRecord(int index) const override;
    InspectionRecord inspectionRecordAt(const QPointF& position) const override;
    bool positionInspectionSupported() const override;
    InspectionDataPoint inspectionDataPointAt(const QPointF& position) const override;
    DataRanges computeDataRanges() const override;
    void onAxisScaleChanged() override;
    void collectColorValues(ColorValueRange& range) const override;

private:
    friend class HeatmapCellSelection;

    struct Edges {
        qreal xMin;
        qreal xMax;
        qreal yMin;
        qreal yMax;

        bool isFinite() const;
    };

    struct SelectionStyle {
        QColor fillColor;
        QColor unselectedFillColor;
        QColor borderColor;
        qreal borderWidth{0.0};
    };

    Edges resolvedEdges() const;
    Internal::HeatmapGridDimension xDimension() const;
    Internal::HeatmapGridDimension yDimension() const;
    int cellCount() const;
    bool validateShape(std::size_t valueCount, int columns, int rows) const;
    void storeValues(std::vector<float>&& values, int columns);
    void storeValues(std::vector<double>&& values, int columns);
    void applyShape(int columns);
    void setBound(qreal Edges::* edge, qreal value, void (HeatmapSeries::*changed)());
    void setSpacing(Spacing& current, Spacing spacing, void (HeatmapSeries::*changed)());
    std::optional<std::pair<int, int>> cellAt(const QPointF& position, bool clampToGrid = false) const;
    QPointF cellCenter(int row, int column) const;
    bool canDraw(QQuickWindow* window);
    void updateMaterial(HeatmapMaterial& material, QQuickWindow* window, bool newNode);
    void updateSelection(HeatmapMaterial& material, QQuickWindow* window, bool newNode);
    void setDrawnSelection(const std::vector<std::uint8_t>& mask);
    void setSelectionStyle(const SelectionStyle& style);

    Internal::CellValues values_;
    int columns_{0};
    int rows_{0};
    Edges edges_;
    Spacing xSpacing_{Spacing::Linear};
    Spacing ySpacing_{Spacing::Linear};
    // Incremented by every value change; the GPU texture holds the values of uploadedRevision_.
    std::uint64_t valuesRevision_{1};
    std::uint64_t uploadedRevision_{0};
    // Set by HeatmapCellSelection while it is attached.
    QPointer<HeatmapCellSelection> cellSelection_;
    // Set by the attached HeatmapCellSelection: the mask it shows and the style it is drawn in.
    std::vector<std::uint8_t> drawnSelection_;
    SelectionStyle selectionStyle_;
    // Incremented by every selection change; the GPU mask holds the selection of uploadedSelectionRevision_.
    std::uint64_t selectionRevision_{1};
    std::uint64_t uploadedSelectionRevision_{0};
    bool invalidLogSpacing_{false};
    bool overPrecision_{false};
};

} // namespace QAccelPlot
```


