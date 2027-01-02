//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/internal/AxisLayout.hpp"

#include <QtTest/QtTest>

#include <memory>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kSize = QSizeF{400.0, 300.0};
constexpr auto kPadding = QMarginsF{1.0, 2.0, 3.0, 4.0};
constexpr auto kTickOverlap = 5;

// Returns the rectangle of a placement without the room for edge tick labels past both ends of the axis.
QRectF withoutLabelRoom(const Internal::AxisPlacement& placement)
{
    const auto room = placement.axis->labelOverflow();
    return placement.axis->orientation() == Qt::Horizontal ? placement.rect.adjusted(room, 0.0, -room, 0.0) : placement.rect.adjusted(0.0, room, 0.0, -room);
}

} // namespace

class AxisLayoutTest : public QObject {
    Q_OBJECT

private slots:
    void cleanup();

    void plotAreaFillsThePaddingWithoutAxes();
    void primaryAxesSurroundThePlotArea();
    void labelRoomExtendsPastBothEnds();
    void extraAxesStackOnTheirSide_data();
    void extraAxesStackOnTheirSide();
    void orientationOfAnExtraAxisWinsOverItsSide();
    void hiddenAxesTakeNoSpace();
    void tooSmallItemKeepsAPlotArea();

private:
    // Returns an axis with inward ticks that overlap the plot area by kTickOverlap.
    Axis* makeAxis(Axis::Side side, qreal layoutSize);

    std::vector<std::unique_ptr<Axis>> axes_;
};

Axis* AxisLayoutTest::makeAxis(const Axis::Side side, const qreal layoutSize)
{
    auto* axis = axes_.emplace_back(std::make_unique<Axis>(nullptr, side)).get();
    axis->setLayoutSize(layoutSize);
    axis->setBaselinePadding(0.0);
    axis->ticker()->setTickLengthIn(kTickOverlap);
    axis->ticker()->setSubtickLengthIn(0);
    return axis;
}

void AxisLayoutTest::cleanup()
{
    axes_.clear();
}

void AxisLayoutTest::plotAreaFillsThePaddingWithoutAxes()
{
    const auto layout = Internal::axisLayout({}, kSize, kPadding);

    QCOMPARE(layout.plotRect, QRectF(1.0, 2.0, 396.0, 294.0));
    QVERIFY(layout.placements.isEmpty());
}

void AxisLayoutTest::primaryAxesSurroundThePlotArea()
{
    auto places = Internal::AxisPlaces{};
    places.left = makeAxis(Axis::Left, 10.0);
    places.top = makeAxis(Axis::Top, 20.0);
    places.right = makeAxis(Axis::Right, 30.0);
    places.bottom = makeAxis(Axis::Bottom, 40.0);

    const auto layout = Internal::axisLayout(places, kSize, kPadding);

    QCOMPARE(layout.plotRect, QRectF(11.0, 22.0, 356.0, 234.0));
    QCOMPARE(layout.placements.size(), 4);
    for (const auto& placement : layout.placements) {
        const auto* axis = placement.axis;
        // Each item reaches from its layoutSize outside the plot area to its ticks inside it.
        const auto expected = axis == places.left ? QRectF(1.0, 22.0, 15.0, 234.0)
            : axis == places.top                  ? QRectF(11.0, 2.0, 356.0, 25.0)
            : axis == places.right                ? QRectF(362.0, 22.0, 35.0, 234.0)
                                                  : QRectF(11.0, 251.0, 356.0, 45.0);
        QCOMPARE(withoutLabelRoom(placement), expected);
    }
}

void AxisLayoutTest::labelRoomExtendsPastBothEnds()
{
    auto places = Internal::AxisPlaces{};
    places.left = makeAxis(Axis::Left, 10.0);
    const auto labelRoom = places.left->labelOverflow();
    QVERIFY(labelRoom > 0.0);

    const auto layout = Internal::axisLayout(places, kSize, kPadding);

    QCOMPARE(layout.plotRect, QRectF(11.0, 2.0, 386.0, 294.0));
    QCOMPARE(layout.placements.constFirst().rect, QRectF(1.0, 2.0 - labelRoom, 15.0, 294.0 + 2.0 * labelRoom));
}

void AxisLayoutTest::extraAxesStackOnTheirSide_data()
{
    QTest::addColumn<Axis::Side>("side");
    QTest::addColumn<QRectF>("plotRect");
    QTest::addColumn<QRectF>("first");
    QTest::addColumn<QRectF>("second");

    // A primary axis of 10, then extra axes of 20 and 30, each with the tick overlap of 5 outside the plot area.
    QTest::newRow("left") << Axis::Left << QRectF(71.0, 2.0, 326.0, 294.0) << QRectF(1.0, 2.0, 25.0, 294.0) << QRectF(26.0, 2.0, 35.0, 294.0);
    QTest::newRow("top") << Axis::Top << QRectF(1.0, 72.0, 396.0, 224.0) << QRectF(1.0, 2.0, 396.0, 25.0) << QRectF(1.0, 27.0, 396.0, 35.0);
    QTest::newRow("right") << Axis::Right << QRectF(1.0, 2.0, 326.0, 294.0) << QRectF(372.0, 2.0, 25.0, 294.0) << QRectF(337.0, 2.0, 35.0, 294.0);
    QTest::newRow("bottom") << Axis::Bottom << QRectF(1.0, 2.0, 396.0, 224.0) << QRectF(1.0, 236.0, 396.0, 25.0) << QRectF(1.0, 261.0, 396.0, 35.0);
}

void AxisLayoutTest::extraAxesStackOnTheirSide()
{
    QFETCH(const Axis::Side, side);
    QFETCH(const QRectF, plotRect);
    QFETCH(const QRectF, first);
    QFETCH(const QRectF, second);
    auto places = Internal::AxisPlaces{};
    auto*& primary = side == Axis::Left ? places.left : side == Axis::Top ? places.top : side == Axis::Right ? places.right : places.bottom;
    primary = makeAxis(side, 10.0);
    places.extra = {makeAxis(side, 20.0), makeAxis(side, 30.0)};

    const auto layout = Internal::axisLayout(places, kSize, kPadding);

    QCOMPARE(layout.plotRect, plotRect);
    QCOMPARE(layout.placements.size(), 3);
    QCOMPARE(layout.placements.at(1).axis, places.extra.at(0));
    QCOMPARE(withoutLabelRoom(layout.placements.at(1)), first);
    QCOMPARE(layout.placements.at(2).axis, places.extra.at(1));
    QCOMPARE(withoutLabelRoom(layout.placements.at(2)), second);
}

void AxisLayoutTest::orientationOfAnExtraAxisWinsOverItsSide()
{
    auto places = Internal::AxisPlaces{};
    places.extra = {makeAxis(Axis::Bottom, 20.0)};
    places.extra.constFirst()->setOrientation(Qt::Vertical);

    const auto layout = Internal::axisLayout(places, kSize, kPadding);

    QCOMPARE(layout.plotRect, QRectF(1.0, 2.0, 371.0, 294.0));
    QCOMPARE(withoutLabelRoom(layout.placements.constFirst()), QRectF(372.0, 2.0, 25.0, 294.0));
}

void AxisLayoutTest::hiddenAxesTakeNoSpace()
{
    auto places = Internal::AxisPlaces{};
    places.bottom = makeAxis(Axis::Bottom, 10.0);
    places.extra = {makeAxis(Axis::Bottom, 20.0), makeAxis(Axis::Bottom, 30.0)};
    places.bottom->setVisible(false);
    places.extra.constFirst()->setVisible(false);
    places.extra.constFirst()->setPosition({7.0, 8.0});

    const auto layout = Internal::axisLayout(places, kSize, kPadding);

    QCOMPARE(layout.plotRect, QRectF(1.0, 2.0, 396.0, 259.0));
    QVERIFY(!layout.placements.at(0).rect.size().isValid());
    QVERIFY(!layout.placements.at(1).rect.size().isValid());
    QCOMPARE(layout.placements.at(1).rect.topLeft(), QPointF(7.0, 8.0));
    QCOMPARE(withoutLabelRoom(layout.placements.at(2)), QRectF(1.0, 261.0, 396.0, 35.0));
}

void AxisLayoutTest::tooSmallItemKeepsAPlotArea()
{
    auto places = Internal::AxisPlaces{};
    places.left = makeAxis(Axis::Left, 50.0);
    places.bottom = makeAxis(Axis::Bottom, 50.0);

    const auto layout = Internal::axisLayout(places, {20.0, 20.0}, kPadding);

    QCOMPARE(layout.plotRect.size(), QSizeF(Internal::kEmptyPlotAreaLength, Internal::kEmptyPlotAreaLength));
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::AxisLayoutTest)
#include "tst_axis_layout.moc"
