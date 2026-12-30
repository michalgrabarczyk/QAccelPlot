

# File TickLabelFormatter.hpp

[**File List**](files.md) **>** [**formatters**](dir_4eeeb48ede2263d8d479500d459323d3.md) **>** [**TickLabelFormatter.hpp**](TickLabelFormatter_8hpp.md)

[Go to the documentation of this file](TickLabelFormatter_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/AxisTickValues.hpp"

#include <QJSValue>
#include <QList>
#include <QObject>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

#include <optional>

namespace QAccelPlot {

struct TickRequest {
    qreal viewportMin{0.0}; 
    qreal viewportMax{0.0}; 
    int tickCount{1};       
    int subtickCount{0};    
};

struct TickSet {
    bool isBound(qsizetype index) const;

    bool isExplicit(qsizetype index) const;

    bool isPowerOfTen(qsizetype index) const;

    QList<qreal> values;
    qreal viewportMin{0.0}; 
    qreal viewportMax{0.0}; 
    qreal step{0.0};
    bool logScale{false};
    QList<bool> bounds;
    bool explicitValues{false};
};

struct TickSetFormat {
    int prefixExponent{0}; 
};

struct TickSetLabels {
    QStringList labels;   
    QString unitText;     
    TickSetFormat format; 
};

class TickLabelFormatter : public QObject {
    Q_OBJECT
    QML_ANONYMOUS

    Q_PROPERTY(QJSValue tickLabel READ tickLabel WRITE setTickLabel NOTIFY tickLabelChanged)
    Q_PROPERTY(int decimals READ decimals WRITE setDecimals RESET resetDecimals NOTIFY decimalsChanged)

public:
    explicit TickLabelFormatter(QObject* parent = nullptr);

    QString format(qreal value, qreal tickStep) const;

    QString formatLogTick(qreal value) const;

    TickSetLabels formatTicks(const TickSet& tickSet) const;

    QString formatValue(qreal value, qreal resolution, const TickSetFormat& tickSetFormat) const;

    virtual qreal minimumTickStep() const;

    virtual std::optional<AxisTickValues> tickValues(const TickRequest& request) const;

    QJSValue tickLabel() const;
    void setTickLabel(const QJSValue& tickLabel);

    int decimals() const;
    void setDecimals(int decimals);
    void resetDecimals();

signals:
    void tickLabelChanged();
    void decimalsChanged();
    void formatChanged();

protected:
    virtual QString doFormat(qreal value, qreal tickStep) const = 0;

    virtual QString doFormatLogTick(qreal value) const;

    virtual TickSetLabels doFormatTicks(const TickSet& tickSet) const;

    virtual QString doFormatValue(qreal value, qreal resolution, const TickSetFormat& tickSetFormat) const;

    QString formatTick(qreal value, qreal tickStep) const;

    virtual QString doFormatTick(qreal value, qreal tickStep) const;

private:
    bool callTickLabel(qreal value, qreal tickStep, QString& label) const;

    QJSValue tickLabel_;
    int decimals_{-1};
};

} // namespace QAccelPlot
```


