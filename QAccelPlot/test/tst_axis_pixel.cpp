//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/internal/AxisPixel.hpp"

#include <QtTest/QtTest>

#include <cmath>

namespace QAccelPlot {

namespace {

constexpr auto kLength = qreal{300.0};

} // namespace

class AxisPixelTest : public QObject {
    Q_OBJECT

private slots:
    void outOfDomainValuesLieBeyondTheMatchingEdge_data();
    void outOfDomainValuesLieBeyondTheMatchingEdge();
    void placeableValuesFollowTheAxis();
    void nanStaysNaN();
};

void AxisPixelTest::outOfDomainValuesLieBeyondTheMatchingEdge_data()
{
    QTest::addColumn<Axis::Side>("side");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<bool>("reversed");
    QTest::addColumn<bool>("smallestAtPixelZero");

    for (const auto logScale : {false, true}) {
        const auto* scale = logScale ? "log" : "linear";
        QTest::addRow("horizontal, %s", scale) << Axis::Bottom << logScale << false << true;
        QTest::addRow("horizontal, %s, reversed", scale) << Axis::Bottom << logScale << true << false;
        QTest::addRow("vertical, %s", scale) << Axis::Left << logScale << false << false;
        QTest::addRow("vertical, %s, reversed", scale) << Axis::Left << logScale << true << true;
    }
}

void AxisPixelTest::outOfDomainValuesLieBeyondTheMatchingEdge()
{
    QFETCH(const Axis::Side, side);
    QFETCH(const bool, logScale);
    QFETCH(const bool, reversed);
    QFETCH(const bool, smallestAtPixelZero);
    auto axis = Axis{nullptr, side};
    axis.setViewportMin(reversed ? 100.0 : 1.0);
    axis.setViewportMax(reversed ? 1.0 : 100.0);
    axis.setLogScale(logScale);

    const auto belowPixel = smallestAtPixelZero ? -qInf() : qInf();
    const auto belowEdge = smallestAtPixelZero ? 0.0 : kLength;
    auto belowValues = QList<double>{-qInf()};
    if (logScale) {
        belowValues << 0.0 << -5.0;
    }
    for (const auto value : std::as_const(belowValues)) {
        QCOMPARE(Internal::edgePixel(value, axis, kLength), belowPixel);
        QCOMPARE(Internal::finiteEdgePixel(value, axis, kLength), belowEdge);
    }
    QCOMPARE(Internal::edgePixel(qInf(), axis, kLength), -belowPixel);
    QCOMPARE(Internal::finiteEdgePixel(qInf(), axis, kLength), kLength - belowEdge);
}

void AxisPixelTest::placeableValuesFollowTheAxis()
{
    auto axis = Axis{nullptr, Axis::Left};
    axis.setViewportMin(0.0);
    axis.setViewportMax(100.0);

    // A finite value outside the viewport range stays outside the plot area.
    for (const auto value : {-50.0, 0.0, 25.0, 100.0, 150.0}) {
        QCOMPARE(Internal::edgePixel(value, axis, kLength), axis.coordToPixel(value, kLength));
        QCOMPARE(Internal::finiteEdgePixel(value, axis, kLength), axis.coordToPixel(value, kLength));
    }
    QCOMPARE(Internal::finiteEdgePixel(150.0, axis, kLength), -kLength / 2.0);
}

void AxisPixelTest::nanStaysNaN()
{
    auto axis = Axis{nullptr, Axis::Left};
    axis.setViewportMin(1.0);
    axis.setViewportMax(100.0);
    for (const auto logScale : {false, true}) {
        axis.setLogScale(logScale);
        QVERIFY(std::isnan(Internal::edgePixel(qQNaN(), axis, kLength)));
        QVERIFY(std::isnan(Internal::finiteEdgePixel(qQNaN(), axis, kLength)));
    }
}

} // namespace QAccelPlot

using QAccelPlot::AxisPixelTest;
QTEST_MAIN(AxisPixelTest)
#include "tst_axis_pixel.moc"
