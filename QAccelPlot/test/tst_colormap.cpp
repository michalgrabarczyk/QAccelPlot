//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/effects/ColormapExtremes.hpp"
#include "QAccelPlot/effects/GradientFill.hpp"
#include "QAccelPlot/effects/GradientStroke.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QQmlComponent>
#include <QQmlEngine>
#include <QQmlError>
#include <QQmlListReference>
#include <QQmlProperty>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>

namespace QAccelPlot {

namespace {

/// Instantiates \a qml and returns its root, or nullptr after printing the QML errors.
QObject* build(QQmlEngine& engine, QQmlComponent& component, const char* qml)
{
    component.setData(QByteArray{qml}, QUrl{});
    auto* root = component.create(engine.rootContext());
    if (!root) {
        for (const auto& error : component.errors()) {
            qWarning() << error.toString();
        }
    }
    return root;
}

template <typename Effect> void verifyEffectFollowsColormap()
{
    auto effect = Effect{};
    auto* colormap = new Colormap{};
    effect.setColormap(colormap);
    QCOMPARE(effect.payload().stops.front().color, QColor{"#440154"});

    auto effectSpy = QSignalSpy{&effect, &Effect::effectChanged};
    colormap->setPreset(Colormap::Preset::Grayscale);
    QCOMPARE(effectSpy.count(), 1);
    QCOMPARE(effect.payload().stops.front().color, QColor{Qt::black});

    auto colormapSpy = QSignalSpy{&effect, &Effect::colormapChanged};
    delete colormap;
    QCOMPARE(effect.colormap(), nullptr);
    QCOMPARE(colormapSpy.count(), 1);
    QVERIFY(effect.payload().stops.empty());
}

} // namespace

class ColormapTest : public QObject {
    Q_OBJECT

private slots:
    void defaultsToViridisRamp();
    void presetsDifferFromEachOther();
    void presetsSpanReferenceColors_data();
    void presetsSpanReferenceColors();
    void reversedFlipsPresetRamp();
    void qmlReversedFlipsCustomStops();
    void qmlStopsAtOnePositionKeepTheirOrder();
    void boundsAreUnsetUntilAssigned();
    void setRangeNotifiesOnce();
    void extremeColorsAreUnsetUntilAssigned_data();
    void extremeColorsAreUnsetUntilAssigned();
    void extremeThresholdsAreUnsetUntilAssigned_data();
    void extremeThresholdsAreUnsetUntilAssigned();
    void extremeColorsLeaveTheResolvedRangeAlone();
    void qmlExtremesGroupSetsEveryMember();
    void qmlStopsOverridePreset();
    void qmlNullStopsAreIgnored();
    void qmlNanStopsAreIgnored();
    void qmlGradientIsAccepted();
    void gradientFillFollowsColormap();
    void gradientStrokeFollowsColormap();
    void qmlEffectColormapOverridesGradient();
    void destroyedStopsAreRemoved();
    void sharedGradientStopChangesUpdateRamp();
    void notifyingStopChangesUpdateRamp();
    void qmlBoundStopsFollowBindings();
    void qmlBoundStopsListedByIdAreReadAfterBindings();
    void replacedStopsAreNoLongerTracked();
};

void ColormapTest::defaultsToViridisRamp()
{
    const auto colormap = Colormap{};
    const auto& stops = colormap.resolvedStops();

    QCOMPARE(colormap.preset(), Colormap::Preset::Viridis);
    QVERIFY(!colormap.logScale());
    QVERIFY(stops.size() >= 2);
    // The ramp always spans the full coordinate range.
    QCOMPARE(stops.front().position, 0.0f);
    QCOMPARE(stops.back().position, 1.0f);
    // Viridis runs dark purple to yellow.
    QCOMPARE(stops.front().color, QColor{"#440154"});
    QCOMPARE(stops.back().color, QColor{"#fde725"});
}

void ColormapTest::presetsDifferFromEachOther()
{
    auto colormap = Colormap{};
    const auto viridis = colormap.resolvedStops();

    colormap.setPreset(Colormap::Preset::Grayscale);
    const auto grayscale = colormap.resolvedStops();
    QCOMPARE(grayscale.front().color, QColor{Qt::black});
    QCOMPARE(grayscale.back().color, QColor{Qt::white});
    QVERIFY(grayscale.front().color != viridis.front().color);
}

void ColormapTest::presetsSpanReferenceColors_data()
{
    QTest::addColumn<Colormap::Preset>("preset");
    QTest::addColumn<QColor>("first");
    QTest::addColumn<QColor>("last");

    QTest::newRow("Viridis") << Colormap::Preset::Viridis << QColor{"#440154"} << QColor{"#fde725"};
    QTest::newRow("Plasma") << Colormap::Preset::Plasma << QColor{"#0d0887"} << QColor{"#f0f921"};
    QTest::newRow("Inferno") << Colormap::Preset::Inferno << QColor{"#000004"} << QColor{"#fcffa4"};
    QTest::newRow("Magma") << Colormap::Preset::Magma << QColor{"#000004"} << QColor{"#fcfdbf"};
}

void ColormapTest::presetsSpanReferenceColors()
{
    QFETCH(const Colormap::Preset, preset);
    QFETCH(const QColor, first);
    QFETCH(const QColor, last);

    auto colormap = Colormap{};
    colormap.setPreset(preset);
    const auto& stops = colormap.resolvedStops();
    QCOMPARE(stops.size(), std::size_t{32});
    QCOMPARE(stops.front().position, 0.0f);
    QCOMPARE(stops.back().position, 1.0f);
    QCOMPARE(stops.front().color, first);
    QCOMPARE(stops.back().color, last);
}

void ColormapTest::reversedFlipsPresetRamp()
{
    auto colormap = Colormap{};
    const auto forward = colormap.resolvedStops();
    QVERIFY(!colormap.reversed());

    auto spy = QSignalSpy{&colormap, &Colormap::colormapChanged};
    colormap.setReversed(true);
    QCOMPARE(spy.count(), 1);
    colormap.setReversed(true);
    QCOMPARE(spy.count(), 1);

    const auto& reversed = colormap.resolvedStops();
    QCOMPARE(reversed.size(), forward.size());
    for (auto index = std::size_t{0}; index < reversed.size(); ++index) {
        const auto& mirrored = forward[forward.size() - 1 - index];
        QCOMPARE(reversed[index].color, mirrored.color);
        QCOMPARE(reversed[index].position, 1.0f - mirrored.position);
    }

    // The flip follows the ramp when the preset changes afterwards.
    colormap.setPreset(Colormap::Preset::Grayscale);
    QCOMPARE(colormap.resolvedStops().front().color, QColor{Qt::white});
    QCOMPARE(colormap.resolvedStops().back().color, QColor{Qt::black});
}

void ColormapTest::qmlReversedFlipsCustomStops()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Colormap {\n"
        "    reversed: true\n"
        "    stops: [ GradientStop { position: 0.0; color: \"#ff0000\" },\n"
        "             GradientStop { position: 0.25; color: \"#0000ff\" } ]\n"
        "}\n");
    QVERIFY(root);

    const auto* colormap = qobject_cast<Colormap*>(root);
    QVERIFY(colormap);
    // The last stop is extended to 1, then the whole ramp is mirrored.
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{3});
    QCOMPARE(stops[0].color, QColor{"#0000ff"});
    QCOMPARE(stops[0].position, 0.0f);
    QCOMPARE(stops[1].color, QColor{"#0000ff"});
    QCOMPARE(stops[1].position, 0.75f);
    QCOMPARE(stops[2].color, QColor{"#ff0000"});
    QCOMPARE(stops[2].position, 1.0f);
    delete root;
}

void ColormapTest::qmlStopsAtOnePositionKeepTheirOrder()
{
    // Twelve flat bands with hard edges: band k runs from k/12 to (k+1)/12 in color k, so
    // every inner edge has two stops at one position, the earlier band's color first.
    constexpr auto bandCount = 12;
    auto stopList = QByteArrayList{};
    for (auto band = 0; band < bandCount; ++band) {
        const auto color = QColor::fromHsv(band * 360 / bandCount, 255, 255).name().toLatin1();
        for (const auto edge : {band, band + 1}) {
            stopList.append("GradientStop { position: " + QByteArray::number(edge) + " / " + QByteArray::number(bandCount) + "; color: \"" + color + "\" }");
        }
    }
    const auto qml = "import QtQuick\nimport QAccelPlot\nColormap {\n    stops: [ " + stopList.join(",\n") + " ]\n}\n";

    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component, qml.constData());
    QVERIFY(root);
    const auto* colormap = qobject_cast<Colormap*>(root);
    QVERIFY(colormap);

    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{2 * bandCount});
    for (auto band = 0; band < bandCount; ++band) {
        const auto color = QColor{QColor::fromHsv(band * 360 / bandCount, 255, 255).name()};
        QCOMPARE(stops[static_cast<std::size_t>(2 * band)].color, color);
        QCOMPARE(stops[static_cast<std::size_t>(2 * band + 1)].color, color);
    }
    delete root;
}

void ColormapTest::boundsAreUnsetUntilAssigned()
{
    auto colormap = Colormap{};
    QVERIFY(std::isnan(colormap.min()));
    QVERIFY(std::isnan(colormap.max()));

    auto spy = QSignalSpy{&colormap, &Colormap::colormapChanged};
    colormap.setMin(-2.0);
    QCOMPARE(colormap.min(), -2.0);
    QCOMPARE(spy.count(), 1);
    // Setting the same value again must not re-notify.
    colormap.setMin(-2.0);
    QCOMPARE(spy.count(), 1);
}

void ColormapTest::setRangeNotifiesOnce()
{
    auto colormap = Colormap{};
    auto spy = QSignalSpy{&colormap, &Colormap::colormapChanged};

    colormap.setRange(2.0, 8.0);
    QCOMPARE(colormap.min(), 2.0);
    QCOMPARE(colormap.max(), 8.0);
    QCOMPARE(spy.count(), 1);

    colormap.setRange(2.0, 8.0);
    QCOMPARE(spy.count(), 1);

    colormap.setRange(2.0, 9.0);
    QCOMPARE(colormap.max(), 9.0);
    QCOMPARE(spy.count(), 2);

    // NaN unsets a bound, and unsetting an unset bound is not a change.
    const auto unset = std::numeric_limits<qreal>::quiet_NaN();
    colormap.setRange(unset, unset);
    QVERIFY(std::isnan(colormap.min()));
    QVERIFY(std::isnan(colormap.max()));
    QCOMPARE(spy.count(), 3);
    colormap.setRange(unset, unset);
    QCOMPARE(spy.count(), 3);
}

void ColormapTest::extremeColorsAreUnsetUntilAssigned_data()
{
    QTest::addColumn<QByteArray>("property");
    QTest::newRow("overColor") << QByteArray{"overColor"};
    QTest::newRow("underColor") << QByteArray{"underColor"};
    QTest::newRow("invalidColor") << QByteArray{"invalidColor"};
}

void ColormapTest::extremeColorsAreUnsetUntilAssigned()
{
    QFETCH(const QByteArray, property);
    auto colormap = Colormap{};
    auto* extremes = colormap.extremes();
    QVERIFY(extremes);
    const auto* meta = extremes->metaObject();
    const auto metaProperty = meta->property(meta->indexOfProperty(property.constData()));
    QVERIFY(metaProperty.isValid());
    QVERIFY(!metaProperty.read(extremes).value<QColor>().isValid());

    auto colormapSpy = QSignalSpy{&colormap, &Colormap::colormapChanged};
    auto ownSpy = QSignalSpy{extremes, metaProperty.notifySignal()};
    QVERIFY(metaProperty.write(extremes, QColor{Qt::magenta}));
    QCOMPARE(metaProperty.read(extremes).value<QColor>(), QColor{Qt::magenta});
    QCOMPARE(ownSpy.count(), 1);
    QCOMPARE(colormapSpy.count(), 1);
    QVERIFY(metaProperty.write(extremes, QColor{Qt::magenta}));
    QCOMPARE(colormapSpy.count(), 1);

    // An invalid color unsets it, as the reset does.
    QVERIFY(metaProperty.write(extremes, QColor{}));
    QVERIFY(!metaProperty.read(extremes).value<QColor>().isValid());
    QCOMPARE(ownSpy.count(), 2);
    QCOMPARE(colormapSpy.count(), 2);
    QVERIFY(metaProperty.write(extremes, QColor{Qt::gray}));
    QVERIFY(metaProperty.reset(extremes));
    QVERIFY(!metaProperty.read(extremes).value<QColor>().isValid());
    QCOMPARE(ownSpy.count(), 4);
    QCOMPARE(colormapSpy.count(), 4);
}

void ColormapTest::extremeThresholdsAreUnsetUntilAssigned_data()
{
    QTest::addColumn<QByteArray>("property");
    QTest::newRow("overThreshold") << QByteArray{"overThreshold"};
    QTest::newRow("underThreshold") << QByteArray{"underThreshold"};
}

void ColormapTest::extremeThresholdsAreUnsetUntilAssigned()
{
    QFETCH(const QByteArray, property);
    const auto nan = std::numeric_limits<double>::quiet_NaN();
    auto colormap = Colormap{};
    auto* extremes = colormap.extremes();
    const auto* meta = extremes->metaObject();
    const auto metaProperty = meta->property(meta->indexOfProperty(property.constData()));
    QVERIFY(metaProperty.isValid());
    QVERIFY(std::isnan(metaProperty.read(extremes).toDouble()));

    auto colormapSpy = QSignalSpy{&colormap, &Colormap::colormapChanged};
    auto ownSpy = QSignalSpy{extremes, metaProperty.notifySignal()};
    QVERIFY(metaProperty.write(extremes, 17.0));
    QCOMPARE(metaProperty.read(extremes).toDouble(), 17.0);
    QCOMPARE(ownSpy.count(), 1);
    QCOMPARE(colormapSpy.count(), 1);
    QVERIFY(metaProperty.write(extremes, 17.0));
    QCOMPARE(colormapSpy.count(), 1);

    // A threshold differing in its last bit is a change: thresholds compare values exactly.
    QVERIFY(metaProperty.write(extremes, std::nextafter(17.0, 18.0)));
    QCOMPARE(ownSpy.count(), 2);
    QCOMPARE(colormapSpy.count(), 2);

    // NaN unsets it, as the reset does.
    QVERIFY(metaProperty.write(extremes, nan));
    QVERIFY(std::isnan(metaProperty.read(extremes).toDouble()));
    QCOMPARE(ownSpy.count(), 3);
    QCOMPARE(colormapSpy.count(), 3);
    QVERIFY(metaProperty.write(extremes, nan));
    QCOMPARE(ownSpy.count(), 3);
    QVERIFY(metaProperty.write(extremes, 1.0));
    QVERIFY(metaProperty.reset(extremes));
    QVERIFY(std::isnan(metaProperty.read(extremes).toDouble()));
    QCOMPARE(ownSpy.count(), 5);
    QCOMPARE(colormapSpy.count(), 5);
}

void ColormapTest::extremeColorsLeaveTheResolvedRangeAlone()
{
    const auto nan = std::numeric_limits<double>::quiet_NaN();
    auto heatmap = HeatmapSeries{};
    heatmap.setValues({nan, 2.0, 5.0, -1.0}, 2);
    heatmap.colormap()->setLogScale(true);
    QCOMPARE(heatmap.dataValueMin(), 2.0);
    QCOMPARE(heatmap.dataValueMax(), 5.0);

    auto* extremes = heatmap.colormap()->extremes();
    extremes->setInvalidColor(Qt::magenta);
    extremes->setOverColor(Qt::red);
    extremes->setUnderColor(Qt::blue);
    QCOMPARE(heatmap.dataValueMin(), 2.0);
    QCOMPARE(heatmap.dataValueMax(), 5.0);
}

void ColormapTest::qmlExtremesGroupSetsEveryMember()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Colormap {\n"
        "    min: 0\n"
        "    max: 120\n"
        "    extremes {\n"
        "        overColor: \"red\"; overThreshold: 17\n"
        "        underColor: \"#4060ff\"; underThreshold: 1\n"
        "        invalidColor: \"gray\"\n"
        "    }\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = qobject_cast<Colormap*>(root);
    QVERIFY(colormap);
    QCOMPARE(colormap->extremes()->overColor(), QColor{Qt::red});
    QCOMPARE(colormap->extremes()->underColor(), QColor{"#4060ff"});
    QCOMPARE(colormap->extremes()->invalidColor(), QColor{"gray"});
    QCOMPARE(colormap->extremes()->overThreshold(), 17.0);
    QCOMPARE(colormap->extremes()->underThreshold(), 1.0);
    delete root;
}

void ColormapTest::qmlStopsOverridePreset()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Colormap {\n"
        "    preset: Colormap.Grayscale\n"
        "    stops: [ GradientStop { position: 0.0; color: \"#ff0000\" },\n"
        "             GradientStop { position: 1.0; color: \"#0000ff\" } ]\n"
        "}\n");
    QVERIFY(root);

    const auto* colormap = qobject_cast<Colormap*>(root);
    QVERIFY(colormap);
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{2});
    // Explicit stops win over the preset, which would be black-to-white here.
    QCOMPARE(stops.front().color, QColor{"#ff0000"});
    QCOMPARE(stops.back().color, QColor{"#0000ff"});
    delete root;
}

void ColormapTest::qmlNullStopsAreIgnored()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    // A JavaScript array reaches the list one element at a time, null elements included.
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    id: root\n"
        "    property alias colormap: map\n"
        "    property var missing: null\n"
        "    Gradient {\n"
        "        GradientStop { id: first; position: 0.0; color: \"#ff0000\" }\n"
        "        GradientStop { id: second; position: 1.0; color: \"#0000ff\" }\n"
        "    }\n"
        "    Colormap { id: map; stops: [root.missing, first, second] }\n"
        "}\n");
    QVERIFY(root);

    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{2});
    QCOMPARE(stops.front().color, QColor{"#ff0000"});
    QCOMPARE(stops.back().color, QColor{"#0000ff"});
    QCOMPARE(QQmlListReference(colormap, "stops").count(), 2);
    delete root;
}

void ColormapTest::qmlNanStopsAreIgnored()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Colormap {\n"
        "    stops: [ GradientStop { position: 0.5; color: \"#00ff00\" },\n"
        "             GradientStop { position: NaN; color: \"#000000\" } ]\n"
        "}\n");
    QVERIFY(root);

    const auto* colormap = qobject_cast<Colormap*>(root);
    QVERIFY(colormap);
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{3});
    QCOMPARE(stops[0].position, 0.0f);
    QCOMPARE(stops[1].position, 0.5f);
    QCOMPARE(stops[2].position, 1.0f);
    for (const auto& stop : stops) {
        QCOMPARE(stop.color, QColor{"#00ff00"});
    }
    delete root;
}

void ColormapTest::qmlGradientIsAccepted()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    // Sharing one ramp between a colour bar and a series is the common case, so assigning
    // another object's stop list has to work.
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    property alias colormap: map\n"
        "    Gradient {\n"
        "        id: ramp\n"
        "        GradientStop { position: 0.0; color: \"#fde725\" }\n"
        "        GradientStop { position: 1.0; color: \"#440154\" }\n"
        "    }\n"
        "    Colormap { id: map; stops: ramp.stops }\n"
        "}\n");
    QVERIFY(root);

    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{2});
    QCOMPARE(stops.front().color, QColor{"#fde725"});
    QCOMPARE(stops.back().color, QColor{"#440154"});
    delete root;
}

void ColormapTest::gradientFillFollowsColormap()
{
    verifyEffectFollowsColormap<GradientFill>();
}

void ColormapTest::gradientStrokeFollowsColormap()
{
    verifyEffectFollowsColormap<GradientStroke>();
}

void ColormapTest::qmlEffectColormapOverridesGradient()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    property alias fill: fillEffect\n"
        "    property alias stroke: strokeEffect\n"
        "    Gradient {\n"
        "        id: ramp\n"
        "        GradientStop { position: 0.0; color: \"#ff0000\" }\n"
        "        GradientStop { position: 1.0; color: \"#0000ff\" }\n"
        "    }\n"
        "    GradientFill {\n"
        "        id: fillEffect\n"
        "        gradient: ramp\n"
        "        colormap: Colormap { preset: Colormap.Grayscale }\n"
        "    }\n"
        "    GradientStroke {\n"
        "        id: strokeEffect\n"
        "        gradient: ramp\n"
        "        colormap: Colormap { preset: Colormap.Grayscale }\n"
        "    }\n"
        "}\n");
    QVERIFY(root);

    auto* fill = root->property("fill").value<GradientFill*>();
    auto* stroke = root->property("stroke").value<GradientStroke*>();
    QVERIFY(fill);
    QVERIFY(stroke);
    QCOMPARE(fill->payload().stops.front().color, QColor{Qt::black});
    QCOMPARE(stroke->payload().stops.back().color, QColor{Qt::white});

    // Without a colormap the effects fall back to the gradient stops.
    fill->setColormap(nullptr);
    stroke->setColormap(nullptr);
    QCOMPARE(fill->payload().stops.front().color, QColor{"#ff0000"});
    QCOMPARE(stroke->payload().stops.back().color, QColor{"#0000ff"});
    delete root;
}

void ColormapTest::destroyedStopsAreRemoved()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    property alias colormap: map\n"
        "    property alias ramp: ramp\n"
        "    Gradient {\n"
        "        id: ramp\n"
        "        GradientStop { position: 0.0; color: \"#ff0000\" }\n"
        "        GradientStop { position: 1.0; color: \"#0000ff\" }\n"
        "    }\n"
        "    Colormap { id: map; Component.onCompleted: stops = ramp.stops }\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#ff0000"});
    auto spy = QSignalSpy{colormap, &Colormap::colormapChanged};

    // The stops belong to the gradient, which can go away before the colormap does.
    delete root->property("ramp").value<QObject*>();

    auto stops = colormap->stops();
    QCOMPARE(stops.count(&stops), 0);
    QVERIFY(spy.count() >= 1);
    // Without valid stops the preset supplies the ramp again.
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#440154"});
    colormap->setReversed(true);
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#fde725"});
    delete root;
}

void ColormapTest::sharedGradientStopChangesUpdateRamp()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    property alias colormap: map\n"
        "    property alias firstStop: firstStop\n"
        "    Gradient {\n"
        "        id: ramp\n"
        "        GradientStop { id: firstStop; position: 0.0; color: \"#ff0000\" }\n"
        "        GradientStop { position: 1.0; color: \"#0000ff\" }\n"
        "    }\n"
        "    Colormap { id: map; stops: ramp.stops }\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    auto spy = QSignalSpy{colormap, &Colormap::colormapChanged};

    // GradientStop has no change signals of its own; its Gradient emits updated().
    auto* firstStop = root->property("firstStop").value<QObject*>();
    QVERIFY(firstStop);
    firstStop->setProperty("color", QColor{"#00ff00"});

    QCOMPARE(spy.count(), 1);
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#00ff00"});
    delete root;
}

void ColormapTest::notifyingStopChangesUpdateRamp()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Colormap {\n"
        "    property alias firstStop: firstStop\n"
        "    stops: [ QtObject { id: firstStop; property real position: 0.0; property color color: \"#ff0000\" },\n"
        "             QtObject { property real position: 1.0; property color color: \"#0000ff\" } ]\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = qobject_cast<Colormap*>(root);
    QVERIFY(colormap);
    auto spy = QSignalSpy{colormap, &Colormap::colormapChanged};

    auto* firstStop = root->property("firstStop").value<QObject*>();
    QVERIFY(firstStop);
    firstStop->setProperty("color", QColor{"#00ff00"});
    firstStop->setProperty("position", 0.5);

    QCOMPARE(spy.count(), 2);
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.front().color, QColor{"#00ff00"});
    QCOMPARE(stops[1].position, 0.5f);
    delete root;
}

void ColormapTest::qmlBoundStopsFollowBindings()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    // Inline GradientStops read their bindings after being appended and have no change signals.
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    id: root\n"
        "    property color low: \"#ff0000\"\n"
        "    property real middle: 0.25\n"
        "    property alias colormap: map\n"
        "    Colormap {\n"
        "        id: map\n"
        "        stops: [ GradientStop { position: 0.0; color: root.low },\n"
        "                 GradientStop { position: root.middle; color: \"#00ff00\" },\n"
        "                 GradientStop { position: 1.0; color: \"#0000ff\" } ]\n"
        "    }\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    QCOMPARE(colormap->resolvedStops().size(), std::size_t{3});
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#ff0000"});
    QCOMPARE(colormap->resolvedStops()[1].position, 0.25f);
    auto spy = QSignalSpy{colormap, &Colormap::colormapChanged};

    root->setProperty("low", QColor{"#ffff00"});
    QCOMPARE(spy.count(), 1);
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#ffff00"});

    root->setProperty("middle", 0.75);
    QCOMPARE(spy.count(), 2);
    QCOMPARE(colormap->resolvedStops()[1].position, 0.75f);
    delete root;
}

void ColormapTest::qmlBoundStopsListedByIdAreReadAfterBindings()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    // Stops outside the list and outside a Gradient have no change signals. Declared before the
    // colormap, their bindings run after its stops binding.
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    id: root\n"
        "    property color low: \"#ff0000\"\n"
        "    property real middle: 0.25\n"
        "    property alias colormap: map\n"
        "    GradientStop { id: first; position: 0.0; color: root.low }\n"
        "    GradientStop { id: second; position: root.middle; color: \"#00ff00\" }\n"
        "    GradientStop { id: last; position: 1.0; color: \"#0000ff\" }\n"
        "    Colormap { id: map; stops: [first, second, last] }\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    const auto& stops = colormap->resolvedStops();
    QCOMPARE(stops.size(), std::size_t{3});
    QCOMPARE(stops.front().color, QColor{"#ff0000"});
    QCOMPARE(stops[1].position, 0.25f);
    delete root;
}

void ColormapTest::replacedStopsAreNoLongerTracked()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    auto* root = build(engine, component,
        "import QtQuick\n"
        "import QAccelPlot\n"
        "Item {\n"
        "    property alias colormap: map\n"
        "    property alias firstStop: firstStop\n"
        "    property alias otherRamp: otherRamp\n"
        "    Gradient {\n"
        "        id: ramp\n"
        "        GradientStop { id: firstStop; position: 0.0; color: \"#ff0000\" }\n"
        "        GradientStop { position: 1.0; color: \"#0000ff\" }\n"
        "    }\n"
        "    Gradient {\n"
        "        id: otherRamp\n"
        "        GradientStop { position: 0.0; color: \"#00ff00\" }\n"
        "        GradientStop { position: 1.0; color: \"#ffffff\" }\n"
        "    }\n"
        "    Colormap { id: map; stops: ramp.stops }\n"
        "}\n");
    QVERIFY(root);
    auto* colormap = root->property("colormap").value<Colormap*>();
    QVERIFY(colormap);
    QQmlProperty::write(colormap, "stops", QQmlProperty::read(root->property("otherRamp").value<QObject*>(), "stops"));
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#00ff00"});
    auto spy = QSignalSpy{colormap, &Colormap::colormapChanged};

    root->property("firstStop").value<QObject*>()->setProperty("color", QColor{"#ffff00"});
    delete root->property("firstStop").value<QObject*>();

    QCOMPARE(spy.count(), 0);
    QCOMPARE(colormap->resolvedStops().front().color, QColor{"#00ff00"});
    delete root;
}

} // namespace QAccelPlot

using QAccelPlot::ColormapTest;
QTEST_MAIN(ColormapTest)
#include "tst_colormap.moc"
