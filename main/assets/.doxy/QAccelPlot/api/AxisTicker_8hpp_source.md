

# File AxisTicker.hpp

[**File List**](files.md) **>** [**axis**](dir_4047c0a16b95170c37806a99233d1784.md) **>** [**AxisTicker.hpp**](AxisTicker_8hpp.md)

[Go to the documentation of this file](AxisTicker_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/formatters/TickLabelFormatter.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QFont>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QtQml/qqmlregistration.h>

#include <optional>

namespace QAccelPlot {

namespace TickPlacementNS {
Q_NAMESPACE
QML_NAMED_ELEMENT(TickPlacement)


enum class Mode {
    RoundValues,          
    Bounds,               
    RoundValuesAndBounds, 
};
Q_ENUM_NS(Mode)
} // namespace TickPlacementNS

using TickPlacement = TickPlacementNS::Mode;

class AxisTicker : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(QColor tickColor READ tickColor WRITE setTickColor NOTIFY tickColorChanged)
    Q_PROPERTY(QColor tickLabelColor READ tickLabelColor WRITE setTickLabelColor RESET resetTickLabelColor NOTIFY tickLabelColorChanged)
    Q_PROPERTY(int tickCount READ tickCount WRITE setTickCount NOTIFY tickCountChanged)
    Q_PROPERTY(int subtickCount READ subtickCount WRITE setSubtickCount NOTIFY subtickCountChanged)
    Q_PROPERTY(TickPlacement tickPlacement READ tickPlacement WRITE setTickPlacement NOTIFY tickPlacementChanged)
    Q_PROPERTY(QList<qreal> tickValues READ tickValues WRITE setTickValues RESET resetTickValues NOTIFY tickValuesChanged)
    Q_PROPERTY(QList<qreal> subtickValues READ subtickValues WRITE setSubtickValues RESET resetSubtickValues NOTIFY subtickValuesChanged)
    Q_PROPERTY(qreal tickLength READ tickLength WRITE setTickLength NOTIFY tickLengthChanged)
    Q_PROPERTY(qreal subtickLength READ subtickLength WRITE setSubtickLength NOTIFY subtickLengthChanged)
    Q_PROPERTY(qreal tickLengthIn READ tickLengthIn WRITE setTickLengthIn NOTIFY tickLengthInChanged)
    Q_PROPERTY(qreal tickLengthOut READ tickLengthOut WRITE setTickLengthOut NOTIFY tickLengthOutChanged)
    Q_PROPERTY(qreal subtickLengthIn READ subtickLengthIn WRITE setSubtickLengthIn NOTIFY subtickLengthInChanged)
    Q_PROPERTY(qreal subtickLengthOut READ subtickLengthOut WRITE setSubtickLengthOut NOTIFY subtickLengthOutChanged)
    Q_PROPERTY(QColor subtickColor READ subtickColor WRITE setSubtickColor NOTIFY subtickColorChanged)
    Q_PROPERTY(qreal tickWidth READ tickWidth WRITE setTickWidth NOTIFY tickWidthChanged)
    Q_PROPERTY(qreal subtickWidth READ subtickWidth WRITE setSubtickWidth NOTIFY subtickWidthChanged)
    Q_PROPERTY(qreal tickLabelPadding READ tickLabelPadding WRITE setTickLabelPadding NOTIFY tickLabelPaddingChanged)
    Q_PROPERTY(qreal tickLabelRotation READ tickLabelRotation WRITE setTickLabelRotation NOTIFY tickLabelRotationChanged)
    Q_PROPERTY(QFont tickLabelFont READ tickLabelFont WRITE setTickLabelFont NOTIFY tickLabelFontChanged)
    Q_PROPERTY(TickLabelFormatter* tickLabelFormatter READ tickLabelFormatter WRITE setTickLabelFormatter RESET resetTickLabelFormatter NOTIFY
            tickLabelFormatterChanged)

public:
    explicit AxisTicker(QObject* parent = nullptr);

    QColor tickColor() const;
    void setTickColor(const QColor& c);

    QColor tickLabelColor() const;
    void setTickLabelColor(const QColor& c);
    void resetTickLabelColor();

    int tickCount() const;
    void setTickCount(int count);

    int subtickCount() const;
    void setSubtickCount(int count);

    TickPlacement tickPlacement() const;
    void setTickPlacement(TickPlacement placement);

    QList<qreal> tickValues() const;
    bool hasTickValues() const;
    void setTickValues(const QList<qreal>& values);
    void resetTickValues();

    QList<qreal> subtickValues() const;
    bool hasSubtickValues() const;
    void setSubtickValues(const QList<qreal>& values);
    void resetSubtickValues();

    qreal tickLength() const;
    void setTickLength(qreal length);

    qreal subtickLength() const;
    void setSubtickLength(qreal length);

    qreal tickLengthIn() const;
    void setTickLengthIn(qreal length);

    qreal tickLengthOut() const;
    void setTickLengthOut(qreal length);

    qreal subtickLengthIn() const;
    void setSubtickLengthIn(qreal length);

    qreal subtickLengthOut() const;
    void setSubtickLengthOut(qreal length);

    QColor subtickColor() const;
    void setSubtickColor(const QColor& c);

    qreal tickWidth() const;
    void setTickWidth(qreal width);

    qreal subtickWidth() const;
    void setSubtickWidth(qreal width);

    qreal tickLabelPadding() const;
    void setTickLabelPadding(qreal padding);

    qreal tickLabelRotation() const;
    void setTickLabelRotation(qreal rotation);

    QFont tickLabelFont() const;
    void setTickLabelFont(const QFont& f);

    TickLabelFormatter* tickLabelFormatter() const;
    void setTickLabelFormatter(TickLabelFormatter* formatter);
    void resetTickLabelFormatter();

signals:
    void tickColorChanged();
    void tickLabelColorChanged();
    void tickCountChanged();
    void subtickCountChanged();
    void tickPlacementChanged();
    void tickValuesChanged();
    void subtickValuesChanged();
    void tickLengthChanged();
    void subtickLengthChanged();
    void tickLengthInChanged();
    void tickLengthOutChanged();
    void subtickLengthInChanged();
    void subtickLengthOutChanged();
    void subtickColorChanged();
    void tickWidthChanged();
    void subtickWidthChanged();
    void tickLabelPaddingChanged();
    void tickLabelRotationChanged();
    void tickLabelFontChanged();
    void tickLabelFormatterChanged();
    void tickLabelFormatChanged();

private:
    QColor tickColor_{ColorPalette::dark().tick};
    Internal::ResettableValue<QColor> tickLabelColor_{tickColor_};
    int tickCount_{5};
    int subtickCount_{10};
    TickPlacement tickPlacement_{TickPlacement::RoundValues};
    // Not a ResettableValue: unset and empty read the same, but a change between them must be announced.
    std::optional<QList<qreal>> tickValues_;
    std::optional<QList<qreal>> subtickValues_;
    qreal tickLengthIn_{8.0};
    qreal tickLengthOut_{8.0};
    qreal subtickLengthIn_{4.0};
    qreal subtickLengthOut_{4.0};
    QColor subtickColor_{ColorPalette::dark().subtick};
    qreal tickWidth_{2.0};
    qreal subtickWidth_{1.0};
    qreal tickLabelPadding_{5.0};
    qreal tickLabelRotation_{0.0};
    QFont tickLabelFont_;
    TickLabelFormatter* defaultTickLabelFormatter_{nullptr};
    QPointer<TickLabelFormatter> customTickLabelFormatter_;
    QMetaObject::Connection customFormatterDestroyedConnection_;
};

} // namespace QAccelPlot
```


