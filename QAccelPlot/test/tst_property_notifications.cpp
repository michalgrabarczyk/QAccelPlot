//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/Interaction.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/annotations/DataAnchor.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisLabel.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/axis/ColorBar.hpp"
#include "QAccelPlot/axis/TextLabel.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/effects/ColormapExtremes.hpp"
#include "QAccelPlot/effects/GradientFill.hpp"
#include "QAccelPlot/effects/GradientStroke.hpp"
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"
#include "QAccelPlot/formatters/TextTickLabelFormatter.hpp"
#include "QAccelPlot/grid/Grid.hpp"
#include "QAccelPlot/grid/ZeroLine.hpp"
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"
#include "QAccelPlot/series/BandSeries.hpp"
#include "QAccelPlot/series/BarSeries.hpp"
#include "QAccelPlot/series/CandlestickSeries.hpp"
#include "QAccelPlot/series/ErrorBarSeries.hpp"
#include "QAccelPlot/series/LineCurve.hpp"
#include "QAccelPlot/series/PointCloud.hpp"
#include "QAccelPlot/series/RectangleSeries.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"
#include "QAccelPlot/transitions/MorphTransition.hpp"

#include <QEasingCurve>
#include <QFont>
#include <QMetaProperty>
#include <QtTest/QtTest>

#include <functional>
#include <limits>
#include <map>
#include <memory>

namespace QAccelPlot {

namespace {

using Factory = std::function<std::unique_ptr<QObject>()>;

template <typename T> Factory make()
{
    return [] { return std::make_unique<T>(); };
}

const std::map<QString, Factory>& factories()
{
    static const auto instances = std::map<QString, Factory>{
        {QStringLiteral("Axis"), make<Axis>()},
        {QStringLiteral("AxisLabel"), make<AxisLabel>()},
        {QStringLiteral("BandEdges"), make<BandEdges>()},
        {QStringLiteral("BandSeries"), make<BandSeries>()},
        {QStringLiteral("Category"), make<Category>()},
        {QStringLiteral("AxisTicker"), make<AxisTicker>()},
        {QStringLiteral("ColorBar"), make<ColorBar>()},
        {QStringLiteral("BarSeries"), make<BarSeries>()},
        {QStringLiteral("CandlestickSeries"), make<CandlestickSeries>()},
        {QStringLiteral("Colormap"), make<Colormap>()},
        {QStringLiteral("ColormapExtremes"), make<ColormapExtremes>()},
        {QStringLiteral("DataAnchor"), make<DataAnchor>()},
        {QStringLiteral("DateTimeTickLabelFormatter"), make<DateTimeTickLabelFormatter>()},
        {QStringLiteral("ErrorBarSeries"), make<ErrorBarSeries>()},
        {QStringLiteral("GradientFill"), make<GradientFill>()},
        {QStringLiteral("GradientStroke"), make<GradientStroke>()},
        {QStringLiteral("Grid"), make<Grid>()},
        {QStringLiteral("HeatmapCellSelection"), make<HeatmapCellSelection>()},
        {QStringLiteral("LineCurve"), make<LineCurve>()},
        {QStringLiteral("MorphTransition"), make<MorphTransition>()},
        {QStringLiteral("PlotView"), make<PlotView>()},
        {QStringLiteral("PointCloud"), make<PointCloud>()},
        {QStringLiteral("RectangleSeries"), make<RectangleSeries>()},
        {QStringLiteral("TextLabel"), make<TextLabel>()},
        {QStringLiteral("TextTickLabelFormatter"), make<TextTickLabelFormatter>()},
        {QStringLiteral("ZeroLine"), make<ZeroLine>()},
    };
    return instances;
}

} // namespace

class PropertyNotificationsTest : public QObject {
    Q_OBJECT

private slots:
    void writeNotifiesOnceAndRoundTrips_data();
    void writeNotifiesOnceAndRoundTrips();
    void sizeRejectsInvalidValues_data();
    void sizeRejectsInvalidValues();
    void staggerIgnoresNaNAndClampsInfinity();
    void zeroLineWidthClampsNegativeValues();
};

void PropertyNotificationsTest::writeNotifiesOnceAndRoundTrips_data()
{
    QTest::addColumn<QString>("type");
    QTest::addColumn<QByteArray>("property");
    QTest::addColumn<QVariant>("value");

    const auto row = [](const char* type, const char* property, const QVariant& value) {
        QTest::addRow("%s.%s", type, property) << QString::fromLatin1(type) << QByteArray{property} << value;
    };

    row("Axis", "baselineColor", QColor{Qt::magenta});
    row("Axis", "hoverColor", QColor{Qt::yellow});
    row("Axis", "hoverEnabled", false);
    row("Axis", "baselinePadding", 9.0);
    row("Axis", "rangePadding", 0.1);

    row("AxisLabel", "text", QStringLiteral("Time"));
    row("AxisLabel", "font", QFont{QStringLiteral("Arial"), 17});
    row("AxisLabel", "color", QColor{Qt::cyan});
    row("AxisLabel", "padding", 13.0);
    row("AxisLabel", "alignment", QVariant::fromValue(Axis::End));
    row("AxisLabel", "rotation", 30.0);
    row("AxisLabel", "offset", QPointF{3.0, -4.0});

    row("AxisTicker", "subtickLengthIn", 7.0);
    row("AxisTicker", "subtickLengthOut", 6.0);
    row("AxisTicker", "subtickColor", QColor{Qt::darkRed});
    row("AxisTicker", "subtickWidth", 3.0);

    row("TextLabel", "text", QStringLiteral("Intensity"));
    row("TextLabel", "font", QFont{QStringLiteral("Arial"), 17});
    row("TextLabel", "color", QColor{Qt::cyan});
    row("TextLabel", "padding", 9.0);

    row("Category", "value", 3);
    row("Category", "name", QStringLiteral("Idle"));
    row("Category", "color", QColor{Qt::gray});

    row("ColorBar", "orientation", QVariant::fromValue(Qt::Horizontal));
    row("ColorBar", "barThickness", 20.0);
    row("ColorBar", "tickLabelWidth", 30.0);
    row("ColorBar", "layoutSize", 80.0);
    row("ColorBar", "interactions", QVariant::fromValue(Interactions{Interaction::Pan}));
    row("ColorBar", "zoomScaleFactor", 0.5);
    row("ColorBar", "hoverEnabled", false);

    row("Colormap", "logScale", true);
    row("ColormapExtremes", "overColor", QColor{Qt::red});
    row("ColormapExtremes", "underColor", QColor{Qt::blue});
    row("ColormapExtremes", "invalidColor", QColor{Qt::magenta});
    row("ColormapExtremes", "overThreshold", 17.0);
    row("ColormapExtremes", "underThreshold", 1.0);

    row("HeatmapCellSelection", "fillColor", QColor{Qt::green});
    row("HeatmapCellSelection", "unselectedFillColor", QColor{Qt::green});
    row("HeatmapCellSelection", "enabled", false);
    row("HeatmapCellSelection", "button", QVariant::fromValue(Qt::RightButton));
    row("HeatmapCellSelection", "toggleModifiers", QVariant::fromValue(Qt::KeyboardModifiers{Qt::AltModifier}));
    row("HeatmapCellSelection", "dragModifiers", QVariant::fromValue(Qt::KeyboardModifiers{Qt::AltModifier}));

    row("DataAnchor", "dataX1", 1.5);
    row("DataAnchor", "dataY1", 2.5);
    row("DataAnchor", "dataX2", 3.5);
    row("DataAnchor", "dataY2", 4.5);
    row("DataAnchor", "hoverRadius", 2.0);

    row("DateTimeTickLabelFormatter", "dateTimeFormat", QStringLiteral("yyyy"));

    row("GradientFill", "direction", QVariant::fromValue(Qt::Vertical));
    row("GradientFill", "valueMin", -2.0);
    row("GradientFill", "valueMax", 8.0);
    row("GradientFill", "baselineValue", 1.25);
    row("GradientFill", "opacity", 0.8);
    row("GradientFill", "enabled", false);

    row("GradientStroke", "direction", QVariant::fromValue(Qt::Vertical));
    row("GradientStroke", "valueMin", -2.0);
    row("GradientStroke", "valueMax", 8.0);
    row("GradientStroke", "enabled", false);

    row("Grid", "gridLineWidth", 3.0);
    row("Grid", "subGridLineWidth", 2.0);
    row("Grid", "gridColor", QColor{Qt::red});
    row("Grid", "subGridColor", QColor{Qt::blue});
    row("Grid", "gridVisible", false);
    row("Grid", "subGridVisible", false);
    row("BandEdges", "width", 2.0);
    row("BandEdges", "color", QColor{Qt::darkRed});
    row("BandSeries", "color", QColor{Qt::darkCyan});

    row("Grid", "gridHorizontalLinesVisible", false);
    row("Grid", "gridVerticalLinesVisible", false);
    row("Grid", "subGridHorizontalLinesVisible", false);
    row("Grid", "subGridVerticalLinesVisible", false);

    row("LineCurve", "name", QStringLiteral("Series A"));
    row("LineCurve", "hoverColor", QColor{Qt::yellow});
    row("LineCurve", "hoverRadius", 4.0);
    row("LineCurve", "hoverEnabled", false);

    row("MorphTransition", "duration", 1234);
    row("MorphTransition", "easing", QEasingCurve{QEasingCurve::OutBounce});
    row("MorphTransition", "enabled", false);

    row("PlotView", "padding", 12.0);
    row("PlotView", "leftPadding", 12.0);
    row("PlotView", "topPadding", 12.0);
    row("PlotView", "rightPadding", 0.0);
    row("PlotView", "bottomPadding", -5.0);
    row("PlotView", "plotAreaColor", QColor{Qt::darkGreen});
    row("PlotView", "axesAreaColor", QColor{Qt::darkBlue});

    const auto& palette = ColorPalette::dark();
    row("BarSeries", "orientation", QVariant::fromValue(Qt::Horizontal));
    row("BarSeries", "barWidth", 0.5);
    row("BarSeries", "barOffset", -0.25);
    row("BarSeries", "baselineValue", 2.0);
    row("BarSeries", "minimumWidth", 3.0);
    row("BarSeries", "color", palette.seriesSecondary);
    row("BarSeries", "hoverColor", palette.seriesYellow);

    row("CandlestickSeries", "style", QVariant::fromValue(CandlestickSeries::Style::Ohlc));
    row("CandlestickSeries", "upColor", palette.seriesSecondary);
    row("CandlestickSeries", "downColor", palette.seriesSecondary);
    row("CandlestickSeries", "candleWidth", 0.5);
    row("CandlestickSeries", "spacing", 2.0);
    row("CandlestickSeries", "lineWidth", 3.0);
    row("CandlestickSeries", "minimumWidth", 3.0);
    row("CandlestickSeries", "hoverColor", palette.seriesYellow);
    row("CandlestickSeries", "hoverRadius", 2.0);

    row("ErrorBarSeries", "orientation", QVariant::fromValue(Qt::Horizontal));
    row("ErrorBarSeries", "color", palette.seriesSecondary);
    row("ErrorBarSeries", "lineWidth", 3.0);
    row("ErrorBarSeries", "capLength", 12.0);
    row("ErrorBarSeries", "offset", 0.25);
    row("ErrorBarSeries", "hoverColor", palette.seriesYellow);
    row("ErrorBarSeries", "hoverRadius", 2.0);

    row("PointCloud", "hoverColor", palette.seriesYellow);
    row("PointCloud", "hoverRadius", 2.0);

    row("RectangleSeries", "color", palette.seriesSecondary);
    row("RectangleSeries", "hoverColor", palette.seriesYellow);
    row("RectangleSeries", "minimumWidth", 4.0);
    row("RectangleSeries", "minimumHeight", 0.0);

    row("TextTickLabelFormatter", "labels", QStringList{QStringLiteral("a"), QStringLiteral("b")});

    row("ZeroLine", "visible", true);
    row("ZeroLine", "color", QColor{Qt::red});
    row("ZeroLine", "width", 3.0);
}

void PropertyNotificationsTest::writeNotifiesOnceAndRoundTrips()
{
    QFETCH(const QString, type);
    QFETCH(const QByteArray, property);
    QFETCH(const QVariant, value);

    const auto factory = factories().find(type);
    QVERIFY2(factory != factories().end(), qPrintable(type));
    const auto object = factory->second();
    const auto* meta = object->metaObject();
    const auto metaProperty = meta->property(meta->indexOfProperty(property.constData()));
    QVERIFY2(metaProperty.isValid(), property.constData());
    QVERIFY(metaProperty.hasNotifySignal());
    QVERIFY2(metaProperty.read(object.get()) != value, "test value must differ from the default");

    auto spy = QSignalSpy{object.get(), metaProperty.notifySignal()};
    QVERIFY(metaProperty.write(object.get(), value));
    QCOMPARE(metaProperty.read(object.get()), value);
    QCOMPARE(spy.count(), 1);

    QVERIFY(metaProperty.write(object.get(), value));
    QCOMPARE(spy.count(), 1);
}

void PropertyNotificationsTest::sizeRejectsInvalidValues_data()
{
    QTest::addColumn<QString>("type");
    QTest::addColumn<QByteArray>("group");
    QTest::addColumn<QByteArray>("property");
    QTest::addColumn<qreal>("value");

    const auto row = [](const char* type, const char* group, const char* property, const qreal value) {
        const auto path = *group ? QByteArray{group} + '.' + property : QByteArray{property};
        QTest::addRow("%s.%s", type, path.constData()) << QString::fromLatin1(type) << QByteArray{group} << QByteArray{property} << value;
    };

    row("BandEdges", "", "width", 2.0);
    row("BarSeries", "", "barWidth", 0.5);
    row("BarSeries", "", "minimumWidth", 3.0);
    row("ErrorBarSeries", "", "lineWidth", 3.0);
    row("ErrorBarSeries", "", "capLength", 12.0);
    row("LineCurve", "", "lineWidth", 3.0);
    row("LineCurve", "marker", "size", 6.0);
    row("LineCurve", "marker", "strokeWidth", 3.0);
    row("RectangleSeries", "", "minimumWidth", 4.0);
    row("RectangleSeries", "", "minimumHeight", 3.0);
}

void PropertyNotificationsTest::sizeRejectsInvalidValues()
{
    QFETCH(const QString, type);
    QFETCH(const QByteArray, group);
    QFETCH(const QByteArray, property);
    QFETCH(const qreal, value);

    const auto factory = factories().find(type);
    QVERIFY2(factory != factories().end(), qPrintable(type));
    const auto owner = factory->second();
    auto* object = group.isEmpty() ? owner.get() : owner->property(group.constData()).value<QObject*>();
    QVERIFY2(object, group.constData());
    const auto* meta = object->metaObject();
    const auto metaProperty = meta->property(meta->indexOfProperty(property.constData()));
    QVERIFY2(metaProperty.isValid(), property.constData());
    QVERIFY(metaProperty.write(object, value));

    auto spy = QSignalSpy{object, metaProperty.notifySignal()};
    constexpr auto kNaN = std::numeric_limits<qreal>::quiet_NaN();
    constexpr auto kInf = std::numeric_limits<qreal>::infinity();
    for (const auto invalid : {kNaN, kInf}) {
        metaProperty.write(object, invalid);
        QCOMPARE(metaProperty.read(object).toReal(), value);
    }
    QCOMPARE(spy.count(), 0);

    metaProperty.write(object, -3.0);
    QCOMPARE(metaProperty.read(object).toReal(), 0.0);
    QCOMPARE(spy.count(), 1);
}

void PropertyNotificationsTest::staggerIgnoresNaNAndClampsInfinity()
{
    auto transition = MorphTransition{};
    transition.setStagger(0.5);
    auto spy = QSignalSpy{&transition, &DataTransition::staggerChanged};

    transition.setStagger(std::numeric_limits<qreal>::quiet_NaN());
    QCOMPARE(transition.stagger(), 0.5);
    QCOMPARE(spy.count(), 0);

    transition.setStagger(std::numeric_limits<qreal>::infinity());
    QCOMPARE(transition.stagger(), 1.0);
    transition.setStagger(-std::numeric_limits<qreal>::infinity());
    QCOMPARE(transition.stagger(), 0.0);
    QCOMPARE(spy.count(), 2);
}

void PropertyNotificationsTest::zeroLineWidthClampsNegativeValues()
{
    ZeroLine zeroLine;
    QCOMPARE(zeroLine.width(), 2.0);
    const QSignalSpy spy{&zeroLine, &ZeroLine::widthChanged};

    zeroLine.setWidth(-3.0);
    QCOMPARE(zeroLine.width(), 0.0);
    QCOMPARE(spy.count(), 1);

    zeroLine.setWidth(-1.0);
    QCOMPARE(spy.count(), 1);
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::PropertyNotificationsTest)
#include "tst_property_notifications.moc"
